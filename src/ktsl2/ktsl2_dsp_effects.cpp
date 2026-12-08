#include "ktsl2_dsp_effects.h"
#include <math.h>
#include <string.h>
#include <intrin.h>

namespace ktsl2 {

using namespace DirectX;

// ============================================================================
// Batch 1: Ctors/Dtors, EffectNodeBase, EffectNodeRoot, StreamVoiceObj,
//          EffectPlayerImpl, EffectOwner helpers, AudioListenerData
// ============================================================================

// FUNCTION: KTSL2 0x1403b2ff0
VoiceTrackSlotEffA::VoiceTrackSlotEffA(void* subBuf, uint32_t subCount)
    : f00(0.0f)
    , f04(1.0f)
    , f08(1.0f)
    , f0c(1.0f)
    , subs((TrackSub4C*)(((uintptr_t)subBuf + 7) & ~(uintptr_t)7))
    , b18((uint8_t)subCount)
    , b19(0)
    , b1a(0)
    , b1b(0)
    , u1c(0)
    , f20(0.0f)
    , f24(0.0f) {
    for (uint32_t i = 0; i < subCount; ++i) {
        new (&subs[i]) TrackSub4C();
    }
}

// FUNCTION: KTSL2 0x1403b30c0
VoiceTrackSlotEffB::VoiceTrackSlotEffB(void* subBuf, uint32_t subCount)
    : f00(0.0f)
    , f04(1.0f)
    , f08(1.0f)
    , f0c(1.0f)
    , subs((TrackSub4C*)(((uintptr_t)subBuf + 7) & ~(uintptr_t)7))
    , b18((uint8_t)subCount)
    , b19(0)
    , b1a(0)
    , b1b(0)
    , u1c(0)
    , f20(0.0f)
    , f24(0.0f) {
    for (uint32_t i = 0; i < subCount; ++i) {
        new (&subs[i]) TrackSub4C();
    }
}

// FUNCTION: KTSL2 0x1403b3190
StreamVoiceObj::StreamVoiceObj(const StreamVoiceInitDesc* desc, void* blockBuf)
    : m_lock()
    , m_event(true, true, NULL)
    , m_format(desc->format)
    , m_channels(desc->channels)
    , m_sampleRate(desc->sampleRate)
    , m_u4c(desc->u0c)
    , m_blockSize(desc->blockSize)
    , m_blockCount(desc->blockCount)
    , m_ringMem(desc->ringMem)
    , m_blocks((StreamRingBlock*)blockBuf)
    , m_bEof(false)
    , m_state(1)
    , m_playedSamples(0)
    , m_queuedBlocks(0)
    , m_readIdx(0) {
    uint8_t* ptr = m_ringMem;
    for (uint32_t i = 0; i < m_blockCount; ++i) {
        new (&m_blocks[i]) StreamRingBlock(ptr);
        ptr += m_blockSize;
    }
}

StreamVoiceObj::~StreamVoiceObj() {
    m_event.Signal();
}

// FUNCTION: KTSL2 0x1403b32c0
EffectNodeLayer::EffectNodeLayer(EffectOwner* owner, const Node1Data* data, RefCountedAsset* ref, void* workBuf, float fParam, uint32_t uParam)
    : EffectNodeBase(owner)
    , m_data(data)
    , m_ref(ref)
    , m_paramCount(data->paramCount)
    , m_params(data->paramCount > 0 ? (ParamEntry*)(((uintptr_t)workBuf + 7) & ~(uintptr_t)7) : NULL)
    , m_u58(0)
    , m_f5c(0.0f)
    , m_f60(1.0f)
    , m_f64(0.0f)
    , m_f68(0.0f)
    , m_f6c(0.0f)
    , m_f70(0.0f)
    , m_f74(0.0f)
    , m_f78(fParam)
    , m_u7c(uParam)
    , m_u80(0)
    , m_u84(0)
    , m_u88(0)
    , m_u8c(0)
    , m_f90(0.0f)
    , m_f94(0.0f)
    , m_f98(1.0f)
    , m_envelope((IEnvelope*)((uint64_t*)0 + (((uintptr_t)(data->paramCount > 0 ? (uint8_t*)workBuf + (size_t)data->paramCount * sizeof(ParamEntry) + 8 : (uint8_t*)workBuf) + 7) >> 3)))
    , m_fA8(1.0f)
    , m_fAC(-1.0f)
    , m_delayTotal(0)
    , m_delayStart(0)
    , m_delayCur(0)
    , m_uBC(0)
    , m_fC0(1.0f)
    , m_fC4(1.0f)
    , m_fC8(1.0f)
    , m_fCC(0.0f)
    , m_rampDur(0)
    , m_rampType(0.0f)
    , m_uD8(0)
    , m_bDC(false)
    , m_bDD(false)
    , m_uDE(0) {
    if (m_ref != NULL) {
        _InterlockedIncrement(&m_ref->m_refCount);
    }
    if ((data->flags & 0x400) != 0) {
        new (m_envelope) EnvelopeB((const uint8_t*)data + data->envOffset);
    } else {
        new (m_envelope) EnvelopeA();
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        new (&m_params[i]) ParamEntry((const ParamCurveData*)((const uint8_t*)data + ((const uint32_t*)((const uint8_t*)data + data->paramTableOffset))[i]));
    }
}

// FUNCTION: KTSL2 0x1403b3580
EffectNodeWave::EffectNodeWave(EffectOwner* owner, void* f38, const Node4Data* data, RefCountedAsset* refA, RefCountedAsset* refB, void* streamReader, uint32_t streamId, void* workBuf, uint32_t trackCount, uint32_t subCount)
    : EffectNodeBase(owner)
    , m_f38(f38)
    , m_data(data)
    , m_refA(refA)
    , m_f50(1.0f)
    , m_refB(refB)
    , m_releasedRefA(false)
    , m_b61(false)
    , m_b62(false)
    , m_b63(false)
    , m_streamReader(streamReader)
    , m_streamId(streamId)
    , m_voiceList()
    , m_fA8(1.0f)
    , m_fAC(0.0f)
    , m_uB0(0)
    , m_uB4(0)
    , m_uB8(0)
    , m_uBC(0)
    , m_uC0(0)
    , m_uC4(0)
    , m_uC8(0)
    , m_uCC(0)
    , m_uD0(0)
    , m_uD4(0)
    , m_fD8(0.0f)
    , m_uDC(0)
    , m_uE0(0)
    , m_uE4(0)
    , m_uE8(0)
    , m_trackCount(trackCount)
    , m_subCount(subCount)
    , m_trackStates((((uint8_t)(owner->m_flags >> 9) & 1) != 0) ? (TrackDelayState*)(((uintptr_t)workBuf + 7) & ~(uintptr_t)7) : NULL)
    , m_tracks((VoiceTrackSlotEffA*)((uint64_t*)0 + (((uintptr_t)(m_trackStates != NULL ? (void*)(m_trackStates + trackCount) : workBuf) + 7) >> 3)))
    , m_f108(0.0f)
    , m_f10c(1.0f)
    , m_f110(0.0f)
    , m_f114(0.0f)
    , m_f118(1.0f)
    , m_f11c(1.0f)
    , m_f140(-1.0f)
    , m_u144(0)
    , m_u148(0)
    , m_b14c(false)
    , m_b14d(false)
    , m_b14e(0) {
    memset(&m_u64, 0, 0x14);
    _InterlockedIncrement(&m_refA->m_refCount);
    (*(void(**)(void*))(*(uintptr_t*)m_streamReader + 8))(m_streamReader);
    if (m_refB != NULL) {
        _InterlockedIncrement(&m_refB->m_refCount);
    }
    for (uint32_t i = 0; i < 8; ++i) {
        m_trackGains[i] = 1.0f;
    }
    uint32_t subStride = subCount * sizeof(TrackSub4C) + 8;
    uint8_t* subPtr = (uint8_t*)(m_tracks + trackCount);
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        if (m_trackStates != NULL) {
            m_trackStates[i].value = -1.0f;
            m_trackStates[i].f04 = 0;
        }
        new (&m_tracks[i]) VoiceTrackSlotEffA(subPtr, subCount);
        subPtr += subStride;
    }
    const uint8_t* ab = m_refA->m_data;
    if (*(const uint32_t*)(ab + 0x10) >= 1) {
        const uint32_t* tbl = (const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
        const uint8_t* entry = ab + tbl[0];
        switch (*(const uint32_t*)entry) {
        case 0x6cfcf4a0u:
            m_f50 = *(const float*)(entry + 0x50);
            break;
        case 0xd71f3a79u:
            m_f50 = *(const float*)(entry + 0x40);
            break;
        default:
            break;
        }
    }
}

// FUNCTION: KTSL2 0x1403b3900
EffectNodeGroup::EffectNodeGroup(EffectOwner* owner, const Node3Data* data, RefCountedAsset* ref, void* workBuf, float fParam)
    : EffectNodeBase(owner)
    , m_data(data)
    , m_ref(ref)
    , m_paramCount(*(const uint32_t*)((const uint8_t*)data + 0x40))
    , m_params(*(const uint32_t*)((const uint8_t*)data + 0x40) > 0 ? (ParamEntry*)(((uintptr_t)workBuf + 7) & ~(uintptr_t)7) : NULL)
    , m_u58(0)
    , m_f5c(0.0f)
    , m_u60(0)
    , m_f64(0.0f)
    , m_u68(0)
    , m_f6c(1.0f)
    , m_f70(0.0f)
    , m_f74(0.0f)
    , m_f78(0.0f)
    , m_f7c(fParam)
    , m_f80(0.0f)
    , m_f84(0.0f)
    , m_f88(0.0f)
    , m_f8c(0.0f)
    , m_u90(0)
    , m_u94(0)
    , m_u98(0)
    , m_u9c(0)
    , m_uA0(0)
    , m_bA4(false)
    , m_bA5(0) {
    if (m_ref != NULL) {
        _InterlockedIncrement(&m_ref->m_refCount);
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        new (&m_params[i]) ParamEntry((const ParamCurveData*)((const uint8_t*)data + ((const uint32_t*)((const uint8_t*)data + *(const uint32_t*)((const uint8_t*)data + 0x44)))[i]));
    }
}

// FUNCTION: KTSL2 0x1403b3aa0
EffectNodeWaveParam::EffectNodeWaveParam(EffectOwner* owner, const Node2Data* data, RefCountedAsset* refA, RefCountedAsset* refB, void* streamReader, uint32_t streamId, void* workBuf, uint32_t trackCount, uint32_t subCount, float fParam)
    : EffectNodeBase(owner)
    , m_data(data)
    , m_refA(refA)
    , m_f48(1.0f)
    , m_refB(refB)
    , m_releasedRefA(false)
    , m_b59(false)
    , m_b5a(false)
    , m_b5b(false)
    , m_streamReader(streamReader)
    , m_streamId(streamId)
    , m_voiceList()
    , m_paramCount(*(const uint32_t*)((const uint8_t*)data + 0x38))
    , m_params(*(const uint32_t*)((const uint8_t*)data + 0x38) > 0 ? (ParamEntry*)(((uintptr_t)workBuf + 7) & ~(uintptr_t)7) : NULL)
    , m_uB0(0)
    , m_fB4(0.0f)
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
    , m_trackStates((((uint8_t)(owner->m_flags >> 9) & 1) != 0) ? (TrackDelayState*)(((uintptr_t)(*(const uint32_t*)((const uint8_t*)data + 0x38) != 0 ? (uint8_t*)workBuf + (size_t)(*(const uint32_t*)((const uint8_t*)data + 0x38)) * sizeof(ParamEntry) + 8 : (uint8_t*)workBuf) + 7) & ~(uintptr_t)7) : NULL)
    , m_tracks((VoiceTrackSlotEffB*)((uint64_t*)0 + (m_trackStates != NULL ? (((uintptr_t)(m_trackStates + trackCount) + 7) >> 3) : (((uintptr_t)(*(const uint32_t*)((const uint8_t*)data + 0x38) != 0 ? (uint8_t*)workBuf + (size_t)(*(const uint32_t*)((const uint8_t*)data + 0x38)) * sizeof(ParamEntry) + 8 : (uint8_t*)workBuf) + 7) >> 3))))
    , m_f130(0.0f)
    , m_f134(1.0f)
    , m_f138(0.0f)
    , m_f13c(0.0f)
    , m_f140(1.0f)
    , m_f144(1.0f)
    , m_f168(-1.0f)
    , m_u16c(0)
    , m_u170(0)
    , m_b174(false)
    , m_b175(false)
    , m_b176(0) {
    memset(&m_u5c, 0, 0x14);
    _InterlockedIncrement(&m_refA->m_refCount);
    (*(void(**)(void*))(*(uintptr_t*)m_streamReader + 8))(m_streamReader);
    if (m_refB != NULL) {
        _InterlockedIncrement(&m_refB->m_refCount);
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        new (&m_params[i]) ParamEntry((const ParamCurveData*)((const uint8_t*)data + ((const uint32_t*)((const uint8_t*)data + *(const uint32_t*)((const uint8_t*)data + 0x3c)))[i]));
    }
    for (uint32_t i = 0; i < 8; ++i) {
        m_trackGains[i] = 1.0f;
    }
    uint32_t subStride = subCount * sizeof(TrackSub4C) + 8;
    uint8_t* subPtr = (uint8_t*)(m_tracks + trackCount);
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        if (m_trackStates != NULL) {
            m_trackStates[i].value = -1.0f;
            m_trackStates[i].f04 = 0;
        }
        new (&m_tracks[i]) VoiceTrackSlotEffB(subPtr, subCount);
        subPtr += subStride;
    }
    const uint8_t* ab = m_refA->m_data;
    if (*(const uint32_t*)(ab + 0x10) >= 1) {
        const uint32_t* tbl = (const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
        const uint8_t* entry = ab + tbl[0];
        switch (*(const uint32_t*)entry) {
        case 0x6cfcf4a0u:
            m_f48 = *(const float*)(entry + 0x50);
            break;
        case 0xd71f3a79u:
            m_f48 = *(const float*)(entry + 0x40);
            break;
        default:
            break;
        }
    }
}

// FUNCTION: KTSL2 0x1403b3f80
EffectNodeStream::EffectNodeStream(EffectOwner* owner, const StreamVoiceInitDesc* desc, uint32_t uC4, void* workBuf, uint32_t trackCount, uint32_t subCount)
    : EffectNodeBase(owner)
    , m_b38(false)
    , m_b39(false)
    , m_streamVoice(desc, (void*)(((uintptr_t)workBuf + 7) & ~(uintptr_t)7))
    , m_streamId(desc->streamId)
    , m_uC4(uC4)
    , m_uC8(desc->u28)
    , m_bCC(desc->b2c)
    , m_voiceList()
    , m_uF0(desc->u3c)
    , m_uF4(0)
    , m_uF8(desc->u34)
    , m_uFC(0)
    , m_u100(0)
    , m_u104(0)
    , m_u108(0)
    , m_u10c(0)
    , m_u110(0)
    , m_trackCount(trackCount)
    , m_subCount(subCount)
    , m_trackStates((((uint8_t)(owner->m_flags >> 9) & 1) != 0) ? (TrackDelayState*)((((uintptr_t)m_streamVoice.m_blocks + (size_t)desc->blockCount * sizeof(StreamRingBlock)) + 7) & ~(uintptr_t)7) : NULL)
    , m_tracks((VoiceTrackSlotEffC*)(((uintptr_t)(m_trackStates != NULL ? (void*)(m_trackStates + trackCount) : (void*)((uint8_t*)m_streamVoice.m_blocks + (size_t)desc->blockCount * sizeof(StreamRingBlock))) + 7) & ~(uintptr_t)7))
    , m_f130(0.0f)
    , m_f134(1.0f)
    , m_f138(0.0f)
    , m_f13c(0.0f)
    , m_u140(0)
    , m_u144(0)
    , m_b148(false)
    , m_b149(false)
    , m_b14a(0) {
    uint32_t subStride = subCount * sizeof(TrackSub2C) + 8;
    uint8_t* subPtr = (uint8_t*)(m_tracks + trackCount);
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        if (m_trackStates != NULL) {
            m_trackStates[i].value = -1.0f;
            m_trackStates[i].f04 = 0;
        }
        new (&m_tracks[i]) VoiceTrackSlotEffC(subPtr, subCount);
        subPtr += subStride;
    }
}

// FUNCTION: KTSL2 0x1403b4350
EffectNodeLayer::~EffectNodeLayer() {
    if (m_envelope != NULL) {
        m_envelope->~IEnvelope();
    }
}

// FUNCTION: KTSL2 0x1403b43a0
EffectNodeWave::~EffectNodeWave() {
    if (!m_releasedRefA) {
        if (m_refA != NULL) {
            _InterlockedDecrement(&m_refA->m_refCount);
        }
        if (m_streamReader != NULL) {
            (*(void(**)(void*))(*(uintptr_t*)m_streamReader + 0x10))(m_streamReader);
        }
    }
}

// FUNCTION: KTSL2 0x1403b4430
EffectNodeWaveParam::~EffectNodeWaveParam() {
    if (!m_releasedRefA) {
        if (m_refA != NULL) {
            _InterlockedDecrement(&m_refA->m_refCount);
        }
        if (m_streamReader != NULL) {
            (*(void(**)(void*))(*(uintptr_t*)m_streamReader + 0x10))(m_streamReader);
        }
    }
}

// FUNCTION: KTSL2 0x1403b44b0
EffectNodeStream::~EffectNodeStream() {
}

// ============================================================================
// EffectNodeBase virtuals
// ============================================================================

// FUNCTION: KTSL2 0x1403c5fc0
float EffectNodeBase::vfn_07() {
    switch (m_state) {
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    default:
        return 0.0f;
    }
    float total = 0.0f;
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        float v = child->vfn_07();
        if (v < 0.0f) {
            return -1.0f;
        }
        total += v;
    }
    return total;
}

// FUNCTION: KTSL2 0x1403b7e70
int32_t EffectNodeBase::vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5) {
    if (m_state != 0) {
        return -4;
    }
    bool anyActive = false;
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        int32_t err = child->vfn_08(a1, a2, a3, a4, a5);
        if (err != 0) {
            return err;
        }
        if (child->GetState() != 8) {
            anyActive = true;
        }
    }
    m_state = anyActive ? 1 : 8;
    return 0;
}

// FUNCTION: KTSL2 0x1403c64d0
int32_t EffectNodeBase::vfn_09(void* a1) {
    int32_t ret = 0;
    if (m_state != 8) {
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_09(a1);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
    }
    m_state = 8;
    return ret;
}

// FUNCTION: KTSL2 0x1403d0d20
int32_t EffectNodeBase::vfn_10(void* a1, uint32_t a2, uint32_t a3) {
    int32_t ret = 0;
    if (m_state != 8) {
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_10(a1, a2, a3);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
    }
    return ret;
}

// FUNCTION: KTSL2 0x1403d05f0
int32_t EffectNodeBase::vfn_11(void* a1, uint32_t a2, float a3, uint32_t a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 3) {
        bool anyActive = false;
        if (st != 3) {
            for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                if (child->vfn_11(a1, 1, 0.0f, 0) != 8) {
                    anyActive = true;
                }
            }
        } else {
            for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                if (child->vfn_11(a1, a2, a3, a4) != 8) {
                    anyActive = true;
                }
            }
        }
        if (!anyActive) {
            m_state = 8;
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403cfd30
int32_t EffectNodeBase::vfn_14(float a1, float a2) {
    bool anyActive = false;
    float maxPos = -1.0f;
    float minNeg = 0.0f;
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_14(a1, a2) != 8) {
            anyActive = true;
        }
        float val = child->GetField34();
        if (val < 0.0f) {
            if (val < minNeg) minNeg = val;
        } else {
            if (val > maxPos) maxPos = val;
        }
    }
    m_field34 = (maxPos > 0.0f) ? maxPos : minNeg;
    if (!anyActive) {
        m_state = 8;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403c9660
int32_t EffectNodeBase::vfn_16(uint32_t a1, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 3) {
        bool anyActive = false;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_16(a1, a2, a3, a4) != 8) {
                anyActive = true;
            }
        }
        if (!anyActive) {
            m_state = 8;
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403c89b0
int32_t EffectNodeBase::vfn_17() {
    int32_t st = m_state;
    if (st != 0 && st != 8) {
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->GetState() != 8) {
                return m_state;
            }
        }
        m_state = 8;
        if (m_parent != NULL) {
            m_parent->vfn_17();
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403c4230
int32_t EffectNodeBase::vfn_18(void* a1, float a2) {
    int32_t st = m_state;
    if (st != 0 && st != 8) {
        bool anyActive = false;
        float maxPos = -1.0f;
        float minNeg = 0.0f;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_18(a1, a2) != 8) {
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
            m_field34 = (maxPos > 0.0f) ? maxPos : minNeg;
            m_state = 8;
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403b9d10
int32_t EffectNodeBase::vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        return 0;
    case 3:
        if (out1 != NULL && out2 != NULL) {
            *out2 = 0.0f;
            *out1 = 0.0f;
            for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                float v1 = 0.0f;
                float v2 = 0.0f;
                child->vfn_19(a1, a2, a3, a4, a5, a6, &v1, &v2);
                *out1 += v1;
                *out2 += v2;
            }
        } else {
            for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                child->vfn_19(a1, a2, a3, a4, a5, a6, NULL, NULL);
            }
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403bb370
int32_t EffectNodeBase::vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        return 0;
    case 3:
        if (out1 != NULL && out2 != NULL) {
            *out2 = 0.0f;
            *out1 = 0.0f;
            for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                float v1 = 0.0f;
                float v2 = 0.0f;
                child->vfn_20(a1, a2, a3, a4, a5, a6, &v1, &v2);
                *out1 += v1;
                *out2 += v2;
            }
        } else {
            for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                child->vfn_20(a1, a2, a3, a4, a5, a6, NULL, NULL);
            }
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403be070
int32_t EffectNodeBase::vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8) {
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        return 0;
    case 3: {
        int32_t ret = 0;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_21(a1, a2, a3, a4, a5, a6, a7, a8);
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

// FUNCTION: KTSL2 0x1403c17f0
int32_t EffectNodeBase::vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        return 0;
    case 3: {
        int32_t ret = 0;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_22(a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13);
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

// FUNCTION: KTSL2 0x1403c29a0
int32_t EffectNodeBase::vfn_23(float a1) {
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        return 0;
    case 3:
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_23(a1);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403c3370
int32_t EffectNodeBase::vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6) {
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        return 0;
    case 3:
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_24(a1, a2, a3, a4, a5, a6);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403d1810
int32_t EffectNodeBase::vfn_25(float a1, float a2) {
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        return 0;
    case 3:
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_25(a1, a2);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403d1370
int32_t EffectNodeBase::vfn_26(float a1, float a2, bool a3) {
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        return 0;
    case 3:
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_26(a1, a2, a3);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403c7060
void EffectNodeBase::vfn_28(float a1) {
    if (m_state == 3) {
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_28(a1);
        }
    }
}

// FUNCTION: KTSL2 0x1403c6780
int32_t EffectNodeBase::vfn_32() {
    if (m_state != 8) {
        return -2;
    }
    int32_t ret = 0;
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        int32_t err = child->vfn_32();
        if (ret == 0 && err != 0) {
            ret = err;
        }
    }
    return ret;
}

// FUNCTION: KTSL2 0x1403cd580
void EffectNodeBase::vfn_34(uint32_t a1, float a2) {
    if (m_state != 8) {
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_34(a1, a2);
        }
    }
}

// FUNCTION: KTSL2 0x1403cd960
int32_t EffectNodeBase::vfn_35(uint32_t a1) {
    if (m_state == 8) {
        return -46;
    }
    int32_t ret = 0;
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        int32_t err = child->vfn_35(a1);
        if (ret == 0 && err != 0) {
            ret = err;
        }
    }
    return ret;
}

// FUNCTION: KTSL2 0x1403c55b0
bool EffectNodeBase::vfn_36(float* out1, uint32_t* out2) {
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_36(out1, out2)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KTSL2 0x1403c5380
bool EffectNodeBase::vfn_37(uint32_t* out1) {
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_37(out1)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KTSL2 0x1403c4e40
void EffectNodeBase::vfn_38(bool a1) {
    if (m_state != 8) {
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_38(a1);
        }
    }
}

// ============================================================================
// EffectNodeRoot virtuals
// ============================================================================

// Built by ktsl2_engine_core.cpp (the original keeps it in that object); +0x18 of the descriptor is the condition count
// FUNCTION: KTSL2 0x140307cc0
EffectNodeRoot::EffectNodeRoot(EffectOwner* owner, const RootNodeData* data, void* extraMem)
    : EffectNodeBase(owner)
    , m_data(data)
    , m_condCount((data->flags & 2) ? *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(data) + 0x18) : 0)
    , m_conds(((data->flags & 2) && *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(data) + 0x18) > 0)
        ? reinterpret_cast<RootCondEntry*>(((uintptr_t)extraMem + 7) & ~(uintptr_t)7)
        : NULL) {
}

// FUNCTION: KTSL2 0x1403b6270
int32_t EffectNodeRoot::vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5) {
    bool pass = ((m_data->flags >> 2) & 1) == 0;
    if (m_condCount != 0) {
        pass = true;
        for (uint32_t i = 0; i < m_condCount; ++i) {
            if (!m_conds[i].active) {
                pass = false;
                break;
            }
        }
    }
    if (!pass) {
        IntrusiveList<StreamDecoderSlot> dummy;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_09(&dummy);
        }
        m_state = 8;
        return 0;
    }
    return EffectNodeBase::vfn_08(a1, a2, a3, a4, a5);
}

// FUNCTION: KTSL2 0x1403d2000
int32_t EffectNodeRoot::vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag) {
    if (outFlag != NULL) {
        *outFlag = false;
    }
    if (m_state == 1 || m_state == 2) {
        m_state = 3;
        m_field34 = 0.0f;
    }
    if (m_state == 3) {
        bool anyActive = false;
        float maxPos = -1.0f;
        float minNeg = 0.0f;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_15(a1, a2, a3, a4, a5, outFlag) != 8) {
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
            m_state = 8;
        }
        m_field34 = (maxPos > 0.0f) ? maxPos : minNeg;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403c8d80
int32_t EffectNodeRoot::vfn_16(uint32_t a1, float a2, void* a3, float a4) {
    if (m_state <= 0) {
        return m_state;
    }
    if (m_state <= 3) {
        bool anyActive = false;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_16(a1, a2, a3, a4) != 8) {
                anyActive = true;
            }
        }
        m_field34 = a2;
        int32_t res = anyActive ? 3 : 8;
        m_state = res;
        return res;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403cd450
void EffectNodeRoot::vfn_34(uint32_t a1, float a2) {
    for (uint32_t i = 0; i < m_condCount; ++i) {
        const RootCondData* cond = m_conds[i].data;
        if (cond->paramId == a1) {
            if (a2 > cond->minVal && a2 <= cond->maxVal) {
                m_conds[i].active = !cond->invert;
            } else {
                m_conds[i].active = cond->invert != 0;
            }
        }
    }
}

// ============================================================================
// StreamVoiceObj virtuals & PushBlock
// ============================================================================

// FUNCTION: KTSL2 0x1403d18e0
int32_t StreamVoiceObj::vfn_03() {
    if (m_state != 1) {
        return (int32_t)m_state;
    }
    if (m_channels == 0 || m_sampleRate == 0 || vfn_04() == 0) {
        m_state = 4;
        return 4;
    }
    uint32_t frameBytes = vfn_09();
    if (frameBytes == 0) {
        m_state = 4;
        return 4;
    }
    m_state = ((m_blockSize % frameBytes) != 0) ? 4u : 2u;
    return (int32_t)m_state;
}

// FUNCTION: KTSL2 0x1403c5830
uint32_t StreamVoiceObj::vfn_04() {
    uint32_t fmt = (uint8_t)m_format;
    if (fmt != 2) {
        return (fmt != 0x24) ? 0 : 12;
    }
    return 3;
}

// FUNCTION: KTSL2 0x1403c5200
uint32_t StreamVoiceObj::vfn_05() {
    return m_channels;
}

// FUNCTION: KTSL2 0x1403c6090
uint32_t StreamVoiceObj::vfn_06() {
    return m_sampleRate;
}

// FUNCTION: KTSL2 0x1403c60f0
uint32_t StreamVoiceObj::vfn_07() {
    return 1;
}

// FUNCTION: KTSL2 0x1403c6080
uint32_t StreamVoiceObj::vfn_08() {
    return 1;
}

// FUNCTION: KTSL2 0x1403c5150
uint32_t StreamVoiceObj::vfn_09() {
    uint32_t hi = m_format & 0xf0;
    if (hi != 0 && hi != 0x20) {
        return 0;
    }
    return (m_format & 0xf) * m_channels;
}

// FUNCTION: KTSL2 0x1403c60e0
uint32_t StreamVoiceObj::vfn_10() {
    return 0xffffffffu;
}

// FUNCTION: KTSL2 0x1403c5860
int32_t StreamVoiceObj::vfn_11(uint32_t* out0, uint32_t* out1) {
    if (out0 != NULL) {
        *out0 = 0;
    }
    if (out1 != NULL) {
        *out1 = 0xffffffffu;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c4f80
int32_t StreamVoiceObj::vfn_12(bool flag) {
    return flag ? 0 : -26;
}

// FUNCTION: KTSL2 0x1403c5180
float StreamVoiceObj::vfn_13() {
    DspScopedLock lock(&m_lock);
    return (m_blockCount != 0) ? (float)m_queuedBlocks / (float)m_blockCount : 0.0f;
}

// FUNCTION: KTSL2 0x1403c6b00
bool StreamVoiceObj::vfn_14() {
    DspScopedLock lock(&m_lock);
    return m_queuedBlocks >= 2;
}

// FUNCTION: KTSL2 0x1403c5210
uint32_t StreamVoiceObj::vfn_15() {
    return m_playedSamples;
}

// FUNCTION: KTSL2 0x1403c9990
int32_t StreamVoiceObj::vfn_16() {
    return -4;
}

// FUNCTION: KTSL2 0x1403c5c10
uint32_t StreamVoiceObj::vfn_17(bool* outEof) {
    DspScopedLock lock(&m_lock);
    if (outEof != NULL) {
        *outEof = m_bEof;
    }
    uint32_t totalBytes = 0;
    for (uint32_t i = 0; i < m_queuedBlocks; ++i) {
        uint32_t idx = (m_readIdx + i) % m_blockCount;
        totalBytes += m_blocks[idx].validSize;
    }
    uint32_t frameBytes = vfn_09();
    return (frameBytes != 0) ? totalBytes / frameBytes : 0;
}

// FUNCTION: KTSL2 0x1403c8770
int32_t StreamVoiceObj::vfn_18(StreamReadReq* req, bool* outDone) {
    if (req->type != 0x1000) {
        return -23;
    }
    if (req->structSize < 0x20) {
        return -22;
    }
    uint8_t* dst = req->dst;
    if (dst == NULL || req->size < m_blockSize) {
        return -1;
    }
    uint32_t frameBytes = vfn_09();
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        if (m_queuedBlocks <= 0) {
            return -44;
        }
        uint32_t rem = req->size;
        while (rem > 0 && m_queuedBlocks > 0) {
            StreamRingBlock* blk = &m_blocks[m_readIdx];
            if (blk->validSize > rem) {
                break;
            }
            memcpy(dst, blk->ptr, blk->validSize);
            dst += blk->validSize;
            rem -= blk->validSize;
            blk->validSize = 0;
            m_readIdx = (m_readIdx + 1) % m_blockCount;
            --m_queuedBlocks;
        }
        req->size -= rem;
        if (m_queuedBlocks < m_blockCount) {
            m_event.Signal();
        }
        m_playedSamples = (m_playedSamples + req->size / frameBytes) % 0xffffffffu;
        if (outDone != NULL) {
            *outDone = (m_bEof && m_queuedBlocks <= 0) ? true : false;
        }
        return 0;
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403c5820
int32_t StreamVoiceObj::vfn_20() {
    return -28;
}

// FUNCTION: KTSL2 0x1403c6f10
int32_t StreamVoiceObj::PushBlock(uint32_t size, bool isEof) {
    DspScopedLock lock(&m_lock);
    if (m_bEof) {
        return -49;
    }
    if (m_queuedBlocks >= m_blockCount) {
        return -47;
    }
    if (size == 0) {
        size = m_blockSize;
    } else if (size > m_blockSize) {
        return -7;
    }
    uint32_t writeIdx = (m_readIdx + m_queuedBlocks) % m_blockCount;
    m_blocks[writeIdx].validSize = size;
    ++m_queuedBlocks;
    if (isEof) {
        m_bEof = isEof;
    }
    if (m_bEof || m_queuedBlocks >= m_blockCount) {
        m_event.Reset();
    }
    return 0;
}

// ============================================================================
// EffectPlayerImpl & EffectOwner / Tree / WorkBuf helpers
// ============================================================================

// FUNCTION: KTSL2 0x1403cd3f0
void MemorySoundInstance::SetParam(uint32_t paramId, float value) {
    for (EffectNodeBase* node = m_treeRoot; node != NULL; node = node->m_nextSibling) {
        node->vfn_34(paramId, value);
    }
}

// FUNCTION: KTSL2 0x1403cd730
int32_t MemorySoundInstance::DispatchVfn38(uint32_t delaySamples) {  // sets the delay
    switch (m_state) {
    case 3:
    case 4:
        return -46;
    default:
        break;
    }
    for (EffectNodeBase* node = m_treeRoot; node != NULL; node = node->m_nextSibling) {
        node->vfn_35(delaySamples);
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c5420
int32_t MemorySoundInstance::GetPlaybackPos(float* outProgress, uint32_t* outSamples) {  // playback progress
    EffectNodeBase* cur = m_treeRoot;
    while (cur != NULL) {
        if (cur->vfn_36(outProgress, outSamples)) {
            return 0;
        }
        if (cur->m_firstChild != NULL) {
            cur = cur->m_firstChild;
        } else if (cur->m_nextSibling != NULL) {
            cur = cur->m_nextSibling;
        } else {
            EffectNodeBase* p = cur->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                return -46;
            }
            cur = p->m_nextSibling;
        }
    }
    return -46;
}

// FUNCTION: KTSL2 0x1403c5250
int32_t MemorySoundInstance::GetPlaybackSample(uint32_t* outSamples) {
    EffectNodeBase* cur = m_treeRoot;
    while (cur != NULL) {
        if (cur->vfn_37(outSamples)) {
            return 0;
        }
        if (cur->m_firstChild != NULL) {
            cur = cur->m_firstChild;
        } else if (cur->m_nextSibling != NULL) {
            cur = cur->m_nextSibling;
        } else {
            EffectNodeBase* p = cur->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                return -46;
            }
            cur = p->m_nextSibling;
        }
    }
    return -46;
}

// FUNCTION: KTSL2 0x1403c6d90
bool IntrusiveTreeNode<EffectNodeBase>::HasDescendant(const EffectNodeBase* target) const {
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child == target || child->HasDescendant(target)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KTSL2 0x1403c6df0
bool IntrusiveTree<EffectNodeBase>::Contains(const EffectNodeBase* target) const {
    for (EffectNodeBase* node = m_root; node != NULL; node = node->m_nextSibling) {
        if (node == target || node->HasDescendant(target)) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KTSL2 0x1403c8a40
bool IntrusiveTree<EffectNodeBase>::Remove(EffectNodeBase* node) {
    if (node->m_firstChild != NULL) {
        return false;
    }
    if (node->m_parent != NULL) {
        if (node->m_parent->m_firstChild == node) {
            node->m_parent->m_firstChild = node->m_nextSibling;
            if (node->m_nextSibling != NULL) {
                node->m_nextSibling->m_prevSibling = NULL;
                node->m_nextSibling = NULL;
            }
        } else {
            if (node->m_prevSibling != NULL) {
                node->m_prevSibling->m_nextSibling = node->m_nextSibling;
            }
            if (node->m_nextSibling != NULL) {
                node->m_nextSibling->m_prevSibling = node->m_prevSibling;
            }
            node->m_prevSibling = NULL;
            node->m_nextSibling = NULL;
        }
        node->m_parent = NULL;
        return true;
    }
    if (m_root == node) {
        m_root = node->m_nextSibling;
        if (m_root != NULL) {
            m_root->m_prevSibling = NULL;
            node->m_nextSibling = NULL;
        }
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

// FUNCTION: KTSL2 0x1403c6e90
uint32_t EffectNodeLayer::GetEnvMode(const Node1Data* data) {
    uint32_t v = data->flags & 0x7000;
    if (v != 0x2000) {
        return (v != 0x4000) ? 0 : 2;
    }
    return 1;
}

// FUNCTION: KTSL2 0x1403c6ed0
uint32_t EffectNodeWaveParam::GetEnvMode(const Node2Data* data) {
    uint32_t v = data->flags & 0x7000;
    if (v != 0x2000) {
        return (v != 0x4000) ? 0 : 2;
    }
    return 1;
}

// FUNCTION: KTSL2 0x1403c8610
uint32_t EffectNodeLayer::GetWorkBufSize(const Node1Data* data) {
    uint32_t paramSize = (data->paramCount != 0) ? (data->paramCount * (uint32_t)sizeof(ParamEntry) + 8) : 0;
    if ((data->flags & 0x400) != 0) {
        return paramSize + 0x18;
    }
    return paramSize + 0x28;
}

// FUNCTION: KTSL2 0x1403c8640
uint32_t EffectNodeWave::GetWorkBufSize(const Node4Data*, uint32_t trackCount, uint32_t subCount, bool hasTrackDelay) {
    uint32_t subSize = (subCount * (uint32_t)sizeof(TrackSub4C) + 8u) * trackCount;
    uint32_t trackSize = trackCount * (uint32_t)sizeof(VoiceTrackSlotEffA);
    uint32_t delaySize = hasTrackDelay ? (trackCount * 8u + 8u) : 0u;
    return (delaySize + 8u) + trackSize + subSize;
}

// FUNCTION: KTSL2 0x1403c8690
uint32_t EffectNodeGroup::GetWorkBufSize(const Node3Data* data) {
    uint32_t paramCount = *(const uint32_t*)((const uint8_t*)data + 0x40);
    if (paramCount != 0) {
        return paramCount * (uint32_t)sizeof(ParamEntry) + 8;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c86b0
uint32_t EffectNodeWaveParam::GetWorkBufSize(const Node2Data* data, uint32_t trackCount, uint32_t subCount, bool hasTrackDelay) {
    uint32_t paramCount = *(const uint32_t*)((const uint8_t*)data + 0x38);
    uint32_t paramSize = (paramCount != 0) ? (paramCount * (uint32_t)sizeof(ParamEntry) + 8) : 0;
    uint32_t delaySize = hasTrackDelay ? (trackCount * 8 + 8) : 0;
    uint32_t trackSize = trackCount * (uint32_t)sizeof(VoiceTrackSlotEffB) + 8;
    uint32_t subSize = trackCount * (subCount * (uint32_t)sizeof(TrackSub4C) + 8);
    return paramSize + delaySize + trackSize + subSize;
}

// FUNCTION: KTSL2 0x1403c8720
uint32_t EffectNodeStream::GetWorkBufSize(const StreamVoiceInitDesc* desc, uint32_t trackCount, uint32_t subCount, bool hasTrackDelay) {
    uint32_t ringSize = desc->blockCount * (uint32_t)sizeof(StreamRingBlock);
    uint32_t trackSize = trackCount * (uint32_t)sizeof(VoiceTrackSlotEffC);
    uint32_t subSize = (subCount * (uint32_t)sizeof(TrackSub2C) + 8u) * trackCount;
    uint32_t delaySize = hasTrackDelay ? (trackCount * 8u + 8u) : 0u;
    return (ringSize + 16u) + trackSize + delaySize + subSize;
}

// FUNCTION: KTSL2 0x1403c36d0
void* ValidateStreamHeader(void* hdr) {
    uint32_t magic = *(const uint32_t*)hdr;
    if (magic == 0x6cfcf4a0u || magic == 0x7c002264u || magic == 0x7d43d038u || magic == 0x9f5292dfu || magic == 0xd71f3a79u) {
        return hdr;
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1403c3710
int32_t EffectOwner::CheckFadeOutDone(void* a1) {
    if (m_state != 2) {
        return -4;
    }
    float maxPos = -1.0f;
    float minNeg = 0.0f;
    for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        if (node->vfn_18(a1, 0.0f) != 8) {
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

// FUNCTION: KTSL2 0x1403c4f00
bool EffectOwner::DestroySubtree(EffectNodeBase* node) {
    if (node->m_firstChild != NULL) {
        DestroySubtree(node->m_firstChild);
    }
    if (node->m_nextSibling != NULL) {
        DestroySubtree(node->m_nextSibling);
    }
    bool removed = m_tree.Remove(node);
    node->~EffectNodeBase();
    return removed;
}

// FUNCTION: KTSL2 0x1403c5220
uint32_t GetStreamHeaderExtra(const uint8_t* hdr) {
    uint32_t magic = *(const uint32_t*)hdr;
    if (magic != 0x6cfcf4a0u) {
        if (magic == 0xd71f3a79u && (hdr[0x44] & 1) != 0) {
            return *(const uint32_t*)(hdr + 0x48);
        }
        return 0;
    }
    if ((hdr[0x54] & 1) != 0) {
        return *(const uint32_t*)(hdr + 0x58);
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c5af0
uint32_t EffectOwner::GetAssetId() {
    if (m_type50 != 3) {
        if ((m_flags & 4) == 0 && m_bankAsset != NULL) {
            return m_bankAsset->m_id30;
        }
        return 0;
    }
    if (m_tree.m_root != NULL) {
        return ((EffectNodeStream*)m_tree.m_root)->m_streamId;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c5b50
int32_t EffectOwner::GetStreamInfo(uint32_t* out0, bool* out1, uint32_t* out2) {
    if (m_type50 != 3) {
        if (out0 != NULL) {
            *out0 = m_u7c;
        }
        if (out1 != NULL) {
            *out1 = ((m_b78 >> 1) & 1) != 0;
        }
        if (out2 != NULL) {
            *out2 = m_u80;
        }
        return 0;
    }
    EffectNodeStream* node = (EffectNodeStream*)m_tree.m_root;
    if (node != NULL) {
        if (out0 != NULL) {
            *out0 = node->m_uC8;
        }
        if (out1 != NULL) {
            *out1 = *(const bool*)&node->m_bCC;
        }
        if (out2 != NULL) {
            *out2 = 0;
        }
        return 0;
    }
    return -4;
}

// FUNCTION: KTSL2 0x1403cda20
void EffectOwner::SetTrackGain(uint32_t trackIdx, float val, float time) {
    m_busPending.SetBusGain(trackIdx, val, time);
}

// FUNCTION: KTSL2 0x1403cda30
void EffectOwner::SetTrackGains(uint32_t count, const uint32_t* ids, const float* vals, const float* times) {
    for (uint32_t i = 0; i < count; ++i) {
        float t = (times != NULL) ? times[i] : 0.0f;
        m_busPending.SetBusGain(ids[i], vals[i], t);
    }
}

// ============================================================================
// 3D Spatial Listener & Speaker Angle Helpers (0x1403da670..0x1403db2d5)
// ============================================================================

static __forceinline void StoreVec128(DirectX::XMVECTOR* dst, DirectX::FXMVECTOR v) {
    _mm_store_si128(reinterpret_cast<__m128i*>(dst), _mm_castps_si128(v));
}

static __forceinline void CopyVec128(DirectX::XMVECTOR* dst, const DirectX::XMVECTOR* src) {
    _mm_store_si128(reinterpret_cast<__m128i*>(dst), _mm_load_si128(reinterpret_cast<const __m128i*>(src)));
}

// FUNCTION: KTSL2 0x1403da670
AudioListenerState::AudioListenerState() {
    StoreVec128(&m_v00, g_XMIdentityR3);
    StoreVec128(&m_v10, g_XMIdentityR3);
    StoreVec128(&m_v20, g_XMIdentityR3);
    StoreVec128(&m_v30, g_XMZero);
    const XMMATRIX* id = GetIdentityMatrix();
    m_mat40.r[0] = id->r[0];
    m_mat40.r[1] = id->r[1];
    m_mat40.r[2] = id->r[2];
    m_mat40.r[3] = id->r[3];
    m_f80 = 1.0f;
    m_f84 = 1.0f;
    m_f88 = 1.0f;
    m_f8c = 1.0f;
    m_f90 = 1.0f;
    m_f94 = 343.5f;
    m_u98 = 0;
    m_f9c = -1.0f;
}

// FUNCTION: KTSL2 0x1403da750
AudioListenerData::AudioListenerData()
    : m_inScale((StoreVec128(&m_inPos, g_XMIdentityR3), StoreVec128(&m_inFwd, g_XMIdentityR2), StoreVec128(&m_inUp, g_XMIdentityR1), StoreVec128(&m_inVel, g_XMZero), StoreVec128(&m_inExtra, g_XMZero), 1.0f))
    , m_inDoppler(1.0f)
    , m_inAirAbs(1.0f)
    , m_inF5c(1.0f)
    , m_inU60(0)
    , m_inF64(-1.0f)
    , m_curScale((StoreVec128(&m_curPos, g_XMIdentityR3), StoreVec128(&m_curFwd, g_XMIdentityR2), StoreVec128(&m_curUp, g_XMIdentityR1), StoreVec128(&m_curVel, g_XMZero), StoreVec128(&m_curExtra, g_XMZero), 1.0f))
    , m_curScale2(1.0f)
    , m_curDoppler(1.0f)
    , m_curAirAbs(1.0f)
    , m_curFd0(1.0f)
    , m_curUd4(0)
    , m_curFd8(-1.0f)
    , m_dirtyMat(true)
    , m_dirtyVel(true)
    , m_state() {
}

// FUNCTION: KTSL2 0x1403dad10
__declspec(noinline) XMMATRIX XM_CALLCONV BuildLookToMatrix(FXMVECTOR eyePos, FXMVECTOR eyeDir, FXMVECTOR upDir) {
    XMVECTOR R2 = XMVector3Normalize(eyeDir);
    XMVECTOR R0 = XMVector3Cross(upDir, R2);
    R0 = XMVector3Normalize(R0);
    XMVECTOR R1 = XMVector3Cross(R2, R0);
    XMVECTOR NegEyePosition = XMVectorNegate(eyePos);
    XMVECTOR D0 = XMVector3Dot(R0, NegEyePosition);
    XMVECTOR D1 = XMVector3Dot(R1, NegEyePosition);
    XMVECTOR D2 = XMVector3Dot(R2, NegEyePosition);
    XMMATRIX M;
    M.r[0] = XMVectorSelect(D0, R0, g_XMSelect1110.v);
    M.r[1] = XMVectorSelect(D1, R1, g_XMSelect1110.v);
    M.r[2] = XMVectorSelect(D2, R2, g_XMSelect1110.v);
    M.r[3] = g_XMIdentityR3.v;
    M = XMMatrixTranspose(M);
    return M;
}

static inline XMVECTOR XM_CALLCONV EffVector4Transform(FXMVECTOR V, CXMMATRIX M) {
    XMVECTOR vTempX = XM_PERMUTE_PS(V, _MM_SHUFFLE(0, 0, 0, 0));
    XMVECTOR vTempY = XM_PERMUTE_PS(V, _MM_SHUFFLE(1, 1, 1, 1));
    XMVECTOR vTempZ = XM_PERMUTE_PS(V, _MM_SHUFFLE(2, 2, 2, 2));
    XMVECTOR vTempW = XM_PERMUTE_PS(V, _MM_SHUFFLE(3, 3, 3, 3));
    vTempX = _mm_mul_ps(vTempX, M.r[0]);
    vTempY = _mm_mul_ps(vTempY, M.r[1]);
    vTempZ = _mm_mul_ps(vTempZ, M.r[2]);
    vTempW = _mm_mul_ps(vTempW, M.r[3]);
    vTempX = _mm_add_ps(vTempX, vTempY);
    vTempZ = _mm_add_ps(vTempZ, vTempW);
    vTempX = _mm_add_ps(vTempX, vTempZ);
    return vTempX;
}

// FUNCTION: KTSL2 0x1403da8a0
bool AudioListenerData::UpdateState() {
    bool changed = false;
    if (m_dirtyMat) {
        XMVECTOR pos = m_curPos;
        XMVECTOR dir = XMVectorNegate(m_curFwd);
        XMVECTOR up = m_curUp;
        StoreVec128(&m_state.m_v00, pos);
        XMMATRIX m = BuildLookToMatrix(pos, dir, up);
        if (!XMVector4Equal(m_state.m_mat40.r[0], m.r[0]) ||
            !XMVector4Equal(m_state.m_mat40.r[1], m.r[1]) ||
            !XMVector4Equal(m_state.m_mat40.r[2], m.r[2]) ||
            !XMVector4Equal(m_state.m_mat40.r[3], m.r[3])) {
            m_state.m_mat40 = m;
            changed = true;
        }
        m_dirtyMat = false;
        m_dirtyVel = true;
    }
    if (m_dirtyVel) {
        if (XMVector4Equal(m_curVel, g_XMZero)) {
            StoreVec128(&m_state.m_v10, m_state.m_v00);
            StoreVec128(&m_state.m_v20, g_XMIdentityR3);
        } else {
            XMVECTOR v = XMVectorAdd(m_state.m_v00, m_curVel);
            v = XMVectorSetW(v, XMVectorGetW(m_state.m_v00));
            m_state.m_v10 = v;
            m_state.m_v20 = EffVector4Transform(v, m_state.m_mat40);
        }
        m_dirtyVel = false;
    }
    if (m_state.m_f80 != m_curScale) {
        m_state.m_f80 = m_curScale;
        m_state.m_f94 = 343.5f / m_curScale;
        changed = true;
    }
    if (!XMVector4Equal(m_state.m_v30, m_curExtra)) {
        StoreVec128(&m_state.m_v30, XMLoadFloat4A((const XMFLOAT4A*)&m_curExtra));
        changed = true;
    }
    if (m_state.m_f84 != m_curScale2) {
        m_state.m_f84 = m_curScale2;
    }
    if (m_state.m_f88 != m_curDoppler) {
        m_state.m_f88 = m_curDoppler;
    }
    if (m_state.m_f8c != m_curAirAbs) {
        m_state.m_f8c = m_curAirAbs;
    }
    if (m_state.m_f90 != m_curFd0) {
        m_state.m_f90 = m_curFd0;
        changed = true;
    }
    if (m_state.m_u98 != m_curUd4) {
        m_state.m_u98 = m_curUd4;
    }
    if (m_state.m_f9c != m_curFd8) {
        m_state.m_f9c = m_curFd8;
    }
    return changed;
}

// FUNCTION: KTSL2 0x1403dabd0
void AudioListenerData::CommitInputs(float scale, float doppler, float airAbs, float scale2) {
    if (!XMVector4Equal(m_inPos, m_curPos)) {
        StoreVec128(&m_curPos, XMLoadFloat4A((const XMFLOAT4A*)&m_inPos));
        m_dirtyMat = true;
    }
    if (!XMVector4Equal(m_curFwd, m_inFwd)) {
        StoreVec128(&m_curFwd, XMLoadFloat4A((const XMFLOAT4A*)&m_inFwd));
        m_dirtyMat = true;
    }
    if (!XMVector4Equal(m_curUp, m_inUp)) {
        StoreVec128(&m_curUp, XMLoadFloat4A((const XMFLOAT4A*)&m_inUp));
        m_dirtyMat = true;
    }
    if (!XMVector4Equal(m_curVel, m_inVel)) {
        StoreVec128(&m_curVel, XMLoadFloat4A((const XMFLOAT4A*)&m_inVel));
        m_dirtyVel = true;
    }
    XMVECTOR extra = m_inExtra;
    XMVECTOR vel = m_inVel;
    m_curScale = scale * m_inScale;
    m_curFd0 = m_inF5c;
    m_curDoppler = doppler * m_inDoppler;
    m_curUd4 = m_inU60;
    m_curAirAbs = airAbs * m_inAirAbs;
    m_curScale2 = m_curScale * scale2;
    m_curFd8 = m_inF64;
    StoreVec128(&m_curExtra, extra);
    StoreVec128(&m_curVel, vel);
}

// FUNCTION: KTSL2 0x1403dafd0
void SpeakerAngleTable::CalcPanCoords(float angle, float radius, float* outX, float* outY, bool use51) const {
    bool neg = false;
    if (angle < 0.0f) {
        angle = -angle;
        neg = true;
    }
    if (angle <= frontAngle) {
        *outX = angle / frontAngle;
        *outY = -1.0f;
    } else if (!use51 && !(rearAngle < 0.0f)) {
        if (angle <= sideAngle) {
            *outX = 1.0f;
            *outY = (angle - frontAngle) / (sideAngle - frontAngle) - 1.0f;
        } else if (angle <= rearAngle) {
            *outX = 1.0f;
            *outY = (angle - sideAngle) / (rearAngle - sideAngle);
        } else {
            *outX = (angle - 3.1415927410125732f) / (rearAngle - 3.1415927410125732f);
            *outY = 1.0f;
        }
    } else {
        if (angle <= sideAngle) {
            *outX = 1.0f;
            float t = (angle - frontAngle) / (sideAngle - frontAngle);
            *outY = t + t - 1.0f;
        } else {
            *outX = (angle - 3.1415927410125732f) / (sideAngle - 3.1415927410125732f);
            *outY = 1.0f;
        }
    }
    *outX *= radius;
    *outY *= radius;
    if (neg) {
        *outX = -(*outX);
    }
}

// FUNCTION: KTSL2 0x1403db260
int32_t SpeakerAngleTable::InitPreset(uint32_t preset) {
    float f;
    float s;
    float r;
    switch (preset) {
    case 0:
        f = 0.7853981852531433f;
        s = 2.3561944961547852f;
        r = -1.0f;
        break;
    case 1:
        f = 0.5235987901687622f;
        s = 1.9198621511459351f;
        r = -1.0f;
        break;
    case 2:
        f = 0.5235987901687622f;
        s = 1.9198621511459351f;
        r = 2.617994f;
        break;
    default:
        return -1;
    }
    frontAngle = f;
    sideAngle = s;
    rearAngle = r;
    return 0;
}

// ============================================================================
// Batch 2: EffectNodeLayer (19 funcs) & EffectNodeGroup (18 funcs)
// ============================================================================

static inline RefCountedAsset* EffFindNodeOverride(RefCountedAsset* list, uint32_t nodeId, uint32_t paramHash) {
    for (RefCountedAsset* cur = list; cur != NULL; cur = cur->m_dupNext) {
        const uint8_t* d = cur->m_data;
        if (*(const uint32_t*)(d + 0x0c) == nodeId && *(const uint32_t*)(d + 0x10) == paramHash) {
            return cur;
        }
    }
    return NULL;
}

static inline void EffSetEnvelopeA(EnvelopeA* env, float f08, float f0c, float f10, float f14, float f18) {
    env->m_f08 = f08;
    env->m_f0c = f0c;
    env->m_f10 = (f10 > 0.0f) ? f10 : f0c;
    env->m_f14 = f14;
    env->m_f18 = f18;
}

static inline void EffRampReset(ParamRamp* r, float v) {
    r->m_curveType = 0;
    r->m_current = r->m_start = r->m_target = v;
}

static inline void EffRampStart(ParamRamp* r, int32_t type, float target, uint32_t dur, float power) {
    r->m_curveType = type;
    r->m_start = r->m_current;
    r->m_curvePower = power;
    r->m_target = target;
    r->m_elapsed = 0;
    r->m_duration = dur;
}

static inline void EffRampFade(ParamRamp* r, float target, uint32_t dur, float power) {
    float cur = r->m_current;
    r->m_curvePower = power;
    r->m_duration = dur;
    r->m_target = target;
    r->m_elapsed = 0;
    r->m_start = cur;
}

struct EffEnvCtx {
    IEnvelope* env; // +0x00
    float f08;      // +0x08
    float f0c;      // +0x0c
    float f10;      // +0x10
    uint32_t u14;   // +0x14
    float f18;      // +0x18
    float f1c;      // +0x1c
    float f20;      // +0x20
};

// FUNCTION: KTSL2 0x1403c6100
const void* EffectNodeLayer::GetData() const {
    return m_data;
}

// FUNCTION: KTSL2 0x1403c6120
const void* EffectNodeGroup::GetData() const {
    return m_data;
}

// FUNCTION: KTSL2 0x1403c6810
RefCountedAsset* EffectNodeLayer::vfn_33() {
    RefCountedAsset* ref = m_ref;
    m_ref = NULL;
    if (ref != NULL && _InterlockedDecrement(&ref->m_refCount) <= 0) {
        return ref;
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1403c6870
RefCountedAsset* EffectNodeGroup::vfn_33() {
    RefCountedAsset* ref = m_ref;
    m_ref = NULL;
    if (ref != NULL && _InterlockedDecrement(&ref->m_refCount) <= 0) {
        return ref;
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1403b4880
int32_t EffectNodeLayer::vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5) {
    if (m_state != 0) {
        return -4;
    }
    RefCountedAsset* ovrList = (RefCountedAsset*)a3;
    const uint8_t* raw = (const uint8_t*)m_data;
    RefCountedAsset* ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0xb7216660u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f68)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x04) != 0) {
            m_f68 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x28), a2);
        } else {
            m_f68 = *(const float*)(raw + 0x28);
        }
    }
    float* outDur = (float*)a5;
    bool anyAlive = false;
    *outDur = 0.0f;
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        float childDur = 0.0f;
        int32_t err = child->vfn_08(a1, a2, a3, a4 + m_f68, &childDur);
        if (err != 0) {
            return err;
        }
        if (childDur > *outDur) {
            *outDur = childDur;
        }
        if (child->GetState() != 8) {
            anyAlive = true;
        }
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x063f491fu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f60)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x01) != 0) {
            m_f60 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x20), a2);
        } else {
            m_f60 = *(const float*)(raw + 0x20);
        }
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xfed46f3bu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f64)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x02) != 0) {
            m_f64 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x24), a2);
        } else {
            m_f64 = *(const float*)(raw + 0x24);
        }
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4d07a3f0u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f74)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x08) != 0) {
            m_f74 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x2c), a2);
        } else {
            m_f74 = *(const float*)(raw + 0x2c);
        }
    }
    if (m_f74 > 0.0f) {
        m_delayTotal = (uint32_t)((float)a1 * m_f74);
        *outDur += m_f74;
    } else {
        m_delayTotal = 0;
    }
    if (m_f78 >= 0.0f) {
        m_u88 = 0;
        m_u80 = (uint32_t)((float)a1 * m_f78);
        m_u84 = m_u7c;
    } else {
        float fadeInSec;
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xe4b15bceu);
        float ovrVal = 0.0f;
        if (ovr != NULL && ovr->EvalOverride(a2, &ovrVal)) {
            fadeInSec = ovrVal;
        } else {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x10) != 0) {
                fadeInSec = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x30), a2);
            } else {
                fadeInSec = *(const float*)(raw + 0x30);
            }
        }
        if (fadeInSec > 0.0f) {
            m_u80 = (uint32_t)((float)a1 * fadeInSec);
        }
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x12e4058au);
        if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_u88)) {
            raw = (const uint8_t*)m_data;
            uint32_t magic = *(const uint32_t*)raw;
            if ((magic == 0x03260199u || magic == 0x53cfdf9au) && (raw[0x70] & 0x01) != 0) {
                m_u88 = *(const uint32_t*)(raw + 0x74);
            } else {
                m_u88 = 0;
            }
        }
        switch (m_data->flags & 0x300000u) {
        case 0x100000u:
            m_u84 = 1;
            break;
        case 0x200000u:
            m_u84 = 2;
            break;
        case 0x300000u:
            m_u84 = 3;
            break;
        default:
            m_u84 = 0;
            break;
        }
    }
    {
        float fadeOutSec;
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x12d89f21u);
        float ovrVal = 0.0f;
        if (ovr != NULL && ovr->EvalOverride(a2, &ovrVal)) {
            fadeOutSec = ovrVal;
        } else {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x20) != 0) {
                fadeOutSec = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x34), a2);
            } else {
                fadeOutSec = *(const float*)(raw + 0x34);
            }
        }
        if (fadeOutSec > 0.0f) {
            m_u8c = (uint32_t)((float)a1 * fadeOutSec);
        }
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xaafb2ce5u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f90)) {
        raw = (const uint8_t*)m_data;
        uint32_t magic = *(const uint32_t*)raw;
        if ((magic == 0x03260199u || magic == 0x53cfdf9au) && (raw[0x70] & 0x02) != 0) {
            m_f90 = *(const float*)(raw + 0x78);
        } else {
            m_f90 = 0.0f;
        }
    }
    if ((m_data->flags & 0x4000u) != 0) {
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xfd9ba16bu);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f94)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x40) != 0) {
                m_f94 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x38), a2);
            } else {
                m_f94 = *(const float*)(raw + 0x38);
            }
        }
        if (m_f94 < -1.0f) {
            m_f94 = -1.0f;
        } else if (m_f94 > 1.0f) {
            m_f94 = 1.0f;
        }
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x3d0ae7b0u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f98)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x80) != 0) {
                m_f98 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x3c), a2);
            } else {
                m_f98 = *(const float*)(raw + 0x3c);
            }
        }
        if (m_f98 < -1.0f) {
            m_f98 = -1.0f;
        } else if (m_f98 > 1.0f) {
            m_f98 = 1.0f;
        }
    } else {
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xb27bd82du);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f94)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x40) != 0) {
                m_f94 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x38), a2);
            } else {
                m_f94 = *(const float*)(raw + 0x38);
            }
        }
        if (m_f94 > 3.1415927410125732f) {
            m_f94 = 3.1415927410125732f;
        } else if (m_f94 < -3.1415927410125732f) {
            m_f94 = -3.1415927410125732f;
        }
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x756d4b45u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f98)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x80) != 0) {
                m_f98 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x3c), a2);
            } else {
                m_f98 = *(const float*)(raw + 0x3c);
            }
        }
        if (m_f98 < 0.0f) {
            m_f98 = 0.0f;
        } else if (m_f98 > 1.0f) {
            m_f98 = 1.0f;
        }
    }
    if ((m_data->flags & 0x400u) == 0) {
        float ev0 = 0.0f;
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4f97a8d9u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &ev0)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x100u) != 0) {
                ev0 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x40), a2);
            } else {
                ev0 = *(const float*)(raw + 0x40);
            }
        }
        float ev1 = 0.0f;
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4f93f778u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &ev1)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x200u) != 0) {
                ev1 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x44), a2);
            } else {
                ev1 = *(const float*)(raw + 0x44);
            }
        }
        float ev3 = 0.0f;
        float ev4 = 0.0f;
        raw = (const uint8_t*)m_data;
        uint32_t magic = *(const uint32_t*)raw;
        if (magic == 0x03260199u || magic == 0x53cfdf9au || magic == 0xb27c2398u) {
            ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0xdab0ecf1u);
            if (ovr == NULL || !ovr->EvalOverride(a2, &ev3)) {
                if ((m_data->flags & 0x1000000u) != 0) {
                    ev3 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x68), a2);
                } else {
                    ev3 = *(const float*)(raw + 0x68);
                }
            }
            if (ev3 > 0.0f) {
                ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x8284968cu);
                if (ovr == NULL || !ovr->EvalOverride(a2, &ev4)) {
                    if ((m_data->flags & 0x2000000u) != 0) {
                        ev4 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x6c), a2);
                    } else {
                        ev4 = *(const float*)(raw + 0x6c);
                    }
                }
            }
        } else {
            ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0xdab0ecf1u);
            if (ovr == NULL || !ovr->EvalOverride(a2, &ev3)) {
                ev3 = 0.0f;
            }
            if (ev3 > 0.0f) {
                ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x8284968cu);
                if (ovr == NULL || !ovr->EvalOverride(a2, &ev4)) {
                    ev4 = 0.0f;
                }
            }
        }
        float ev2tmp = 0.0f;
        float ev2 = 0.0f;
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x0cdc11eau);
        bool ok = (ovr != NULL && ovr->EvalOverride(a2, &ev2tmp));
        ev2 = ev2tmp;
        if (!ok) {
            raw = (const uint8_t*)m_data;
            if (*(const uint32_t*)raw == 0x53cfdf9au) {
                if ((m_data->flags & 0x8000000u) != 0) {
                    ev2 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x88), a2);
                } else {
                    ev2 = *(const float*)(raw + 0x88);
                }
            }
        }
        EffSetEnvelopeA((EnvelopeA*)m_envelope, ev0, ev1, ev2, ev3, ev4);
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x491258a5u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fA8)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x800u) != 0) {
            m_fA8 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x4c), a2);
        } else {
            m_fA8 = *(const float*)(raw + 0x4c);
        }
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xd7e43007u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fAC)) {
        raw = (const uint8_t*)m_data;
        if (*(const uint32_t*)raw == 0x53cfdf9au) {
            if ((m_data->flags & 0x4000000u) != 0) {
                m_fAC = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x84), a2);
            } else {
                m_fAC = *(const float*)(raw + 0x84);
            }
        } else {
            m_fAC = -1.0f;
        }
    }
    raw = (const uint8_t*)m_data;
    uint32_t magic = *(const uint32_t*)raw;
    if (magic == 0x03260199u || magic == 0x53cfdf9au || magic == 0x61d24597u || magic == 0xb27c2398u) {
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x3ade31f1u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f6c)) {
            if ((m_data->flags & 0x1000u) != 0) {
                m_f6c = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x60), a2);
            } else {
                m_f6c = *(const float*)(raw + 0x60);
            }
        }
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x3ade3175u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f70)) {
            if ((m_data->flags & 0x2000u) != 0) {
                m_f70 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x64), a2);
            } else {
                m_f70 = *(const float*)(raw + 0x64);
            }
        }
    } else {
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x3ade31f1u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f6c)) {
            m_f6c = 0.0f;
        }
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x3ade3175u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f70)) {
            m_f70 = 0.0f;
        }
    }
    m_fCC = 0.0f;
    m_rampDur = 0;
    if (m_u80 > 0) {
        EffRampReset(reinterpret_cast<ParamRamp*>(&m_uBC), 0.0f);
        EffRampStart(reinterpret_cast<ParamRamp*>(&m_uBC), (int32_t)m_u84, 1.0f, m_u80, *(float*)&m_u88);
    } else {
        EffRampReset(reinterpret_cast<ParamRamp*>(&m_uBC), 1.0f);
    }
    m_state = anyAlive ? 1 : 8;
    return 0;
}

// FUNCTION: KTSL2 0x1403b6790
int32_t EffectNodeGroup::vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5) {
    if (m_state != 0) {
        return -4;
    }
    RefCountedAsset* ovrList = (RefCountedAsset*)a3;
    const uint8_t* raw = (const uint8_t*)m_data;
    RefCountedAsset* ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)(raw + 0x08), 0x4372f8d5u);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_u68)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x100u) != 0) {
            *(float*)&m_u68 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x3c), a2);
        } else {
            m_u68 = *(const uint32_t*)(raw + 0x3c);
        }
    }
    if (*(float*)&m_u68 < 0.0f) {
        m_u68 = 0;
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xaf0f7b91u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f88)) {
        raw = (const uint8_t*)m_data;
        m_f88 = *(const float*)(raw + 0x38);
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x77da1d12u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f6c)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x02) != 0) {
            m_f6c = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x1c), a2);
        } else {
            m_f6c = *(const float*)(raw + 0x1c);
        }
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xfed46f3bu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f70)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x04) != 0) {
            m_f70 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x20), a2);
        } else {
            m_f70 = *(const float*)(raw + 0x20);
        }
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x78e110cdu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f74)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x08) != 0) {
            m_f74 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x24), a2);
        } else {
            m_f74 = *(const float*)(raw + 0x24);
        }
    }
    if (m_f7c < 0.0f) {
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x722bd8d5u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_f7c)) {
            raw = (const uint8_t*)m_data;
            if ((m_data->flags & 0x20) != 0) {
                m_f7c = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x2c), a2);
            } else {
                m_f7c = *(const float*)(raw + 0x2c);
            }
        }
        if (m_f7c < 0.0f) {
            m_f7c = 0.0f;
        }
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xb195762cu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f80)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x40) != 0) {
            m_f80 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x30), a2);
        } else {
            m_f80 = *(const float*)(raw + 0x30);
        }
    }
    if (m_f80 < 0.0f) {
        m_f80 = 0.0f;
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4d07a3f0u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f78)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x10) != 0) {
            m_f78 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x28), a2);
        } else {
            m_f78 = *(const float*)(raw + 0x28);
        }
    }
    float* outDur = (float*)a5;
    if (m_f78 > 0.0f) {
        m_u94 = (uint32_t)((float)a1 * m_f78);
        *outDur += m_f78;
    } else {
        m_u94 = 0;
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xce9fba6au);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_f84)) {
        raw = (const uint8_t*)m_data;
        if ((m_data->flags & 0x80) != 0) {
            m_f84 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x34), a2);
        } else {
            m_f84 = *(const float*)(raw + 0x34);
        }
    }
    if (m_f84 < 0.0f) {
        m_f84 = 0.0f;
    } else if (m_f84 > 1.0f) {
        m_f84 = 1.0f;
    }
    if (m_data->magic == 0xd829c8b1u) {
        if ((m_data->flags & 0x10000u) != 0) {
            ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x29764d58u);
            if (ovr == NULL || !ovr->EvalOverride(a2, &m_f8c)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x20000u) != 0) {
                    m_f8c = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x48), a2);
                } else {
                    m_f8c = *(const float*)(raw + 0x48);
                }
            }
            if (m_f8c < -2.0f) {
                m_f8c = -2.0f;
            } else if (m_f8c > 2.0f) {
                m_f8c = 2.0f;
            }
            ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x68e5939du);
            if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_u90)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x40000u) != 0) {
                    *(float*)&m_u90 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x4c), a2);
                } else {
                    m_u90 = *(const uint32_t*)(raw + 0x4c);
                }
            }
            if (*(float*)&m_u90 < -2.0f) {
                *(float*)&m_u90 = -2.0f;
            } else if (*(float*)&m_u90 > 2.0f) {
                *(float*)&m_u90 = 2.0f;
            }
        } else {
            ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x743b829au);
            if (ovr == NULL || !ovr->EvalOverride(a2, &m_f8c)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x20000u) != 0) {
                    m_f8c = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x48), a2);
                } else {
                    m_f8c = *(const float*)(raw + 0x48);
                }
            }
            if (m_f8c > 6.2831854820251465f) {
                m_f8c = 6.2831854820251465f;
            } else if (m_f8c < -6.2831854820251465f) {
                m_f8c = -6.2831854820251465f;
            }
            ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x9b0638b2u);
            if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_u90)) {
                raw = (const uint8_t*)m_data;
                if ((m_data->flags & 0x40000u) != 0) {
                    *(float*)&m_u90 = EvalRandomRange(raw + *(const uint32_t*)(raw + 0x4c), a2);
                } else {
                    m_u90 = *(const uint32_t*)(raw + 0x4c);
                }
            }
            if (*(float*)&m_u90 < -1.0f) {
                *(float*)&m_u90 = -1.0f;
            } else if (*(float*)&m_u90 > 1.0f) {
                *(float*)&m_u90 = 1.0f;
            }
        }
    } else {
        m_f8c = 0.0f;
        m_u90 = 0;
    }
    m_u60 = 0;
    m_f64 = 0.0f;
    if ((((uint8_t)(m_owner->m_flags >> 5)) & 1) == 0) {
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            const uint8_t* cdata = (const uint8_t*)child->GetData();
            if (cdata != NULL) {
                uint32_t cmagic = *(const uint32_t*)cdata;
                if (cmagic == 0xc234b6d3u || cmagic == 0x2256bb78u) {
                    uint32_t ch = cdata[0x18];
                    if (ch == 0) {
                        RefCountedAsset* cref = ((EffectNodeWave*)child)->m_refA;
                        const uint8_t* rdata = cref->m_data;
                        if (*(const uint32_t*)(rdata + 0x10) > 0) {
                            const uint8_t* sub = rdata + *(const uint32_t*)(rdata + *(const uint32_t*)(rdata + 0x14));
                            if (sub != NULL) {
                                if (*(const uint32_t*)sub == 0x8d47ea3du) {
                                    ch = sub[0x28];
                                } else {
                                    const uint8_t* vhdr = (const uint8_t*)ValidateStreamHeader((void*)sub);
                                    ch = (vhdr != NULL) ? vhdr[0x28] : 0;
                                }
                            }
                        }
                    }
                    uint32_t mode = *(const uint32_t*)(cdata + 0x0c) & 0x7000u;
                    if (mode != 0x1000u) {
                        m_u60 |= ch;
                    }
                    uint32_t mode2 = *(const uint32_t*)(cdata + 0x0c) & 0x7000u;
                    if (mode2 != 0x1000u && mode2 != 0x3000u) {
                        *(uint32_t*)&m_f64 |= ch;
                    }
                }
            }
        }
    }
    bool anyAlive = false;
    *outDur = 0.0f;
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        float childDur = 0.0f;
        int32_t err = child->vfn_08(a1, a2, a3, a4 + m_f74, &childDur);
        if (err != 0) {
            return err;
        }
        if (childDur > *outDur) {
            *outDur = childDur;
        }
        if (child->GetState() != 8) {
            anyAlive = true;
        }
    }
    m_state = anyAlive ? 1 : 8;
    return 0;
}

// FUNCTION: KTSL2 0x1403b8bd0
int32_t EffectNodeLayer::vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    float g1 = a3 * m_f60;
    float g2 = a4 * m_f64;
    float envVal = m_fAC;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& pe = m_params[i];
        if (pe.data->type == 1) {
            if (pe.value08 != 0.0f) {
                pe.value08 = 0.0f;
                pe.value0c = pe.data->Evaluate(0.0f);
            }
            switch (pe.data->subType) {
            case 9:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f08 = pe.value0c;
                break;
            case 10:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f0c = pe.value0c;
                break;
            case 12:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f10 = pe.value0c;
                break;
            case 16:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f14 = pe.value0c;
                break;
            case 17:
                if ((m_data->flags & 0x400u) == 0) *(float*)&((EnvelopeA*)m_envelope)->m_u18 = pe.value0c;
                break;
            default:
                break;
            }
        }
        switch (pe.data->subType) {
        case 0:
            g1 *= pe.value0c;
            break;
        case 1:
            g2 *= pe.value0c;
            break;
        case 11:
            envVal = pe.value0c;
            break;
        default:
            break;
        }
    }
    const EffEnvCtx* srcCtx = (const EffEnvCtx*)a6;
    EffEnvCtx localCtx;
    localCtx.env = m_envelope;
    localCtx.f08 = envVal;
    localCtx.f0c = srcCtx->f0c;
    localCtx.f10 = srcCtx->f10;
    localCtx.u14 = srcCtx->u14;
    localCtx.f18 = srcCtx->f18;
    localCtx.f1c = srcCtx->f1c;
    localCtx.f20 = (envVal >= 0.0f) ? srcCtx->f20 : 0.0f;
    if (a2 == NULL) {
        a2 = m_ref;
    }
    float vol = m_fC0;
    return EffectNodeBase::vfn_19(a1, a2, vol * g1, g2, a5, &localCtx, out1, out2);
}

// FUNCTION: KTSL2 0x1403b9500
int32_t EffectNodeGroup::vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    float g1 = a3 * m_f6c;
    float g2 = a4 * m_f70;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& pe = m_params[i];
        if (pe.data->type == 1) {
            if (pe.value08 != 0.0f) {
                pe.value08 = 0.0f;
                pe.value0c = pe.data->Evaluate(0.0f);
            }
        }
        switch (pe.data->subType) {
        case 0:
            g1 *= pe.value0c;
            break;
        case 1:
            g2 *= pe.value0c;
            break;
        default:
            break;
        }
    }
    void* ref = (a2 != NULL) ? a2 : m_ref;
    return EffectNodeBase::vfn_19(a1, ref, g1, g2, a5, a6, out1, out2);
}

// FUNCTION: KTSL2 0x1403ba190
int32_t EffectNodeLayer::vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    float g1 = a3 * m_f60;
    float g2 = a4 * m_f64;
    const EffEnvCtx* srcCtx = (const EffEnvCtx*)a6;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& pe = m_params[i];
        if (pe.data->type == 1) {
            float dist = srcCtx->f08;
            if (pe.value08 != dist) {
                pe.value08 = dist;
                pe.value0c = pe.data->Evaluate(dist);
            }
            switch (pe.data->subType) {
            case 9:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f08 = pe.value0c;
                break;
            case 10:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f0c = pe.value0c;
                break;
            case 12:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f10 = pe.value0c;
                break;
            case 16:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f14 = pe.value0c;
                break;
            case 17:
                if ((m_data->flags & 0x400u) == 0) *(float*)&((EnvelopeA*)m_envelope)->m_u18 = pe.value0c;
                break;
            default:
                break;
            }
        }
        switch (pe.data->subType) {
        case 0:
            g1 *= pe.value0c;
            break;
        case 1:
            g2 *= pe.value0c;
            break;
        default:
            break;
        }
    }
    EffEnvCtx localCtx;
    localCtx.env = m_envelope;
    localCtx.f08 = srcCtx->f08;
    localCtx.f0c = srcCtx->f0c;
    localCtx.f10 = srcCtx->f10;
    localCtx.u14 = srcCtx->u14;
    localCtx.f18 = srcCtx->f18;
    localCtx.f1c = srcCtx->f1c;
    localCtx.f20 = srcCtx->f20;
    if (a2 == NULL) {
        a2 = m_ref;
    }
    float vol = m_fC0;
    return EffectNodeBase::vfn_20(a1, a2, vol * g1, g2, a5, &localCtx, out1, out2);
}

// FUNCTION: KTSL2 0x1403baaf0
int32_t EffectNodeGroup::vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    float g1 = a3 * m_f6c;
    float g2 = a4 * m_f70;
    const EffEnvCtx* srcCtx = (const EffEnvCtx*)a6;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& pe = m_params[i];
        if (pe.data->type == 1) {
            float dist = srcCtx->f08;
            if (pe.value08 != dist) {
                pe.value08 = dist;
                pe.value0c = pe.data->Evaluate(dist);
            }
        }
        switch (pe.data->subType) {
        case 0:
            g1 *= pe.value0c;
            break;
        case 1:
            g2 *= pe.value0c;
            break;
        default:
            break;
        }
    }
    void* ref = (a2 != NULL) ? a2 : m_ref;
    return EffectNodeBase::vfn_20(a1, ref, g1, g2, a5, a6, out1, out2);
}

// FUNCTION: KTSL2 0x1403bb870
int32_t EffectNodeLayer::vfn_21(uint32_t a1, void* a2, void* a3, float, float, uint32_t a6, bool, bool a8) {
    bool dirty;
    if ((m_uDE & (1u << a1)) != 0) {
        m_uDE &= (uint8_t)~(1u << a1);
        dirty = true;
    } else {
        dirty = a8;
    }
    float p0 = m_f94;
    float p1 = m_f98;
    bool cart = ((m_data->flags >> 14) & 1) != 0;
    if (cart) {
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            switch (p.data->subType) {
            case 7:
                p0 += p.value0c;
                break;
            case 8:
                p1 += p.value0c;
                break;
            }
        }
        if (p0 < -1.0f) p0 = -1.0f;
        else if (p0 > 1.0f) p0 = 1.0f;
        if (p1 < -1.0f) p1 = -1.0f;
        else if (p1 > 1.0f) p1 = 1.0f;
        return EffectNodeBase::vfn_21(a1, (a2 != NULL) ? a2 : m_ref, a3, p0, p1, a6, cart, dirty);
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 3:
            p0 += p.value0c;
            break;
        case 4:
            p1 *= p.value0c;
            break;
        }
    }
    if (p0 > 3.1415927410125732f) p0 = 3.1415927410125732f;
    else if (p0 < -3.1415927410125732f) p0 = -3.1415927410125732f;
    if (p1 < 0.0f) p1 = 0.0f;
    else if (p1 > 1.0f) p1 = 1.0f;
    return EffectNodeBase::vfn_21(a1, (a2 != NULL) ? a2 : m_ref, a3, p0, p1, a6, ((m_data->flags >> 14) & 1) != 0, dirty);
}

// FUNCTION: KTSL2 0x1403bcb70
int32_t EffectNodeGroup::vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8) {
    bool dirty;
    if ((m_bA5 & (1u << a1)) != 0) {
        m_bA5 &= (uint8_t)~(1u << a1);
        dirty = true;
    } else {
        dirty = a8;
    }
    if (a7) {
        float p0 = a4;
        float p1 = a5;
        if (m_data->magic == 0xd829c8b1u && (m_data->flags & 0x10000u) != 0) {
            p0 += m_f8c;
            p1 += *(float*)&m_u90;
        }
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            switch (p.data->subType) {
            case 7:
                p0 += p.value0c;
                break;
            case 8:
                p1 += p.value0c;
                break;
            }
        }
        if (p0 < -1.0f) p0 = 1.0f;
        else if (p0 > 1.0f) p0 = 1.0f;
        if (p1 < 0.0f) p1 = 0.0f;
        else if (p1 > 1.0f) p1 = 1.0f;
        return EffectNodeBase::vfn_21(a1, (a2 != NULL) ? a2 : m_ref, a3, p0, p1, a6, a7, dirty);
    }
    float p0 = a4;
    float p1 = a5;
    if (m_data->magic == 0xd829c8b1u && (m_data->flags & 0x10000u) == 0) {
        p0 += m_f8c;
        p1 += *(float*)&m_u90;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 3:
            p0 += p.value0c;
            break;
        case 4:
            p1 *= p.value0c;
            break;
        }
    }
    if (p0 > 3.1415927410125732f) p0 = 3.1415927410125732f;
    else if (p0 < -3.1415927410125732f) p0 = -3.1415927410125732f;
    if (p1 < 0.0f) p1 = 0.0f;
    else if (p1 > 1.0f) p1 = 1.0f;
    return EffectNodeBase::vfn_21(a1, (a2 != NULL) ? a2 : m_ref, a3, p0, p1, a6, a7, dirty);
}

// FUNCTION: KTSL2 0x1403be950
int32_t EffectNodeLayer::vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    float val = m_fA8;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->subType == 15) {
            val = p.value0c;
        }
    }
    void* ref = (a2 != NULL) ? a2 : m_ref;
    int32_t ret = 0;
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        break;
    case 3:
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_22(a1, ref, a3, a4, a5, a6, a7, val, a9, a10, a11, a12, a13);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
        break;
    default:
        return -4;
    }
    return ret;
}

// FUNCTION: KTSL2 0x1403c0200
int32_t EffectNodeGroup::vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    void* ref = (a2 != NULL) ? a2 : m_ref;
    return EffectNodeBase::vfn_22(a1, ref, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13);
}

// FUNCTION: KTSL2 0x1403c25c0
int32_t EffectNodeLayer::vfn_23(float a1) {
    float pitch = a1 + m_f68;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->subType == 2) {
            pitch += p.value0c;
        }
    }
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        return 0;
    case 3:
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_23(pitch);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403c2790
int32_t EffectNodeGroup::vfn_23(float a1) {
    float pitch = a1 + m_f74;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->subType == 2) {
            pitch += p.value0c;
        }
    }
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        return 0;
    case 3:
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_23(pitch);
        }
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403c2ab0
int32_t EffectNodeLayer::vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float) {
    float pitch = a4 + m_f68;
    float doppler = m_fA8;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 2:
            pitch += p.value0c;
            break;
        case 15:
            doppler = p.value0c;
            break;
        default:
            break;
        }
    }
    return EffectNodeBase::vfn_24(a1, a2, a3, pitch, a5, doppler);
}

// FUNCTION: KTSL2 0x1403c2f10
int32_t EffectNodeGroup::vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6) {
    float pitch = a4 + m_f74;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        if (p.data->subType == 2) {
            pitch += p.value0c;
        }
    }
    return EffectNodeBase::vfn_24(a1, a2, a3, pitch, a5, a6);
}

// FUNCTION: KTSL2 0x1403c3830
int32_t EffectNodeLayer::vfn_18(void* a1, float a2) {
    if (m_state == 0 || m_state == 8) {
        return m_state;
    }
    bool anyActive = false;
    float maxPos = -1.0f;
    float minNeg = 0.0f;
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_18(a1, a2 + m_f68) != 8) {
            anyActive = true;
        }
        float v = child->GetField34();
        if (v < 0.0f) {
            if (v < minNeg) minNeg = v;
        } else {
            if (v > maxPos) maxPos = v;
        }
    }
    if (!anyActive) {
        if (m_delayTotal != 0 && m_delayCur < m_delayTotal) {
            m_field34 = ((float)m_delayCur * m_f74) / (float)m_delayTotal;
        } else {
            m_field34 = m_f74;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_field34;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_field34;
        }
        m_state = 8;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403c3d10
int32_t EffectNodeGroup::vfn_18(void* a1, float a2) {
    if (m_state == 0 || m_state == 8) {
        return m_state;
    }
    bool anyActive = false;
    float maxPos = -1.0f;
    float minNeg = 0.0f;
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_18(a1, a2 + m_f74) != 8) {
            anyActive = true;
        }
        float v = child->GetField34();
        if (v < 0.0f) {
            if (v < minNeg) minNeg = v;
        } else {
            if (v > maxPos) maxPos = v;
        }
    }
    if (!anyActive) {
        if (m_u94 != 0 && m_u9c < m_u94) {
            m_field34 = ((float)m_u9c * m_f78) / (float)m_u94;
        } else {
            m_field34 = m_f78;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_field34;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_field34;
        }
        m_state = 8;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403c45c0
void EffectNodeLayer::vfn_38(bool a1) {
    if (m_state == 8) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& pe = m_params[i];
        const ParamCurveData* cd = pe.data;
        if (cd->type == 0 && pe.value08 != pe.value10) {
            pe.value08 = pe.value10;
            pe.value0c = cd->Evaluate(pe.value10);
            switch (cd->subType) {
            case 3:
            case 4:
                if ((m_data->flags & 0x4000u) == 0) m_uDE = 0x0f;
                break;
            case 7:
            case 8:
                if ((m_data->flags & 0x4000u) != 0) m_uDE = 0x0f;
                break;
            case 10:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f0c = pe.value0c;
                break;
            case 9:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f08 = pe.value0c;
                break;
            case 12:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f10 = pe.value0c;
                break;
            case 16:
                if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f14 = pe.value0c;
                break;
            case 17:
                if ((m_data->flags & 0x400u) == 0) *(float*)&((EnvelopeA*)m_envelope)->m_u18 = pe.value0c;
                break;
            default:
                break;
            }
        }
    }
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        child->vfn_38(a1);
    }
}

// FUNCTION: KTSL2 0x1403c4bb0
void EffectNodeGroup::vfn_38(bool a1) {
    if (m_state == 8) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& pe = m_params[i];
        const ParamCurveData* cd = pe.data;
        if (cd->type == 0 && pe.value08 != pe.value10) {
            pe.value08 = pe.value10;
            pe.value0c = cd->Evaluate(pe.value10);
            switch (cd->subType) {
            case 3:
            case 4:
            case 7:
            case 8:
                m_bA5 = 0x0f;
                break;
            default:
                break;
            }
        }
    }
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        child->vfn_38(a1);
    }
}

// FUNCTION: KTSL2 0x1403c8b30
int32_t EffectNodeLayer::vfn_16(uint32_t a1, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 3) {
        bool anyActive = false;
        float childTime = a2;
        float fRate = (float)a1;
        uint32_t samples = (uint32_t)(fRate * a2);
        if (samples < m_delayTotal) {
            m_delayCur = samples;
            m_state = 2;
        } else {
            m_delayCur = m_delayTotal;
            m_state = 3;
            childTime = (float)(samples - m_delayTotal) / fRate;
        }
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_16(a1, childTime, a3, a4) != 8) {
                anyActive = true;
            }
        }
        if (anyActive) {
            m_f5c = a2;
            m_u58 = 0;
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& pe = m_params[i];
                if (pe.data->type == 2) {
                    float curTime = m_f5c;
                    if (pe.value08 != curTime) {
                        pe.value08 = curTime;
                        pe.value0c = pe.data->Evaluate(curTime);
                    }
                    switch (pe.data->subType) {
                    case 3:
                    case 4:
                        if ((m_data->flags & 0x2000000u) == 0) {
                            m_uDE = 0x0f;
                        }
                        break;
                    case 7:
                    case 8:
                        if ((m_data->flags & 0x2000000u) != 0) {
                            m_uDE = 0x0f;
                        }
                        break;
                    default:
                        break;
                    }
                }
            }
        } else {
            m_state = 8;
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403c9150
int32_t EffectNodeGroup::vfn_16(uint32_t a1, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 3) {
        bool anyActive = false;
        float childTime = a2;
        float fRate = (float)a1;
        uint32_t samples = (uint32_t)(fRate * a2);
        if (samples < m_u94) {
            m_u9c = samples;
            m_state = 2;
        } else {
            m_u9c = m_u94;
            m_state = 3;
            childTime = (float)(samples - m_u94) / fRate;
        }
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_16(a1, childTime, a3, a4) != 8) {
                anyActive = true;
            }
        }
        if (anyActive) {
            m_f5c = a2;
            m_u58 = 0;
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& pe = m_params[i];
                if (pe.data->type == 2) {
                    float curTime = m_f5c;
                    if (pe.value08 != curTime) {
                        pe.value08 = curTime;
                        pe.value0c = pe.data->Evaluate(curTime);
                    }
                    switch (pe.data->subType) {
                    case 3:
                    case 4:
                    case 7:
                    case 8:
                        m_bA5 = 0x0f;
                        break;
                    default:
                        break;
                    }
                }
            }
        } else {
            m_state = 8;
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403cd350
void EffectNodeLayer::vfn_34(uint32_t a1, float a2) {
    if (m_state == 8) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        if (m_params[i].data->type == 0 && m_params[i].data->paramId == a1) {
            m_params[i].value10 = a2;
        }
    }
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        child->vfn_34(a1, a2);
    }
}

// FUNCTION: KTSL2 0x1403cd4c0
void EffectNodeGroup::vfn_34(uint32_t a1, float a2) {
    if (m_state == 8) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        if (m_params[i].data->type == 0 && m_params[i].data->paramId == a1) {
            m_params[i].value10 = a2;
        }
    }
}

// FUNCTION: KTSL2 0x1403cd5f0
int32_t EffectNodeLayer::vfn_35(uint32_t a1) {
    switch (m_state) {
    case 0:
        m_uD8 = a1;
        m_bDC = true;
        m_bDD = true;
        return 0;
    case 1:
    case 2:
    case 3: {
        int32_t ret = 0;
        uint32_t childDelay = (m_delayTotal > m_delayStart) ? (m_delayTotal - m_delayStart + a1) : a1;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_35(childDelay);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
        m_uD8 = a1;
        m_bDC = true;
        m_bDD = false;
        return ret;
    }
    case 7:
    case 8:
        return -46;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403cd7e0
int32_t EffectNodeGroup::vfn_35(uint32_t a1) {
    switch (m_state) {
    case 0:
        m_uA0 = a1;
        m_bA4 = true;
        return 0;
    case 1:
    case 2:
    case 3: {
        int32_t ret = 0;
        uint32_t childDelay = (m_u94 > m_u98) ? (m_u94 - m_u98 + a1) : a1;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            int32_t err = child->vfn_35(childDelay);
            if (ret == 0 && err != 0) {
                ret = err;
            }
        }
        m_uA0 = a1;
        m_bA4 = false;
        return ret;
    }
    case 8:
        return -46;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403cf250
int32_t EffectNodeLayer::vfn_14(float a1, float a2) {
    float rem = a2;
    if (m_f74 > 0.0f) {
        uint32_t samples = (uint32_t)((rem / m_f74) * (float)m_delayTotal);
        m_delayStart = samples;
        if (m_f74 > rem) {
            m_field34 = rem;
            m_delayCur = samples;
            return m_state;
        }
        m_field34 = m_f74;
        rem -= m_f74;
        m_delayCur = m_delayTotal;
    } else {
        m_field34 = 0.0f;
    }
    if (rem > 0.0f) {
        bool anyActive = false;
        float minNeg = 0.0f;
        float maxPos = -1.0f;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_14(a1 + m_f68, rem) != 8) {
                anyActive = true;
            }
            float v = child->GetField34();
            if (v < 0.0f) {
                if (v < minNeg) minNeg = v;
            } else {
                if (v > maxPos) maxPos = v;
            }
        }
        if (!anyActive) {
            m_state = 8;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_field34;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_field34;
        }
        m_f5c = rem;
        m_u58 = 0;
        if (m_state != 8) {
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& pe = m_params[i];
                if (pe.data->type == 2) {
                    float curTime = m_f5c;
                    if (pe.value08 != curTime) {
                        pe.value08 = curTime;
                        pe.value0c = pe.data->Evaluate(curTime);
                    }
                    switch (pe.data->subType) {
                    case 3:
                    case 4:
                        if ((m_data->flags & 0x4000u) == 0) {
                            m_uDE = 0x0f;
                        }
                        break;
                    case 7:
                    case 8:
                        if ((m_data->flags & 0x4000u) != 0) {
                            m_uDE = 0x0f;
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

// FUNCTION: KTSL2 0x1403cf780
int32_t EffectNodeGroup::vfn_14(float a1, float a2) {
    float rem = a2;
    if (m_f78 > 0.0f) {
        uint32_t samples = (uint32_t)((rem / m_f78) * (float)m_u94);
        m_u98 = samples;
        if (m_f78 > rem) {
            m_field34 = rem;
            m_u9c = samples;
            return m_state;
        }
        m_field34 = m_f78;
        rem -= m_f78;
        m_u9c = m_u94;
    } else {
        m_field34 = 0.0f;
    }
    if (rem > 0.0f) {
        bool anyActive = false;
        float minNeg = 0.0f;
        float maxPos = -1.0f;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            if (child->vfn_14(a1 + m_f74, rem) != 8) {
                anyActive = true;
            }
            float v = child->GetField34();
            if (v < 0.0f) {
                if (v < minNeg) minNeg = v;
            } else {
                if (v > maxPos) maxPos = v;
            }
        }
        if (!anyActive) {
            m_state = 8;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_field34;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_field34;
        }
        m_f5c = rem;
        m_u58 = 0;
        if (m_state != 8) {
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& pe = m_params[i];
                if (pe.data->type == 2) {
                    float curTime = m_f5c;
                    if (pe.value08 != curTime) {
                        pe.value08 = curTime;
                        pe.value0c = pe.data->Evaluate(curTime);
                    }
                    switch (pe.data->subType) {
                    case 3:
                    case 4:
                    case 7:
                    case 8:
                        m_bA5 = 0x0f;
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

// FUNCTION: KTSL2 0x1403cff50
int32_t EffectNodeLayer::vfn_11(void* a1, uint32_t a2, float a3, uint32_t a4) {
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
                for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                    if (child->vfn_11(a1, 1, a3, a4) != 8) {
                        anyActive = true;
                    }
                }
                if (!anyActive) {
                    m_state = 8;
                }
                return m_state;
            }
        } else if (a2 == 0 || a2 == 6) {
            uint32_t dur = m_u8c;
            if (dur != 0) {
                if (m_fC8 > 0.0f) {
                    float power = m_f90;
                    switch (m_data->flags & 0xc00000u) {
                    case 0x400000u:
                        EffRampFade(reinterpret_cast<ParamRamp*>(&m_uBC), 0.0f, dur, power);
                        m_uBC = 1;
                        break;
                    case 0x800000u:
                        EffRampFade(reinterpret_cast<ParamRamp*>(&m_uBC), 0.0f, dur, power);
                        m_uBC = 2;
                        break;
                    case 0xc00000u:
                        EffRampFade(reinterpret_cast<ParamRamp*>(&m_uBC), 0.0f, dur, power);
                        m_uBC = 3;
                        break;
                    default:
                        EffRampFade(reinterpret_cast<ParamRamp*>(&m_uBC), 0.0f, dur, power);
                        m_uBC = 0;
                        break;
                    }
                }
                goto done;
            }
            for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                if (child->vfn_11(a1, 1, 0.0f, 0) != 8) {
                    anyActive = true;
                }
            }
            if (!anyActive) {
                m_state = 8;
            }
            goto done;
        } else {
            uint32_t dur = (a3 > 0.0f) ? (uint32_t)((float)a4 * a3) : 0u;
            if (dur != 0) {
                if (m_fC8 > 0.0f) {
                    switch ((int32_t)a2) {
                    case 3:
                    case 8:
                        m_uBC = 1;
                        EffRampFade(reinterpret_cast<ParamRamp*>(&m_uBC), 0.0f, dur, 0.0f);
                        break;
                    case 4:
                    case 9:
                        m_uBC = 2;
                        EffRampFade(reinterpret_cast<ParamRamp*>(&m_uBC), 0.0f, dur, 0.0f);
                        break;
                    case 5:
                    case 10:
                        m_uBC = 3;
                        EffRampFade(reinterpret_cast<ParamRamp*>(&m_uBC), 0.0f, dur, 0.0f);
                        break;
                    default:
                        m_uBC = 0;
                        EffRampFade(reinterpret_cast<ParamRamp*>(&m_uBC), 0.0f, dur, 0.0f);
                        break;
                    }
                }
                goto done;
            }
            for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                if (child->vfn_11(a1, 1, 0.0f, 0) != 8) {
                    anyActive = true;
                }
            }
            if (!anyActive) {
                m_state = 8;
            }
            goto done;
        }
    }
    for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
        if (child->vfn_11(a1, 1, 0.0f, 0) != 8) {
            anyActive = true;
        }
    }
    if (!anyActive) {
        m_state = 8;
    }
done:
    return m_state;
}

// FUNCTION: KTSL2 0x1403d0f00
int32_t EffectNodeLayer::vfn_26(float a1, float a2, bool a3) {
    float lpf = a1;
    float hpf = a2;
    if (m_f6c > 0.0f && (lpf <= 0.0f || lpf > m_f6c)) {
        lpf = m_f6c;
    }
    if (m_f70 > 0.0f && (hpf <= 0.0f || m_f70 > hpf)) {
        hpf = m_f70;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 5: {
            float v = p.value0c;
            if (v > 0.0f && (lpf <= 0.0f || lpf > v)) {
                lpf = v;
            }
            break;
        }
        case 6: {
            float v = p.value0c;
            if (v > 0.0f && (hpf <= 0.0f || v > hpf)) {
                hpf = v;
            }
            break;
        }
        default:
            break;
        }
    }
    return EffectNodeBase::vfn_26(lpf, hpf, a3);
}

// FUNCTION: KTSL2 0x1403d1100
int32_t EffectNodeGroup::vfn_26(float a1, float a2, bool a3) {
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 5: {
            float v = p.value0c;
            if (v > 0.0f && (a1 <= 0.0f || a1 > v)) {
                a1 = v;
            }
            break;
        }
        case 6: {
            float v = p.value0c;
            if (v > 0.0f && (a2 <= 0.0f || v > a2)) {
                a2 = v;
            }
            break;
        }
        }
    }
    return EffectNodeBase::vfn_26(a1, a2, a3);
}

// FUNCTION: KTSL2 0x1403d14f0
int32_t EffectNodeLayer::vfn_25(float a1, float a2) {
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 13:
            a1 *= p.value0c;
            break;
        case 14:
            a2 *= p.value0c;
            break;
        }
    }
    return EffectNodeBase::vfn_25(a1, a2);
}

// FUNCTION: KTSL2 0x1403d1650
int32_t EffectNodeGroup::vfn_25(float a1, float a2) {
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& p = m_params[i];
        switch (p.data->subType) {
        case 13:
            a1 *= p.value0c;
            break;
        case 14:
            a2 *= p.value0c;
            break;
        }
    }
    return EffectNodeBase::vfn_25(a1, a2);
}

// FUNCTION: KTSL2 0x1403d1970
int32_t EffectNodeLayer::vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag) {
    if (outFlag != NULL) {
        *outFlag = false;
    }
    switch (m_state) {
    case 1:
        if (m_delayCur < m_delayTotal) {
            m_state = 2;
            m_field34 = ((float)m_delayCur * m_f74) / (float)m_delayTotal;
        } else {
            m_field34 = m_f74;
            m_state = 3;
        }
        break;
    case 2:
        m_delayCur += a3;
        if (m_delayCur < m_delayTotal) {
            m_field34 = ((float)m_delayCur * m_f74) / (float)m_delayTotal;
        } else {
            m_field34 = m_f74;
            m_state = 3;
        }
        break;
    default:
        break;
    }
    if (m_bDC && m_bDD) {
        uint32_t childDelay = (m_delayTotal > m_delayStart) ? (m_uD8 - m_delayStart + m_delayTotal) : m_uD8;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_35(childDelay);
        }
        m_bDD = false;
    }
    if (m_state == 3) {
        bool hasDelta = (a3 != 0);
        if ((!m_bDC || (uint32_t)(m_uD8 - a2) >= 0x7fffffffu) && hasDelta && m_rampDur > 0) {
            reinterpret_cast<ParamRamp*>(&m_uBC)->Step(a3);
        }
        if (m_rampDur <= 0 && m_fC0 == 0.0f) {
            for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
                child->vfn_11(a4, 1, 0.0f, 0);
            }
        }
        bool anyActive = false;
        bool anyStarted = false;
        float maxPos = -1.0f;
        float minNeg = 0.0f;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            bool childFlag = false;
            if (child->vfn_15(a1, a2, a3, a4, a5 + m_f68, &childFlag) != 8) {
                anyActive = true;
            }
            if (childFlag) {
                anyStarted = true;
                if (outFlag != NULL) {
                    *outFlag = true;
                }
            }
            float v = child->GetField34();
            if (v < 0.0f) {
                if (v < minNeg) minNeg = v;
            } else {
                if (v > maxPos) maxPos = v;
            }
        }
        if (!anyActive) {
            m_state = 8;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_f74;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_f74;
        }
        if (hasDelta && m_state != 8) {
            if (anyStarted || m_u58 != 0) {
                if (m_u58 == 0) {
                    m_u58 = (uint32_t)((float)a1 * m_f5c);
                }
                if (~m_u58 > a3) {
                    m_u58 += a3;
                } else {
                    m_u58 = 0xffffffffu;
                }
                m_f5c = (float)m_u58 / (float)a1;
            }
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& pe = m_params[i];
                if (pe.data->type == 2) {
                    float curTime = m_f5c;
                    if (pe.value08 != curTime) {
                        pe.value08 = curTime;
                        pe.value0c = pe.data->Evaluate(curTime);
                    }
                    switch (pe.data->subType) {
                    case 3:
                    case 4:
                        if ((m_data->flags & 0x4000u) == 0) m_uDE = 0x0f;
                        break;
                    case 7:
                    case 8:
                        if ((m_data->flags & 0x4000u) != 0) m_uDE = 0x0f;
                        break;
                    case 10:
                        if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f0c = pe.value0c;
                        break;
                    case 9:
                        if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f08 = pe.value0c;
                        break;
                    case 12:
                        if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f10 = pe.value0c;
                        break;
                    case 16:
                        if ((m_data->flags & 0x400u) == 0) ((EnvelopeA*)m_envelope)->m_f14 = pe.value0c;
                        break;
                    case 17:
                        if ((m_data->flags & 0x400u) == 0) *(float*)&((EnvelopeA*)m_envelope)->m_u18 = pe.value0c;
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

// FUNCTION: KTSL2 0x1403d2730
int32_t EffectNodeGroup::vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag) {
    if (outFlag != NULL) {
        *outFlag = false;
    }
    switch (m_state) {
    case 1:
        if (m_u9c < m_u94) {
            m_state = 2;
            m_field34 = ((float)m_u9c * m_f78) / (float)m_u94;
        } else {
            m_field34 = m_f78;
            m_state = 3;
        }
        break;
    case 2:
        m_u9c += a3;
        if (m_u9c < m_u94) {
            m_field34 = ((float)m_u9c * m_f78) / (float)m_u94;
        } else {
            m_field34 = m_f78;
            m_state = 3;
        }
        break;
    default:
        break;
    }
    if (m_bA4) {
        uint32_t childDelay = (m_u94 > m_u98) ? (m_uA0 - m_u98 + m_u94) : m_uA0;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            child->vfn_35(childDelay);
        }
        m_bA4 = false;
    }
    if (m_state == 3) {
        bool anyActive = false;
        bool anyStarted = false;
        float maxPos = -1.0f;
        float minNeg = 0.0f;
        for (EffectNodeBase* child = m_firstChild; child != NULL; child = child->m_nextSibling) {
            bool childFlag = false;
            if (child->vfn_15(a1, a2, a3, a4, a5 + m_f74, &childFlag) != 8) {
                anyActive = true;
            }
            if (childFlag) {
                anyStarted = true;
                if (outFlag != NULL) {
                    *outFlag = true;
                }
            }
            float v = child->GetField34();
            if (v < 0.0f) {
                if (v < minNeg) minNeg = v;
            } else {
                if (v > maxPos) maxPos = v;
            }
        }
        if (!anyActive) {
            m_state = 8;
        }
        if (maxPos > 0.0f) {
            m_field34 = maxPos + m_f78;
        } else if (minNeg < 0.0f) {
            m_field34 = minNeg - m_f78;
        }
        if (a3 != 0 && m_state != 8) {
            if (anyStarted || m_u58 != 0) {
                if (m_u58 == 0) {
                    m_u58 = (uint32_t)((float)a1 * m_f5c);
                }
                if (~m_u58 > a3) {
                    m_u58 += a3;
                } else {
                    m_u58 = 0xffffffffu;
                }
                m_f5c = (float)m_u58 / (float)a1;
            }
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& pe = m_params[i];
                if (pe.data->type == 2) {
                    float curTime = m_f5c;
                    if (pe.value08 != curTime) {
                        pe.value08 = curTime;
                        pe.value0c = pe.data->Evaluate(curTime);
                    }
                    switch (pe.data->subType) {
                    case 3:
                    case 4:
                    case 7:
                    case 8:
                        m_bA5 = 0x0f;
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

// ============================================================================
// Batch 3A: EffectNodeWave & EffectNodeWaveParam (57 small/medium virtuals)
// ============================================================================

struct PriorityVoiceList {
    void InsertSorted(void* owner, void* item, void* extra, uint32_t orderId, int32_t priority, bool sameOwnerFirst, float volume);
};

// FUNCTION: KTSL2 0x1403c6110
const void* EffectNodeWave::GetData() const {
    return m_data;
}

// FUNCTION: KTSL2 0x1403c6130
const void* EffectNodeWaveParam::GetData() const {
    return m_data;
}

// FUNCTION: KTSL2 0x1403c50f0
uint32_t EffectNodeWave::vfn_04(uint32_t* outId) const {
    if (outId != NULL) {
        *outId = m_streamId;
    }
    return m_voiceList.m_count;
}

// FUNCTION: KTSL2 0x1403c5110
uint32_t EffectNodeWaveParam::vfn_04(uint32_t* outId) const {
    if (outId != NULL) {
        *outId = m_streamId;
    }
    return m_voiceList.m_count;
}

// FUNCTION: KTSL2 0x1403c60a0
uint32_t EffectNodeWave::vfn_05() const {
    return m_uE4;
}

// FUNCTION: KTSL2 0x1403c60b0
uint32_t EffectNodeWaveParam::vfn_05() const {
    return m_u110;
}

// FUNCTION: KTSL2 0x1403c5670
uint32_t EffectNodeWave::vfn_06() const {
    return m_uE8;
}

// FUNCTION: KTSL2 0x1403c5680
uint32_t EffectNodeWaveParam::vfn_06() const {
    return m_u114;
}

// FUNCTION: KTSL2 0x1403c8990
int32_t EffectNodeWave::vfn_17() {
    return m_state;
}

// FUNCTION: KTSL2 0x1403c89a0
int32_t EffectNodeWaveParam::vfn_17() {
    return m_state;
}

// FUNCTION: KTSL2 0x1403c7020
void EffectNodeWave::vfn_28(float) {
    switch (m_state) {
    case 4:
    case 5:
        m_uE0 |= 1;
        break;
    default:
        break;
    }
}

// FUNCTION: KTSL2 0x1403c7040
void EffectNodeWaveParam::vfn_28(float) {
    switch (m_state) {
    case 4:
    case 5:
        m_u10c |= 1;
        break;
    default:
        break;
    }
}

// FUNCTION: KTSL2 0x1403c6840
RefCountedAsset* EffectNodeWave::vfn_33() {
    RefCountedAsset* ref = m_refB;
    m_refB = NULL;
    if (ref != NULL && _InterlockedDecrement(&ref->m_refCount) <= 0) {
        return ref;
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1403c68a0
RefCountedAsset* EffectNodeWaveParam::vfn_33() {
    RefCountedAsset* ref = m_refB;
    m_refB = NULL;
    if (ref != NULL && _InterlockedDecrement(&ref->m_refCount) <= 0) {
        return ref;
    }
    return NULL;
}

// FUNCTION: KTSL2 0x1403c66c0
int32_t EffectNodeWave::vfn_32() {
    if (m_state != 8) {
        return -2;
    }
    if (!m_releasedRefA) {
        if (m_refA != NULL) {
            _InterlockedDecrement(&m_refA->m_refCount);
        }
        if (m_streamReader != NULL) {
            typedef void (*FnRelease)(void*);
            (*(FnRelease*)(*(uintptr_t*)m_streamReader + 0x10))(m_streamReader);
        }
        m_releasedRefA = true;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c6720
int32_t EffectNodeWaveParam::vfn_32() {
    if (m_state != 8) {
        return -2;
    }
    if (!m_releasedRefA) {
        if (m_refA != NULL) {
            _InterlockedDecrement(&m_refA->m_refCount);
        }
        if (m_streamReader != NULL) {
            typedef void (*FnRelease)(void*);
            (*(FnRelease*)(*(uintptr_t*)m_streamReader + 0x10))(m_streamReader);
        }
        m_releasedRefA = true;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c6cd0
bool EffectNodeWave::vfn_31(uintptr_t start, uintptr_t end) {
    if (m_u144 != 0) {
        return true;
    }
    for (StreamDecoderSlot* it = m_voiceList.m_head; it != NULL; it = it->m_next) {
        if (it->m_b40 || it->m_b41 || it->m_p70 != NULL) {
            uintptr_t ptr = (uintptr_t)it->m_p38;
            if (ptr >= start && ptr < end) {
                return false;
            }
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x1403c6d30
bool EffectNodeWaveParam::vfn_31(uintptr_t start, uintptr_t end) {
    if (m_u16c != 0) {
        return true;
    }
    for (StreamDecoderSlot* it = m_voiceList.m_head; it != NULL; it = it->m_next) {
        if (it->m_b40 || it->m_b41 || it->m_p70 != NULL) {
            uintptr_t ptr = (uintptr_t)it->m_p38;
            if (ptr >= start && ptr < end) {
                return false;
            }
        }
    }
    return true;
}

// FUNCTION: KTSL2 0x1403cd510
void EffectNodeWaveParam::vfn_34(uint32_t a1, float a2) {
    if (m_state == 8) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        if (m_params[i].data->type == 0 && m_params[i].data->paramId == a1) {
            m_params[i].value10 = a2;
        }
    }
}

// FUNCTION: KTSL2 0x1403cd7a0
int32_t EffectNodeWave::vfn_35(uint32_t a1) {
    switch (m_state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        m_b14c = true;
        m_b14d = true;
        m_u148 = a1;
        return 0;
    case 7:
    case 8:
        return -46;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403cd920
int32_t EffectNodeWaveParam::vfn_35(uint32_t a1) {
    switch (m_state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        m_b174 = true;
        m_b175 = true;
        m_u170 = a1;
        return 0;
    case 7:
    case 8:
        return -46;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403c5320
bool EffectNodeWave::vfn_37(uint32_t* out1) {
    switch (m_state) {
    case 5:
    case 6:
        if (out1 != NULL) {
            *out1 = *(uint32_t*)&m_f108;
        }
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x1403c5350
bool EffectNodeWaveParam::vfn_37(uint32_t* out1) {
    switch (m_state) {
    case 5:
    case 6:
        if (out1 != NULL) {
            *out1 = *(uint32_t*)&m_f130;
        }
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x1403c54f0
bool EffectNodeWave::vfn_36(float* out1, uint32_t* out2) {
    switch (m_state) {
    case 5:
    case 6:
        if (out1 != NULL) {
            *out1 = ((float)(m_u6c - m_u70) / (float)m_u68) * m_fD8;
        }
        if (out2 != NULL) {
            *out2 = m_uDC;
        }
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x1403c5550
bool EffectNodeWaveParam::vfn_36(float* out1, uint32_t* out2) {
    switch (m_state) {
    case 5:
    case 6:
        if (out1 != NULL) {
            *out1 = ((float)(m_u64 - m_u68) / (float)m_u60) * m_f104;
        }
        if (out2 != NULL) {
            *out2 = m_u108;
        }
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x1403c5880
uint32_t EffectNodeWave::vfn_02(uint32_t* outId) {
    switch (m_state) {
    case 3:
    case 6:
        break;
    default:
        return 0;
    }
    if (m_voiceList.m_count != 0) {
        return 0;
    }
    const uint8_t* raw = m_refA->m_data;
    if (*(const uint32_t*)(raw + 0x10) < 1) {
        return 0;
    }
    uint32_t off0 = *(const uint32_t*)(raw + 0x14);
    uint32_t off1 = *(const uint32_t*)(raw + off0);
    uint32_t magic = *(const uint32_t*)(raw + off1);
    if (magic != 0x8d47ea3du && magic != 0x6cfcf4a0u && magic != 0x7c002264u &&
        magic != 0x7d43d038u && magic != 0x9f5292dfu && magic != 0xd71f3a79u) {
        return 0;
    }
    if (outId != NULL) {
        *outId = m_streamId;
    }
    return 1;
}

// FUNCTION: KTSL2 0x1403c5920
uint32_t EffectNodeWaveParam::vfn_02(uint32_t* outId) {
    switch (m_state) {
    case 3:
    case 6:
        break;
    default:
        return 0;
    }
    if (m_voiceList.m_count != 0) {
        return 0;
    }
    const uint8_t* raw = m_refA->m_data;
    if (*(const uint32_t*)(raw + 0x10) < 1) {
        return 0;
    }
    uint32_t off0 = *(const uint32_t*)(raw + 0x14);
    uint32_t off1 = *(const uint32_t*)(raw + off0);
    uint32_t magic = *(const uint32_t*)(raw + off1);
    if (magic != 0x8d47ea3du && magic != 0x6cfcf4a0u && magic != 0x7c002264u &&
        magic != 0x7d43d038u && magic != 0x9f5292dfu && magic != 0xd71f3a79u) {
        return 0;
    }
    if (outId != NULL) {
        *outId = m_streamId;
    }
    return 1;
}

// FUNCTION: KTSL2 0x1403c5d70
float EffectNodeWave::vfn_07() {
    switch (m_state) {
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    default:
        return 0.0f;
    }
    if (!m_b62) {
        m_b62 = true;
        if ((m_data->flags & 4) != 0) {
            const uint8_t* raw = m_refA->m_data;
            if (*(const uint32_t*)(raw + 0x10) >= 1) {
                m_f140 = 0.0f;
                for (uint32_t i = 0; i < m_trackCount; ++i) {
                    float g = m_tracks[i].f00;
                    m_f140 += g * g;
                }
                if (m_f140 > 0.0f) {
                    uint32_t off0 = *(const uint32_t*)(raw + 0x14);
                    uint32_t off1 = *(const uint32_t*)(raw + off0);
                    const uint8_t* sub = raw + off1;
                    uint32_t magic = *(const uint32_t*)sub;
                    float scale = 0.0f;
                    switch (magic) {
                    case 0x6cfcf4a0u:
                    case 0x9f5292dfu:
                        scale = *(const float*)(sub + 0x4c);
                        break;
                    case 0x7c002264u:
                        scale = *(const float*)(sub + 0x40);
                        break;
                    default:
                        break;
                    }
                    m_f140 *= scale;
                }
            } else {
                m_f140 = -1.0f;
            }
        } else {
            m_f140 = -1.0f;
        }
    }
    return m_f140;
}

// FUNCTION: KTSL2 0x1403c5e90
float EffectNodeWaveParam::vfn_07() {
    switch (m_state) {
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    default:
        return 0.0f;
    }
    if (!m_b5a) {
        m_b5a = true;
        if ((m_data->flags & 0x400u) != 0) {
            const uint8_t* raw = m_refA->m_data;
            if (*(const uint32_t*)(raw + 0x10) >= 1) {
                m_f168 = 0.0f;
                for (uint32_t i = 0; i < m_trackCount; ++i) {
                    float g = m_tracks[i].f00;
                    m_f168 += g * g;
                }
                if (m_f168 > 0.0f) {
                    uint32_t off0 = *(const uint32_t*)(raw + 0x14);
                    uint32_t off1 = *(const uint32_t*)(raw + off0);
                    const uint8_t* sub = raw + off1;
                    uint32_t magic = *(const uint32_t*)sub;
                    float scale = 0.0f;
                    switch (magic) {
                    case 0x6cfcf4a0u:
                    case 0x9f5292dfu:
                        scale = *(const float*)(sub + 0x4c);
                        break;
                    case 0x7c002264u:
                        scale = *(const float*)(sub + 0x40);
                        break;
                    default:
                        break;
                    }
                    m_f168 *= scale;
                }
            } else {
                m_f168 = -1.0f;
            }
        } else {
            m_f168 = -1.0f;
        }
    }
    return m_f168;
}

// FUNCTION: KTSL2 0x1403b7fe0
void EffectNodeWave::vfn_27(void* a1, void* a2, uint32_t a3, bool a4) {
    PriorityVoiceList* list = (PriorityVoiceList*)a2;
    for (StreamDecoderSlot* it = m_voiceList.m_head; it != NULL; it = it->m_next) {
        list->InsertSorted(a1, this, it, m_uE4, (int32_t)a3, a4, vfn_07());
    }
}

// FUNCTION: KTSL2 0x1403b80a0
void EffectNodeWaveParam::vfn_27(void* a1, void* a2, uint32_t a3, bool a4) {
    PriorityVoiceList* list = (PriorityVoiceList*)a2;
    for (StreamDecoderSlot* it = m_voiceList.m_head; it != NULL; it = it->m_next) {
        list->InsertSorted(a1, this, it, m_u110, (int32_t)a3, a4, vfn_07());
    }
}

static __forceinline bool EffOwnerBit9(uint32_t f) { return ((uint8_t)(f >> 9) & 1) != 0; }
static __forceinline bool EffOwnerBit10(uint32_t f) { return ((uint8_t)(f >> 10) & 1) != 0; }
static __forceinline bool EffIsSpatialMode4To6(uint32_t mode) {
    switch (mode) {
    case 4:
    case 5:
    case 6:
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x1403b8720
bool EffectNodeWave::vfn_03(IntrusiveList<StreamDecoderSlot>* list, uint32_t a2, uint32_t a3) {
    if (m_voiceList.m_count > 0) {
        return false;
    }
    if (m_state != 3 && m_state != 6) {
        return false;
    }
    for (StreamDecoderSlot* item = list->PopFront(); item != NULL; item = list->PopFront()) {
        m_voiceList.PushBack(item);
    }
    if (m_trackStates != NULL && EffOwnerBit9(m_owner->m_flags)) {
        if (EffOwnerBit10(m_owner->m_flags) || (m_owner->m_sub278 != NULL && EffIsSpatialMode4To6(m_owner->m_sub278->m_mode48))) {
            for (uint32_t i = 0; i < m_trackCount; ++i) {
                m_trackStates[i].value = -1.0f;
            }
        }
    }
    if (m_uE8 == 0) {
        m_uE8 = a3;
    }
    m_uDC = a2;
    m_u144 = 0;
    m_state = 4;
    return true;
}

// FUNCTION: KTSL2 0x1403b88b0
bool EffectNodeWaveParam::vfn_03(IntrusiveList<StreamDecoderSlot>* list, uint32_t a2, uint32_t a3) {
    if (m_voiceList.m_count > 0) {
        return false;
    }
    if (m_state != 3 && m_state != 6) {
        return false;
    }
    for (StreamDecoderSlot* item = list->PopFront(); item != NULL; item = list->PopFront()) {
        m_voiceList.PushBack(item);
    }
    if (m_trackStates != NULL && EffOwnerBit9(m_owner->m_flags)) {
        if (EffOwnerBit10(m_owner->m_flags) || (m_owner->m_sub278 != NULL && EffIsSpatialMode4To6(m_owner->m_sub278->m_mode48))) {
            for (uint32_t i = 0; i < m_trackCount; ++i) {
                m_trackStates[i].value = -1.0f;
            }
        }
    }
    if (m_u114 == 0) {
        m_u114 = a3;
    }
    m_u108 = a2;
    m_u16c = 0;
    m_state = 4;
    return true;
}

// FUNCTION: KTSL2 0x1403c6390
int32_t EffectNodeWave::vfn_09(void* a1) {
    IntrusiveList<StreamDecoderSlot>* outList = (IntrusiveList<StreamDecoderSlot>*)a1;
    while (StreamDecoderSlot* item = m_voiceList.PopFront()) {
        outList->PushBack(item);
    }
    m_state = 8;
    return 0;
}

// FUNCTION: KTSL2 0x1403c6430
int32_t EffectNodeWaveParam::vfn_09(void* a1) {
    IntrusiveList<StreamDecoderSlot>* outList = (IntrusiveList<StreamDecoderSlot>*)a1;
    while (StreamDecoderSlot* item = m_voiceList.PopFront()) {
        outList->PushBack(item);
    }
    m_state = 8;
    return 0;
}

// FUNCTION: KTSL2 0x1403c2720
int32_t EffectNodeWave::vfn_23(float a1) {
    switch (m_state) {
    case 4:
    case 5:
        if (m_f10c != 1.0f) {
            m_uE0 |= 2;
            m_f10c = 1.0f;
        }
        {
            float v = a1 + m_fAC;
            if (m_f108 != v) {
                m_uE0 |= 2;
                m_f108 = v;
            }
        }
        break;
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c28f0
int32_t EffectNodeWaveParam::vfn_23(float a1) {
    switch (m_state) {
    case 4:
    case 5:
        if (m_f134 != 1.0f) {
            m_u10c |= 2;
            m_f134 = 1.0f;
        }
        {
            float v = a1 + *(float*)&m_uC4;
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                if (p.data->subType == 2) {
                    v += p.value0c;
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

// FUNCTION: KTSL2 0x1403c2cf0
int32_t EffectNodeWave::vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6) {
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
        if (m_f10c != dopplerScale) {
            m_uE0 |= 2;
            m_f10c = dopplerScale;
        }
        float v = a4 + m_fAC;
        if (m_f108 != v) {
            m_uE0 |= 2;
            m_f108 = v;
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c3110
int32_t EffectNodeWaveParam::vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6) {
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
        float v = a4 + *(float*)&m_uC4;
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            if (p.data->subType == 2) {
                v += p.value0c;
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

// FUNCTION: KTSL2 0x1403c4b50
void EffectNodeWave::vfn_38(bool a1) {
    if (m_state == 8) {
        return;
    }
    if (m_trackStates != NULL && a1) {
        for (uint32_t i = 0; i < m_trackCount; ++i) {
            m_trackStates[i].value = -1.0f;
            m_trackStates[i].f04 = 0.0f;
        }
    }
}

// FUNCTION: KTSL2 0x1403c4cd0
void EffectNodeWaveParam::vfn_38(bool a1) {
    if (m_state == 8) {
        return;
    }
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& pe = m_params[i];
        const ParamCurveData* cd = pe.data;
        if (cd->type == 0) {
            float val = pe.value10;
            if (pe.value08 != val) {
                pe.value08 = val;
                pe.value0c = cd->Evaluate(val);
                switch (cd->subType) {
                case 3:
                case 4:
                case 7:
                case 8:
                    m_b176 = 0;
                    break;
                default:
                    break;
                }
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

// FUNCTION: KTSL2 0x1403d1060
int32_t EffectNodeWave::vfn_26(float a1, float a2, bool a3) {
    switch (m_state) {
    case 4:
    case 5: {
        float lpf = a1;
        if (m_trackStates != NULL && a3) {
            float ts = m_trackStates[0].f04;
            if (lpf > 0.0f) {
                if (ts > 0.0f && ts < lpf) {
                    lpf = ts;
                }
            } else {
                lpf = ts;
            }
        }
        if (m_f110 != lpf) {
            m_uE0 |= 4;
            m_f110 = lpf;
        }
        if (m_f114 != a2) {
            m_uE0 |= 8;
            m_f114 = a2;
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d1250
int32_t EffectNodeWaveParam::vfn_26(float a1, float a2, bool a3) {
    switch (m_state) {
    case 4:
    case 5: {
        float lpf = a1;
        float hpf = a2;
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& p = m_params[i];
            switch (p.data->subType) {
            case 5: {
                float v = p.value0c;
                if (v > 0.0f && (lpf <= 0.0f || lpf > v)) {
                    lpf = v;
                }
                break;
            }
            case 6: {
                float v = p.value0c;
                if (v > 0.0f && (hpf <= 0.0f || v > hpf)) {
                    hpf = v;
                }
                break;
            }
            default:
                break;
            }
        }
        if (m_trackStates != NULL && a3) {
            float ts = m_trackStates[0].f04;
            if (lpf > 0.0f) {
                if (ts > 0.0f && ts < lpf) {
                    lpf = ts;
                }
            } else {
                lpf = ts;
            }
        }
        if (m_f138 != lpf) {
            m_u10c |= 4;
            m_f138 = lpf;
        }
        if (m_f13c != hpf) {
            m_u10c |= 8;
            m_f13c = hpf;
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d15f0
int32_t EffectNodeWave::vfn_25(float a1, float a2) {
    switch (m_state) {
    case 4:
    case 5:
        if (m_f118 != a1) {
            m_uE0 |= 1;
            m_f118 = a1;
        }
        if (m_f11c != a2) {
            m_uE0 |= 1;
            m_f11c = a2;
        }
        break;
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d1750
int32_t EffectNodeWaveParam::vfn_25(float a1, float a2) {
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
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d0370
int32_t EffectNodeWave::vfn_11(void* a1, uint32_t a2, float a3, uint32_t) {
    IntrusiveList<StreamDecoderSlot>* outList = (IntrusiveList<StreamDecoderSlot>*)a1;
    switch (m_state) {
    case 1:
    case 2:
    case 3:
    case 6:
        while (StreamDecoderSlot* item = m_voiceList.PopFront()) {
            outList->PushBack(item);
        }
        m_state = 8;
        return 8;
    case 4:
    case 5:
        switch (a2) {
        case 0:
        case 6:
            break;
        case 1:
            *(float*)&m_uB4 = (m_state == 5) ? a3 : 0.0f;
            break;
        default:
            *(float*)&m_uB4 = a3;
            break;
        }
        m_uE0 |= 0x10;
        m_b63 = true;
        return m_state;
    case 7:
    case 8:
        return m_state;
    default:
        break;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403d04b0
int32_t EffectNodeWaveParam::vfn_11(void* a1, uint32_t a2, float a3, uint32_t) {
    IntrusiveList<StreamDecoderSlot>* outList = (IntrusiveList<StreamDecoderSlot>*)a1;
    switch (m_state) {
    case 1:
    case 2:
    case 3:
    case 6:
        while (StreamDecoderSlot* item = m_voiceList.PopFront()) {
            outList->PushBack(item);
        }
        m_state = 8;
        return 8;
    case 4:
    case 5:
        switch (a2) {
        case 0:
        case 6:
            break;
        case 1:
            *(float*)&m_uD0 = (m_state == 5) ? a3 : 0.0f;
            break;
        default:
            *(float*)&m_uD0 = a3;
            break;
        }
        m_u10c |= 0x10;
        m_b5b = true;
        return m_state;
    case 7:
    case 8:
        return m_state;
    default:
        break;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403d09a0
int32_t EffectNodeWave::vfn_10(void* a1, uint32_t a2, uint32_t a3) {
    IntrusiveList<StreamDecoderSlot>* outList = (IntrusiveList<StreamDecoderSlot>*)a1;
    while (StreamDecoderSlot* item = m_voiceList.PopFront()) {
        outList->PushBack(item);
    }
    switch (m_state) {
    case 3:
    case 4:
        m_uB8 = 0;
        if (m_uE8 == 0) {
            m_uE8 = a3;
        }
        m_uDC = a2;
        m_state = m_b63 ? 8 : 6;
        break;
    case 5: {
        uint32_t total = m_u6c - m_u70;
        if (total != 0) {
            uint32_t cur = (uint32_t)((float)total * m_fD8);
            m_uD4 = cur;
            if (m_u74 != 0xffffffffu && m_uCC != 0) {
                uint32_t loopPt = m_u74 - m_u70;
                if (m_uCC >= loopPt) {
                    if (cur < loopPt) {
                        m_uD4 = loopPt;
                    }
                } else {
                    if (cur < m_uCC) {
                        m_uD4 = m_uCC;
                    }
                }
            }
        }
        m_uB8 = 0;
        m_state = m_b63 ? 8 : 6;
        break;
    }
    case 1:
    case 2:
    case 6:
    case 7:
    case 8:
        break;
    default:
        return m_state;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d0b60
int32_t EffectNodeWaveParam::vfn_10(void* a1, uint32_t a2, uint32_t a3) {
    IntrusiveList<StreamDecoderSlot>* outList = (IntrusiveList<StreamDecoderSlot>*)a1;
    while (StreamDecoderSlot* item = m_voiceList.PopFront()) {
        outList->PushBack(item);
    }
    switch (m_state) {
    case 3:
    case 4:
        m_uD4 = 0;
        if (m_u114 == 0) {
            m_u114 = a3;
        }
        m_u108 = a2;
        m_state = m_b5b ? 8 : 6;
        break;
    case 5: {
        uint32_t total = m_u64 - m_u68;
        if (total != 0) {
            uint32_t cur = (uint32_t)((float)total * m_f104);
            m_u100 = cur;
            if (m_u6c != 0xffffffffu && m_uF8 != 0) {
                uint32_t loopPt = m_u6c - m_u68;
                if (m_uF8 >= loopPt) {
                    if (cur < loopPt) {
                        m_u100 = loopPt;
                    }
                } else {
                    if (cur < m_uF8) {
                        m_u100 = m_uF8;
                    }
                }
            }
        }
        m_uD4 = 0;
        m_state = m_b5b ? 8 : 6;
        break;
    }
    case 1:
    case 2:
    case 6:
    case 7:
    case 8:
        break;
    default:
        return m_state;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c39f0
int32_t EffectNodeWave::vfn_18(void* a1, float a2) {
    if (m_state != 5) {
        return m_state;
    }
    for (StreamDecoderSlot* it = m_voiceList.m_head; it != NULL; it = it->m_next) {
        if (it->m_b40) {
            m_fD8 = it->m_f48;
            m_uDC = it->m_u4c;
            m_uB8 = it->m_u50;
            return 5;
        }
    }
    IntrusiveList<StreamDecoderSlot>* outList = (IntrusiveList<StreamDecoderSlot>*)a1;
    StreamDecoderSlot* item = m_voiceList.PopFront();
    if (item != NULL) {
        m_fD8 = item->m_f48;
        m_uDC = item->m_u4c;
        m_uB8 = item->m_u50;
        do {
            outList->PushBack(item);
            item = m_voiceList.PopFront();
        } while (item != NULL);
    }
    float pitch = a2 + m_fAC;
    float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
    uint32_t total = m_u6c - m_u70;
    if (m_u74 == 0xffffffffu) {
        if (m_fD8 >= 1.0f) {
            m_field34 = -(((float)(total - m_uCC) / (float)m_u68) / rate);
        } else {
            uint32_t cur = (uint32_t)((float)total * m_fD8);
            if (cur >= m_uCC) {
                m_field34 = ((float)(cur - m_uCC) / (float)m_u68) / rate;
            } else {
                m_field34 = 0.0f;
            }
        }
    } else {
        uint32_t cur = (uint32_t)((float)total * m_fD8);
        uint32_t played;
        if (cur >= m_uCC) {
            played = cur - m_uCC;
        } else {
            uint32_t loopPt = m_u74 - m_u70;
            if (cur > loopPt) {
                played = cur - m_uCC - loopPt + total;
            } else {
                played = total - m_uCC;
            }
        }
        m_field34 = ((float)played / (float)m_u68) / rate;
    }
    if (*(float*)&m_uC8 < *(float*)&m_uB0) {
        if (m_field34 < 0.0f) {
            m_field34 -= *(float*)&m_uC8;
        } else {
            m_field34 += *(float*)&m_uC8;
        }
    } else {
        if (m_field34 < 0.0f) {
            m_field34 -= *(float*)&m_uB0;
        } else {
            m_field34 += *(float*)&m_uB0;
        }
    }
    m_state = 8;
    return 8;
}

// FUNCTION: KTSL2 0x1403c3ed0
int32_t EffectNodeWaveParam::vfn_18(void* a1, float a2) {
    if (m_state != 5) {
        return m_state;
    }
    for (StreamDecoderSlot* it = m_voiceList.m_head; it != NULL; it = it->m_next) {
        if (it->m_b40) {
            m_f104 = it->m_f48;
            m_u108 = it->m_u4c;
            m_uD4 = it->m_u50;
            return 5;
        }
    }
    IntrusiveList<StreamDecoderSlot>* outList = (IntrusiveList<StreamDecoderSlot>*)a1;
    StreamDecoderSlot* item = m_voiceList.PopFront();
    if (item != NULL) {
        m_f104 = item->m_f48;
        m_u108 = item->m_u4c;
        m_uD4 = item->m_u50;
        do {
            outList->PushBack(item);
            item = m_voiceList.PopFront();
        } while (item != NULL);
    }
    float pitch = a2 + *(float*)&m_uC4;
    float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
    uint32_t total = m_u64 - m_u68;
    if (m_u6c == 0xffffffffu) {
        if (m_f104 >= 1.0f) {
            m_field34 = -(((float)(total - m_uF8) / (float)m_u60) / rate);
        } else {
            uint32_t cur = (uint32_t)((float)total * m_f104);
            if (cur >= m_uF8) {
                m_field34 = ((float)(cur - m_uF8) / (float)m_u60) / rate;
            } else {
                m_field34 = 0.0f;
            }
        }
    } else {
        uint32_t cur = (uint32_t)((float)total * m_f104);
        uint32_t played;
        if (cur >= m_uF8) {
            played = cur - m_uF8;
        } else {
            uint32_t loopPt = m_u6c - m_u68;
            if (cur > loopPt) {
                played = cur - m_uF8 - loopPt + total;
            } else {
                played = total - m_uF8;
            }
        }
        m_field34 = ((float)played / (float)m_u60) / rate;
    }
    if (m_uF4 < m_uE8) {
        float cur = m_field34;
        float delayAdd = ((float)m_uF4 * *(float*)&m_uC8) / (float)m_uE8;
        if (cur < 0.0f) {
            m_field34 = cur - delayAdd;
        } else {
            m_field34 = delayAdd + cur;
        }
    } else {
        if (m_field34 < 0.0f) {
            m_field34 -= *(float*)&m_uC8;
        } else {
            m_field34 += *(float*)&m_uC8;
        }
    }
    m_state = 8;
    return 8;
}

// FUNCTION: KTSL2 0x1403c8e80
int32_t EffectNodeWave::vfn_16(uint32_t, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 6) {
        IntrusiveList<StreamDecoderSlot>* outList = (IntrusiveList<StreamDecoderSlot>*)a3;
        while (StreamDecoderSlot* item = m_voiceList.PopFront()) {
            outList->PushBack(item);
        }
        m_uB8 = 0;
        if (m_b63) {
            m_state = 8;
        } else {
            float rem = a2;
            m_uDC = 0;
            m_state = 1;
            float delaySec = *(float*)&m_uB0;
            if (delaySec > 0.0f) {
                if (delaySec > rem) {
                    m_uD4 = m_uCC;
                    *(float*)&m_uC8 = rem;
                    m_field34 = rem;
                    m_fD8 = 0.0f;
                    m_state = 2;
                } else {
                    *(float*)&m_uC8 = delaySec;
                    rem -= delaySec;
                    m_field34 = delaySec;
                }
            }
            if (m_state == 1) {
                if (rem > 0.0f) {
                    m_uD4 = (uint32_t)((float)m_u68 * rem) + m_uCC;
                } else {
                    m_uD4 = m_uCC;
                }
                float pitch = a4 + m_fAC;
                float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
                uint32_t total = m_u6c - m_u70;
                if (m_u74 == 0xffffffffu) {
                    if (m_uD4 >= total) {
                        m_uD4 = total;
                        m_field34 = ((float)(total - m_uCC) / (float)m_u68) / rate;
                        m_fD8 = 1.0f;
                        m_state = 8;
                    } else {
                        m_fD8 = (m_uD4 != 0) ? ((float)m_uD4 / (float)total) : 0.0f;
                        m_field34 = ((float)(m_uD4 - m_uCC) / (float)m_u68) / rate;
                        m_state = 1;
                    }
                } else {
                    uint32_t loopPt = m_u74 - m_u70;
                    if (m_uD4 >= total) {
                        m_uD4 = ((m_uD4 - loopPt) % (total - loopPt)) + loopPt;
                    }
                    m_fD8 = (m_uD4 != 0) ? ((float)m_uD4 / (float)total) : 0.0f;
                    m_field34 = ((float)(m_uD4 - m_uCC) / (float)m_u68) / rate;
                    m_state = 1;
                }
                m_field34 += *(float*)&m_uB0;
            }
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403c9360
int32_t EffectNodeWaveParam::vfn_16(uint32_t, float a2, void* a3, float a4) {
    int32_t st = m_state;
    if (st <= 0) {
        return st;
    }
    if (st <= 6) {
        IntrusiveList<StreamDecoderSlot>* outList = (IntrusiveList<StreamDecoderSlot>*)a3;
        while (StreamDecoderSlot* item = m_voiceList.PopFront()) {
            outList->PushBack(item);
        }
        m_uD4 = 0;
        if (m_b5b) {
            m_state = 8;
        } else {
            float rem = a2;
            m_u108 = 0;
            m_state = 1;
            float delaySec = *(float*)&m_uC8;
            if (delaySec > 0.0f) {
                uint32_t samples = (uint32_t)((rem / delaySec) * (float)m_uE8);
                m_uEC = samples;
                if (delaySec > rem) {
                    m_u100 = m_uF8;
                    m_field34 = rem;
                    m_uF4 = samples;
                    m_f104 = 0.0f;
                    m_state = 2;
                } else {
                    m_field34 = delaySec;
                    rem -= delaySec;
                    m_uF4 = m_uE8;
                }
            }
            if (m_state == 1) {
                if (rem > 0.0f) {
                    m_u100 = (uint32_t)((float)m_u60 * rem) + m_uF8;
                } else {
                    m_u100 = m_uF8;
                }
                float pitch = a4 + *(float*)&m_uC4;
                float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
                uint32_t total = m_u64 - m_u68;
                if (m_u6c == 0xffffffffu) {
                    if (m_u100 >= total) {
                        m_u100 = total;
                        m_field34 = ((float)(total - m_uF8) / (float)m_u60) / rate;
                        m_f104 = 1.0f;
                        m_state = 8;
                    } else {
                        m_f104 = (m_u100 != 0) ? ((float)m_u100 / (float)total) : 0.0f;
                        m_field34 = ((float)(m_u100 - m_uF8) / (float)m_u60) / rate;
                        m_state = 1;
                    }
                } else {
                    uint32_t loopPt = m_u6c - m_u68;
                    if (m_u100 >= total) {
                        m_u100 = ((m_u100 - loopPt) % (total - loopPt)) + loopPt;
                    }
                    m_f104 = (m_u100 != 0) ? ((float)m_u100 / (float)total) : 0.0f;
                    m_field34 = ((float)(m_u100 - m_uF8) / (float)m_u60) / rate;
                    m_state = 1;
                }
                m_field34 += *(float*)&m_uC8;
            }
        }
        return m_state;
    }
    return st;
}

// FUNCTION: KTSL2 0x1403cf530
int32_t EffectNodeWave::vfn_14(float a1, float a2) {
    float rem = a2;
    if (*(float*)&m_uB0 > 0.0f) {
        m_uC0 = (uint32_t)((rem / *(float*)&m_uB0) * (float)m_uBC);
        if (*(float*)&m_uB0 > rem) {
            *(float*)&m_uC8 = rem;
            m_field34 = rem;
            return m_state;
        }
        *(float*)&m_uC8 = *(float*)&m_uB0;
        rem -= *(float*)&m_uB0;
        m_field34 = *(float*)&m_uB0;
    } else {
        m_field34 = 0.0f;
    }
    if (!(rem > 0.0f)) {
        return m_state;
    }
    bool alive = true;
    float pitch = a1 + m_fAC;
    float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
    float fSr = (float)m_u68;
    m_uD4 = m_uCC + (uint32_t)(fSr * rem * rate);
    uint32_t total = m_u6c - m_u70;
    float durSec;
    if (m_u74 == 0xffffffffu) {
        if (m_uD4 >= total) {
            m_uD4 = total;
            durSec = -((float)(total - m_uCC) / fSr);
            alive = false;
        } else {
            durSec = (float)(m_uD4 - m_uCC) / fSr;
        }
    } else {
        uint32_t loopPt = m_u74 - m_u70;
        if (m_uD4 > total) {
            m_uD4 = ((m_uD4 - loopPt) % (total - loopPt)) + loopPt;
        }
        if (m_uD4 >= m_uCC) {
            durSec = (float)(m_uD4 - m_uCC) / fSr;
        } else {
            durSec = (float)(m_uD4 - m_uCC - loopPt + total) / fSr;
        }
    }
    durSec /= rate;
    m_fD8 = (m_uD4 != 0) ? ((float)m_uD4 / (float)total) : 0.0f;
    *(float*)&m_uD0 = durSec;
    if (durSec < 0.0f) {
        m_field34 = durSec - m_field34;
    } else {
        m_field34 = durSec + m_field34;
    }
    if (!alive) {
        m_state = 8;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403cfa20
int32_t EffectNodeWaveParam::vfn_14(float a1, float a2) {
    float rem = a2;
    float delaySec = *(float*)&m_uC8;
    if (delaySec > 0.0f) {
        uint32_t samples = (uint32_t)((rem / delaySec) * (float)m_uE8);
        m_uEC = samples;
        if (delaySec > rem) {
            m_field34 = rem;
            m_uF4 = samples;
            return m_state;
        }
        m_field34 = delaySec;
        rem -= delaySec;
        m_uF4 = m_uE8;
    } else {
        m_field34 = 0.0f;
    }
    if (!(rem > 0.0f)) {
        return m_state;
    }
    bool alive = true;
    float pitch = a1 + *(float*)&m_uC4;
    float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
    float fSr = (float)m_u60;
    m_u100 = m_uF8 + (uint32_t)(fSr * rem * rate);
    uint32_t total = m_u64 - m_u68;
    float durSec;
    if (m_u6c == 0xffffffffu) {
        if (m_u100 >= total) {
            m_u100 = total;
            durSec = -((float)(total - m_uF8) / fSr);
            alive = false;
        } else {
            durSec = (float)(m_u100 - m_uF8) / fSr;
        }
    } else {
        uint32_t loopPt = m_u6c - m_u68;
        if (m_u100 > total) {
            m_u100 = ((m_u100 - loopPt) % (total - loopPt)) + loopPt;
        }
        if (m_u100 >= m_uF8) {
            durSec = (float)(m_u100 - m_uF8) / fSr;
        } else {
            durSec = (float)(m_u100 - m_uF8 - loopPt + total) / fSr;
        }
    }
    durSec /= rate;
    m_f104 = (m_u100 != 0) ? ((float)m_u100 / (float)total) : 0.0f;
    *(float*)&m_uFC = durSec;
    if (durSec < 0.0f) {
        m_field34 = durSec - m_field34;
    } else {
        m_field34 = durSec + m_field34;
    }
    if (!alive) {
        m_state = 8;
    }
    m_fB4 = rem;
    m_uB0 = 0;
    if (m_state != 8) {
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& pe = m_params[i];
            if (pe.data->type == 2) {
                float curTime = m_fB4;
                if (pe.value08 != curTime) {
                    pe.value08 = curTime;
                    pe.value0c = pe.data->Evaluate(curTime);
                }
                switch (pe.data->subType) {
                case 3:
                case 4:
                case 7:
                case 8:
                    m_b176 = 0;
                    break;
                default:
                    break;
                }
            }
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403d21f0
int32_t EffectNodeWave::vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void*, float a5, bool* outFlag) {
    if (outFlag != NULL) {
        *outFlag = false;
    }
    switch (m_state) {
    case 1:
        m_field34 = *(float*)&m_uD0;
        m_state = (*(float*)&m_uB0 > 0.0f) ? 2 : 3;
        break;
    case 2:
        if (*(float*)&m_uB0 > 0.0f) {
            if (a3 != 0) {
                float rate = (a5 == 0.0f) ? 1.0f : exp2f(a5);
                *(float*)&m_uC8 += ((float)a3 / (float)a1) * rate;
            }
            if (*(float*)&m_uC8 < *(float*)&m_uB0) {
                m_field34 = *(float*)&m_uC8 + *(float*)&m_uD0;
            } else {
                m_field34 = *(float*)&m_uB0 + *(float*)&m_uD0;
                m_state = 3;
            }
        } else {
            m_state = 3;
        }
        break;
    case 5: {
        float pitch = a5 + m_fAC;
        m_uC4 += a3;
        float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
        uint32_t total = m_u6c - m_u70;
        if (m_u74 == 0xffffffffu) {
            if (m_fD8 >= 1.0f) {
                m_field34 = -(((float)(total - m_uCC) / (float)m_u68) / rate);
            } else {
                uint32_t cur = (uint32_t)((float)total * m_fD8);
                if (cur >= m_uCC) {
                    m_field34 = ((float)(cur - m_uCC) / (float)m_u68) / rate;
                } else {
                    m_field34 = 0.0f;
                }
            }
        } else {
            uint32_t cur = (uint32_t)((float)total * m_fD8);
            uint32_t played;
            if (cur >= m_uCC) {
                played = cur - m_uCC;
            } else {
                uint32_t loopPt = m_u74 - m_u70;
                if (cur > loopPt) {
                    played = cur - m_uCC - loopPt + total;
                } else {
                    played = total - m_uCC;
                }
            }
            m_field34 = ((float)played / (float)m_u68) / rate;
        }
        if (m_field34 < 0.0f) {
            m_field34 -= *(float*)&m_uB0;
        } else {
            m_field34 += *(float*)&m_uB0;
        }
        if (m_voiceList.m_count == 0) {
            m_state = 8;
        } else if (outFlag != NULL) {
            *outFlag = true;
        }
        break;
    }
    case 6:
        if (a3 != 0) {
            float pitch = a5 + m_fAC;
            m_uC4 += a3;
            float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
            uint32_t total = m_u6c - m_u70;
            uint32_t adv = (uint32_t)(((float)(m_u68 * a3) * rate) / (float)a1);
            m_uD4 += adv;
            if (m_u74 == 0xffffffffu) {
                if (m_uD4 >= total) {
                    m_uD4 = total;
                    m_fD8 = 1.0f;
                    m_field34 = -(((float)(total - m_uCC) / (float)m_u68) / rate);
                } else {
                    m_fD8 = (float)m_uD4 / (float)total;
                    m_field34 = ((float)(m_uD4 - m_uCC) / (float)m_u68) / rate;
                }
            } else {
                uint32_t loopPt = m_u74 - m_u70;
                if (m_uD4 >= total) {
                    m_uD4 = ((m_uD4 - loopPt) % (total - loopPt)) + loopPt;
                }
                m_fD8 = (float)m_uD4 / (float)total;
                if (m_uD4 >= m_uCC) {
                    m_field34 = ((float)(m_uD4 - m_uCC) / (float)m_u68) / rate;
                } else {
                    m_field34 = ((float)(total + (m_uD4 - m_uCC - loopPt)) / (float)m_u68) / rate;
                }
            }
            m_uDC = a2;
            if (m_field34 < 0.0f) {
                m_field34 -= *(float*)&m_uB0;
                m_state = 8;
                break;
            }
            m_field34 += *(float*)&m_uB0;
        }
        if (outFlag != NULL) {
            *outFlag = false;
        }
        break;
    default:
        break;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403d2b60
int32_t EffectNodeWaveParam::vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void*, float a5, bool* outFlag) {
    if (outFlag != NULL) {
        *outFlag = false;
    }
    switch (m_state) {
    case 1:
        if (m_uF4 < m_uE8) {
            m_state = 2;
            m_field34 = ((float)m_uF4 * *(float*)&m_uC8) / (float)m_uE8 + *(float*)&m_uFC;
        } else {
            m_field34 = *(float*)&m_uFC + *(float*)&m_uC8;
            m_state = 3;
        }
        break;
    case 2:
        m_uF4 += a3;
        if (m_uF4 < m_uE8) {
            m_field34 = ((float)m_uF4 * *(float*)&m_uC8) / (float)m_uE8 + *(float*)&m_uFC;
        } else {
            m_field34 = *(float*)&m_uFC + *(float*)&m_uC8;
            m_state = 3;
        }
        break;
    case 5: {
        if (a3 != 0) {
            m_uF0 += a3;
            if (m_uB0 == 0) {
                m_uB0 = (uint32_t)((float)a1 * m_fB4);
            }
            if (~m_uB0 > a3) {
                m_uB0 += a3;
            } else {
                m_uB0 = 0xffffffffu;
            }
            m_fB4 = (float)m_uB0 / (float)a1;
        }
        float pitch = a5 + *(float*)&m_uC4;
        float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
        uint32_t total = m_u64 - m_u68;
        if (m_u6c == 0xffffffffu) {
            if (m_f104 >= 1.0f) {
                m_field34 = -(((float)(total - m_uF8) / (float)m_u60) / rate);
            } else {
                uint32_t cur = (uint32_t)((float)total * m_f104);
                if (cur >= m_uF8) {
                    m_field34 = ((float)(cur - m_uF8) / (float)m_u60) / rate;
                } else {
                    m_field34 = 0.0f;
                }
            }
        } else {
            uint32_t cur = (uint32_t)((float)total * m_f104);
            uint32_t played;
            if (cur >= m_uF8) {
                played = cur - m_uF8;
            } else {
                uint32_t loopPt = m_u6c - m_u68;
                if (cur > loopPt) {
                    played = cur - m_uF8 - loopPt + total;
                } else {
                    played = total - m_uF8;
                }
            }
            m_field34 = ((float)played / (float)m_u60) / rate;
        }
        if (m_field34 < 0.0f) {
            m_field34 -= *(float*)&m_uC8;
        } else {
            m_field34 += *(float*)&m_uC8;
        }
        if (m_voiceList.m_count == 0) {
            m_state = 8;
        } else if (outFlag != NULL) {
            *outFlag = true;
        }
        break;
    }
    case 6:
        if (a3 != 0) {
            m_uF0 += a3;
            if (m_uB0 == 0) {
                m_uB0 = (uint32_t)(m_fB4 * (float)a1);
            }
            if (~m_uB0 > a3) {
                m_uB0 += a3;
            } else {
                m_uB0 = 0xffffffffu;
            }
            m_fB4 = (float)m_uB0 / (float)a1;
            float pitch = a5 + *(float*)&m_uC4;
            float rate = (pitch == 0.0f) ? 1.0f : exp2f(pitch);
            uint32_t total = m_u64 - m_u68;
            uint32_t adv = (uint32_t)(((float)(m_u60 * a3) * rate) / (float)a1);
            m_u100 += adv;
            if (m_u6c == 0xffffffffu) {
                if (m_u100 >= total) {
                    m_u100 = total;
                    m_f104 = 1.0f;
                    m_field34 = -(((float)(total - m_uF8) / (float)m_u60) / rate);
                } else {
                    m_f104 = (float)m_u100 / (float)total;
                    m_field34 = ((float)(m_u100 - m_uF8) / (float)m_u60) / rate;
                }
            } else {
                uint32_t loopPt = m_u6c - m_u68;
                if (m_u100 >= total) {
                    m_u100 = ((m_u100 - loopPt) % (total - loopPt)) + loopPt;
                }
                m_f104 = (float)m_u100 / (float)total;
                if (m_u100 >= m_uF8) {
                    m_field34 = ((float)(m_u100 - m_uF8) / (float)m_u60) / rate;
                } else {
                    m_field34 = ((float)(total + (m_u100 - m_uF8 - loopPt)) / (float)m_u60) / rate;
                }
            }
            m_u108 = a2;
            if (m_field34 < 0.0f) {
                m_field34 -= *(float*)&m_uC8;
                m_state = 8;
                break;
            }
            m_field34 += *(float*)&m_uC8;
        }
        if (outFlag != NULL) {
            *outFlag = false;
        }
        break;
    default:
        break;
    }
    if (a3 != 0 && m_state != 8) {
        for (uint32_t i = 0; i < m_paramCount; ++i) {
            ParamEntry& pe = m_params[i];
            if (pe.data->type == 2) {
                float curTime = m_fB4;
                if (pe.value08 != curTime) {
                    pe.value08 = curTime;
                    pe.value0c = pe.data->Evaluate(curTime);
                }
                switch (pe.data->subType) {
                case 3:
                case 4:
                case 7:
                case 8:
                    m_b176 = 0;
                    break;
                default:
                    break;
                }
            }
        }
    }
    return m_state;
}

extern int32_t FindNthSetBit8(uint32_t mask, uint32_t n);

static __forceinline uint32_t EffMapBusMode(uint8_t m) {
    switch (m) {
    case 0: return 0;
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    default: return 0;
    }
}

static inline uint8_t EffMapBusChCount(uint8_t c) {
    switch (c) {
    case 1: return 1;
    case 2: return 2;
    case 6: return 6;
    case 8: return 8;
    default: return 0;
    }
}

static const float s_effInvSqrtN[3] = {
    0.7071067690849304f,
    0.5773502588272095f,
    0.5f,
};

// FUNCTION: KTSL2 0x1403b6380
int32_t EffectNodeWave::vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5) {
    if (m_state != 0) {
        return -4;
    }
    int32_t err = ParseWaveInfo(m_refA->m_data, &m_u64);
    if (err != 0) {
        return err;
    }
    RefCountedAsset* ovrList = (RefCountedAsset*)a3;
    RefCountedAsset* ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x77da1d12u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fA8)) {
        m_fA8 = *(const float*)((const uint8_t*)m_data + 0x1c);
    }
    const uint8_t* f38 = (const uint8_t*)m_f38;
    *(float*)&m_uB4 = *(const float*)(f38 + 0x80);
    *(float*)&m_uB8 = (*(const float*)(f38 + 0x7c) > 0.0f) ? 0.0f : 1.0f;
    float startSec = *(const float*)(f38 + 0x68);
    if (startSec > 0.0f) {
        m_uCC = (uint32_t)((float)m_u68 * startSec);
    }
    uint32_t total = m_u6c - m_u70;
    float* outDur = (float*)a5;
    if (m_u74 == 0xffffffffu) {
        if (total > m_uCC) {
            *outDur = (float)(total - m_uCC) / (float)m_u68;
        } else {
            *outDur = 0.0f;
        }
    } else {
        uint32_t loopPt = m_u74 - m_u70;
        uint32_t rem;
        if (m_uCC <= loopPt) {
            rem = total - m_uCC;
        } else {
            if (m_uCC >= total) {
                m_uCC = ((m_uCC - loopPt) % (total - loopPt)) + loopPt;
            }
            rem = total - loopPt;
        }
        *outDur = (float)rem / (float)m_u68;
    }
    m_uD4 = m_uCC;
    m_fD8 = (m_uCC != 0) ? ((float)m_uCC / (float)total) : 0.0f;

    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x78e110cdu);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fAC)) {
        if (*(const uint32_t*)m_data == 0x2256bb78u) {
            m_fAC = *(const float*)((const uint8_t*)m_data + 0x24);
        } else {
            m_fAC = 0.0f;
        }
    }
    float pitch = a4 + m_fAC;
    if (pitch != 0.0f) {
        *outDur /= exp2f(pitch);
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x778f05a0u);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uB0)) {
        *(float*)&m_uB0 = *(const float*)((const uint8_t*)m_data + 0x20);
    }
    float delay = *(float*)&m_uB0;
    if (delay > 0.0f) {
        m_uBC = (uint32_t)((float)a1 * delay);
        *outDur += delay;
    } else {
        m_uBC = 0;
        *(float*)&m_uB0 = 0.0f;
    }
    m_uE0 = 0;
    m_uE4 = 0;
    m_uE8 = 0;
    *(float*)&m_uC8 = 0.0f;
    m_field34 = 0.0f;
    m_b62 = false;
    if (*outDur <= 0.0f) {
        m_state = 8;
        return 0;
    }
    m_state = 1;
    return 0;
}

// FUNCTION: KTSL2 0x1403b7250
int32_t EffectNodeWaveParam::vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5) {
    if (m_state != 0) {
        return -4;
    }
    int32_t err = ParseWaveInfo(m_refA->m_data, &m_u5c);
    if (err != 0) {
        return err;
    }
    RefCountedAsset* ovrList = (RefCountedAsset*)a3;
    uint32_t magic = *(const uint32_t*)m_data;
    if (magic == 0x9cd55e74u || magic == 0x7e673c53u) {
        RefCountedAsset* ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4372f8d5u);
        if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uB8)) {
            if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x100u) != 0) {
                *(float*)&m_uB8 = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x44), a2);
            } else {
                *(float*)&m_uB8 = *(const float*)((const uint8_t*)m_data + 0x44);
            }
        }
        if (*(float*)&m_uB8 < 0.0f) {
            *(float*)&m_uB8 = 0.0f;
        }
        if (*(float*)&m_uB8 > 0.0f) {
            m_uF8 = (uint32_t)((float)m_u60 * *(float*)&m_uB8);
        }
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xaf0f7b91u);
        if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uDC)) {
            *(float*)&m_uDC = *(const float*)((const uint8_t*)m_data + 0x40);
        }
    } else {
        RefCountedAsset* ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4372f8d5u);
        if (ovr != NULL && ovr->EvalOverride(a2, (float*)&m_uB8)) {
            if (*(float*)&m_uB8 < 0.0f) {
                *(float*)&m_uB8 = 0.0f;
            }
            if (*(float*)&m_uB8 > 0.0f) {
                m_uF8 = (uint32_t)((float)m_u60 * *(float*)&m_uB8);
            }
        } else {
            *(float*)&m_uB8 = 0.0f;
        }
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xaf0f7b91u);
        if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uDC)) {
            *(float*)&m_uDC = 0.0f;
        }
    }

    if (*(const uint32_t*)m_data == 0x7e673c53u) {
        if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x10000u) != 0) {
            RefCountedAsset* ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x29764d58u);
            if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uE0)) {
                if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x20000u) != 0) {
                    *(float*)&m_uE0 = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x48), a2);
                } else {
                    *(float*)&m_uE0 = *(const float*)((const uint8_t*)m_data + 0x48);
                }
            }
            if (*(float*)&m_uE0 < -2.0f) *(float*)&m_uE0 = -2.0f;
            else if (*(float*)&m_uE0 > 2.0f) *(float*)&m_uE0 = 2.0f;

            ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x68e5939du);
            if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uE4)) {
                if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x40000u) != 0) {
                    *(float*)&m_uE4 = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x4c), a2);
                } else {
                    *(float*)&m_uE4 = *(const float*)((const uint8_t*)m_data + 0x4c);
                }
            }
            if (*(float*)&m_uE4 < -2.0f) *(float*)&m_uE4 = -2.0f;
            else if (*(float*)&m_uE4 > 2.0f) *(float*)&m_uE4 = 2.0f;
        } else {
            RefCountedAsset* ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x743b829au);
            if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uE0)) {
                if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x20000u) != 0) {
                    *(float*)&m_uE0 = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x48), a2);
                } else {
                    *(float*)&m_uE0 = *(const float*)((const uint8_t*)m_data + 0x48);
                }
            }
            if (*(float*)&m_uE0 > 6.2831854820251465f) *(float*)&m_uE0 = 6.2831854820251465f;
            else if (*(float*)&m_uE0 < -6.2831854820251465f) *(float*)&m_uE0 = -6.2831854820251465f;

            ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x9b0638b2u);
            if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uE4)) {
                if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x40000u) != 0) {
                    *(float*)&m_uE4 = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x4c), a2);
                } else {
                    *(float*)&m_uE4 = *(const float*)((const uint8_t*)m_data + 0x4c);
                }
            }
            if (*(float*)&m_uE4 < -1.0f) *(float*)&m_uE4 = -1.0f;
            else if (*(float*)&m_uE4 > 1.0f) *(float*)&m_uE4 = 1.0f;
        }
    } else {
        m_uE0 = 0;
        m_uE4 = 0;
    }

    uint32_t total = m_u64 - m_u68;
    float* outDur = (float*)a5;
    if (m_u6c == 0xffffffffu) {
        if (total > m_uF8) {
            *outDur = (float)(total - m_uF8) / (float)m_u60;
        } else {
            *outDur = 0.0f;
        }
    } else {
        uint32_t loopPt = m_u6c - m_u68;
        uint32_t rem;
        if (m_uF8 <= loopPt) {
            rem = total - m_uF8;
        } else {
            if (m_uF8 >= total) {
                m_uF8 = ((m_uF8 - loopPt) % (total - loopPt)) + loopPt;
            }
            rem = total - loopPt;
        }
        *outDur = (float)rem / (float)m_u60;
    }
    m_u100 = m_uF8;
    m_f104 = (m_uF8 != 0) ? ((float)m_uF8 / (float)total) : 0.0f;

    RefCountedAsset* ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x77da1d12u);
    if (ovr == NULL || !ovr->EvalOverride(a2, &m_fBC)) {
        if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x02u) != 0) {
            m_fBC = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x1c), a2);
        } else {
            m_fBC = *(const float*)((const uint8_t*)m_data + 0x1c);
        }
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xfed46f3bu);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uC0)) {
        if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x04u) != 0) {
            *(float*)&m_uC0 = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x20), a2);
        } else {
            *(float*)&m_uC0 = *(const float*)((const uint8_t*)m_data + 0x20);
        }
    }
    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x78e110cdu);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uC4)) {
        if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x08u) != 0) {
            *(float*)&m_uC4 = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x24), a2);
        } else {
            *(float*)&m_uC4 = *(const float*)((const uint8_t*)m_data + 0x24);
        }
    }
    float pitch = a4 + *(float*)&m_uC4;
    if (pitch != 0.0f) {
        *outDur /= exp2f(pitch);
    }
    if (m_fCC < 0.0f) {
        ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x722bd8d5u);
        if (ovr == NULL || !ovr->EvalOverride(a2, &m_fCC)) {
            if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x20u) != 0) {
                m_fCC = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x2c), a2);
            } else {
                m_fCC = *(const float*)((const uint8_t*)m_data + 0x2c);
            }
        }
        if (m_fCC < 0.0f) {
            m_fCC = 0.0f;
        }
    }
    *(float*)&m_uD4 = (m_fCC > 0.0f) ? 0.0f : 1.0f;

    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xb195762cu);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uD0)) {
        if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x40u) != 0) {
            *(float*)&m_uD0 = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x30), a2);
        } else {
            *(float*)&m_uD0 = *(const float*)((const uint8_t*)m_data + 0x30);
        }
    }
    if (*(float*)&m_uD0 < 0.0f) {
        *(float*)&m_uD0 = 0.0f;
    }

    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0x4d07a3f0u);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uC8)) {
        if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x10u) != 0) {
            *(float*)&m_uC8 = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x28), a2);
        } else {
            *(float*)&m_uC8 = *(const float*)((const uint8_t*)m_data + 0x28);
        }
    }
    float delay = *(float*)&m_uC8;
    if (delay > 0.0f) {
        m_uE8 = (uint32_t)((float)a1 * delay);
        *outDur += delay;
    } else {
        m_uE8 = 0;
    }

    ovr = EffFindNodeOverride(ovrList, *(const uint32_t*)((const uint8_t*)m_data + 0x08), 0xce9fba6au);
    if (ovr == NULL || !ovr->EvalOverride(a2, (float*)&m_uD8)) {
        if ((*(const uint32_t*)((const uint8_t*)m_data + 0x0c) & 0x80u) != 0) {
            *(float*)&m_uD8 = EvalRandomRange((const uint8_t*)m_data + *(const uint32_t*)((const uint8_t*)m_data + 0x34), a2);
        } else {
            *(float*)&m_uD8 = *(const float*)((const uint8_t*)m_data + 0x34);
        }
    }
    if (*(float*)&m_uD8 < 0.0f) *(float*)&m_uD8 = 0.0f;
    else if (*(float*)&m_uD8 > 1.0f) *(float*)&m_uD8 = 1.0f;

    m_u10c = 0;
    m_u110 = 0;
    m_u114 = 0;
    m_b5a = false;
    if (*outDur <= 0.0f) {
        m_state = 8;
        return 0;
    }
    m_state = 1;
    return 0;
}

struct EffEnvPoint {
    float x;
    float y;
};

struct EffEnvTable {
    uint32_t count;
    EffEnvPoint pts[1];
};

// FUNCTION: KTSL2 0x1403b8f30
int32_t EffectNodeWave::vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (m_state < 3 || m_state > 5) {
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
    float vol = m_fA8 * a3 * catGain;
    float dryVol = a4 * catGain;
    if (out1 != NULL && out2 != NULL) {
        const uint8_t* sub = assetBase + *(const uint32_t*)(assetBase + *(const uint32_t*)(assetBase + 0x14));
        uint32_t magic = *(const uint32_t*)sub;
        if (magic == 0x6cfcf4a0u || magic == 0x7c002264u || magic == 0x9f5292dfu) {
            const EffEnvTable* envTbl = (const EffEnvTable*)(sub + *(const uint32_t*)(sub + 0x48));
            float baseEnv = *(const float*)(sub + 0x40);
            if (envTbl != NULL) {
                if (envTbl->count > 0) {
                    float curPos = m_fD8;
                    if (m_state == 5) {
                        curPos = m_voiceList.m_head->m_f48;
                    }
                    EffEnvPoint prev;
                    prev.x = 0.0f;
                    prev.y = 0.0f;
                    *out2 = 0.0f;
                    for (uint32_t i = 0; i < envTbl->count; ++i) {
                        if (envTbl->pts[i].x > prev.x && envTbl->pts[i].x >= curPos) {
                            *out2 = prev.y + ((envTbl->pts[i].y - prev.y) * (curPos - prev.x)) / (envTbl->pts[i].x - prev.x);
                            break;
                        }
                        *out2 = envTbl->pts[i].y;
                        prev = envTbl->pts[i];
                    }
                    *out1 = baseEnv * m_fA8 * *(const float*)((const uint8_t*)m_f38 + 0x6c);
                    *out2 *= m_fA8 * *(const float*)((const uint8_t*)m_f38 + 0x6c);
                } else {
                    float v = baseEnv * m_fA8 * *(const float*)((const uint8_t*)m_f38 + 0x6c);
                    *out2 = v;
                    *out1 = v;
                }
                *out1 *= *(float*)&m_uB8;
                *out2 *= *(float*)&m_uB8;
            } else {
                *out2 = 0.0f;
                *out1 = 0.0f;
            }
        } else {
            *out2 = 0.0f;
            *out1 = 0.0f;
        }
    }
    VoiceTrackSlotEffA* slot = &m_tracks[a1];
    if (slot->f00 != vol) {
        slot->f00 = vol;
        m_uE0 |= 1;
        m_b62 = false;
    }
    if (slot->f04 != dryVol) {
        slot->f04 = dryVol;
        m_uE0 |= 1;
    }
    const EffEnvCtx* ctx = (const EffEnvCtx*)a6;
    float env0 = 1.0f;
    float env1 = 1.0f;
    if (ctx->env != NULL && ctx->f20 > 0.0f) {
        ctx->env->GetEnd(ctx->f08, ctx->f10, ctx->u14, ctx->f18, ctx->f1c, ctx->f20, &env0, &env1);
    }
    env0 *= dryVol;
    env1 *= dryVol;
    if (slot->f08 != env0) {
        slot->f08 = env0;
        m_uE0 |= 1;
    }
    if (slot->f0c != env1) {
        slot->f0c = env1;
        m_uE0 |= 1;
    }
    const float* tg = (const float*)a5;
    for (uint32_t i = 0; i < 8; ++i) {
        if (m_trackGains[i] != tg[i]) {
            m_trackGains[i] = tg[i];
            m_uE0 |= (0x100u << i);
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403b9670
int32_t EffectNodeWaveParam::vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    switch (m_state) {
    case 3:
    case 4:
    case 5:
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
    float vol = a3 * m_fBC;
    float dryVol = a4 * *(float*)&m_uC0;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& pe = m_params[i];
        if (pe.data->type == 1 && pe.value08 != 0.0f) {
            pe.value08 = 0.0f;
            pe.value0c = pe.data->Evaluate(0.0f);
        }
        switch (pe.data->subType) {
        case 0:
            vol *= pe.value0c;
            break;
        case 1:
            dryVol *= pe.value0c;
            break;
        default:
            break;
        }
    }
    float catGain = *(const float*)((const uint8_t*)a2 + 0x50);
    vol *= catGain;
    dryVol *= catGain;
    if (out1 != NULL && out2 != NULL) {
        const uint8_t* sub = assetBase + *(const uint32_t*)(assetBase + *(const uint32_t*)(assetBase + 0x14));
        uint32_t magic = *(const uint32_t*)sub;
        if (magic == 0x6cfcf4a0u || magic == 0x7c002264u || magic == 0x9f5292dfu) {
            const EffEnvTable* envTbl = (const EffEnvTable*)(sub + *(const uint32_t*)(sub + 0x48));
            float baseEnv = *(const float*)(sub + 0x40);
            if (envTbl != NULL) {
                if (envTbl->count > 0) {
                    float curPos = m_f104;
                    if (m_state == 5) {
                        curPos = m_voiceList.m_head->m_f48;
                    }
                    EffEnvPoint prev;
                    prev.x = 0.0f;
                    prev.y = 0.0f;
                    *out2 = 0.0f;
                    for (uint32_t i = 0; i < envTbl->count; ++i) {
                        if (envTbl->pts[i].x > prev.x && envTbl->pts[i].x >= curPos) {
                            *out2 = prev.y + ((envTbl->pts[i].y - prev.y) * (curPos - prev.x)) / (envTbl->pts[i].x - prev.x);
                            break;
                        }
                        *out2 = envTbl->pts[i].y;
                        prev = envTbl->pts[i];
                    }
                    *out1 = baseEnv * m_fBC;
                    *out2 *= m_fBC;
                } else {
                    float v = baseEnv * m_fBC;
                    *out2 = v;
                    *out1 = v;
                }
                *out1 *= *(float*)&m_uD4;
                *out2 *= *(float*)&m_uD4;
            } else {
                *out2 = 0.0f;
                *out1 = 0.0f;
            }
        } else {
            *out2 = 0.0f;
            *out1 = 0.0f;
        }
    }
    VoiceTrackSlotEffB* slot = &m_tracks[a1];
    if (slot->f00 != vol) {
        slot->f00 = vol;
        m_u10c |= 1;
        m_b5a = false;
    }
    if (slot->f04 != dryVol) {
        slot->f04 = dryVol;
        m_u10c |= 1;
    }
    const EffEnvCtx* ctx = (const EffEnvCtx*)a6;
    float env0 = 1.0f;
    float env1 = 1.0f;
    if (ctx->env != NULL && ctx->f20 > 0.0f) {
        ctx->env->GetEnd(ctx->f08, ctx->f10, ctx->u14, ctx->f18, ctx->f1c, ctx->f20, &env0, &env1);
    }
    env0 *= dryVol;
    env1 *= dryVol;
    if (slot->f08 != env0) {
        slot->f08 = env0;
        m_u10c |= 1;
    }
    if (slot->f0c != env1) {
        slot->f0c = env1;
        m_u10c |= 1;
    }
    const float* tg = (const float*)a5;
    for (uint32_t i = 0; i < 8; ++i) {
        if (m_trackGains[i] != tg[i]) {
            m_trackGains[i] = tg[i];
            m_u10c |= (0x100u << i);
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403ba4b0
int32_t EffectNodeWave::vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    switch (m_state) {
    case 3:
    case 4:
    case 5:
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
    const EffEnvCtx* ctx = (const EffEnvCtx*)a6;
    float atten = (ctx->env != NULL) ? ctx->env->Eval(ctx->f08, ctx->f0c, ctx->u14, ctx->f18, ctx->f1c) : 1.0f;
    float vol = m_fA8 * a3 * atten;
    float catGain = *(const float*)((const uint8_t*)a2 + 0x50);
    vol *= catGain;
    float dryVol = a4 * catGain;
    if (out1 != NULL && out2 != NULL) {
        const uint8_t* sub = assetBase + *(const uint32_t*)(assetBase + *(const uint32_t*)(assetBase + 0x14));
        uint32_t magic = *(const uint32_t*)sub;
        if (magic == 0x6cfcf4a0u || magic == 0x7c002264u || magic == 0x9f5292dfu) {
            const EffEnvTable* envTbl = (const EffEnvTable*)(sub + *(const uint32_t*)(sub + 0x48));
            float baseEnv = *(const float*)(sub + 0x40);
            if (envTbl != NULL) {
                if (envTbl->count > 0) {
                    float curPos = m_fD8;
                    if (m_state == 5) {
                        curPos = m_voiceList.m_head->m_f48;
                    }
                    EffEnvPoint prev;
                    prev.x = 0.0f;
                    prev.y = 0.0f;
                    *out2 = 0.0f;
                    for (uint32_t i = 0; i < envTbl->count; ++i) {
                        if (envTbl->pts[i].x > prev.x && envTbl->pts[i].x >= curPos) {
                            *out2 = prev.y + ((envTbl->pts[i].y - prev.y) * (curPos - prev.x)) / (envTbl->pts[i].x - prev.x);
                            break;
                        }
                        *out2 = envTbl->pts[i].y;
                        prev = envTbl->pts[i];
                    }
                    *out1 = baseEnv * m_fA8 * *(const float*)((const uint8_t*)m_f38 + 0x6c);
                    *out2 *= m_fA8 * *(const float*)((const uint8_t*)m_f38 + 0x6c);
                } else {
                    float v = baseEnv * m_fA8 * *(const float*)((const uint8_t*)m_f38 + 0x6c);
                    *out2 = v;
                    *out1 = v;
                }
                *out1 *= *(float*)&m_uB8;
                *out2 *= *(float*)&m_uB8;
            } else {
                *out2 = 0.0f;
                *out1 = 0.0f;
            }
        } else {
            *out2 = 0.0f;
            *out1 = 0.0f;
        }
    }
    VoiceTrackSlotEffA* slot = &m_tracks[a1];
    if (slot->f00 != vol) {
        slot->f00 = vol;
        m_uE0 |= 1;
        m_b62 = false;
    }
    if (slot->f04 != dryVol) {
        slot->f04 = dryVol;
        m_uE0 |= 1;
    }
    float env0 = 1.0f;
    float env1 = 1.0f;
    if (ctx->env != NULL && ctx->f20 > 0.0f) {
        ctx->env->GetEnd(ctx->f08, ctx->f10, ctx->u14, ctx->f18, ctx->f1c, ctx->f20, &env0, &env1);
    }
    env0 *= dryVol;
    env1 *= dryVol;
    if (slot->f08 != env0) {
        slot->f08 = env0;
        m_uE0 |= 1;
    }
    if (slot->f0c != env1) {
        slot->f0c = env1;
        m_uE0 |= 1;
    }
    const float* tg = (const float*)a5;
    for (uint32_t i = 0; i < 8; ++i) {
        if (m_trackGains[i] != tg[i]) {
            m_trackGains[i] = tg[i];
            m_uE0 |= (0x100u << i);
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403bac60
int32_t EffectNodeWaveParam::vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    switch (m_state) {
    case 3:
    case 4:
    case 5:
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
    const EffEnvCtx* ctx = (const EffEnvCtx*)a6;
    float atten = 1.0f;
    if (ctx->env != NULL) {
        atten = ctx->env->Eval(ctx->f08, ctx->f0c, ctx->u14, ctx->f18, ctx->f1c);
    }
    float vol = a3 * m_fBC * atten;
    float dryVol = a4 * *(float*)&m_uC0;
    for (uint32_t i = 0; i < m_paramCount; ++i) {
        ParamEntry& pe = m_params[i];
        if (pe.data->type == 1 && pe.value08 != 0.0f) {
            pe.value08 = 0.0f;
            pe.value0c = pe.data->Evaluate(0.0f);
        }
        switch (pe.data->subType) {
        case 0:
            vol *= pe.value0c;
            break;
        case 1:
            dryVol *= pe.value0c;
            break;
        default:
            break;
        }
    }
    float catGain = *(const float*)((const uint8_t*)a2 + 0x50);
    vol *= catGain;
    dryVol *= catGain;
    if (out1 != NULL && out2 != NULL) {
        const uint8_t* sub = assetBase + *(const uint32_t*)(assetBase + *(const uint32_t*)(assetBase + 0x14));
        uint32_t magic = *(const uint32_t*)sub;
        if (magic == 0x6cfcf4a0u || magic == 0x7c002264u || magic == 0x9f5292dfu) {
            const EffEnvTable* envTbl = (const EffEnvTable*)(sub + *(const uint32_t*)(sub + 0x48));
            float baseEnv = *(const float*)(sub + 0x40);
            if (envTbl != NULL) {
                if (envTbl->count > 0) {
                    float curPos = m_f104;
                    if (m_state == 5) {
                        curPos = m_voiceList.m_head->m_f48;
                    }
                    EffEnvPoint prev;
                    prev.x = 0.0f;
                    prev.y = 0.0f;
                    *out2 = 0.0f;
                    for (uint32_t i = 0; i < envTbl->count; ++i) {
                        if (envTbl->pts[i].x > prev.x && envTbl->pts[i].x >= curPos) {
                            *out2 = prev.y + ((envTbl->pts[i].y - prev.y) * (curPos - prev.x)) / (envTbl->pts[i].x - prev.x);
                            break;
                        }
                        *out2 = envTbl->pts[i].y;
                        prev = envTbl->pts[i];
                    }
                    *out1 = baseEnv * m_fBC;
                    *out2 *= m_fBC;
                } else {
                    float v = baseEnv * m_fBC;
                    *out2 = v;
                    *out1 = v;
                }
                *out1 *= *(float*)&m_uD4;
                *out2 *= *(float*)&m_uD4;
            } else {
                *out2 = 0.0f;
                *out1 = 0.0f;
            }
        } else {
            *out2 = 0.0f;
            *out1 = 0.0f;
        }
    }
    VoiceTrackSlotEffB* slot = &m_tracks[a1];
    if (slot->f00 != vol) {
        slot->f00 = vol;
        m_u10c |= 1;
        m_b5a = false;
    }
    if (slot->f04 != dryVol) {
        slot->f04 = dryVol;
        m_u10c |= 1;
    }
    float env0 = 1.0f;
    float env1 = 1.0f;
    if (ctx->env != NULL && ctx->f20 > 0.0f) {
        ctx->env->GetEnd(ctx->f08, ctx->f10, ctx->u14, ctx->f18, ctx->f1c, ctx->f20, &env0, &env1);
    }
    env0 *= dryVol;
    env1 *= dryVol;
    if (slot->f08 != env0) {
        slot->f08 = env0;
        m_u10c |= 1;
    }
    if (slot->f0c != env1) {
        slot->f0c = env1;
        m_u10c |= 1;
    }
    const float* tg = (const float*)a5;
    for (uint32_t i = 0; i < 8; ++i) {
        if (m_trackGains[i] != tg[i]) {
            m_trackGains[i] = tg[i];
            m_u10c |= (0x100u << i);
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403bba80
int32_t EffectNodeWave::vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (!a8) {
        if ((m_b14e & (1u << a1)) != 0) {
            return 0;
        }
    } else {
        m_b14e &= (uint8_t)~(1u << a1);
    }
    VoiceTrackSlotEffA* slot = &m_tracks[a1];
    uint8_t outCount = 0;
    switch (m_state) {
    case 4:
    case 5:
        break;
    default:
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_uE0 |= 1;
        }
        return 0;
    }
    if (slot->f00 <= 0.0f && slot->b19 > 0) {
        return 0;
    }
    if (m_refA == NULL || *(const uint32_t*)(m_refA->m_data + 0x10) <= 0) {
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_uE0 |= 1;
        }
        return -4;
    }
    const uint8_t* ab = m_refA->m_data;
    const uint8_t* hdr = ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
    if (hdr == NULL) {
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_uE0 |= 1;
        }
        return -4;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            if (slot->b19 != 0) {
                slot->b19 = 0;
                m_uE0 |= 1;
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
            if (*(const uint32_t*)hdr == 0x8d47ea3du) {
                chMask = hdr[0x28];
            } else {
                const uint8_t* vhdr = (const uint8_t*)ValidateStreamHeader((void*)hdr);
                chMask = (vhdr != NULL) ? vhdr[0x28] : 0;
            }
        }
    }
    const float* busGains = (const float*)(catData + *(const uint32_t*)(catData + 0x14));
    const uint8_t* busModes = catData + *(const uint32_t*)(catData + 0x18);
    const uint8_t* busIds = *(const uint8_t* const*)((const uint8_t*)a2 + 0x60);
    const uint8_t* busChs = *(const uint8_t* const*)((const uint8_t*)a2 + 0x68);
    int32_t envMode = directOnly ? 0 : (int32_t)EffectNodeLayer::GetEnvMode((const Node1Data*)m_data);
    float f20 = (chMask != 0) ? 1.0f : 0.0f;
    float f24 = 0.0f;
    if (chMask != 0 && envMode == 0) {
        for (uint32_t i = 0; i < busCount; ++i) {
            uint8_t busId = busIds[i];
            uint32_t mode = EffMapBusMode(busModes[i]);
            float g = busGains[i];
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19 || dst->busIdx != busId || dst->gain08 != g || dst->chCount != ch || dst->f04 != mode) {
                dst->f04 = mode;
                dst->gain08 = g;
                dst->busIdx = busId;
                dst->chCount = ch;
                float ones[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
                for (uint32_t k = 0; k < dst->chCount; ++k) {
                    dst->weights[k] = ones[k];
                }
                if ((chMask & 8) == 0) {
                    dst->weights[3] = *(const float*)((const uint8_t*)m_f38 + 0x88);
                }
                m_uE0 |= 1;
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
            uint32_t mask60 = *(const uint32_t*)((const uint8_t*)m_f38 + 0x60);
            bool is71 = (a6 < 8) || (mask60 != 0 && (mask60 & 0xc0) == 0);
            ((const SpeakerAngleTable*)a3)->CalcPanCoords(a4, a5, &x, &y, is71);
        }
        if (chMask != 0 && envMode == 2 && radius > 0.5f) {
            if (radius >= 1.0f) {
                f20 = 0.0f;
                f24 = 1.0f;
            } else {
                float c = cosf((radius - 0.5f) * 3.1415927410125732f);
                f20 = c;
                f24 = 1.0f - c;
            }
        }
        float spread = *(const float*)((const uint8_t*)m_f38 + 0x84);
        bool hasLfe = (chMask & 8) != 0;
        for (uint32_t i = 0; i < busCount; ++i) {
            TrackSub4C tmp;
            tmp.busIdx = busIds[i];
            tmp.f04 = EffMapBusMode(busModes[i]);
            tmp.gain08 = busGains[i];
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            tmp.chCount = ch;
            float lfeVal = *(const float*)((const uint8_t*)a2 + 0x58);
            if (ch == 8) {
                uint32_t mask60 = *(const uint32_t*)((const uint8_t*)m_f38 + 0x60);
                bool is71 = (a6 < 8) || (mask60 != 0 && (mask60 & 0xc0) == 0);
                if (is71) {
                    Pan8ChAlt(tmp.weights, x, y, spread, lfeVal);
                    if (f24 > 0.0f) {
                        Pan8ChAltSpread(&tmp.weights[8], x / radius, y / radius, spread);
                    }
                } else {
                    Pan8Ch(tmp.weights, x, y, spread, lfeVal);
                    if (f24 > 0.0f) {
                        Pan8ChSpread(&tmp.weights[8], x / radius, y / radius, spread);
                    }
                }
                if (hasLfe) {
                    tmp.weights[3] = (lfeVal < 1.0f) ? (1.0f - lfeVal) : 0.0f;
                } else {
                    float lv = (lfeVal < 1.0f) ? ((1.0f - lfeVal) * *(const float*)((const uint8_t*)m_f38 + 0x88)) : 0.0f;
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
            } else if (ch == 6) {
                Pan6Ch(tmp.weights, x, y, spread, lfeVal);
                if (f24 > 0.0f) {
                    Pan6ChSpread(&tmp.weights[8], x / radius, y / radius, spread);
                }
                if (hasLfe) {
                    tmp.weights[3] = (lfeVal < 1.0f) ? (1.0f - lfeVal) : 0.0f;
                } else {
                    float lv = (lfeVal < 1.0f) ? ((1.0f - lfeVal) * *(const float*)((const uint8_t*)m_f38 + 0x88)) : 0.0f;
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
            } else if (ch == 2) {
                Pan2Ch(tmp.weights, x, lfeVal);
                if (f24 > 0.0f) {
                    Pan2ChSpread(&tmp.weights[8], x / radius);
                }
            } else {
                if (envMode > 0) {
                    if (*(const float*)((const uint8_t*)m_f38 + 0x84) > 0.0f) {
                        tmp.weights[2] = 1.0f;
                    } else {
                        tmp.weights[0] = 0.7071067690849304f;
                        tmp.weights[1] = 0.7071067690849304f;
                    }
                } else {
                    tmp.weights[0] = 1.0f;
                }
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19) {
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
                m_uE0 |= 1;
            } else {
                if (dst->busIdx != tmp.busIdx || dst->gain08 != tmp.gain08 || dst->chCount != tmp.chCount || dst->f04 != tmp.f04) {
                    dst->busIdx = tmp.busIdx;
                    dst->f04 = tmp.f04;
                    dst->gain08 = tmp.gain08;
                    dst->chCount = tmp.chCount;
                    m_uE0 |= 1;
                }
                if (envMode > 0) {
                    if (memcmp(dst->weights, tmp.weights, sizeof(tmp.weights)) != 0) {
                        for (uint32_t k = 0; k < 16; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_uE0 |= 1;
                    }
                } else {
                    if (memcmp(dst->weights, tmp.weights, (size_t)dst->chCount * 4) != 0) {
                        for (uint32_t k = 0; k < dst->chCount; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_uE0 |= 1;
                    }
                }
            }
            ++outCount;
        }
    }
    if (slot->b19 != outCount) {
        slot->b19 = outCount;
        m_uE0 |= 1;
    }
    if (slot->u1c != chMask) {
        slot->u1c = chMask;
        m_uE0 |= 1;
    }
    if (chMask != 0) {
        if (slot->b1a == 0) {
            if (envMode > 0) {
                slot->b1a = 1;
                m_uE0 |= 1;
            }
        } else if (envMode == 0) {
            slot->b1a = 0;
            m_uE0 |= 1;
        }
        if (slot->f20 != f20) {
            slot->f20 = f20;
            m_uE0 |= 1;
        }
        if (slot->f24 != f24) {
            slot->f24 = f24;
            m_uE0 |= 1;
        }
    } else {
        slot->b1a = 0;
    }
    m_b14e |= (uint8_t)(1u << a1);
    return 0;
}

// FUNCTION: KTSL2 0x1403bcde0
int32_t EffectNodeWaveParam::vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (!a8) {
        if ((m_b176 & (1u << a1)) != 0) {
            return 0;
        }
    } else {
        m_b176 &= (uint8_t)~(1u << a1);
    }
    VoiceTrackSlotEffB* slot = &m_tracks[a1];
    uint8_t outCount = 0;
    switch (m_state) {
    case 4:
    case 5:
        break;
    default:
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_u10c |= 1;
        }
        return 0;
    }
    if (slot->f00 <= 0.0f && slot->b19 > 0) {
        return 0;
    }
    if (m_refA == NULL || *(const uint32_t*)(m_refA->m_data + 0x10) <= 0) {
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_u10c |= 1;
        }
        return -4;
    }
    const uint8_t* ab = m_refA->m_data;
    const uint8_t* hdr = ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
    if (hdr == NULL) {
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_u10c |= 1;
        }
        return -4;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            if (slot->b19 != 0) {
                slot->b19 = 0;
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
            if (*(const uint32_t*)hdr == 0x8d47ea3du) {
                chMask = hdr[0x28];
            } else {
                const uint8_t* vhdr = (const uint8_t*)ValidateStreamHeader((void*)hdr);
                chMask = (vhdr != NULL) ? vhdr[0x28] : 0;
            }
        }
    }
    const float* busGains = (const float*)(catData + *(const uint32_t*)(catData + 0x14));
    const uint8_t* busModes = catData + *(const uint32_t*)(catData + 0x18);
    const uint8_t* busIds = *(const uint8_t* const*)((const uint8_t*)a2 + 0x60);
    const uint8_t* busChs = *(const uint8_t* const*)((const uint8_t*)a2 + 0x68);
    int32_t envMode = directOnly ? 0 : (int32_t)EffectNodeWaveParam::GetEnvMode(m_data);
    float f20 = (chMask != 0) ? 1.0f : 0.0f;
    float f24 = 0.0f;
    if (chMask != 0 && envMode == 0) {
        for (uint32_t i = 0; i < busCount; ++i) {
            uint8_t busId = busIds[i];
            uint32_t mode = EffMapBusMode(busModes[i]);
            float g = busGains[i];
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19 || dst->busIdx != busId || dst->gain08 != g || dst->chCount != ch || dst->f04 != mode) {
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
            if (*(const uint32_t*)m_data == 0x7e673c53u && (m_data->flags & 0x10000u) != 0) {
                x += *(const float*)&m_uE0;
                y += *(const float*)&m_uE4;
            }
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                switch (p.data->subType) {
                case 7:
                    x += p.value0c;
                    break;
                case 8:
                    y += p.value0c;
                    break;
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
            if (*(const uint32_t*)m_data == 0x7e673c53u && (m_data->flags & 0x10000u) == 0) {
                x += *(const float*)&m_uE0;
                y += *(const float*)&m_uE4;
            }
            for (uint32_t i = 0; i < m_paramCount; ++i) {
                ParamEntry& p = m_params[i];
                switch (p.data->subType) {
                case 3:
                    x += p.value0c;
                    break;
                case 4:
                    y *= p.value0c;
                    break;
                }
            }
            float angle;
            if (x > 3.1415927410125732f) {
                angle = 3.1415927410125732f;
            } else {
                angle = (x > -3.1415927410125732f) ? x : -3.1415927410125732f;
            }
            if (y < 0.0f) {
                radius = 0.0f;
            } else {
                radius = (y < 1.0f) ? y : 1.0f;
            }
            bool is71 = (a6 < 8) || (chMask != 0 && (chMask & 0xc0) == 0);
            ((const SpeakerAngleTable*)a3)->CalcPanCoords(angle, radius, &x, &y, is71);
        }
        if (chMask != 0 && envMode == 2 && radius > 0.5f) {
            if (radius >= 1.0f) {
                f20 = 0.0f;
                f24 = 1.0f;
            } else {
                float c = cosf((radius - 0.5f) * 3.1415927410125732f);
                f20 = c;
                f24 = 1.0f - c;
            }
        }
        float spread = *(const float*)&m_uD8;
        bool hasLfe = (chMask & 8) != 0;
        for (uint32_t i = 0; i < busCount; ++i) {
            TrackSub4C tmp;
            tmp.busIdx = busIds[i];
            tmp.f04 = EffMapBusMode(busModes[i]);
            tmp.gain08 = busGains[i];
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            tmp.chCount = ch;
            float lfeVal = *(const float*)((const uint8_t*)a2 + 0x58);
            if (ch == 8) {
                bool is71 = (a6 < 8) || (chMask != 0 && (chMask & 0xc0) == 0);
                if (is71) {
                    Pan8ChAlt(tmp.weights, x, y, spread, lfeVal);
                    if (f24 > 0.0f) {
                        Pan8ChAltSpread(&tmp.weights[8], x / radius, y / radius, spread);
                    }
                } else {
                    Pan8Ch(tmp.weights, x, y, spread, lfeVal);
                    if (f24 > 0.0f) {
                        Pan8ChSpread(&tmp.weights[8], x / radius, y / radius, spread);
                    }
                }
                if (hasLfe) {
                    tmp.weights[3] = (lfeVal < 1.0f) ? (1.0f - lfeVal) : 0.0f;
                } else {
                    float lv = (lfeVal < 1.0f) ? ((1.0f - lfeVal) * *(const float*)&m_uDC) : 0.0f;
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
            } else if (ch == 6) {
                Pan6Ch(tmp.weights, x, y, spread, lfeVal);
                if (f24 > 0.0f) {
                    Pan6ChSpread(&tmp.weights[8], x / radius, y / radius, spread);
                }
                if (hasLfe) {
                    tmp.weights[3] = (lfeVal < 1.0f) ? (1.0f - lfeVal) : 0.0f;
                } else {
                    float lv = (lfeVal < 1.0f) ? ((1.0f - lfeVal) * *(const float*)&m_uDC) : 0.0f;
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
            } else if (ch == 2) {
                Pan2Ch(tmp.weights, x, lfeVal);
                if (f24 > 0.0f) {
                    Pan2ChSpread(&tmp.weights[8], x / radius);
                }
            } else {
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
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19) {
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
    if (slot->b19 != outCount) {
        slot->b19 = outCount;
        m_u10c |= 1;
    }
    if (slot->u1c != chMask) {
        slot->u1c = chMask;
        m_u10c |= 1;
    }
    if (chMask != 0) {
        if (slot->b1a == 0) {
            if (envMode > 0) {
                slot->b1a = 1;
                m_u10c |= 1;
            }
        } else if (envMode == 0) {
            slot->b1a = 0;
            m_u10c |= 1;
        }
        if (slot->f20 != f20) {
            slot->f20 = f20;
            m_u10c |= 1;
        }
        if (slot->f24 != f24) {
            slot->f24 = f24;
            m_u10c |= 1;
        }
    } else {
        slot->b1a = 0;
    }
    m_b176 |= (uint8_t)(1u << a1);
    return 0;
}

// FUNCTION: KTSL2 0x1403bec20
int32_t EffectNodeWave::vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (!a11) {
        if ((m_b14e & (1u << a1)) != 0) {
            return 0;
        }
    } else {
        m_b14e &= (uint8_t)~(1u << a1);
    }
    VoiceTrackSlotEffA* slot = &m_tracks[a1];
    uint8_t outCount = 0;
    switch (m_state) {
    case 4:
    case 5:
        break;
    default:
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_uE0 |= 1;
        }
        return 0;
    }
    if (slot->f00 <= 0.0f && slot->b19 > 0) {
        return 0;
    }
    if (m_refA == NULL || *(const uint32_t*)(m_refA->m_data + 0x10) <= 0) {
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_uE0 |= 1;
        }
        return -4;
    }
    const uint8_t* ab = m_refA->m_data;
    const uint8_t* hdr = ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
    if (hdr == NULL) {
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_uE0 |= 1;
        }
        return -4;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            if (slot->b19 != 0) {
                slot->b19 = 0;
                m_uE0 |= 1;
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
            if (*(const uint32_t*)hdr == 0x8d47ea3du) {
                chMask = hdr[0x28];
            } else {
                const uint8_t* vhdr = (const uint8_t*)ValidateStreamHeader((void*)hdr);
                chMask = (vhdr != NULL) ? vhdr[0x28] : 0;
            }
        }
    }
    const float* busGains = (const float*)(catData + *(const uint32_t*)(catData + 0x14));
    const uint8_t* busModes = catData + *(const uint32_t*)(catData + 0x18);
    const uint8_t* busIds = *(const uint8_t* const*)((const uint8_t*)a2 + 0x60);
    const uint8_t* busChs = *(const uint8_t* const*)((const uint8_t*)a2 + 0x68);
    int32_t envMode = directOnly ? 0 : (int32_t)EffectNodeLayer::GetEnvMode((const Node1Data*)m_data);
    float f20 = (chMask != 0) ? 1.0f : 0.0f;
    float f24 = 0.0f;
    if (chMask != 0 && envMode == 0) {
        for (uint32_t i = 0; i < busCount; ++i) {
            uint8_t busId = busIds[i];
            uint32_t mode = EffMapBusMode(busModes[i]);
            float g = busGains[i];
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19 || dst->busIdx != busId || dst->gain08 != g || dst->chCount != ch || dst->f04 != mode) {
                dst->f04 = mode;
                dst->gain08 = g;
                dst->busIdx = busId;
                dst->chCount = ch;
                float ones[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
                for (uint32_t k = 0; k < dst->chCount; ++k) {
                    dst->weights[k] = ones[k];
                }
                if ((chMask & 8) == 0) {
                    dst->weights[3] = *(const float*)((const uint8_t*)m_f38 + 0x88);
                }
                m_uE0 |= 1;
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
                    f20 = 0.0f;
                    f24 = 1.0f;
                } else {
                    f20 = cosf((r - 0.5f) * 3.1415927410125732f);
                    f24 = 1.0f - f20;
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
        float spread = *(const float*)((const uint8_t*)m_f38 + 0x84);
        bool hasLfe = ((chMask >> 3) & 1) != 0;
        for (uint32_t i = 0; i < busCount; ++i) {
            TrackSub4C tmp;
            tmp.busIdx = busIds[i];
            tmp.gain08 = busGains[i];
            tmp.f04 = EffMapBusMode(busModes[i]);
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            tmp.chCount = ch;
            float lfeVal = *(const float*)((const uint8_t*)a2 + 0x58);
            if (ch == 8) {
                uint32_t mask64 = *(const uint32_t*)((const uint8_t*)m_f38 + 0x64);
                bool is71 = (a10 < 8) || (mask64 != 0 && (mask64 & 0xc0) == 0);
                if (useDelayMode) {
                    calc->vfn_98(a6, a3, spread, tmp.weights, lfeVal, flag9, is71, false);
                } else {
                    calc->vfn_90(a6, a3, spread, tmp.weights, lfeVal, trackDelayVal, is71, false);
                }
                if (f24 > 0.0f) {
                    calc->vfn_90(a6, a3, spread, &tmp.weights[8], 0.0f, 1.0f, is71, true);
                }
                if (hasLfe) {
                    tmp.weights[3] = (lfeVal < 1.0f) ? (1.0f - lfeVal) : 0.0f;
                } else {
                    float lv = (lfeVal < 1.0f) ? ((1.0f - lfeVal) * *(const float*)((const uint8_t*)m_f38 + 0x88)) : 0.0f;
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
            } else if (ch == 6) {
                if (useDelayMode) {
                    calc->vfn_88(a6, a3, spread, tmp.weights, lfeVal, flag9, false);
                } else {
                    calc->vfn_80(a6, a3, spread, tmp.weights, lfeVal, trackDelayVal, false);
                }
                if (f24 > 0.0f) {
                    calc->vfn_80(a6, a3, spread, &tmp.weights[8], 0.0f, 1.0f, true);
                }
                if (hasLfe) {
                    tmp.weights[3] = (lfeVal < 1.0f) ? (1.0f - lfeVal) : 0.0f;
                } else {
                    float lv = (lfeVal < 1.0f) ? ((1.0f - lfeVal) * *(const float*)((const uint8_t*)m_f38 + 0x88)) : 0.0f;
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
            } else if (ch == 2) {
                if (useDelayMode) {
                    calc->vfn_78(a6, a3, tmp.weights, lfeVal, flag9, false);
                } else {
                    calc->vfn_70(a6, a3, tmp.weights, lfeVal, trackDelayVal, false);
                }
                if (f24 > 0.0f) {
                    calc->vfn_70(a6, a3, &tmp.weights[8], 0.0f, 1.0f, true);
                }
            } else {
                float mono = 0.0f;
                if (useDelayMode) {
                    calc->vfn_68(a6, a3, &mono, lfeVal, flag9);
                } else {
                    reinterpret_cast<SpatialEmitterBase*>(calc)->CalcMonoMixScaled(a6, a3, &mono, lfeVal, trackDelayVal);
                }
                if (envMode > 0) {
                    if (*(const float*)((const uint8_t*)m_f38 + 0x84) > 0.0f) {
                        tmp.weights[2] = mono;
                    } else {
                        tmp.weights[0] = mono * 0.7071067690849304f;
                        tmp.weights[1] = mono * 0.7071067690849304f;
                    }
                } else {
                    tmp.weights[0] = mono;
                }
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19) {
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
                m_uE0 |= 1;
            } else {
                if (dst->busIdx != tmp.busIdx || dst->gain08 != tmp.gain08 || dst->chCount != tmp.chCount || dst->f04 != tmp.f04) {
                    dst->busIdx = tmp.busIdx;
                    dst->f04 = tmp.f04;
                    dst->gain08 = tmp.gain08;
                    dst->chCount = tmp.chCount;
                    m_uE0 |= 1;
                }
                if (envMode > 0) {
                    if (memcmp(dst->weights, tmp.weights, sizeof(tmp.weights)) != 0) {
                        for (uint32_t k = 0; k < 16; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_uE0 |= 1;
                    }
                } else {
                    if (memcmp(dst->weights, tmp.weights, (size_t)dst->chCount * 4) != 0) {
                        for (uint32_t k = 0; k < dst->chCount; ++k) {
                            dst->weights[k] = tmp.weights[k];
                        }
                        m_uE0 |= 1;
                    }
                }
            }
            ++outCount;
        }
    }
    if (slot->b19 != outCount) {
        slot->b19 = outCount;
        m_uE0 |= 1;
    }
    if (slot->u1c != chMask) {
        slot->u1c = chMask;
        m_uE0 |= 1;
    }
    if (chMask != 0) {
        if (slot->b1a == 0) {
            if (envMode > 0) {
                slot->b1a = 1;
                m_uE0 |= 1;
            }
        } else if (envMode == 0) {
            slot->b1a = 0;
            m_uE0 |= 1;
        }
        if (slot->f20 != f20) {
            slot->f20 = f20;
            m_uE0 |= 1;
        }
        if (slot->f24 != f24) {
            slot->f24 = f24;
            m_uE0 |= 1;
        }
    } else {
        slot->b1a = 0;
    }
    m_b14e |= (uint8_t)(1u << a1);
    return 0;
}

// FUNCTION: KTSL2 0x1403c0220
int32_t EffectNodeWaveParam::vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (!a11) {
        if ((m_b176 & (1u << a1)) != 0) {
            return 0;
        }
    } else {
        m_b176 &= (uint8_t)~(1u << a1);
    }
    VoiceTrackSlotEffB* slot = &m_tracks[a1];
    uint8_t outCount = 0;
    switch (m_state) {
    case 4:
    case 5:
        break;
    default:
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_u10c |= 1;
        }
        return 0;
    }
    if (slot->f00 <= 0.0f && slot->b19 > 0) {
        return 0;
    }
    if (m_refA == NULL || *(const uint32_t*)(m_refA->m_data + 0x10) <= 0) {
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_u10c |= 1;
        }
        return -4;
    }
    const uint8_t* ab = m_refA->m_data;
    const uint8_t* hdr = ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
    if (hdr == NULL) {
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_u10c |= 1;
        }
        return -4;
    }
    if (a2 == NULL) {
        a2 = m_refB;
        if (a2 == NULL) {
            if (slot->b19 != 0) {
                slot->b19 = 0;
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
            if (*(const uint32_t*)hdr == 0x8d47ea3du) {
                chMask = hdr[0x28];
            } else {
                const uint8_t* vhdr = (const uint8_t*)ValidateStreamHeader((void*)hdr);
                chMask = (vhdr != NULL) ? vhdr[0x28] : 0;
            }
        }
    }
    const float* busGains = (const float*)(catData + *(const uint32_t*)(catData + 0x14));
    const uint8_t* busModes = catData + *(const uint32_t*)(catData + 0x18);
    const uint8_t* busIds = *(const uint8_t* const*)((const uint8_t*)a2 + 0x60);
    const uint8_t* busChs = *(const uint8_t* const*)((const uint8_t*)a2 + 0x68);
    int32_t envMode = directOnly ? 0 : (int32_t)EffectNodeWaveParam::GetEnvMode(m_data);
    float f20 = (chMask != 0) ? 1.0f : 0.0f;
    float f24 = 0.0f;
    if (chMask != 0 && envMode == 0) {
        for (uint32_t i = 0; i < busCount; ++i) {
            uint8_t busId = busIds[i];
            uint32_t mode = EffMapBusMode(busModes[i]);
            float g = busGains[i];
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19 || dst->busIdx != busId || dst->gain08 != g || dst->chCount != ch || dst->f04 != mode) {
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
                    f20 = 0.0f;
                    f24 = 1.0f;
                } else {
                    f20 = cosf((r - 0.5f) * 3.1415927410125732f);
                    f24 = 1.0f - f20;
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
            tmp.f04 = EffMapBusMode(busModes[i]);
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            tmp.chCount = ch;
            float lfeVal = *(const float*)((const uint8_t*)a2 + 0x58);
            if (ch == 8) {
                bool is71 = (a10 < 8) || (chMask != 0 && (chMask & 0xc0) == 0);
                if (useDelayMode) {
                    calc->vfn_98(a6, a3, spread, tmp.weights, lfeVal, flag9, is71, false);
                } else {
                    calc->vfn_90(a6, a3, spread, tmp.weights, lfeVal, trackDelayVal, is71, false);
                }
                if (f24 > 0.0f) {
                    calc->vfn_90(a6, a3, spread, &tmp.weights[8], 0.0f, 1.0f, is71, true);
                }
                if (hasLfe) {
                    tmp.weights[3] = (lfeVal < 1.0f) ? (1.0f - lfeVal) : 0.0f;
                } else {
                    float lv = (lfeVal < 1.0f) ? ((1.0f - lfeVal) * *(const float*)&m_uDC) : 0.0f;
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
            } else if (ch == 6) {
                if (useDelayMode) {
                    calc->vfn_88(a6, a3, spread, tmp.weights, lfeVal, flag9, false);
                } else {
                    calc->vfn_80(a6, a3, spread, tmp.weights, lfeVal, trackDelayVal, false);
                }
                if (f24 > 0.0f) {
                    calc->vfn_80(a6, a3, spread, &tmp.weights[8], 0.0f, 1.0f, true);
                }
                if (hasLfe) {
                    tmp.weights[3] = (lfeVal < 1.0f) ? (1.0f - lfeVal) : 0.0f;
                } else {
                    float lv = (lfeVal < 1.0f) ? ((1.0f - lfeVal) * *(const float*)&m_uDC) : 0.0f;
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
            } else if (ch == 2) {
                if (useDelayMode) {
                    calc->vfn_78(a6, a3, tmp.weights, lfeVal, flag9, false);
                } else {
                    calc->vfn_70(a6, a3, tmp.weights, lfeVal, trackDelayVal, false);
                }
                if (f24 > 0.0f) {
                    calc->vfn_70(a6, a3, &tmp.weights[8], 0.0f, 1.0f, true);
                }
            } else {
                float mono = 0.0f;
                if (useDelayMode) {
                    calc->vfn_68(a6, a3, &mono, lfeVal, flag9);
                } else {
                    reinterpret_cast<SpatialEmitterBase*>(calc)->CalcMonoMixScaled(a6, a3, &mono, lfeVal, trackDelayVal);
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
            }
            TrackSub4C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19) {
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
    if (slot->b19 != outCount) {
        slot->b19 = outCount;
        m_u10c |= 1;
    }
    if (slot->u1c != chMask) {
        slot->u1c = chMask;
        m_u10c |= 1;
    }
    if (chMask != 0) {
        if (slot->b1a == 0) {
            if (envMode > 0) {
                slot->b1a = 1;
                m_u10c |= 1;
            }
        } else if (envMode == 0) {
            slot->b1a = 0;
            m_u10c |= 1;
        }
        if (slot->f20 != f20) {
            slot->f20 = f20;
            m_u10c |= 1;
        }
        if (slot->f24 != f24) {
            slot->f24 = f24;
            m_u10c |= 1;
        }
    } else {
        slot->b1a = 0;
    }
    m_b176 |= (uint8_t)(1u << a1);
    return 0;
}

#define KTSL2_FILL_MIX_MATRIX(DST, CASE2_STMTS) \
    do { \
        if (slot->b1a != 0) { \
            for (uint32_t inCh = 0; inCh < inChCount; ++inCh) { \
                int32_t chIdx = FindNthSetBit8(slot->u1c, inCh); \
                if (out->chCount == 1) { \
                    switch (chIdx) { \
                    case 0: \
                    case 1: \
                        (DST)[inCh] = g * sub->weights[chIdx]; \
                        break; \
                    case 2: \
                        (DST)[inCh] = g * sub->weights[2]; \
                        break; \
                    default: \
                        break; \
                    } \
                } else if (out->chCount == 2) { \
                    if ((uint32_t)chIdx <= 1 && !(sub->weights[chIdx] <= 0.0f)) { \
                        if (slot->f24 > 0.0f && sub->weights[chIdx + 8] > 0.0f) { \
                            uint32_t base = inChCount * (uint32_t)chIdx; \
                            if (slot->f20 <= 0.0f) { \
                                float s = g * sub->weights[chIdx]; \
                                (DST)[base] = s * sub->weights[8]; \
                                (DST)[base + 1] = s * sub->weights[9]; \
                            } else { \
                                (DST)[base + inCh] = slot->f20; \
                                (DST)[base] += sub->weights[8] * slot->f24; \
                                (DST)[base + 1] += sub->weights[9] * slot->f24; \
                                float norm = sqrtf((DST)[base] * (DST)[base] + (DST)[base + 1] * (DST)[base + 1]); \
                                float scale = (g * sub->weights[chIdx]) / norm; \
                                (DST)[base] *= scale; \
                                (DST)[base + 1] *= scale; \
                            } \
                        } else { \
                            (DST)[inChCount * (uint32_t)chIdx + inCh] = g * sub->weights[chIdx]; \
                        } \
                    } \
                } else if (out->chCount == 6 || out->chCount == 8) { \
                    switch (chIdx) { \
                    case 0: \
                    case 1: \
                    case 2: \
                    case 4: \
                    case 5: \
                    case 6: \
                    case 7: \
                        if (!(sub->weights[chIdx] <= 0.0f)) { \
                            if (slot->f24 > 0.0f && sub->weights[chIdx + 8] > 0.0f) { \
                                uint32_t base = inChCount * (uint32_t)chIdx; \
                                if (slot->f20 <= 0.0f) { \
                                    float s = g * sub->weights[chIdx]; \
                                    (DST)[base] = s * sub->weights[8]; \
                                    (DST)[base + 1] = s * sub->weights[9]; \
                                    (DST)[base + 2] = s * sub->weights[10]; \
                                    (DST)[base + 4] = s * sub->weights[12]; \
                                    (DST)[base + 5] = s * sub->weights[13]; \
                                    if (out->chCount == 8) { \
                                        (DST)[base + 6] = s * sub->weights[14]; \
                                        (DST)[base + 7] = s * sub->weights[15]; \
                                    } \
                                } else { \
                                    (DST)[base + inCh] = slot->f20; \
                                    (DST)[base] += sub->weights[8] * slot->f24; \
                                    (DST)[base + 1] += sub->weights[9] * slot->f24; \
                                    (DST)[base + 2] += sub->weights[10] * slot->f24; \
                                    (DST)[base + 4] += sub->weights[12] * slot->f24; \
                                    (DST)[base + 5] += sub->weights[13] * slot->f24; \
                                    if (out->chCount == 8) { \
                                        (DST)[base + 6] += sub->weights[14] * slot->f24; \
                                        (DST)[base + 7] += sub->weights[15] * slot->f24; \
                                    } \
                                    float sq = (DST)[base]*(DST)[base] + (DST)[base + 1]*(DST)[base + 1] \
                                             + (DST)[base + 2]*(DST)[base + 2] + (DST)[base + 4]*(DST)[base + 4] \
                                             + (DST)[base + 5]*(DST)[base + 5]; \
                                    if (out->chCount == 8) { \
                                        sq += (DST)[base + 6]*(DST)[base + 6] + (DST)[base + 7]*(DST)[base + 7]; \
                                    } \
                                    float scale = (g * sub->weights[chIdx]) / sqrtf(sq); \
                                    (DST)[base] *= scale; \
                                    (DST)[base + 1] *= scale; \
                                    (DST)[base + 2] *= scale; \
                                    (DST)[base + 4] *= scale; \
                                    (DST)[base + 5] *= scale; \
                                    if (out->chCount == 8) { \
                                        (DST)[base + 6] *= scale; \
                                        (DST)[base + 7] *= scale; \
                                    } \
                                } \
                                if ((slot->u1c & 8) == 0) { \
                                    (DST)[3 * inChCount + inCh] = sub->weights[3] * sub->weights[chIdx] * g; \
                                } \
                            } else { \
                                float s = sub->weights[chIdx] * g; \
                                (DST)[inChCount * (uint32_t)chIdx + inCh] = s; \
                                if ((slot->u1c & 8) == 0) { \
                                    (DST)[3 * inChCount + inCh] = s * sub->weights[3]; \
                                } \
                            } \
                        } \
                        break; \
                    case 3: \
                        (DST)[3 * inChCount + inCh] = g * sub->weights[3]; \
                        break; \
                    default: \
                        break; \
                    } \
                } \
            } \
        } else { \
            for (uint32_t inCh = 0; inCh < inChCount; ++inCh) { \
                int32_t chIdx = FindNthSetBit8(slot->u1c, inCh); \
                if (out->chCount == 1) { \
                    switch (chIdx) { \
                    case 0: \
                    case 1: \
                    case 2: \
                    case 4: \
                    case 5: \
                    case 6: \
                    case 7: \
                        (DST)[inCh] = g; \
                        break; \
                    default: \
                        break; \
                    } \
                } else if (out->chCount == 2) { \
                    switch (chIdx) { \
                    case 0: \
                        (DST)[inCh] = g; \
                        break; \
                    case 1: \
                        (DST)[inChCount + inCh] = g; \
                        break; \
                    case 2: { \
                        CASE2_STMTS \
                        break; \
                    } \
                    case 4: \
                    case 6: \
                        (DST)[inCh] = g * 0.7071067690849304f; \
                        break; \
                    case 5: \
                    case 7: \
                        (DST)[inChCount + inCh] = g * 0.7071067690849304f; \
                        break; \
                    default: \
                        break; \
                    } \
                } else if (out->chCount == 6) { \
                    switch (chIdx) { \
                    case 0: \
                    case 1: \
                    case 2: \
                    case 4: \
                    case 5: \
                        (DST)[inChCount * (uint32_t)chIdx + inCh] = g; \
                        if ((slot->u1c & 8) == 0) { \
                            (DST)[3 * inChCount + inCh] = g * sub->weights[3]; \
                        } \
                        break; \
                    case 3: \
                        (DST)[3 * inChCount + inCh] = g; \
                        break; \
                    case 6: \
                        (DST)[4 * inChCount + inCh] = g; \
                        if ((slot->u1c & 8) == 0) { \
                            (DST)[3 * inChCount + inCh] = g * sub->weights[3]; \
                        } \
                        break; \
                    case 7: \
                        (DST)[5 * inChCount + inCh] = g; \
                        if ((slot->u1c & 8) == 0) { \
                            (DST)[3 * inChCount + inCh] = g * sub->weights[3]; \
                        } \
                        break; \
                    default: \
                        break; \
                    } \
                } else if (out->chCount == 8) { \
                    switch (chIdx) { \
                    case 0: \
                    case 1: \
                    case 2: \
                    case 4: \
                    case 5: \
                    case 6: \
                    case 7: \
                        (DST)[inChCount * (uint32_t)chIdx + inCh] = g; \
                        if ((slot->u1c & 8) == 0) { \
                            (DST)[3 * inChCount + inCh] = g * sub->weights[3]; \
                        } \
                        break; \
                    case 3: \
                        (DST)[3 * inChCount + inCh] = g; \
                        break; \
                    default: \
                        break; \
                    } \
                } \
            } \
        } \
    } while (0)

// FUNCTION: KTSL2 0x1403c99a0
int32_t EffectNodeWave::BuildMixMatrix(uint32_t trackCount, StreamCmdPacket* cmd, uint32_t inChCount, float gain, bool flag, float scale1, float scale2) {
    cmd->busCount = 0;
    for (uint32_t subIdx = 0; subIdx < m_subCount; ++subIdx) {
        if (cmd->busCount >= cmd->maxBuses) {
            break;
        }
        StreamMixBusOut* out = &cmd->buses[cmd->busCount];
        out->busIdx = -1;
        bool squared = false;
        for (uint32_t tr = 0; tr < trackCount; ++tr) {
            const VoiceTrackSlotEffA* slot = &m_tracks[tr];
            if (subIdx >= slot->b19) {
                continue;
            }
            const TrackSub4C* sub = &slot->subs[subIdx];
            float f00 = (4.0f < slot->f00) ? 4.0f : slot->f00;
            float g = (gain * sub->gain08) * f00;
            if (scale1 < 1.0f || scale2 < 1.0f) {
                if (g >= 1.0f) {
                    g *= scale2;
                } else {
                    g *= (scale2 - scale1) * g + scale1;
                }
            }
            g *= m_f50;
            if (sub->f04 == 1) {
                g *= m_f11c * slot->f04;
            } else if (sub->f04 == 2) {
                g *= m_f11c * slot->f08;
            } else if (sub->f04 == 3) {
                g *= m_f11c * slot->f0c;
            } else {
                g *= m_f118;
            }
            if (out->busIdx == -1) {
                out->busIdx = (int8_t)sub->busIdx;
                out->chCount = sub->chCount;
                out->f08 = 1.0f;
                if (flag || g <= 0.0f) {
                    memset(out->gains, 0, (size_t)out->chCount * (size_t)inChCount * sizeof(float));
                } else if (slot->u1c != 0) {
                    memset(out->gains, 0, (size_t)out->chCount * (size_t)inChCount * sizeof(float));
                    KTSL2_FILL_MIX_MATRIX(out->gains, out->gains[inChCount + inCh] = g * 0.7071067690849304f; out->gains[inCh] = g * 0.7071067690849304f;);
                } else {
                    float* dst = out->gains;
                    for (uint32_t oc = 0; oc < out->chCount; ++oc) {
                        for (uint32_t ic = 0; ic < inChCount; ++ic) {
                            *dst++ = g * sub->weights[oc];
                        }
                    }
                }
            } else if (!(flag || g <= 0.0f)) {
                if (!squared) {
                    for (uint32_t k = 0; k < inChCount * out->chCount; ++k) {
                        out->gains[k] *= out->gains[k];
                    }
                    squared = true;
                }
                float tmp[64] = { 0.0f };
                if (slot->u1c != 0) {
                    KTSL2_FILL_MIX_MATRIX(tmp, tmp[inCh] = g * 0.7071067690849304f; tmp[inChCount + inCh] = g * 0.7071067690849304f;);
                } else {
                    float* dst = tmp;
                    for (uint32_t oc = 0; oc < out->chCount; ++oc) {
                        for (uint32_t ic = 0; ic < inChCount; ++ic) {
                            *dst++ = g * sub->weights[oc];
                        }
                    }
                }
                for (uint32_t k = 0; k < inChCount * out->chCount; ++k) {
                    out->gains[k] += tmp[k] * tmp[k];
                }
            }
        }
        if (squared) {
            for (uint32_t k = 0; k < inChCount * out->chCount; ++k) {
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

// FUNCTION: KTSL2 0x1403cb1a0
int32_t EffectNodeWaveParam::BuildMixMatrix(uint32_t trackCount, StreamCmdPacket* cmd, uint32_t inChCount, float gain, bool flag, float scale1, float scale2) {
    cmd->busCount = 0;
    for (uint32_t subIdx = 0; subIdx < m_subCount; ++subIdx) {
        if (cmd->busCount >= cmd->maxBuses) {
            break;
        }
        StreamMixBusOut* out = &cmd->buses[cmd->busCount];
        out->busIdx = -1;
        bool squared = false;
        for (uint32_t tr = 0; tr < trackCount; ++tr) {
            const VoiceTrackSlotEffB* slot = &m_tracks[tr];
            if (subIdx >= slot->b19) {
                continue;
            }
            const TrackSub4C* sub = &slot->subs[subIdx];
            float f00 = (4.0f < slot->f00) ? 4.0f : slot->f00;
            float g = (gain * sub->gain08) * f00;
            if (scale1 < 1.0f || scale2 < 1.0f) {
                if (g >= 1.0f) {
                    g *= scale2;
                } else {
                    g *= (scale2 - scale1) * g + scale1;
                }
            }
            g *= m_f48;
            if (sub->f04 == 1) {
                g *= m_f144 * slot->f04;
            } else if (sub->f04 == 2) {
                g *= m_f144 * slot->f08;
            } else if (sub->f04 == 3) {
                g *= m_f144 * slot->f0c;
            } else {
                g *= m_f140;
            }
            if (out->busIdx == -1) {
                out->busIdx = (int8_t)sub->busIdx;
                out->chCount = sub->chCount;
                out->f08 = 1.0f;
                if (flag || g <= 0.0f) {
                    memset(out->gains, 0, (size_t)out->chCount * (size_t)inChCount * sizeof(float));
                } else if (slot->u1c != 0) {
                    memset(out->gains, 0, (size_t)out->chCount * (size_t)inChCount * sizeof(float));
                    KTSL2_FILL_MIX_MATRIX(out->gains, out->gains[inChCount + inCh] = g * 0.7071067690849304f; out->gains[inCh] = g * 0.7071067690849304f;);
                } else {
                    float* dst = out->gains;
                    for (uint32_t oc = 0; oc < out->chCount; ++oc) {
                        for (uint32_t ic = 0; ic < inChCount; ++ic) {
                            *dst++ = g * sub->weights[oc];
                        }
                    }
                }
            } else if (!(flag || g <= 0.0f)) {
                if (!squared) {
                    for (uint32_t k = 0; k < inChCount * out->chCount; ++k) {
                        out->gains[k] *= out->gains[k];
                    }
                    squared = true;
                }
                float tmp[64] = { 0.0f };
                if (slot->u1c != 0) {
                    KTSL2_FILL_MIX_MATRIX(tmp, tmp[inCh] = g * 0.7071067690849304f; tmp[inChCount + inCh] = g * 0.7071067690849304f;);
                } else {
                    float* dst = tmp;
                    for (uint32_t oc = 0; oc < out->chCount; ++oc) {
                        for (uint32_t ic = 0; ic < inChCount; ++ic) {
                            *dst++ = g * sub->weights[oc];
                        }
                    }
                }
                for (uint32_t k = 0; k < inChCount * out->chCount; ++k) {
                    out->gains[k] += tmp[k] * tmp[k];
                }
            }
        }
        if (squared) {
            for (uint32_t k = 0; k < inChCount * out->chCount; ++k) {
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
#undef KTSL2_FILL_MIX_MATRIX

// FUNCTION: KTSL2 0x1403cdae0
int32_t EffectNodeWave::vfn_29(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6) {
    if ((m_uE0 & 0x10) != 0) {
        return -41;
    }
    StreamCmdPacket* cmdBase = (StreamCmdPacket*)a3;
    if (m_u144 == 0) {
        bool allClear = true;
        for (StreamDecoderSlot* it = m_voiceList.m_head; it != NULL; it = it->m_next) {
            if (it->m_b40) {
                it->RequestStop(&cmdBase[it->m_slotIdx]);
                allClear = false;
            } else if (it->m_b41 || it->m_p70 != NULL) {
                if (it->DetachAll() == -2) {
                    allClear = false;
                }
            }
        }
        if (!allClear) {
            return 0;
        }
        for (StreamDecoderSlot* it = m_voiceList.m_head; it != NULL; it = it->m_next) {
            it->ResetRingCounters();
        }
        m_u144 = 1;
    }
    if (m_refA == NULL) {
        return -4;
    }
    StreamDecoderSlot* slot = m_voiceList.m_head;
    if (m_u144 == 1) {
        const uint8_t* ab = m_refA->m_data;
        if (*(const uint32_t*)(ab + 0x10) < 1) {
            return -4;
        }
        const uint8_t* hdr = ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
        const uint8_t* hdrA = (*(const uint32_t*)hdr == 0x8d47ea3du) ? hdr : NULL;
        int32_t err;
        if (hdrA != NULL) {
            uint32_t baseOff = 0;
            StreamFileStream* fs = ((IStreamReader*)m_streamReader)->GetFileStream(&baseOff);
            uint32_t encSize = GetStreamHeaderExtra(hdr);
            uint64_t off = (uint32_t)(*(const uint32_t*)(hdrA + 0x30) + baseOff);
            uint64_t sz = *(const uint32_t*)(hdrA + 0x34);
            uint64_t pre = *(const uint32_t*)(hdrA + 0x38);
            if (encSize != 0) {
                BlowfishContext* bf = (BlowfishContext*)(*(uint8_t**)((uint8_t*)m_refA + 0x48) + 0xb8);
                err = slot->AttachEncryptedFile(fs, off, sz, pre, encSize, bf);
            } else {
                err = slot->AttachFile(fs, off, sz, pre);
            }
        } else {
            const uint8_t* vhdr = (const uint8_t*)ValidateStreamHeader((void*)hdr);
            if (vhdr == NULL) {
                return -4;
            }
            uint32_t baseOff = 0;
            StreamFileStream* fs = ((IStreamReader*)m_streamReader)->GetFileStream(&baseOff);
            uint32_t encSize = GetStreamHeaderExtra(hdr);
            uint64_t off = (uint32_t)(*(const uint32_t*)(vhdr + 0x34) + baseOff);
            uint64_t sz = *(const uint32_t*)(vhdr + 0x38);
            uint64_t pre = *(const uint32_t*)(vhdr + 0x3c);
            if (encSize != 0) {
                BlowfishContext* bf = (BlowfishContext*)(*(uint8_t**)((uint8_t*)m_refA + 0x48) + 0xb8);
                err = slot->AttachEncryptedFile(fs, off, sz, pre, encSize, bf);
            } else {
                err = slot->AttachFile(fs, off, sz, pre);
            }
        }
        if (err != 0) {
            return err;
        }
        m_u144 = 2;
        return 0;
    }
    if (m_u144 == 2) {
        int32_t st = slot->m_cacher->CheckReady();
        if (st == -2) {
            return 0;
        }
        if (st != 0) {
            slot->DetachAll();
            return st;
        }
        const uint8_t* ab = m_refA->m_data;
        if (*(const uint32_t*)(ab + 0x10) < 1) {
            slot->DetachAll();
            return -4;
        }
        const StreamAssetHeader* shdr = (const StreamAssetHeader*)(ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14)));
        int32_t err = slot->CreateStreamDecoder(a2, shdr);
        if (err != 0) {
            slot->DetachAll();
            return err;
        }
        m_u144 = 3;
    }
    if (m_u144 == 3) {
        int32_t st = slot->CheckDecoderState();
        if (st == -2) {
            return 0;
        }
        if (st != 0) {
            slot->DetachAll();
            return st;
        }
        IDecoder* dec = slot->m_p70;
        if (m_uD4 != 0) {
            int32_t err = slot->SeekDecoder(m_uD4);
            if (err != 0) {
                slot->DetachAll();
                return err;
            }
        }
        const uint8_t* ab = m_refA->m_data;
        if (*(const uint32_t*)(ab + 0x10) < 1) {
            slot->DetachAll();
            return -4;
        }
        uint32_t tracks = (a1 > m_trackCount) ? m_trackCount : a1;
        uint32_t codec = dec->GetCodec();
        if (codec == 0) {
            slot->DetachAll();
            return -4;
        }
        StreamCmdPacket* cmd = &cmdBase[slot->m_slotIdx];
        uint32_t channels = dec->GetChannels();
        uint32_t subCh = dec->GetSubChCount();
        uint32_t sampleRate = dec->GetSampleRate();
        uint32_t totalSamples = dec->GetTotalSamples();
        uint32_t loopStart = 0;
        uint32_t loopLen = 0;
        if (m_u74 != 0xffffffffu) {
            dec->GetLoopInfo(&loopStart, &loopLen);
        } else {
            uint32_t dummyStart = 0;
            uint32_t dummyLen = 0;
            dec->GetLoopInfo(&dummyStart, &dummyLen);
            if (dummyLen > 0) {
                slot->DisableDecoderLoop();
            }
        }
        float gain = m_owner->m_f290;
        cmd->codec = codec;
        cmd->channels = channels;
        cmd->sampleRate = sampleRate;
        cmd->totalSamples = totalSamples;
        cmd->loopStart = (loopLen > 0) ? loopStart : 0xffffffffu;
        cmd->curSample = dec->GetCurSample();
        cmd->subChCount = subCh;
        cmd->u20 = *(const uint32_t*)((const uint8_t*)m_f38 + 0x7c);
        cmd->delaySamples = 0;
        if (cmd->codec == 0x1002u) {
            dec->GetExtraInfo(cmd->extra, 0x20);
        } else if (cmd->codec == 0x1000u) {
            dec->GetExtraInfo(cmd->extra, 0x10);
        }
        cmd->fadeOutSec = *(const float*)&m_uB4;
        cmd->pitchRatio = exp2f(m_f108) * m_f10c;
        cmd->lpf = m_f110;
        cmd->hpf = m_f114;
        cmd->trackGainMask = (1u << subCh) - 1u;
        for (uint32_t i = 0; i < subCh; ++i) {
            cmd->trackGains[i] = m_trackGains[i];
        }
        float scale1 = 1.0f;
        float scale2 = 1.0f;
        if (tracks > 1) {
            const MixerGainCfg* cfg = (const MixerGainCfg*)a2;
            float diff = 1.0f - s_effInvSqrtN[tracks - 2];
            scale1 = 1.0f - diff * cfg->m_fA84;
            scale2 = 1.0f - diff * cfg->m_fA88;
        }
        if (BuildMixMatrix(tracks, cmd, channels, gain, a6, scale1, scale2) == 0) {
            slot->DetachAll();
            return -4;
        }
        cmd->mixInChCount = channels;
        uint32_t curSmp = dec->GetCurSample();
        slot->m_f50 = *(const float*)&m_uB8;
        slot->m_p38 = ab;
        slot->m_b40 = true;
        slot->m_b42 = false;
        slot->m_b43 = false;
        slot->m_b44 = false;
        slot->m_b45 = false;
        slot->m_b46 = false;
        slot->m_u4c = a4;
        float prog = (float)curSmp / (float)totalSamples;
        slot->m_f48 = prog;
        m_fD8 = prog;
        m_uDC = a4;
        cmd->flags = 1;
        if (m_b14c) {
            uint32_t dly = m_u148 + m_uC4;
            if (m_uBC > m_uC0) {
                dly = dly - m_uC0 + m_uBC;
            }
            cmd->delaySamples = dly;
            cmd->flags = 0x1000001;
        }
        if (gain <= 0.0f) {
            slot->RequestPause(cmd);
        }
        m_uE4 = a5;
        m_uE0 = 0;
        m_b61 = a6;
        m_b14c = false;
        m_u144 = 4;
        return 0;
    }
    if (m_u144 == 4) {
        int32_t st = slot->CheckReadyToPlay();
        if (st == -2) {
            return 0;
        }
        if (st != 0) {
            slot->DetachAll();
            return st;
        }
    }
    m_state = 5;
    m_u144 = 5;
    return 0;
}

// FUNCTION: KTSL2 0x1403ce3d0
int32_t EffectNodeWaveParam::vfn_29(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6) {
    if ((m_u10c & 0x10) != 0) {
        return -41;
    }
    StreamCmdPacket* cmdBase = (StreamCmdPacket*)a3;
    if (m_u16c == 0) {
        bool allClear = true;
        for (StreamDecoderSlot* it = m_voiceList.m_head; it != NULL; it = it->m_next) {
            if (it->m_b40) {
                it->RequestStop(&cmdBase[it->m_slotIdx]);
                allClear = false;
            } else if (it->m_b41 || it->m_p70 != NULL) {
                if (it->DetachAll() == -2) {
                    allClear = false;
                }
            }
        }
        if (!allClear) {
            return 0;
        }
        for (StreamDecoderSlot* it = m_voiceList.m_head; it != NULL; it = it->m_next) {
            it->ResetRingCounters();
        }
        m_u16c = 1;
    }
    if (m_refA == NULL) {
        return -4;
    }
    StreamDecoderSlot* slot = m_voiceList.m_head;
    if (m_u16c == 1) {
        const uint8_t* ab = m_refA->m_data;
        if (*(const uint32_t*)(ab + 0x10) < 1) {
            return -4;
        }
        const uint8_t* hdr = ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14));
        const uint8_t* hdrA = (*(const uint32_t*)hdr == 0x8d47ea3du) ? hdr : NULL;
        int32_t err;
        if (hdrA != NULL) {
            uint32_t baseOff = 0;
            StreamFileStream* fs = ((IStreamReader*)m_streamReader)->GetFileStream(&baseOff);
            uint32_t encSize = GetStreamHeaderExtra(hdr);
            uint64_t off = (uint32_t)(*(const uint32_t*)(hdrA + 0x30) + baseOff);
            uint64_t sz = *(const uint32_t*)(hdrA + 0x34);
            uint64_t pre = *(const uint32_t*)(hdrA + 0x38);
            if (encSize != 0) {
                BlowfishContext* bf = (BlowfishContext*)(*(uint8_t**)((uint8_t*)m_refA + 0x48) + 0xb8);
                err = slot->AttachEncryptedFile(fs, off, sz, pre, encSize, bf);
            } else {
                err = slot->AttachFile(fs, off, sz, pre);
            }
        } else {
            const uint8_t* vhdr = (const uint8_t*)ValidateStreamHeader((void*)hdr);
            if (vhdr == NULL) {
                return -4;
            }
            uint32_t baseOff = 0;
            StreamFileStream* fs = ((IStreamReader*)m_streamReader)->GetFileStream(&baseOff);
            uint32_t encSize = GetStreamHeaderExtra(hdr);
            uint64_t off = (uint32_t)(*(const uint32_t*)(vhdr + 0x34) + baseOff);
            uint64_t sz = *(const uint32_t*)(vhdr + 0x38);
            uint64_t pre = *(const uint32_t*)(vhdr + 0x3c);
            if (encSize != 0) {
                BlowfishContext* bf = (BlowfishContext*)(*(uint8_t**)((uint8_t*)m_refA + 0x48) + 0xb8);
                err = slot->AttachEncryptedFile(fs, off, sz, pre, encSize, bf);
            } else {
                err = slot->AttachFile(fs, off, sz, pre);
            }
        }
        if (err != 0) {
            return err;
        }
        m_u16c = 2;
        return 0;
    }
    if (m_u16c == 2) {
        int32_t st = slot->m_cacher->CheckReady();
        if (st == -2) {
            return 0;
        }
        if (st != 0) {
            slot->DetachAll();
            return st;
        }
        const uint8_t* ab = m_refA->m_data;
        if (*(const uint32_t*)(ab + 0x10) < 1) {
            slot->DetachAll();
            return -4;
        }
        const StreamAssetHeader* shdr = (const StreamAssetHeader*)(ab + *(const uint32_t*)(ab + *(const uint32_t*)(ab + 0x14)));
        int32_t err = slot->CreateStreamDecoder(a2, shdr);
        if (err != 0) {
            slot->DetachAll();
            return err;
        }
        m_u16c = 3;
    }
    if (m_u16c == 3) {
        int32_t st = slot->CheckDecoderState();
        if (st == -2) {
            return 0;
        }
        if (st != 0) {
            slot->DetachAll();
            return st;
        }
        IDecoder* dec = slot->m_p70;
        if (m_u100 != 0) {
            int32_t err = slot->SeekDecoder(m_u100);
            if (err != 0) {
                slot->DetachAll();
                return err;
            }
        }
        const uint8_t* ab = m_refA->m_data;
        if (*(const uint32_t*)(ab + 0x10) < 1) {
            slot->DetachAll();
            return -4;
        }
        uint32_t tracks = (a1 > m_trackCount) ? m_trackCount : a1;
        uint32_t codec = dec->GetCodec();
        if (codec == 0) {
            slot->DetachAll();
            return -4;
        }
        StreamCmdPacket* cmd = &cmdBase[slot->m_slotIdx];
        uint32_t channels = dec->GetChannels();
        uint32_t subCh = dec->GetSubChCount();
        uint32_t sampleRate = dec->GetSampleRate();
        uint32_t totalSamples = dec->GetTotalSamples();
        uint32_t loopStart = 0;
        uint32_t loopLen = 0;
        if (m_u6c != 0xffffffffu) {
            dec->GetLoopInfo(&loopStart, &loopLen);
        } else {
            uint32_t dummyStart = 0;
            uint32_t dummyLen = 0;
            dec->GetLoopInfo(&dummyStart, &dummyLen);
            if (dummyLen > 0) {
                slot->DisableDecoderLoop();
            }
        }
        float gain = m_owner->m_f290;
        cmd->codec = codec;
        cmd->channels = channels;
        cmd->sampleRate = sampleRate;
        cmd->totalSamples = totalSamples;
        cmd->loopStart = (loopLen > 0) ? loopStart : 0xffffffffu;
        cmd->curSample = dec->GetCurSample();
        cmd->subChCount = subCh;
        cmd->u20 = *(const uint32_t*)&m_fCC;
        cmd->delaySamples = 0;
        if (cmd->codec == 0x1002u) {
            dec->GetExtraInfo(cmd->extra, 0x20);
        } else if (cmd->codec == 0x1000u) {
            dec->GetExtraInfo(cmd->extra, 0x10);
        }
        cmd->fadeOutSec = *(const float*)&m_uD0;
        cmd->pitchRatio = exp2f(m_f130) * m_f134;
        cmd->lpf = m_f138;
        cmd->hpf = m_f13c;
        cmd->trackGainMask = (1u << subCh) - 1u;
        for (uint32_t i = 0; i < subCh; ++i) {
            cmd->trackGains[i] = m_trackGains[i];
        }
        float scale1 = 1.0f;
        float scale2 = 1.0f;
        if (tracks > 1) {
            const MixerGainCfg* cfg = (const MixerGainCfg*)a2;
            float diff = 1.0f - s_effInvSqrtN[tracks - 2];
            scale1 = 1.0f - diff * cfg->m_fA84;
            scale2 = 1.0f - diff * cfg->m_fA88;
        }
        if (BuildMixMatrix(tracks, cmd, channels, gain, a6, scale1, scale2) == 0) {
            slot->DetachAll();
            return -4;
        }
        cmd->mixInChCount = channels;
        uint32_t curSmp = dec->GetCurSample();
        slot->m_f50 = *(const float*)&m_uD4;
        slot->m_p38 = ab;
        slot->m_b40 = true;
        slot->m_b42 = false;
        slot->m_b43 = false;
        slot->m_b44 = false;
        slot->m_b45 = false;
        slot->m_b46 = false;
        slot->m_u4c = a4;
        float prog = (float)curSmp / (float)totalSamples;
        slot->m_f48 = prog;
        m_f104 = prog;
        m_u108 = a4;
        cmd->flags = 1;
        if (m_b174) {
            uint32_t dly = m_u170 + m_uF0;
            if (m_uE8 > m_uEC) {
                dly = dly - m_uEC + m_uE8;
            }
            cmd->delaySamples = dly;
            cmd->flags = 0x1000001;
        }
        if (gain <= 0.0f) {
            slot->RequestPause(cmd);
        }
        m_u110 = a5;
        m_u10c = 0;
        m_b59 = a6;
        m_b174 = false;
        m_u16c = 4;
        return 0;
    }
    if (m_u16c == 4) {
        int32_t st = slot->CheckReadyToPlay();
        if (st == -2) {
            return 0;
        }
        if (st != 0) {
            slot->DetachAll();
            return st;
        }
    }
    m_state = 5;
    m_u16c = 5;
    return 0;
}

// FUNCTION: KTSL2 0x1403d3400
int32_t EffectNodeWave::vfn_30(uint32_t a1, void* a2, void* a3, bool a4) {
    uint32_t tracks = (a1 > m_trackCount) ? m_trackCount : a1;
    StreamDecoderSlot* slot = m_voiceList.m_head;
    if (slot == NULL) {
        return -4;
    }
    StreamCmdPacket* cmd = &((StreamCmdPacket*)a3)[slot->m_slotIdx];
    if ((m_uE0 & 0x10) != 0) {
        float fadeOut = *(const float*)&m_uB4;
        if (fadeOut <= 0.0f) {
            slot->RequestStop(cmd);
        } else {
            slot->RequestFadeOut(cmd, fadeOut);
        }
    }
    if (!slot->m_b40) {
        m_uE0 = 0;
        return -46;
    }
    float gain = m_owner->m_f290;
    if ((m_b61 && !a4) || (!m_b61 && a4)) {
        m_uE0 |= 1;
    }
    if ((m_uE0 & 1) != 0) {
        uint32_t channels = slot->m_p70->GetChannels();
        float scale1 = 1.0f;
        float scale2 = 1.0f;
        if (tracks > 1) {
            const MixerGainCfg* cfg = (const MixerGainCfg*)a2;
            float diff = 1.0f - s_effInvSqrtN[tracks - 2];
            scale1 = 1.0f - diff * cfg->m_fA84;
            scale2 = 1.0f - diff * cfg->m_fA88;
        }
        if (BuildMixMatrix(tracks, cmd, channels, gain, a4, scale1, scale2) != 0) {
            cmd->flags |= 0x200;
            cmd->mixInChCount = channels;
        }
    }
    if ((m_uE0 & 2) != 0) {
        float pitchRatio = exp2f(m_f108) * m_f10c;
        cmd->flags |= 0x80;
        cmd->pitchRatio = pitchRatio;
    }
    if ((m_uE0 & 4) != 0) {
        cmd->lpf = m_f110;
        cmd->flags |= 0x400;
    }
    if ((m_uE0 & 8) != 0) {
        cmd->hpf = m_f114;
        cmd->flags |= 0x800;
    }
    if ((m_uE0 & 0xff00u) != 0) {
        if ((cmd->flags & 0x1000u) == 0) {
            cmd->trackGainMask = 0;
        }
        for (uint32_t i = 0; i < 8; ++i) {
            if ((m_uE0 & (0x100u << i)) != 0) {
                cmd->trackGainMask |= (1u << i);
                cmd->trackGains[i] = m_trackGains[i];
            }
        }
        cmd->flags |= 0x1000u;
    }
    m_b61 = a4;
    m_uE0 = 0;
    if (slot->m_b43) {
        if (gain > 0.0f) {
            slot->RequestResume(cmd);
        }
    } else if (gain == 0.0f) {
        slot->RequestPause(cmd);
    }
    return slot->DecodeAvailable();
}

// FUNCTION: KTSL2 0x1403d3830
int32_t EffectNodeWaveParam::vfn_30(uint32_t a1, void* a2, void* a3, bool a4) {
    uint32_t tracks = (a1 > m_trackCount) ? m_trackCount : a1;
    StreamDecoderSlot* slot = m_voiceList.m_head;
    if (slot == NULL) {
        return -4;
    }
    StreamCmdPacket* cmd = &((StreamCmdPacket*)a3)[slot->m_slotIdx];
    if ((m_u10c & 0x10) != 0) {
        float fadeOut = *(const float*)&m_uD0;
        if (fadeOut <= 0.0f) {
            slot->RequestStop(cmd);
        } else {
            slot->RequestFadeOut(cmd, fadeOut);
        }
    }
    if (!slot->m_b40) {
        m_u10c = 0;
        return -46;
    }
    float gain = m_owner->m_f290;
    if ((m_b59 && !a4) || (!m_b59 && a4)) {
        m_u10c |= 1;
    }
    if ((m_u10c & 1) != 0) {
        uint32_t channels = slot->m_p70->GetChannels();
        float scale1 = 1.0f;
        float scale2 = 1.0f;
        if (tracks > 1) {
            const MixerGainCfg* cfg = (const MixerGainCfg*)a2;
            float diff = 1.0f - s_effInvSqrtN[tracks - 2];
            scale1 = 1.0f - diff * cfg->m_fA84;
            scale2 = 1.0f - diff * cfg->m_fA88;
        }
        if (BuildMixMatrix(tracks, cmd, channels, gain, a4, scale1, scale2) != 0) {
            cmd->flags |= 0x200;
            cmd->mixInChCount = channels;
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
    if ((m_u10c & 0xff00u) != 0) {
        if ((cmd->flags & 0x1000u) == 0) {
            cmd->trackGainMask = 0;
        }
        for (uint32_t i = 0; i < 8; ++i) {
            if ((m_u10c & (0x100u << i)) != 0) {
                cmd->trackGainMask |= (1u << i);
                cmd->trackGains[i] = m_trackGains[i];
            }
        }
        cmd->flags |= 0x1000u;
    }
    m_b59 = a4;
    m_u10c = 0;
    if (slot->m_b43) {
        if (gain > 0.0f) {
            slot->RequestResume(cmd);
        }
    } else if (gain == 0.0f) {
        slot->RequestPause(cmd);
    }
    return slot->DecodeAvailable();
}

// ============================================================================
// Batch 4A: EffectNodeStream virtuals + BuildMixMatrix (34 functions)
// ============================================================================

// FUNCTION: KTSL2 0x1403c6140
const void* EffectNodeStream::GetData() const {
    return NULL;
}

// FUNCTION: KTSL2 0x1403c59b0
uint32_t EffectNodeStream::vfn_02(uint32_t* outId) {
    if (m_state != 3 && m_state != 6) {
        return 0;
    }
    if (m_voiceList.m_count != 0) {
        return 0;
    }
    if (outId != NULL) {
        *outId = m_uC4;
    }
    return 1;
}

// FUNCTION: KTSL2 0x1403b8a40
bool EffectNodeStream::vfn_03(IntrusiveList<StreamDecoderSlot>* list, uint32_t a2, uint32_t a3) {
    if (m_voiceList.m_count > 0) {
        return false;
    }
    if (m_state != 3 && m_state != 6) {
        return false;
    }
    for (StreamDecoderSlot* item = list->PopFront(); item != NULL; item = list->PopFront()) {
        m_voiceList.PushBack(item);
    }
    if (m_trackStates != NULL && EffOwnerBit9(m_owner->m_flags)) {
        if (EffOwnerBit10(m_owner->m_flags) || (m_owner->m_sub278 != NULL && EffIsSpatialMode4To6(((ISpatialCalc*)m_owner->m_sub278)->m_mode48))) {
            for (uint32_t i = 0; i < m_trackCount; ++i) {
                m_trackStates[i].value = -1.0f;
            }
        }
    }
    if (m_u110 == 0) {
        m_u110 = a3;
    }
    m_u104 = a2;
    m_u140 = 0;
    m_state = 4;
    return true;
}

// FUNCTION: KTSL2 0x1403c5130
uint32_t EffectNodeStream::vfn_04(uint32_t* outId) const {
    if (outId != NULL) {
        *outId = m_uC4;
    }
    return m_voiceList.m_count;
}

// FUNCTION: KTSL2 0x1403c60c0
uint32_t EffectNodeStream::vfn_05() const {
    return m_u10c;
}

// FUNCTION: KTSL2 0x1403c5690
uint32_t EffectNodeStream::vfn_06() const {
    return m_u110;
}

// FUNCTION: KTSL2 0x1403c6070
float EffectNodeStream::vfn_07() {
    return -1.0f;
}

// FUNCTION: KTSL2 0x1403b7f90
int32_t EffectNodeStream::vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5) {
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    if (m_state != 0) {
        return -4;
    }
    *(float*)a5 = 1.0f;
    m_u108 = 0;
    m_u10c = 0;
    m_u110 = 0;
    m_u100 = 0;
    m_state = 1;
    return 0;
}

// FUNCTION: KTSL2 0x1403c6590
int32_t EffectNodeStream::vfn_09(void* a1) {
    IntrusiveList<StreamDecoderSlot>* dst = (IntrusiveList<StreamDecoderSlot>*)a1;
    StreamDecoderSlot* slot;
    while ((slot = m_voiceList.PopFront()) != NULL) {
        dst->PushBack(slot);
    }
    m_state = 8;
    return 0;
}

// FUNCTION: KTSL2 0x1403d0dd0
int32_t EffectNodeStream::vfn_10(void* a1, uint32_t a2, uint32_t a3) {
    IntrusiveList<StreamDecoderSlot>* dst = (IntrusiveList<StreamDecoderSlot>*)a1;
    StreamDecoderSlot* slot;
    while ((slot = m_voiceList.PopFront()) != NULL) {
        dst->PushBack(slot);
    }
    switch (m_state) {
    case 3:
    case 4:
        if (m_u110 == 0) {
            m_u110 = a3;
        }
        m_u104 = a2;
        // fall through
    case 5:
        m_state = m_b39 ? 8 : 6;
        break;
    case 1:
    case 2:
    case 6:
    case 7:
    case 8:
        break;
    default:
        return m_state;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d0730
int32_t EffectNodeStream::vfn_11(void* a1, uint32_t a2, float a3, uint32_t a4) {
    (void)a4;
    IntrusiveList<StreamDecoderSlot>* dst = (IntrusiveList<StreamDecoderSlot>*)a1;
    switch (m_state) {
    case 1:
    case 2:
    case 3:
    case 6: {
        StreamDecoderSlot* slot;
        while ((slot = m_voiceList.PopFront()) != NULL) {
            dst->PushBack(slot);
        }
        m_state = 8;
        return 8;
    }
    case 4:
    case 5:
        switch (a2) {
        case 0:
        case 6:
            break;
        case 1:
            *(float*)&m_uF4 = (m_state == 5) ? a3 : 0.0f;
            break;
        default:
            *(float*)&m_uF4 = a3;
            break;
        }
        m_u108 |= 0x10;
        m_b39 = true;
        return m_state;
    case 7:
    case 8:
        return m_state;
    default:
        break;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403cfe70
int32_t EffectNodeStream::vfn_14(float a1, float a2) {
    if (a2 > 0.0f) {
        float sr = (float)m_streamVoice.vfn_06();
        float pitchScale = (a1 == 0.0f) ? 1.0f : exp2f(a1);
        uint32_t samples = (uint32_t)(sr * a2 * pitchScale);
        m_field34 = (float)samples / sr / pitchScale;
    } else {
        m_field34 = 0.0f;
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1403d3210
int32_t EffectNodeStream::vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag) {
    (void)a1;
    (void)a2;
    (void)a4;
    if (outFlag != NULL) {
        *outFlag = false;
    }
    switch (m_state) {
    case 1:
        m_state = 3;
        m_field34 = 0.0f;
        break;
    case 2:
        m_state = 3;
        m_field34 = 0.0f;
        break;
    case 5: {
        m_uFC += a3;
        float pitchScale = (a5 == 0.0f) ? 1.0f : exp2f(a5);
        float total = (float)m_streamVoice.vfn_10() * *(float*)&m_u100;
        float sr = (float)m_streamVoice.vfn_06();
        m_field34 = total / sr / pitchScale;
        if (m_voiceList.m_count == 0) {
            m_state = 8;
        } else if (outFlag != NULL) {
            *outFlag = true;
        }
        break;
    }
    case 6: {
        m_uFC += a3;
        float pitchScale = (a5 == 0.0f) ? 1.0f : exp2f(a5);
        float total = (float)m_streamVoice.vfn_10() * *(float*)&m_u100;
        float sr = (float)m_streamVoice.vfn_06();
        m_field34 = total / sr / pitchScale;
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

// FUNCTION: KTSL2 0x1403c9760
int32_t EffectNodeStream::vfn_16(uint32_t a1, float a2, void* a3, float a4) {
    (void)a1;
    (void)a2;
    (void)a3;
    (void)a4;
    return m_state;
}

// FUNCTION: KTSL2 0x1403c8a30
int32_t EffectNodeStream::vfn_17() {
    return m_state;
}

// FUNCTION: KTSL2 0x1403c4380
int32_t EffectNodeStream::vfn_18(void* a1, float a2) {
    if (m_state != 5) {
        return m_state;
    }
    for (StreamDecoderSlot* slot = m_voiceList.m_head; slot != NULL; slot = slot->m_next) {
        if (slot->m_b40) {
            *(float*)&m_u100 = slot->m_f48;
            m_u104 = slot->m_u4c;
            return 5;
        }
    }
    IntrusiveList<StreamDecoderSlot>* dst = (IntrusiveList<StreamDecoderSlot>*)a1;
    StreamDecoderSlot* slot = m_voiceList.PopFront();
    if (slot != NULL) {
        *(float*)&m_u100 = slot->m_f48;
        m_u104 = slot->m_u4c;
        do {
            dst->PushBack(slot);
            slot = m_voiceList.PopFront();
        } while (slot != NULL);
    }
    if (*(float*)&m_u100 > 0.0f) {
        float pitchScale = (a2 == 0.0f) ? 1.0f : exp2f(a2);
        float total = (float)m_streamVoice.vfn_10() * *(float*)&m_u100;
        float sr = (float)m_streamVoice.vfn_06();
        m_field34 = total / sr / pitchScale;
    } else {
        m_field34 = 0.0f;
    }
    m_state = 8;
    return 8;
}

// FUNCTION: KTSL2 0x1403b9fa0
int32_t EffectNodeStream::vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    (void)a5;
    (void)out1;
    (void)out2;
    if (a1 >= m_trackCount) {
        return -4;
    }
    switch (m_state) {
    case 3:
    case 4:
    case 5:
        break;
    default:
        return 0;
    }
    if (a2 == NULL) {
        return 0;
    }
    float catGain = *(const float*)((const uint8_t*)a2 + 0x50);
    float vol = catGain * a3;
    float dryVol = a4 * *(const float*)&m_uF0 * catGain;
    VoiceTrackSlotEffC* slot = &m_tracks[a1];
    if (slot->f00 != vol) {
        slot->f00 = vol;
        m_u108 |= 1;
    }
    if (slot->f04 != dryVol) {
        slot->f04 = dryVol;
        m_u108 |= 1;
    }
    float env0 = 1.0f;
    float env1 = 1.0f;
    const EffEnvCtx* ctx = (const EffEnvCtx*)a6;
    if (ctx->env != NULL && ctx->f20 > 0.0f) {
        ctx->env->GetEnd(ctx->f08, ctx->f10, ctx->u14, ctx->f18, ctx->f1c, ctx->f20, &env0, &env1);
    }
    env0 *= dryVol;
    env1 *= dryVol;
    if (slot->f08 != env0) {
        slot->f08 = env0;
        m_u108 |= 1;
    }
    if (slot->f0c != env1) {
        slot->f0c = env1;
        m_u108 |= 1;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403bb600
int32_t EffectNodeStream::vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2) {
    (void)a5;
    (void)out1;
    (void)out2;
    if (a1 >= m_trackCount) {
        return -4;
    }
    switch (m_state) {
    case 3:
    case 4:
    case 5:
        break;
    default:
        return 0;
    }
    if (a2 == NULL) {
        return 0;
    }
    const EffEnvCtx* ctx = (const EffEnvCtx*)a6;
    float atten = 1.0f;
    if (ctx->env != NULL) {
        atten = ctx->env->Eval(ctx->f08, ctx->f0c, ctx->u14, ctx->f18, ctx->f1c);
    }
    float catGain = *(const float*)((const uint8_t*)a2 + 0x50);
    float vol = atten * a3 * catGain;
    float dryVol = a4 * *(const float*)&m_uF0 * catGain;
    VoiceTrackSlotEffC* slot = &m_tracks[a1];
    if (slot->f00 != vol) {
        slot->f00 = vol;
        m_u108 |= 1;
    }
    if (slot->f04 != dryVol) {
        slot->f04 = dryVol;
        m_u108 |= 1;
    }
    float env0 = 1.0f;
    float env1 = 1.0f;
    if (ctx->env != NULL && ctx->f20 > 0.0f) {
        ctx->env->GetEnd(ctx->f08, ctx->f10, ctx->u14, ctx->f18, ctx->f1c, ctx->f20, &env0, &env1);
    }
    env0 *= dryVol;
    env1 *= dryVol;
    if (slot->f08 != env0) {
        slot->f08 = env0;
        m_u108 |= 1;
    }
    if (slot->f0c != env1) {
        slot->f0c = env1;
        m_u108 |= 1;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403be200
int32_t EffectNodeStream::vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (!a8) {
        if ((m_b14a & (1u << a1)) != 0) {
            return 0;
        }
    } else {
        m_b14a &= (uint8_t)~(1u << a1);
    }
    VoiceTrackSlotEffC* slot = &m_tracks[a1];
    uint8_t outCount = 0;
    switch (m_state) {
    case 4:
    case 5:
        break;
    default:
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_u108 |= 1;
        }
        return 0;
    }
    if (slot->f00 <= 0.0f && slot->b19 > 0) {
        return 0;
    }
    if (a2 == NULL) {
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_u108 |= 1;
        }
        return -57;
    }
    const uint8_t* cat = *(const uint8_t* const*)((const uint8_t*)a2 + 0x38);
    uint32_t busCount = *(const uint32_t*)(cat + 0x0c);
    if (busCount > m_subCount) {
        busCount = m_subCount;
    }
    uint32_t chMask = (((m_owner->m_flags >> 5) & 1) == 0) ? (uint32_t)(uint8_t)m_streamVoice.m_u4c : 0u;
    const float* busGains = (const float*)(cat + *(const uint32_t*)(cat + 0x14));
    const uint8_t* busModes = cat + *(const uint32_t*)(cat + 0x18);
    const uint8_t* busIds = *(const uint8_t* const*)((const uint8_t*)a2 + 0x60);
    const uint8_t* busChs = *(const uint8_t* const*)((const uint8_t*)a2 + 0x68);
    if (chMask != 0) {
        for (uint32_t i = 0; i < busCount; ++i) {
            uint8_t busIdx = busIds[i];
            float gain = busGains[i];
            uint32_t mode = EffMapBusMode(busModes[i]);
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            TrackSub2C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19 || dst->busIdx != busIdx || dst->gain08 != gain || dst->chCount != ch || dst->f04 != mode) {
                dst->f04 = mode;
                dst->gain08 = gain;
                dst->busIdx = busIdx;
                dst->chCount = ch;
                float ones[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
                for (uint32_t k = 0; k < dst->chCount; ++k) {
                    dst->weights[k] = ones[k];
                }
                m_u108 |= 1;
            }
            ++outCount;
        }
    } else {
        float x = a4;
        float y = a5;
        if (!a7) {
            ((const SpeakerAngleTable*)a3)->CalcPanCoords(x, y, &x, &y, a6 < 8);
        }
        float spread = *(const float*)&m_uF8;
        for (uint32_t i = 0; i < busCount; ++i) {
            TrackSub2C tmp;
            tmp.busIdx = busIds[i];
            tmp.chCount = 0;
            tmp.pad02 = 0;
            tmp.f04 = EffMapBusMode(busModes[i]);
            tmp.gain08 = busGains[i];
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            tmp.chCount = ch;
            float lfeVal = *(const float*)((const uint8_t*)a2 + 0x58);
            if (ch == 8) {
                if (a6 >= 8) {
                    Pan8Ch(tmp.weights, x, y, spread, lfeVal);
                } else {
                    Pan8ChAlt(tmp.weights, x, y, spread, lfeVal);
                }
            } else if (ch == 6) {
                Pan6Ch(tmp.weights, x, y, spread, lfeVal);
            } else if (ch == 2) {
                Pan2Ch(tmp.weights, x, lfeVal);
            } else {
                tmp.weights[0] = 1.0f;
            }
            if (tmp.chCount == 0) {
                continue;
            }
            TrackSub2C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19) {
                dst->busIdx = tmp.busIdx;
                dst->f04 = tmp.f04;
                dst->gain08 = tmp.gain08;
                dst->chCount = tmp.chCount;
                for (uint32_t k = 0; k < dst->chCount; ++k) {
                    dst->weights[k] = tmp.weights[k];
                }
                m_u108 |= 1;
            } else {
                if (dst->busIdx != tmp.busIdx || dst->gain08 != tmp.gain08 || dst->chCount != tmp.chCount || dst->f04 != tmp.f04) {
                    dst->busIdx = tmp.busIdx;
                    dst->f04 = tmp.f04;
                    dst->gain08 = tmp.gain08;
                    dst->chCount = tmp.chCount;
                    m_u108 |= 1;
                }
                if (memcmp(dst->weights, tmp.weights, (size_t)dst->chCount * sizeof(float)) != 0) {
                    for (uint32_t k = 0; k < dst->chCount; ++k) {
                        dst->weights[k] = tmp.weights[k];
                    }
                    m_u108 |= 1;
                }
            }
            ++outCount;
        }
    }
    if (slot->b19 != outCount) {
        slot->b19 = outCount;
        m_u108 |= 1;
    }
    if (slot->u1c != chMask) {
        slot->u1c = chMask;
        m_u108 |= 1;
    }
    m_b14a |= (uint8_t)(1u << a1);
    return 0;
}

// FUNCTION: KTSL2 0x1403c19e0
int32_t EffectNodeStream::vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13) {
    if (a1 >= m_trackCount) {
        return -4;
    }
    if (!a11) {
        if ((m_b14a & (1u << a1)) != 0) {
            return 0;
        }
    } else {
        m_b14a &= (uint8_t)~(1u << a1);
    }
    VoiceTrackSlotEffC* slot = &m_tracks[a1];
    uint8_t outCount = 0;
    switch (m_state) {
    case 4:
    case 5:
        break;
    default:
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_u108 |= 1;
        }
        return 0;
    }
    if (slot->f00 <= 0.0f && slot->b19 > 0) {
        return 0;
    }
    if (a2 == NULL) {
        if (slot->b19 != 0) {
            slot->b19 = 0;
            m_u108 |= 1;
        }
        return -57;
    }
    const uint8_t* cat = *(const uint8_t* const*)((const uint8_t*)a2 + 0x38);
    uint32_t busCount = *(const uint32_t*)(cat + 0x0c);
    if (busCount > m_subCount) {
        busCount = m_subCount;
    }
    uint32_t chMask = (((m_owner->m_flags >> 5) & 1) == 0) ? (uint32_t)(uint8_t)m_streamVoice.m_u4c : 0u;
    const float* busGains = (const float*)(cat + *(const uint32_t*)(cat + 0x14));
    const uint8_t* busModes = cat + *(const uint32_t*)(cat + 0x18);
    const uint8_t* busIds = *(const uint8_t* const*)((const uint8_t*)a2 + 0x60);
    const uint8_t* busChs = *(const uint8_t* const*)((const uint8_t*)a2 + 0x68);
    if (chMask != 0) {
        for (uint32_t i = 0; i < busCount; ++i) {
            uint8_t busIdx = busIds[i];
            float gain = busGains[i];
            uint32_t mode = EffMapBusMode(busModes[i]);
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            TrackSub2C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19 || dst->busIdx != busIdx || dst->gain08 != gain || dst->chCount != ch || dst->f04 != mode) {
                dst->f04 = mode;
                dst->gain08 = gain;
                dst->busIdx = busIdx;
                dst->chCount = ch;
                float ones[8] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
                for (uint32_t k = 0; k < dst->chCount; ++k) {
                    dst->weights[k] = ones[k];
                }
                m_u108 |= 1;
            }
            ++outCount;
        }
    } else {
        const ListenerData* listener = (const ListenerData*)a4;
        ISpatialCalc* calc = (ISpatialCalc*)a5;
        float scaledTime = a8 / listener->m_f160;
        bool hasVel = _mm_movemask_ps(_mm_cmpeq_ps(listener->m_v30, _mm_setzero_ps())) != 0xf;
        if (!calc->vfn_30(a6, scaledTime)) {
            if (hasVel) {
                calc->vfn_60(a6, &listener->m_vE0, &listener->m_vF0, &listener->m_v100, &listener->m_v120, scaledTime);
            } else {
                calc->vfn_58(a6, &listener->m_vE0, &listener->m_v120, scaledTime);
            }
        }
        uint32_t ownerFlags = m_owner->m_flags;
        bool flag9 = ((ownerFlags >> 9) & 1) != 0;
        bool useDelayMode = flag9 && (((ownerFlags >> 10) & 1) != 0 || (uint32_t)(calc->m_mode48 - 4) <= 2);
        float trackDelayVal = 1.0f;
        if (m_trackStates != NULL && flag9) {
            TrackDelayState* td = &m_trackStates[a1];
            SampleRangeTimer* timer = (SampleRangeTimer*)a7;
            if (!useDelayMode) {
                if (td->value < 0.0f) {
                    if (!calc->vfn_b8(a6)) {
                        const __m128* pos = hasVel ? &listener->m_vF0 : &listener->m_vE0;
                        calc->vfn_c0(a6, pos, a9, a12, a13);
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
                        const __m128* pos = hasVel ? &listener->m_vF0 : &listener->m_vE0;
                        calc->vfn_c0(a6, pos, a9, a12, a13);
                    }
                    calc->vfn_c8(a6, &td->value, &td->f04, true);
                    m_owner->m_u2d0 = timer->m_curCount++;
                }
            }
            trackDelayVal = td->value;
        }
        float spread = *(const float*)&m_uF8;
        for (uint32_t i = 0; i < busCount; ++i) {
            TrackSub2C tmp;
            tmp.busIdx = busIds[i];
            tmp.chCount = 0;
            tmp.pad02 = 0;
            tmp.f04 = EffMapBusMode(busModes[i]);
            tmp.gain08 = busGains[i];
            uint8_t ch = EffMapBusChCount(busChs[i]);
            if (ch == 0) {
                continue;
            }
            tmp.chCount = ch;
            float lfeVal = *(const float*)((const uint8_t*)a2 + 0x58);
            if (ch == 8) {
                bool is71 = (a10 < 8);
                if (useDelayMode) {
                    calc->vfn_98(a6, a3, spread, tmp.weights, lfeVal, flag9, is71, false);
                } else {
                    calc->vfn_90(a6, a3, spread, tmp.weights, lfeVal, trackDelayVal, is71, false);
                }
            } else if (ch == 6) {
                if (useDelayMode) {
                    calc->vfn_88(a6, a3, spread, tmp.weights, lfeVal, flag9, false);
                } else {
                    calc->vfn_80(a6, a3, spread, tmp.weights, lfeVal, trackDelayVal, false);
                }
            } else if (ch == 2) {
                if (useDelayMode) {
                    calc->vfn_78(a6, a3, tmp.weights, lfeVal, flag9, false);
                } else {
                    calc->vfn_70(a6, a3, tmp.weights, lfeVal, trackDelayVal, false);
                }
            } else {
                if (useDelayMode) {
                    calc->vfn_68(a6, a3, tmp.weights, lfeVal, flag9);
                } else {
                    reinterpret_cast<SpatialEmitterBase*>(calc)->CalcMonoMixScaled(a6, a3, tmp.weights, lfeVal, trackDelayVal);
                }
            }
            if (tmp.chCount == 0) {
                continue;
            }
            TrackSub2C* dst = &slot->subs[outCount];
            if (outCount >= slot->b19) {
                dst->busIdx = tmp.busIdx;
                dst->f04 = tmp.f04;
                dst->gain08 = tmp.gain08;
                dst->chCount = tmp.chCount;
                for (uint32_t k = 0; k < dst->chCount; ++k) {
                    dst->weights[k] = tmp.weights[k];
                }
                m_u108 |= 1;
            } else {
                if (dst->busIdx != tmp.busIdx || dst->gain08 != tmp.gain08 || dst->chCount != tmp.chCount || dst->f04 != tmp.f04) {
                    dst->busIdx = tmp.busIdx;
                    dst->f04 = tmp.f04;
                    dst->gain08 = tmp.gain08;
                    dst->chCount = tmp.chCount;
                    m_u108 |= 1;
                }
                if (memcmp(dst->weights, tmp.weights, (size_t)dst->chCount * sizeof(float)) != 0) {
                    for (uint32_t k = 0; k < dst->chCount; ++k) {
                        dst->weights[k] = tmp.weights[k];
                    }
                    m_u108 |= 1;
                }
            }
            ++outCount;
        }
    }
    if (slot->b19 != outCount) {
        slot->b19 = outCount;
        m_u108 |= 1;
    }
    if (slot->u1c != chMask) {
        slot->u1c = chMask;
        m_u108 |= 1;
    }
    m_b14a |= (uint8_t)(1u << a1);
    return 0;
}

// FUNCTION: KTSL2 0x1403c2a40
int32_t EffectNodeStream::vfn_23(float a1) {
    switch (m_state) {
    case 4:
    case 5:
        if (m_f134 != 1.0f) {
            m_u108 |= 2;
            m_f134 = 1.0f;
        }
        if (m_f130 != a1) {
            m_u108 |= 2;
            m_f130 = a1;
        }
        break;
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c34b0
int32_t EffectNodeStream::vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6) {
    switch (m_state) {
    case 4:
    case 5: {
        float doppler = 1.0f;
        if (a5) {
            const ListenerData* listener = (const ListenerData*)a1;
            ISpatialCalc* calc = (ISpatialCalc*)a2;
            if (!calc->vfn_a0(a3)) {
                float scaledTime = a6 / listener->m_f160;
                bool isZero = DirectX::XMVector4Equal(listener->m_v30, DirectX::g_XMZero);
                if (!calc->vfn_30(a3, scaledTime)) {
                    if (!isZero) {
                        calc->vfn_60(a3, &listener->m_vE0, &listener->m_vF0, &listener->m_v100, &listener->m_v120, scaledTime);
                    } else {
                        calc->vfn_58(a3, &listener->m_vE0, &listener->m_v120, scaledTime);
                    }
                }
                doppler = calc->vfn_a8(a3, &listener->m_vE0, &listener->m_v110, listener->m_f174, listener->m_f170);
            } else {
                doppler = calc->vfn_b0(a3, listener->m_f174, listener->m_f170);
            }
        }
        if (m_f134 != doppler) {
            m_u108 |= 2;
            m_f134 = doppler;
        }
        if (m_f130 != a4) {
            m_u108 |= 2;
            m_f130 = a4;
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d18d0
int32_t EffectNodeStream::vfn_25(float a1, float a2) {
    (void)a1;
    (void)a2;
    return 0;
}

// FUNCTION: KTSL2 0x1403d1450
int32_t EffectNodeStream::vfn_26(float a1, float a2, bool a3) {
    switch (m_state) {
    case 4:
    case 5: {
        float lpf = a1;
        if (m_trackStates != NULL && a3) {
            float tdLpf = m_trackStates[0].f04;
            if (lpf > 0.0f) {
                if (tdLpf > 0.0f && tdLpf < lpf) {
                    lpf = tdLpf;
                }
            } else {
                lpf = tdLpf;
            }
        }
        if (m_f138 != lpf) {
            m_u108 |= 4;
            m_f138 = lpf;
        }
        if (m_f13c != a2) {
            m_u108 |= 8;
            m_f13c = a2;
        }
        break;
    }
    default:
        break;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403b8160
void EffectNodeStream::vfn_27(void* a1, void* a2, uint32_t a3, bool a4) {
    PriorityVoiceList* list = (PriorityVoiceList*)a2;
    for (StreamDecoderSlot* slot = m_voiceList.m_head; slot != NULL; slot = slot->m_next) {
        list->InsertSorted(a1, this, slot, m_u10c, a3, a4, -1.0f);
    }
}

// FUNCTION: KTSL2 0x1403c70c0
void EffectNodeStream::vfn_28(float a1) {
    (void)a1;
    switch (m_state) {
    case 4:
    case 5:
        m_u108 |= 1;
        break;
    default:
        break;
    }
}

// FUNCTION: KTSL2 0x1403cecc0
int32_t EffectNodeStream::vfn_29(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6) {
    if (m_u140 == 0) {
        bool allClear = true;
        for (StreamDecoderSlot* slot = m_voiceList.m_head; slot != NULL; slot = slot->m_next) {
            if (slot->m_b40) {
                StreamCmdPacket* cmd = &((StreamCmdPacket*)a3)[slot->m_slotIdx];
                slot->RequestStop(cmd);
                allClear = false;
            } else if (slot->m_b41 || slot->m_p70 != NULL) {
                if (slot->DetachAll() == -2) {
                    allClear = false;
                }
            }
        }
        if (!allClear) {
            return 0;
        }
        for (StreamDecoderSlot* slot = m_voiceList.m_head; slot != NULL; slot = slot->m_next) {
            slot->ResetRingCounters();
        }
        m_u140 = 1;
    }
    StreamDecoderSlot* slot = m_voiceList.m_head;
    if (m_u140 == 1) {
        m_u140 = 2;
    }
    if (m_u140 == 2) {
        int32_t err = slot->SetExternalDecoder((IDecoder*)&m_streamVoice);
        if (err != 0) {
            slot->DetachAll();
            return err;
        }
        m_u140 = 3;
    }
    if (m_u140 == 3) {
        int32_t err = slot->CheckDecoderState();
        if (err == -2) {
            return 0;
        }
        if (err != 0) {
            slot->DetachAll();
            return err;
        }
        uint32_t tracks = (a1 > m_trackCount) ? m_trackCount : a1;
        IDecoder* dec = slot->m_p70;
        uint32_t codec = dec->GetCodec();
        if (codec == 0) {
            slot->DetachAll();
            return -4;
        }
        StreamCmdPacket* cmd = &((StreamCmdPacket*)a3)[slot->m_slotIdx];
        uint32_t channels = dec->GetChannels();
        uint32_t subCh = dec->GetSubChCount();
        uint32_t sr = dec->GetSampleRate();
        uint32_t totalSamples = dec->GetTotalSamples();
        uint32_t loopStart = 0;
        uint32_t loopLen = 0;
        dec->GetLoopInfo(&loopStart, &loopLen);
        float gain = m_owner->m_f290;
        cmd->codec = codec;
        cmd->channels = channels;
        cmd->totalSamples = totalSamples;
        cmd->sampleRate = sr;
        cmd->loopStart = (loopLen > 0) ? loopStart : 0xffffffffu;
        cmd->curSample = dec->GetCurSample();
        cmd->u20 = 0;
        cmd->delaySamples = 0;
        cmd->subChCount = subCh;
        if (cmd->codec == 0x1002u) {
            dec->GetExtraInfo(cmd->extra, 0x20);
        } else if (cmd->codec == 0x1000u) {
            dec->GetExtraInfo(cmd->extra, 0x10);
        }
        cmd->fadeOutSec = *(const float*)&m_uF4;
        cmd->pitchRatio = exp2f(m_f130) * m_f134;
        cmd->lpf = m_f138;
        cmd->hpf = m_f13c;
        cmd->trackGainMask = (1u << subCh) - 1u;
        for (uint32_t i = 0; i < subCh; ++i) {
            cmd->trackGains[i] = 1.0f;
        }
        float scale1 = 1.0f;
        float scale2 = 1.0f;
        if (tracks > 1) {
            const MixerGainCfg* cfg = (const MixerGainCfg*)a2;
            float diff = 1.0f - s_effInvSqrtN[tracks - 2];
            scale1 = 1.0f - diff * cfg->m_fA84;
            scale2 = 1.0f - diff * cfg->m_fA88;
        }
        if (BuildMixMatrix(tracks, cmd, channels, gain, a6, scale1, scale2) != 0) {
            cmd->mixInChCount = channels;
            uint32_t curSample = dec->GetCurSample();
            slot->m_b40 = true;
            slot->m_p38 = NULL;
            slot->m_b42 = false;
            slot->m_b43 = false;
            slot->m_b44 = false;
            slot->m_b45 = false;
            slot->m_b46 = false;
            slot->m_f50 = 1.0f;
            float progress = (float)curSample / (float)totalSamples;
            slot->m_f48 = progress;
            slot->m_u4c = a4;
            *(float*)&m_u100 = progress;
            m_u104 = a4;
            cmd->flags = 1;
            if (m_b148) {
                cmd->delaySamples = m_u144 + m_uFC;
                cmd->flags = 0x1000001u;
            }
            if (gain <= 0.0f) {
                slot->RequestPause(cmd);
            }
            m_u10c = a5;
            m_u108 = 0;
            m_b38 = a6;
            m_b148 = false;
            m_u140 = 4;
        } else {
            slot->DetachAll();
            return -4;
        }
    }
    if (m_u140 == 4) {
        int32_t err = slot->DecodeAvailable();
        if (err == 0) {
            err = slot->CheckReadyFlag();
            if (err == -2) {
                return 0;
            }
        }
        if (err != 0) {
            slot->DetachAll();
            return err;
        }
    }
    m_state = 5;
    m_u140 = 5;
    return 0;
}

// FUNCTION: KTSL2 0x1403d3c60
int32_t EffectNodeStream::vfn_30(uint32_t a1, void* a2, void* a3, bool a4) {
    uint32_t tracks = (a1 > m_trackCount) ? m_trackCount : a1;
    StreamDecoderSlot* slot = m_voiceList.m_head;
    if (slot == NULL) {
        return -4;
    }
    StreamCmdPacket* cmd = &((StreamCmdPacket*)a3)[slot->m_slotIdx];
    if ((m_u108 & 0x10) != 0) {
        float fadeOut = *(const float*)&m_uF4;
        if (fadeOut <= 0.0f) {
            slot->RequestStop(cmd);
        } else {
            slot->RequestFadeOut(cmd, fadeOut);
        }
    }
    if (!slot->m_b40) {
        m_u108 = 0;
        return -46;
    }
    float gain = m_owner->m_f290;
    if ((m_b38 && !a4) || (!m_b38 && a4)) {
        m_u108 |= 1;
    }
    if ((m_u108 & 1) != 0) {
        uint32_t channels = slot->m_p70->GetChannels();
        float scale1 = 1.0f;
        float scale2 = 1.0f;
        if (tracks > 1) {
            const MixerGainCfg* cfg = (const MixerGainCfg*)a2;
            float diff = 1.0f - s_effInvSqrtN[tracks - 2];
            scale1 = 1.0f - diff * cfg->m_fA84;
            scale2 = 1.0f - diff * cfg->m_fA88;
        }
        if (BuildMixMatrix(tracks, cmd, channels, gain, a4, scale1, scale2) != 0) {
            cmd->flags |= 0x200;
            cmd->mixInChCount = channels;
        }
    }
    if ((m_u108 & 2) != 0) {
        float pitchRatio = exp2f(m_f130) * m_f134;
        cmd->flags |= 0x80;
        cmd->pitchRatio = pitchRatio;
    }
    if ((m_u108 & 4) != 0) {
        cmd->lpf = m_f138;
        cmd->flags |= 0x400;
    }
    if ((m_u108 & 8) != 0) {
        cmd->hpf = m_f13c;
        cmd->flags |= 0x800;
    }
    m_b38 = a4;
    m_u108 = 0;
    if (slot->m_b43) {
        if (gain > 0.0f) {
            slot->RequestResume(cmd);
        }
    } else if (gain == 0.0f) {
        slot->RequestPause(cmd);
    }
    return slot->DecodeAvailable();
}

// FUNCTION: KTSL2 0x1403c6800
int32_t EffectNodeStream::vfn_32() {
    return 0;
}

// FUNCTION: KTSL2 0x1403cd9e0
int32_t EffectNodeStream::vfn_35(uint32_t a1) {
    switch (m_state) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        m_b148 = true;
        m_b149 = true;
        m_u144 = a1;
        return 0;
    case 7:
    case 8:
        return -46;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403c5630
bool EffectNodeStream::vfn_36(float* out1, uint32_t* out2) {
    switch (m_state) {
    case 5:
    case 6:
        if (out1 != NULL) {
            *out1 = *(const float*)&m_u100;
        }
        if (out2 != NULL) {
            *out2 = m_u104;
        }
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x1403c53f0
bool EffectNodeStream::vfn_37(uint32_t* out1) {
    switch (m_state) {
    case 5:
    case 6:
        if (out1 != NULL) {
            *out1 = *(const uint32_t*)&m_f130;
        }
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x1403c4ea0
void EffectNodeStream::vfn_38(bool a1) {
    if (m_state != 8 && m_trackStates != NULL && a1) {
        for (uint32_t i = 0; i < m_trackCount; ++i) {
            m_trackStates[i].value = -1.0f;
            m_trackStates[i].f04 = 0.0f;
        }
    }
}

#define KTSL2_FILL_STREAM_MIX_MATRIX(DST, CASE2_STMTS) \
    do { \
        uint32_t orderMode = m_streamVoice.m_format & 0xf000u; \
        for (uint32_t inCh = 0; inCh < inChCount; ++inCh) { \
            int32_t chIdx = MapChannelIndex(inChCount, slot->u1c, inCh, orderMode); \
            if (out->chCount == 1) { \
                switch (chIdx) { \
                case 0: \
                case 1: \
                case 2: \
                case 4: \
                case 5: \
                case 6: \
                case 7: \
                    (DST)[inCh] = g; \
                    break; \
                default: \
                    break; \
                } \
            } else if (out->chCount == 2) { \
                switch (chIdx) { \
                case 0: \
                    (DST)[inCh] = g; \
                    break; \
                case 1: \
                    (DST)[inChCount + inCh] = g; \
                    break; \
                case 2: { \
                    CASE2_STMTS \
                    break; \
                } \
                case 4: \
                case 6: \
                    (DST)[inCh] = g * 0.7071067690849304f; \
                    break; \
                case 5: \
                case 7: \
                    (DST)[inChCount + inCh] = g * 0.7071067690849304f; \
                    break; \
                default: \
                    break; \
                } \
            } else if (out->chCount == 6) { \
                switch (chIdx) { \
                case 0: \
                case 1: \
                case 2: \
                case 3: \
                case 4: \
                case 5: \
                    (DST)[inChCount * (uint32_t)chIdx + inCh] = g; \
                    break; \
                case 6: \
                    (DST)[4 * inChCount + inCh] = g; \
                    break; \
                case 7: \
                    (DST)[5 * inChCount + inCh] = g; \
                    break; \
                default: \
                    break; \
                } \
            } else if (out->chCount == 8) { \
                if ((uint32_t)chIdx <= 7) { \
                    (DST)[inChCount * (uint32_t)chIdx + inCh] = g; \
                } \
            } \
        } \
    } while (0)

// FUNCTION: KTSL2 0x1403cc9a0
int32_t EffectNodeStream::BuildMixMatrix(uint32_t trackCount, StreamCmdPacket* cmd, uint32_t inChCount, float gain, bool flag, float scale1, float scale2) {
    cmd->busCount = 0;
    for (uint32_t subIdx = 0; subIdx < m_subCount; ++subIdx) {
        if (cmd->busCount >= cmd->maxBuses) {
            break;
        }
        StreamMixBusOut* out = &cmd->buses[cmd->busCount];
        bool squared = false;
        out->busIdx = -1;
        for (uint32_t trkIdx = 0; trkIdx < trackCount; ++trkIdx) {
            const VoiceTrackSlotEffC* slot = &m_tracks[trkIdx];
            if (subIdx >= slot->b19) {
                continue;
            }
            const TrackSub2C* sub = &slot->subs[subIdx];
            float clampedVol = (4.0f < slot->f00) ? 4.0f : slot->f00;
            float g = (gain * sub->gain08) * clampedVol;
            if (scale1 < 1.0f || scale2 < 1.0f) {
                if (g >= 1.0f) {
                    g *= scale2;
                } else {
                    g *= (scale2 - scale1) * g + scale1;
                }
            }
            if (sub->f04 == 1) {
                g *= slot->f04;
            } else if (sub->f04 == 2) {
                g *= slot->f08;
            } else if (sub->f04 == 3) {
                g *= slot->f0c;
            }
            if (out->busIdx == -1) {
                out->busIdx = (int8_t)sub->busIdx;
                out->chCount = sub->chCount;
                out->f08 = 1.0f;
                if (flag || g <= 0.0f) {
                    memset(out->gains, 0, (size_t)inChCount * (size_t)out->chCount * sizeof(float));
                } else if (slot->u1c != 0) {
                    memset(out->gains, 0, (size_t)inChCount * (size_t)out->chCount * sizeof(float));
                    KTSL2_FILL_STREAM_MIX_MATRIX(out->gains, out->gains[inChCount + inCh] = g * 0.7071067690849304f; out->gains[inCh] = g * 0.7071067690849304f;);
                } else {
                    float* dst = out->gains;
                    for (uint32_t oc = 0; oc < out->chCount; ++oc) {
                        for (uint32_t ic = 0; ic < inChCount; ++ic) {
                            *dst++ = g * sub->weights[oc];
                        }
                    }
                }
            } else if (!(flag || g <= 0.0f)) {
                if (!squared) {
                    for (uint32_t k = 0; k < inChCount * out->chCount; ++k) {
                        out->gains[k] *= out->gains[k];
                    }
                    squared = true;
                }
                float tmp[64] = { 0.0f };
                if (slot->u1c != 0) {
                    KTSL2_FILL_STREAM_MIX_MATRIX(tmp, tmp[inCh] = g * 0.7071067690849304f; tmp[inChCount + inCh] = g * 0.7071067690849304f;);
                } else {
                    float* dst = tmp;
                    for (uint32_t oc = 0; oc < out->chCount; ++oc) {
                        for (uint32_t ic = 0; ic < inChCount; ++ic) {
                            *dst++ = g * sub->weights[oc];
                        }
                    }
                }
                for (uint32_t k = 0; k < inChCount * out->chCount; ++k) {
                    out->gains[k] += tmp[k] * tmp[k];
                }
            }
        }
        if (squared) {
            for (uint32_t k = 0; k < inChCount * out->chCount; ++k) {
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
#undef KTSL2_FILL_STREAM_MIX_MATRIX

// ============================================================================
// Batch 4B: StreamVoiceObj::AcquireWriteBlock + EffectOwner methods (18 funcs)
// ============================================================================

// FUNCTION: KTSL2 0x1403c59f0
int32_t StreamVoiceObj::AcquireWriteBlock(uint8_t** outPtr, bool noDrop) {
    DspScopedLock lock(&m_lock);
    if (m_bEof) {
        return -49;
    }
    if (m_queuedBlocks >= m_blockCount) {
        if (noDrop) {
            return -2;
        }
        m_blocks[m_readIdx].validSize = 0;
        m_readIdx = (m_readIdx + 1) % m_blockCount;
        --m_queuedBlocks;
    }
    if (outPtr != NULL) {
        uint32_t writeIdx = (m_readIdx + m_queuedBlocks) % m_blockCount;
        *outPtr = m_blocks[writeIdx].ptr;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403b5a50
int32_t EffectOwner::StartPlay(uint32_t sampleRate, void* rng, RefCountedAsset** outP270, SoundOwnerSub278** outP278, AssetBankMap* overrideBank) {
    if (m_state != 0) {
        return -4;
    }
    if ((m_holder120.m_dirty & 1) != 0) {
        IntrusiveList<StreamDecoderSlot> dummy;
        for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            node->vfn_09(&dummy);
        }
        return -46;
    }
    uint32_t key;
    if (m_type50 != 3) {
        if ((m_flags & 4) == 0 && m_bankAsset != NULL) {
            key = m_bankAsset->m_id30;
        } else {
            key = 0;
        }
    } else if (m_tree.m_root != NULL) {
        key = ((EffectNodeStream*)m_tree.m_root)->m_streamId;
    } else {
        key = 0;
    }
    RefCountedAsset* ovr = overrideBank->m_root;
    while (ovr != NULL) {
        if (ovr->m_id30 == key) {
            break;
        }
        if (key < ovr->m_id30) {
            ovr = ovr->m_left;
        } else {
            ovr = ovr->m_right;
        }
    }
    bool anyActive = false;
    float maxDur = 0.0f;
    for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        float dur = 0.0f;
        if (node->vfn_08(sampleRate, rng, ovr, 0.0f, &dur) != 0) {
            IntrusiveList<StreamDecoderSlot> dummy;
            for (EffectNodeBase* n = m_tree.m_root; n != NULL; n = n->m_nextSibling) {
                n->vfn_09(&dummy);
            }
            return -46;
        }
        if (dur > maxDur) {
            maxDur = dur;
        }
        if (node->GetState() != 8) {
            anyActive = true;
        }
    }
    if (!anyActive) {
        return -46;
    }
    m_holder1d0.m_f0c = maxDur;
    float seekSec;
    if ((m_holder120.m_dirty & 0x800) != 0) {
        m_holder178.Set800(m_holder120.m_f54);
        seekSec = m_holder120.m_f54;
    } else {
        seekSec = m_f100;
        if (seekSec > 0.0f && (m_flags & 0x80) == 0) {
            seekSec *= maxDur;
        }
    }
    if (seekSec > 0.0f) {
        bool seekActive = false;
        float minNeg = 0.0f;
        float maxPos = -1.0f;
        for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            if (node->vfn_14(0.0f, seekSec) != 8) {
                seekActive = true;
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
        if (!seekActive) {
            return -46;
        }
    } else {
        m_holder1d0.m_f10 = 0.0f;
    }
    if ((m_holder120.m_dirty & 2) != 0) {
        m_holder178.Set02(m_holder120.m_f0c, m_holder120.m_f10);
        if (m_holder120.m_f10 > 0.0f) {
            m_holder1d0.Set02(m_holder120.m_f0c, (uint32_t)((float)sampleRate * m_holder120.m_f10));
        } else {
            m_holder1d0.Set02(m_holder120.m_f0c, 0);
        }
    }
    if ((m_holder120.m_dirty & 4) != 0) {
        m_holder178.Set04(m_holder120.m_f14, m_holder120.m_f18);
        if (m_holder120.m_f18 > 0.0f) {
            m_holder1d0.Set04(m_holder120.m_f14, (uint32_t)((float)sampleRate * m_holder120.m_f18));
        } else {
            m_holder1d0.Set04(m_holder120.m_f14, 0);
        }
    }
    if ((m_holder120.m_dirty & 8) != 0) {
        m_holder178.Set08(m_holder120.m_f1c, m_holder120.m_f20);
        if (m_holder120.m_f20 > 0.0f) {
            m_holder1d0.Set08(m_holder120.m_f1c, (uint32_t)((float)sampleRate * m_holder120.m_f20));
        } else {
            m_holder1d0.Set08(m_holder120.m_f1c, 0);
        }
    }
    if ((m_holder120.m_dirty & 0x10) != 0) {
        m_holder178.Set10(m_holder120.m_f24, m_holder120.m_f28);
        if (m_holder120.m_f28 > 0.0f) {
            m_holder1d0.Set10(m_holder120.m_f24, (uint32_t)((float)sampleRate * m_holder120.m_f28));
        } else {
            m_holder1d0.Set10(m_holder120.m_f24, 0);
        }
    }
    if ((m_holder120.m_dirty & 0x20) != 0) {
        m_holder178.SetAsset(m_holder120.m_p30);
        *outP270 = m_holder1d0.SetAsset(m_holder120.m_p30);
    }
    if ((m_holder120.m_dirty & 0x40) != 0) {
        m_holder178.SetSub278(m_holder120.m_p38);
        *outP278 = m_holder1d0.SetSub278(m_holder120.m_p38);
    }
    if ((m_holder120.m_dirty & 0x400) != 0) {
        m_holder178.Set400(m_holder120.m_f40, true);
        m_i2b8 = (int32_t)((float)sampleRate * m_holder120.m_f40);
        m_i2bc = -1;
    }
    if ((m_holder120.m_dirty & 0x80) != 0) {
        m_holder178.Set80(m_holder120.m_p48);
        m_holder1d0.Set80(m_holder120.m_p48);
    }
    if ((m_holder120.m_dirty & 0x100) != 0) {
        m_holder178.Set100(m_holder120.m_f50);
        m_holder1d0.Set100((uint32_t)((float)sampleRate * m_holder120.m_f50));
    } else if ((m_holder120.m_dirty & 0x200) != 0) {
        m_holder178.Set200(m_holder120.m_f50);
        m_holder1d0.Set200((uint32_t)((float)sampleRate * m_holder120.m_f50));
    }
    m_holder120.m_dirty = 0;
    m_holder178.m_dirty = 0;
    if (m_busPending.dirtyMask != 0) {
        for (uint32_t i = 0; i < 8; ++i) {
            if ((m_busPending.dirtyMask & (1u << i)) != 0) {
                m_busStage.SetBusGain(i, m_busPending.gainA[i], m_busPending.gainB[i]);
                if (m_busPending.gainB[i] > 0.0f) {
                    m_busRamps.SetRamp(i, m_busPending.gainA[i], (uint32_t)((float)sampleRate * m_busPending.gainB[i]));
                } else {
                    m_busRamps.SetRamp(i, m_busPending.gainA[i], 0);
                }
            }
        }
        m_busPending.dirtyMask = 0;
        m_busStage.dirtyMask = 0;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403b8230
int32_t EffectOwner::CommitAudioParams(uint32_t sampleRate, RefCountedAsset** outP270, SoundOwnerSub278** outP278, uint32_t busMask, bool flag1, bool flag2) {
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
                sub278Changed = (m_sub278 != m_holder178.m_p38);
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
        if (m_busStage.dirtyMask != 0) {
            for (uint32_t i = 0; i < 8; ++i) {
                if ((m_busStage.dirtyMask & (1u << i)) != 0) {
                    if (m_busStage.gainB[i] > 0.0f) {
                        m_busRamps.SetRamp(i, m_busStage.gainA[i], (uint32_t)((float)sampleRate * m_busStage.gainB[i]));
                    } else {
                        m_busRamps.SetRamp(i, m_busStage.gainA[i], 0);
                    }
                }
            }
            m_busStage.dirtyMask = 0;
        }
        for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            node->vfn_38(sub278Changed);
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

// FUNCTION: KTSL2 0x1403c4840
int32_t EffectOwner::FlushPendingParams(RefCountedAsset** out1, SoundOwnerSub278** out2) {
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
        if (m_busPending.dirtyMask != 0) {
            for (uint32_t i = 0; i < 8; ++i) {
                if ((m_busPending.dirtyMask & (1u << i)) != 0) {
                    m_busStage.SetBusGain(i, m_busPending.gainA[i], m_busPending.gainB[i]);
                }
            }
            m_busPending.dirtyMask = 0;
        }
        return 0;
    case 3:
        return 0;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1403c4f90
int32_t EffectOwner::Cleanup(RefCountedAsset** outAsset, RefCountedAsset** outP270, SoundOwnerSub278** outP278) {
    for (EffectNodeBase* cur = m_tree.m_root; cur != NULL; cur = m_tree.m_root) {
        DestroySubtree(cur);
    }
    if (m_holder1d0.m_asset != NULL) {
        if (_InterlockedExchangeAdd(&m_holder1d0.m_asset->m_refCount, -1) == 1 && outP270 != NULL) {
            *outP270 = m_holder1d0.m_asset;
        }
        m_holder1d0.m_asset = NULL;
    }
    if (m_sub278 != NULL) {
        if (_InterlockedExchangeAdd(&m_sub278->m_refCount, -1) == 1 && outP278 != NULL) {
            *outP278 = m_sub278;
        }
        m_sub278 = NULL;
    }
    if (outAsset != NULL && (((uint8_t)(m_flags >> 2)) & 1u) == 0) {
        *outAsset = m_bankAsset;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c56a0
EffectNodeBase* EffectOwner::FindActiveVoiceNode(uint32_t* outId) {
    EffectNodeBase* node = m_tree.m_root;
    while (node != NULL) {
        if (node->vfn_04(outId) != 0) {
            return node;
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            EffectNodeBase* p = node->m_parent;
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

// FUNCTION: KTSL2 0x1403c5760
const EffectNodeBase* EffectOwner::FindActiveVoiceNode(uint32_t* outId) const {
    const EffectNodeBase* node = m_tree.m_root;
    while (node != NULL) {
        if (node->vfn_04(outId) != 0) {
            return node;
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            const EffectNodeBase* p = node->m_parent;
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

static __forceinline bool CheckByteBit4(const uint8_t& v) {
    return ((uint8_t)(*(const volatile uint8_t*)&v >> 4) & 1) != 0;
}

// FUNCTION: KTSL2 0x1403c5d00
float EffectOwner::GetPriorityScore() const {
    if (m_state != 2) {
        return 0.0f;
    }
    if (((uint8_t)(m_flags78_16 >> 4) & 1) == 0) {
        return -1.0f;
    }
    if (m_f290 <= 0.0f) {
        return m_tree.m_root->vfn_07() * 0.0001f;
    }
    return m_tree.m_root->vfn_07();
}

// FUNCTION: KTSL2 0x1403c6150
int32_t EffectOwner::StopAll(void* a1, bool immediate) {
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
        for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            node->vfn_09(a1);
        }
        return 0;
    }
    bool allDone = true;
    for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        if (node->vfn_11(a1, 1, 0.1f, 0) != 8) {
            allDone = false;
        }
    }
    return allDone ? 0 : -2;
}

// FUNCTION: KTSL2 0x1403c6270
int32_t EffectOwner::StopNode(EffectNodeBase* node, void* a1, bool immediate) {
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
        node->vfn_09(a1);
    } else if (node->vfn_11(a1, 1, 0.1f, 0) != 8) {
        if (node->m_parent != NULL) {
            node->m_parent->vfn_17();
        }
        return -2;
    }
    if (node->m_parent != NULL) {
        node->m_parent->vfn_17();
    }
    for (EffectNodeBase* n = m_tree.m_root; n != NULL; n = n->m_nextSibling) {
        if (n->GetState() != 8) {
            return -2;
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403c6630
int32_t EffectOwner::ReleaseAssets() {
    if ((m_flags & 4) != 0) {
        return 0;
    }
    if (m_state != 3 && m_state != 4) {
        return -2;
    }
    for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        node->vfn_32();
    }
    if (m_bankAsset != NULL) {
        _InterlockedDecrement(&m_bankAsset->m_refCount);
    }
    m_flags |= 4;
    return 0;
}

// FUNCTION: KTSL2 0x1403c68d0
int32_t EffectOwner::ReleaseUnusedBanks(EffAssetBankMap* bankMap, EffAssetFreeList* freeList) {
    if (m_state == 2) {
        return -2;
    }
    EffectNodeBase* node = m_tree.m_root;
    while (node != NULL) {
        RefCountedAsset* asset = node->vfn_33();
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
            EffectNodeBase* p = node->m_parent;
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

// FUNCTION: KTSL2 0x1403c6b60
bool EffectOwner::CheckMemorySafe(uintptr_t start, uintptr_t end) const {
    const EffectNodeBase* node = FindActiveVoiceNode(NULL);
    while (node != NULL) {
        if (node->GetState() == 4) {
            if (!const_cast<EffectNodeBase*>(node)->vfn_31(start, end)) {
                return false;
            }
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            const EffectNodeBase* p = node->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                return true;
            }
            node = p->m_nextSibling;
        }
        while (node != NULL) {
            if (node->vfn_04(NULL) != 0) {
                break;
            }
            if (node->m_firstChild != NULL) {
                node = node->m_firstChild;
            } else if (node->m_nextSibling != NULL) {
                node = node->m_nextSibling;
            } else {
                const EffectNodeBase* p = node->m_parent;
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

// FUNCTION: KTSL2 0x1403c70e0
void EffectOwner::ApplySpatialAndFilters(const ListenerData* listeners, void* timer, void* a3, void* panner, uint32_t deltaSamples, uint32_t a6, uint32_t outChCount) {
    if (m_state != 2) {
        return;
    }
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        uint8_t bus = m_trackBusMap[i];
        const ListenerData* listener = &listeners[bus];
        bool needUpdate = (m_flags & (0x100000u << bus)) == 0;
        SoundOwnerSub278* sub = m_sub278;
        for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            if (sub != NULL) {
                node->vfn_22(i, m_holder1d0.m_asset, panner, (void*)listener, sub, bus, timer, 0.0f, a3, outChCount, needUpdate, deltaSamples, a6);
            } else {
                node->vfn_21(i, m_holder1d0.m_asset, panner, 0.0f, 0.0f, outChCount, false, needUpdate);
            }
        }
    }
    m_flags |= 0xf00000u;
    if (m_trackCount > 0) {
        SoundOwnerSub278* sub = m_sub278;
        if (sub != NULL) {
            bool dopplerFlag = ((m_flags >> 12) & 1) != 0;
            uint8_t bus0 = m_trackBusMap[0];
            const ListenerData* listener0 = &listeners[bus0];
            for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                node->vfn_24((void*)listener0, sub, m_trackBusMap[0], m_holder1d0.m_ramp40.m_cur, dopplerFlag, 0.0f);
                node->vfn_25(1.0f, 1.0f);
            }
        } else {
            for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                node->vfn_23(m_holder1d0.m_ramp40.m_cur);
                node->vfn_25(1.0f, 1.0f);
            }
        }
    }
    uint16_t flags78 = m_flags78_16;
    if (((flags78 >> 5) & 1) != 0) {
        SoundOwnerSub278* sub = m_sub278;
        bool useTrackDelayLpf = false;
        float lpf = 0.0f;
        if (sub != NULL) {
            if (((uint8_t)(flags78 >> 3) & 1) != 0) {
                for (uint32_t i = 0; i < m_trackCount; ++i) {
                    uint8_t bus = m_trackBusMap[i];
                    float scale = listeners[bus].m_f164;
                    float dist = sub->vfn_40(bus);
                    float airLpf = 210000.0f / (dist * scale * 0.35f + 11.0f) + 700.0f;
                    if (lpf <= 0.0f) {
                        lpf = airLpf;
                    } else {
                        lpf = (airLpf > lpf) ? airLpf : lpf;
                    }
                }
            }
            if ((m_flags & 0x200) != 0) {
                useTrackDelayLpf = true;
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
        for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            node->vfn_26(lpf, hpf, useTrackDelayLpf);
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
            for (uint32_t i = 0; i < 8; ++i) {
                if (m_busRamps.ramps[i].m_dur > 0) {
                    m_busRamps.ramps[i].Step(deltaSamples);
                }
            }
        }
    }
}

static __forceinline int32_t EffCheckBudgetRange(const EnvBudget* budget, uint32_t cur) {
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

// FUNCTION: KTSL2 0x1403c77a0
int32_t EffectOwner::Update(uint32_t sampleRate, const ListenerData* listeners, EnvBudget* budget, void* envObj, uint32_t curSample, uint32_t deltaSamples, float envTime, void* freeList) {
    if (m_state != 2) {
        return -4;
    }
    bool allDone = false;
    float masterGain = m_ramp298.m_cur;
    if ((m_holder1d0.m_dirty & 2) != 0) {
        allDone = true;
        for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            if (node->vfn_16(sampleRate, m_f2c0, freeList, 0.0f) != 8) {
                allDone = false;
            }
        }
    }
    if (!allDone) {
        if ((m_holder1d0.m_dirty & 1) != 0) {
            uint32_t stopMode = m_holder1d0.m_u04;
            if ((uint32_t)(stopMode - 6) <= 4) {
                m_b338 = true;
            }
            if (m_b338 && masterGain <= 0.0f) {
                stopMode = 1;
            }
            allDone = true;
            for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                float fade = (stopMode != 1) ? m_holder1d0.m_f08 : 0.0f;
                if (node->vfn_11(freeList, stopMode, fade, sampleRate) != 8) {
                    allDone = false;
                }
            }
        } else if (masterGain > 0.0f) {
            if (m_i2b8 >= 0 && m_i2bc < m_i2b8) {
                if (m_i2bc < 0) {
                    m_i2bc = (int32_t)deltaSamples;
                } else {
                    m_i2bc += (int32_t)deltaSamples;
                }
                if (m_i2bc >= m_i2b8) {
                    allDone = true;
                    for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                        if (node->vfn_11(freeList, 0, 0.0f, sampleRate) != 8) {
                            allDone = false;
                        }
                    }
                }
            }
        } else if (m_b338) {
            allDone = true;
            for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                if (node->vfn_11(freeList, 1, 0.0f, sampleRate) != 8) {
                    allDone = false;
                }
            }
        }
    }
    m_holder1d0.m_dirty = 0;
    if (m_f290 != masterGain) {
        for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            node->vfn_28(masterGain);
        }
        m_f290 = masterGain;
    }
    if (!allDone) {
        allDone = true;
        float maxPos = -1.0f;
        float minNeg = 0.0f;
        for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
            if (node->vfn_15(sampleRate, curSample, (masterGain > 0.0f) ? deltaSamples : 0u, freeList, 0.0f, NULL) != 8) {
                allDone = false;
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
    }
    SoundOwnerSub278* p278 = m_sub278;
    bool envUpdated = false;
    int32_t budgetStatus = ((m_flags & 0x4100u) == 0x100u) ? 1 : 0;
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        uint8_t bus = m_trackBusMap[i];
        float trackGains[8];
        trackGains[0] = m_busRamps.ramps[0].m_cur;
        trackGains[1] = m_busRamps.ramps[1].m_cur;
        trackGains[2] = m_busRamps.ramps[2].m_cur;
        trackGains[3] = m_busRamps.ramps[3].m_cur;
        trackGains[4] = m_busRamps.ramps[4].m_cur;
        trackGains[5] = m_busRamps.ramps[5].m_cur;
        trackGains[6] = m_busRamps.ramps[6].m_cur;
        trackGains[7] = m_busRamps.ramps[7].m_cur;
        if ((m_flags & 0x100u) != 0) {
            uint32_t busBit = 0x1000000u << bus;
            if ((m_flags & busBit) == 0) {
                if (budgetStatus == 0) {
                    budgetStatus = EffCheckBudgetRange(budget, m_u2cc);
                    if (budgetStatus == 3) {
                        uint32_t cur = budget->curCount++;
                        m_u2cc = cur;
                        budgetStatus = EffCheckBudgetRange(budget, cur);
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
                    m_f108[i] = (m_u104 != 0) ? 0.0f : 1.0f;
                    float cutoff = 0.0f;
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
        bool captureStats = ((m_flags & 0x40u) != 0 && i == 0);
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
                EffEnvCtx ctx;
                ctx.env = NULL;
                ctx.f08 = dist;
                ctx.f0c = listener->m_f168;
                ctx.f10 = listener->m_f16c;
                ctx.u14 = envU14;
                ctx.f18 = paramOut;
                ctx.f1c = listener->m_f17c;
                ctx.f20 = (d8Val >= 0.0f) ? d8Val : envTime;
                if (captureStats) {
                    for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                        float v1 = 0.0f;
                        float v2 = 0.0f;
                        node->vfn_19(i, m_holder1d0.m_asset, trackGain, 1.0f, trackGains, &ctx, &v1, &v2);
                        sum1 += v1;
                        sum2 += v2;
                    }
                    m_holder1d0.m_f14 = sum1;
                    m_holder1d0.m_f18 = sum2;
                } else {
                    for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                        node->vfn_19(i, m_holder1d0.m_asset, trackGain, 1.0f, trackGains, &ctx, NULL, NULL);
                    }
                }
            } else {
                EffEnvCtx ctx;
                ctx.env = NULL;
                ctx.f08 = dist;
                ctx.f0c = listener->m_f168;
                ctx.f10 = listener->m_f16c;
                ctx.u14 = envU14;
                ctx.f18 = paramOut;
                ctx.f1c = listener->m_f17c;
                ctx.f20 = (d8Val >= 0.0f) ? d8Val : envTime;
                if (captureStats) {
                    for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                        float v1 = 0.0f;
                        float v2 = 0.0f;
                        node->vfn_20(i, m_holder1d0.m_asset, trackGain, 1.0f, trackGains, &ctx, &v1, &v2);
                        sum1 += v1;
                        sum2 += v2;
                    }
                    m_holder1d0.m_f14 = sum1;
                    m_holder1d0.m_f18 = sum2;
                } else {
                    for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                        node->vfn_20(i, m_holder1d0.m_asset, trackGain, 1.0f, trackGains, &ctx, NULL, NULL);
                    }
                }
            }
        } else {
            const ListenerData* listener = &listeners[bus];
            EffEnvCtx ctx;
            ctx.env = NULL;
            ctx.f08 = 0.0f;
            ctx.f0c = listener->m_f168;
            ctx.f10 = listener->m_f16c;
            ctx.u14 = 0;
            ctx.f18 = 0.0f;
            ctx.f1c = listener->m_f17c;
            ctx.f20 = envTime;
            if (captureStats) {
                for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                    float v1 = 0.0f;
                    float v2 = 0.0f;
                    node->vfn_19(i, m_holder1d0.m_asset, trackGain, 1.0f, trackGains, &ctx, &v1, &v2);
                    sum1 += v1;
                    sum2 += v2;
                }
                m_holder1d0.m_f14 = sum1;
                m_holder1d0.m_f18 = sum2;
            } else {
                for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
                    node->vfn_19(i, m_holder1d0.m_asset, trackGain, 1.0f, trackGains, &ctx, NULL, NULL);
                }
            }
        }
    }
    if (envUpdated) {
        m_flags |= 0x4000u;
    }
    return allDone ? -46 : 0;
}

// FUNCTION: KTSL2 0x1403c9770
int32_t EffectOwner::ProcessVoices(void* mixerCfg, void* cmdPackets, void* freeList, uint32_t a4, bool a5) {
    EffectNodeBase* node = FindActiveVoiceNode(NULL);
    while (node != NULL) {
        switch (node->GetState()) {
        case 4:
            if (node->vfn_29(m_trackCount, mixerCfg, cmdPackets, a4, m_frameCounter, a5) != 0) {
                node->vfn_09(freeList);
            } else if ((m_flags & 2) == 0 && node->GetState() == 5) {
                m_flags |= 2;
            }
            break;
        case 5:
            if (node->vfn_30(m_trackCount, mixerCfg, cmdPackets, a5) != 0) {
                node->vfn_09(freeList);
            }
            break;
        default:
            break;
        }
        if (node->m_firstChild != NULL) {
            node = node->m_firstChild;
        } else if (node->m_nextSibling != NULL) {
            node = node->m_nextSibling;
        } else {
            EffectNodeBase* p = node->m_parent;
            while (p != NULL && p->m_nextSibling == NULL) {
                p = p->m_parent;
            }
            if (p == NULL) {
                break;
            }
            node = p->m_nextSibling;
        }
        while (node != NULL) {
            if (node->vfn_04(NULL) != 0) {
                break;
            }
            if (node->m_firstChild != NULL) {
                node = node->m_firstChild;
            } else if (node->m_nextSibling != NULL) {
                node = node->m_nextSibling;
            } else {
                EffectNodeBase* p = node->m_parent;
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

// FUNCTION: KTSL2 0x1403d0870
int32_t EffectOwner::DispatchVfn10All(void* a1, uint32_t a2, uint32_t a3) {
    int32_t ret = 0;
    for (EffectNodeBase* node = m_tree.m_root; node != NULL; node = node->m_nextSibling) {
        int32_t err = node->vfn_10(a1, a2, a3);
        if (ret == 0 && err != 0) {
            ret = err;
        }
    }
    m_flags |= 2;
    return ret;
}

// FUNCTION: KTSL2 0x1403d0920
int32_t EffectOwner::DispatchVfn10Node(EffectNodeBase* node, void* a1, uint32_t a2, uint32_t a3) {
    if (!m_tree.Contains(node)) {
        return -4;
    }
    int32_t err = node->vfn_10(a1, a2, a3);
    m_flags |= 2;
    return err;
}

// ============================================================================
// Interactive Sequence Player (0x1403d3f40..0x1403d7162)
// ============================================================================

struct SeqCallbackVtbl {
    void* pad[14];
    void (*onSlotTransition)(void* cb, uint32_t ownerId, uint32_t slotId, uint32_t nodeId,
                             float startPos, uint32_t prevSlotId, uint32_t prevTargetId, float prevTime);
    void (*onSlotEnd)(void* cb, uint32_t ownerId, uint32_t slotId, uint32_t nodeId);
};

struct SeqPlayParamDesc {
    uint32_t flags;         // +0x00
    uint32_t soundId;       // +0x04
    uint32_t chMask;        // +0x08
    float startPos;         // +0x0c
    float volume;           // +0x10
    float pitch;            // +0x14
    float lpf;              // +0x18
    float hpf;              // +0x1c
    uint32_t assetId;       // +0x20
    uint32_t sub278Id;      // +0x24
    uint32_t zero28;        // +0x28
    uint32_t pad2c;         // +0x2c
    uint64_t u288;          // +0x30
    float busGains[8];      // +0x38..+0x57
    float fadeInTime;       // +0x58
    uint32_t u104;          // +0x5c
    uint32_t subKey;        // +0x60
    uint32_t zero64;        // +0x64
    uint32_t zero68;        // +0x68
    uint32_t i280;          // +0x6c
    uint32_t u68;           // +0x70
    uint32_t zero74;        // +0x74
};
static_assert(sizeof(SeqPlayParamDesc) == 0x78, "SeqPlayParamDesc size");

static inline void SeqResetSlot(SeqSlot* slot) {
    slot->m_flags = 0;
    slot->m_children[0] = NULL;
    slot->m_children[1] = NULL;
    slot->m_targetId = 0;
    slot->m_nodeId = 0;
    slot->m_nodeIdx = 0;
    slot->m_b98 = false;
    slot->m_b99 = false;
    slot->m_fA0 = 1.0f;
    slot->m_fA4 = -1.0f;
    slot->m_uA8 = 0;
    slot->m_uAC = 0;
    slot->m_fB0 = -1.0f;
    slot->m_uB4 = 0;
    slot->m_ramp.m_curveType = 0;
    slot->m_ramp.m_target = 1.0f;
    slot->m_ramp.m_start = 1.0f;
    slot->m_ramp.m_current = 1.0f;
    slot->m_ramp.m_elapsed = 0;
    slot->m_ramp.m_duration = 0;
    slot->m_fD4 = 0.0f;
    slot->m_fD8 = 0.0f;
    slot->m_fDC = 0.0f;
    slot->m_fE0 = 0.0f;
}

static inline SeqSlot* SeqPopFront(SeqSlotList* list) {
    SeqSlot* node = list->m_head;
    if (node == NULL) {
        return NULL;
    }
    --list->m_count;
    SeqSlot* next = node->m_next;
    list->m_head = next;
    if (next != NULL) {
        next->m_prev = NULL;
    } else {
        list->m_tail = NULL;
    }
    node->m_prev = NULL;
    node->m_next = NULL;
    return node;
}

static inline void SeqPushFront(SeqSlotList* list, SeqSlot* node) {
    if (node->m_prev != NULL || node->m_next != NULL) {
        return;
    }
    if (list->m_head != NULL) {
        node->m_next = list->m_head;
        list->m_head->m_prev = node;
    } else {
        list->m_tail = node;
    }
    list->m_head = node;
    ++list->m_count;
}

static inline void SeqPushBack(SeqSlotList* list, SeqSlot* node) {
    if (node->m_prev != NULL || node->m_next != NULL) {
        return;
    }
    if (list->m_tail != NULL) {
        node->m_prev = list->m_tail;
        list->m_tail->m_next = node;
    } else {
        list->m_head = node;
    }
    ++list->m_count;
    list->m_tail = node;
}

static __forceinline void SeqRemoveBankNode(EffAssetBankMap* bankMap, EffAssetFreeList* freeList, RefCountedAsset* asset) {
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

// FUNCTION: KTSL2 0x1403d3f40
int32_t SeqOwner::StartPlay(void* engineCtx, uint32_t sampleRate, uint64_t* rngState,
                            RefCountedAsset** outP270, SoundOwnerSub278** outP278,
                            void* unusedParam, uint32_t* outHandle) {
    (void)unusedParam;
    if (m_state != 0) {
        return -4;
    }
    if ((m_holder120.m_dirty & 1u) != 0) {
        return -46;
    }
    if ((m_holder120.m_dirty & 2u) != 0) {
        m_holder178.Set02(m_holder120.m_f0c, m_holder120.m_f10);
        if (m_holder120.m_f10 > 0.0f) {
            m_holder1d0.Set02(m_holder120.m_f0c, (uint32_t)((float)sampleRate * m_holder120.m_f10));
        } else {
            m_holder1d0.Set02(m_holder120.m_f0c, 0);
        }
    }
    if ((m_holder120.m_dirty & 4u) != 0) {
        m_holder178.Set04(m_holder120.m_f14, m_holder120.m_f18);
        if (m_holder120.m_f18 > 0.0f) {
            m_holder1d0.Set04(m_holder120.m_f14, (uint32_t)((float)sampleRate * m_holder120.m_f18));
        } else {
            m_holder1d0.Set04(m_holder120.m_f14, 0);
        }
    }
    if ((m_holder120.m_dirty & 8u) != 0) {
        m_holder178.Set08(m_holder120.m_f1c, m_holder120.m_f20);
        if (m_holder120.m_f20 > 0.0f) {
            m_holder1d0.Set08(m_holder120.m_f1c, (uint32_t)((float)sampleRate * m_holder120.m_f20));
        } else {
            m_holder1d0.Set08(m_holder120.m_f1c, 0);
        }
    }
    if ((m_holder120.m_dirty & 0x10u) != 0) {
        m_holder178.Set10(m_holder120.m_f24, m_holder120.m_f28);
        if (m_holder120.m_f28 > 0.0f) {
            m_holder1d0.Set10(m_holder120.m_f24, (uint32_t)((float)sampleRate * m_holder120.m_f28));
        } else {
            m_holder1d0.Set10(m_holder120.m_f24, 0);
        }
    }
    if ((m_holder120.m_dirty & 0x20u) != 0) {
        m_holder178.SetAsset(m_holder120.m_p30);
        *outP270 = m_holder1d0.SetAsset(m_holder120.m_p30);
    }
    if ((m_holder120.m_dirty & 0x40u) != 0) {
        m_holder178.SetSub278(m_holder120.m_p38);
        *outP278 = m_holder1d0.SetSub278(m_holder120.m_p38);
    }
    if ((m_holder120.m_dirty & 0x400u) != 0) {
        m_holder178.Set400(m_holder120.m_f40, true);
        m_i2bc = -1;
        m_i2b8 = (int32_t)((float)sampleRate * m_holder120.m_f40);
    }
    if ((m_holder120.m_dirty & 0x80u) != 0) {
        m_holder178.Set80(m_holder120.m_p48);
        m_holder1d0.Set80(m_holder120.m_p48);
    }
    if ((m_holder120.m_dirty & 0x100u) != 0) {
        m_holder178.Set100(m_holder120.m_f50);
        m_holder1d0.Set100((uint32_t)((float)sampleRate * m_holder120.m_f50));
    } else if ((m_holder120.m_dirty & 0x200u) != 0) {
        m_holder178.Set200(m_holder120.m_f50);
        m_holder1d0.Set200((uint32_t)((float)sampleRate * m_holder120.m_f50));
    }
    m_holder120.m_dirty = 0;
    m_holder178.m_dirty = 0;

    if (m_busPending.dirtyMask != 0) {
        for (uint32_t i = 0; i < 8; ++i) {
            if ((m_busPending.dirtyMask & (1u << i)) != 0) {
                m_busStage.SetBusGain(i, m_busPending.gainA[i], m_busPending.gainB[i]);
                if (m_busPending.gainB[i] > 0.0f) {
                    m_busRamps.SetRamp(i, m_busPending.gainA[i], (uint32_t)((float)sampleRate * m_busPending.gainB[i]));
                } else {
                    m_busRamps.SetRamp(i, m_busPending.gainA[i], 0);
                }
            }
        }
        m_busPending.dirtyMask = 0;
        m_busStage.dirtyMask = 0;
    }

    if ((m_cmdPending.dirtyMask & 1u) != 0) {
        m_cmdStage.SetPair(m_cmdPending.valA, m_cmdPending.valB);
        m_curTargetId = m_cmdPending.valA;
        m_nextTargetId = m_cmdPending.valB;
    }
    m_cmdStage.dirtyMask = 0;
    m_cmdPending.dirtyMask = 0;

    uint64_t rng = (*rngState) * 0x343fdULL + 0x269ec3ULL;
    *rngState = rng;
    m_rngSeed = (rng >> 16) & 0x7fffu;

    SeqSlot* slot = SeqPopFront(&m_freeSlots);
    if (slot == NULL) {
        return -46;
    }
    SeqResetSlot(slot);

    uint32_t childHandle = 0;
    const uint8_t* seqData = (const uint8_t*)m_bankAsset->m_data;
    if (*(const uint32_t*)seqData == 0xf13bd2a9u) {
        uint32_t nodeCount = *(const uint32_t*)(seqData + 0x24);
        uint32_t nodeIdx = 0;
        const uint8_t* nodeData = NULL;
        for (uint32_t i = 0; i < nodeCount; ++i) {
            uint32_t tblOff = *(const uint32_t*)(seqData + 0x28);
            uint32_t off = *(const uint32_t*)(seqData + tblOff + (size_t)i * 4u);
            const uint8_t* cand = seqData + off;
            if (*(const uint32_t*)(cand + 4) == m_curTargetId ||
                ((*(const uint32_t*)cand & 0x10000u) != 0 &&
                 (*(const uint8_t*)(cand + 0x34) & 1u) != 0 &&
                 *(const uint32_t*)(cand + 0x3c) == m_curTargetId)) {
                nodeIdx = i;
                nodeData = cand;
                break;
            }
        }
        uint32_t curveType = 0;
        float startPos = m_f100;
        float fadeInTime = m_f5a4;
        bool flag2 = ((m_seqFlags >> 1) & 1u) != 0;
        if (startPos <= 0.0f && fadeInTime <= 0.0f &&
            (*(const uint32_t*)nodeData & 0x10000u) != 0 &&
            (*(const uint32_t*)(nodeData + 0x34) & 4u) != 0) {
            startPos = *(const float*)(nodeData + 0x54);
            fadeInTime = *(const float*)(nodeData + 0x58);
            flag2 = true;
            switch (*(const uint32_t*)(nodeData + 0x34) & 0xf00u) {
            case 0x100u:
                curveType = 1;
                break;
            case 0x200u:
                curveType = 2;
                break;
            case 0x300u:
                curveType = 3;
                break;
            }
        }
        bool flag1 = (m_seqFlags & 1u) != 0;
        if (m_ramp298.m_dur <= 0 && m_ramp298.m_cur == 0.0f) {
            flag1 = true;
        }
        if (nodeData != NULL) {
            int32_t err = SpawnChildPlayer(
                engineCtx,
                *(const uint32_t*)(nodeData + 8),
                *(const uint32_t*)(nodeData + 0xc),
                flag1, flag2, startPos, fadeInTime, curveType,
                *(const float*)(nodeData + 0x24),
                &slot->m_children[0], &childHandle);
            if (err == 0) {
                slot->m_flags = 0;
                slot->m_targetId = m_curTargetId;
                slot->m_nodeId = *(const uint32_t*)(nodeData + 4);
                slot->m_nodeIdx = nodeIdx;
                slot->m_b98 = (*(const uint8_t*)nodeData & 1u) != 0;
                slot->m_b99 = false;
                slot->m_fA0 = *(const float*)(nodeData + 0x24);
                slot->m_fA4 = -1.0f;
                slot->m_uA8 = 0;
                *(void**)((uint8_t*)slot->m_children[0] + 0x10) = static_cast<SeqPlayerImpl*>(this);
                if ((*(const uint32_t*)nodeData & 0x10000u) != 0 &&
                    (*(const uint8_t*)(nodeData + 0x34) & 2u) != 0) {
                    slot->m_fD4 = *(const float*)(nodeData + 0x44);
                    slot->m_fD8 = *(const float*)(nodeData + 0x48);
                    slot->m_fDC = *(const float*)(nodeData + 0x4c);
                    slot->m_fE0 = *(const float*)(nodeData + 0x50);
                    switch (*(const uint32_t*)(nodeData + 0x34) & 0xf0u) {
                    case 0x10u:
                        slot->m_flags |= 0x100u;
                        break;
                    case 0x20u:
                        slot->m_flags |= 0x200u;
                        break;
                    case 0x30u:
                        slot->m_flags |= 0x300u;
                        break;
                    }
                }
                SeqPushBack(&m_activeSlots, slot);
                void* cb = *(void**)((uint8_t*)engineCtx + 0x180);
                if (cb != NULL) {
                    (*(SeqCallbackVtbl**)cb)->onSlotTransition(
                        cb, *(const uint32_t*)((const uint8_t*)this + 0x28),
                        slot->m_slotId, slot->m_nodeId, m_f100, 0xffffffffu, 0u, -1.0f);
                }
                if (outHandle != NULL) {
                    *outHandle = childHandle;
                }
                return 0;
            }
        }
    }
    SeqResetSlot(slot);
    SeqPushFront(&m_freeSlots, slot);
    return -46;
}

static inline void SeqRampClear(ParamRamp* r) {
    r->m_curveType = 0;
    r->m_current = 0.0f;
    r->m_start = 0.0f;
    r->m_target = 0.0f;
    r->m_elapsed = 0;
    r->m_duration = 0;
}

static inline void SeqRampStartFade(ParamRamp* r, int32_t type, uint32_t dur) {
    r->m_curveType = type;
    r->m_start = r->m_current;
    r->m_target = 0.0f;
    r->m_elapsed = 0;
    r->m_duration = dur;
    r->m_curvePower = 0.0f;
}

// FUNCTION: KTSL2 0x1403d4a00
int32_t SeqOwner::CommitAudioParams(uint32_t sampleRate, RefCountedAsset** outP270,
                                    SoundOwnerSub278** outP278) {
    switch (m_state) {
    case 2:
        break;
    case 3:
        return 0;
    default:
        return -4;
    }
    if (m_holder178.m_dirty != 0) {
        if ((m_holder178.m_dirty & 1u) != 0) {
            m_holder1d0.Set01(m_holder178.m_u04, m_holder178.m_f08);
            uint32_t cmd = m_holder1d0.m_u04;
            switch (cmd) {
            case 0:
                if (m_fadeRamp.m_current != 0.0f) {
                    SeqRampClear(&m_fadeRamp);
                    m_dirtyFlags |= 1u;
                }
                break;
            case 1:
                SeqRampClear(&m_fadeRamp);
                m_dirtyFlags &= ~1u;
                break;
            case 6:
                if (m_fadeRamp.m_current != 0.0f) {
                    SeqRampClear(&m_fadeRamp);
                    m_dirtyFlags |= 0x21u;
                }
                break;
            default: {
                float fadeTime = m_holder1d0.m_f08;
                float sr = (float)sampleRate;
                uint32_t durSamples = (uint32_t)(fadeTime * sr);
                if (durSamples == 0) {
                    SeqRampClear(&m_fadeRamp);
                    m_dirtyFlags &= ~1u;
                } else if ((m_dirtyFlags & 1u) == 0 && m_fadeRamp.m_current > 0.0f) {
                    if (m_fadeRamp.m_duration <= 0 || (m_fadeRamp.m_duration - m_fadeRamp.m_elapsed) > durSamples) {
                        uint32_t scaledDur = (uint32_t)(m_fadeRamp.m_current * sr * fadeTime);
                        switch (cmd) {
                        case 3:
                            SeqRampStartFade(&m_fadeRamp, 1, scaledDur);
                            break;
                        case 4:
                            SeqRampStartFade(&m_fadeRamp, 2, scaledDur);
                            break;
                        case 5:
                            SeqRampStartFade(&m_fadeRamp, 3, scaledDur);
                            break;
                        default:
                            SeqRampStartFade(&m_fadeRamp, 0, scaledDur);
                            break;
                        }
                    }
                }
                if ((uint32_t)(m_holder1d0.m_u04 - 7u) <= 3u) {
                    m_dirtyFlags |= 0x20u;
                }
                break;
            }
            }
        }
        if ((m_holder178.m_dirty & 2u) != 0) {
            m_holder1d0.Set02(m_holder178.m_f0c, (uint32_t)((float)sampleRate * m_holder178.m_f10));
            m_dirtyFlags |= 2u;
        }
        if ((m_holder178.m_dirty & 4u) != 0) {
            m_holder1d0.Set04(m_holder178.m_f14, (uint32_t)((float)sampleRate * m_holder178.m_f18));
            m_dirtyFlags |= 4u;
        }
        if ((m_holder178.m_dirty & 8u) != 0) {
            m_holder1d0.Set08(m_holder178.m_f1c, (uint32_t)((float)sampleRate * m_holder178.m_f20));
            m_dirtyFlags |= 8u;
        }
        if ((m_holder178.m_dirty & 0x10u) != 0) {
            m_holder1d0.Set10(m_holder178.m_f24, (uint32_t)((float)sampleRate * m_holder178.m_f28));
            m_dirtyFlags |= 0x10u;
        }
        if ((m_holder178.m_dirty & 0x20u) != 0) {
            *outP270 = m_holder1d0.SetAsset(m_holder178.m_p30);
        }
        if ((m_holder178.m_dirty & 0x40u) != 0) {
            *outP278 = m_holder1d0.SetSub278(m_holder178.m_p38);
        }
        if ((m_holder178.m_dirty & 0x400u) != 0) {
            m_i2bc = -1;
            m_i2b8 = (int32_t)((float)sampleRate * m_holder178.m_f40);
        }
        if ((m_holder178.m_dirty & 0x80u) != 0) {
            m_holder1d0.Set80(m_holder178.m_p48);
        }
        if ((m_holder178.m_dirty & 0x100u) != 0) {
            m_holder1d0.Set100((uint32_t)((float)sampleRate * m_holder178.m_f50));
        } else if ((m_holder178.m_dirty & 0x200u) != 0) {
            m_holder1d0.Set200((uint32_t)((float)sampleRate * m_holder178.m_f50));
        }
        m_holder178.m_dirty = 0;
    }

    if (m_busStage.dirtyMask != 0) {
        for (uint32_t i = 0; i < 8; ++i) {
            if ((m_busStage.dirtyMask & (1u << i)) != 0) {
                if (m_busStage.gainB[i] > 0.0f) {
                    m_busRamps.SetRamp(i, m_busStage.gainA[i], (uint32_t)((float)sampleRate * m_busStage.gainB[i]));
                } else {
                    m_busRamps.SetRamp(i, m_busStage.gainA[i], 0);
                }
                m_dirtyFlags |= (0x1000u << i);
            }
        }
        m_busStage.dirtyMask = 0;
    }

    if (m_cmdStage.dirtyMask != 0) {
        if ((m_cmdStage.dirtyMask & 1u) != 0) {
            m_curTargetId = m_cmdStage.valA;
            m_nextTargetId = m_cmdStage.valB;
        }
        m_cmdStage.dirtyMask = 0;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d4ff0
int32_t SeqOwner::CheckDone() {
    if (m_state != 2) {
        return -4;
    }
    for (SeqSlot* slot = m_activeSlots.m_head; slot != NULL; slot = slot->m_next) {
        if (slot->m_b99) {
            return -2;
        }
        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = slot->m_children[i];
            if (ch == NULL) {
                break;
            }
            int32_t st = ch->m_state;
            if (st >= 0) {
                if (st <= 2) {
                    return -2;
                }
                if (st <= 4 && slot->m_b98) {
                    return -2;
                }
            }
        }
    }
    if (m_activeSlots.m_tail != NULL) {
        m_holder1d0.m_f10 = m_activeSlots.m_tail->m_children[0]->m_holder1d0.m_f10;
        m_holder1d0.m_f0c = m_activeSlots.m_tail->m_children[0]->m_holder1d0.m_f0c;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d50c0
int32_t SeqOwner::FlushPendingParams(RefCountedAsset** outP270, SoundOwnerSub278** outP278) {
    switch (m_state) {
    case 1:
    case 2:
        break;
    case 3:
        return 0;
    default:
        return -4;
    }
    if (m_holder120.m_dirty != 0) {
        for (SeqSlot* slot = m_activeSlots.m_head; slot != NULL; slot = slot->m_next) {
            for (uint32_t i = 0; i < 2; ++i) {
                if (slot->m_children[i] == NULL) {
                    break;
                }
                if ((m_holder120.m_dirty & 0x20u) != 0) {
                    slot->m_children[i]->m_holder120.SetAsset(m_holder120.m_p30);
                }
                if ((m_holder120.m_dirty & 0x40u) != 0) {
                    slot->m_children[i]->m_holder120.SetSub278(m_holder120.m_p38);
                }
                if ((m_holder120.m_dirty & 0x80u) != 0) {
                    slot->m_children[i]->m_holder120.Set80(m_holder120.m_p48);
                }
            }
        }
        if ((m_holder120.m_dirty & 1u) != 0) {
            m_holder178.Set01(m_holder120.m_u04, m_holder120.m_f08);
        }
        if ((m_holder120.m_dirty & 2u) != 0) {
            m_holder178.Set02(m_holder120.m_f0c, m_holder120.m_f10);
        }
        if ((m_holder120.m_dirty & 4u) != 0) {
            m_holder178.Set04(m_holder120.m_f14, m_holder120.m_f18);
        }
        if ((m_holder120.m_dirty & 8u) != 0) {
            m_holder178.Set08(m_holder120.m_f1c, m_holder120.m_f20);
        }
        if ((m_holder120.m_dirty & 0x10u) != 0) {
            m_holder178.Set10(m_holder120.m_f24, m_holder120.m_f28);
        }
        if ((m_holder120.m_dirty & 0x20u) != 0) {
            *outP270 = m_holder178.SetAsset(m_holder120.m_p30);
        }
        if ((m_holder120.m_dirty & 0x40u) != 0) {
            *outP278 = m_holder178.SetSub278(m_holder120.m_p38);
        }
        if ((m_holder120.m_dirty & 0x400u) != 0) {
            m_holder178.Set400(m_holder120.m_f40, true);
        }
        if ((m_holder120.m_dirty & 0x80u) != 0) {
            m_holder178.Set80(m_holder120.m_p48);
        }
        if ((m_holder120.m_dirty & 0x100u) != 0) {
            m_holder178.Set100(m_holder120.m_f50);
        } else if ((m_holder120.m_dirty & 0x200u) != 0) {
            m_holder178.Set200(m_holder120.m_f50);
        }
        m_holder120.m_dirty = 0;
    }

    if (m_busPending.dirtyMask != 0) {
        for (uint32_t i = 0; i < 8; ++i) {
            if ((m_busPending.dirtyMask & (1u << i)) != 0) {
                m_busStage.SetBusGain(i, m_busPending.gainA[i], m_busPending.gainB[i]);
            }
        }
        m_busPending.dirtyMask = 0;
    }

    if (m_cmdPending.dirtyMask != 0) {
        if ((m_cmdPending.dirtyMask & 1u) != 0) {
            m_cmdStage.SetPair(m_cmdPending.valA, m_cmdPending.valB);
        }
        m_cmdPending.dirtyMask = 0;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d54a0
int32_t SeqOwner::Cleanup(RefCountedAsset** outBankAsset, RefCountedAsset** outP270,
                          SoundOwnerSub278** outP278) {
    if (m_holder1d0.m_asset != NULL) {
        if (_InterlockedExchangeAdd(&m_holder1d0.m_asset->m_refCount, -1) == 1 && outP270 != NULL) {
            *outP270 = m_holder1d0.m_asset;
        }
        m_holder1d0.m_asset = NULL;
    }
    if (m_sub278 != NULL) {
        if (_InterlockedExchangeAdd(&m_sub278->m_refCount, -1) == 1 && outP278 != NULL) {
            *outP278 = m_sub278;
        }
        m_sub278 = NULL;
    }
    if (outBankAsset != NULL && (((uint8_t)(m_flags >> 2)) & 1) == 0) {
        *outBankAsset = m_bankAsset;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d5550
const uint8_t* FindTransitionEdge(const uint8_t* seqData, const uint8_t* curNode,
                                  uint32_t targetId, uint32_t* outDepth) {
    uint32_t edgeCount = *(const uint32_t*)(curNode + 0x2c);
    const uint8_t* edges = curNode + *(const uint32_t*)(curNode + 0x28);
    uint32_t bestDepth = 0;
    bool hasBridge = false;
    uint32_t nodeTblOff = *(const uint32_t*)(seqData + 0x28);
    for (uint32_t i = 0; i < edgeCount; ++i) {
        const uint8_t* edge = edges + (size_t)i * 0x10u;
        uint32_t destIdx = *(const uint32_t*)(edge + 4);
        const uint8_t* destNode = seqData + *(const uint32_t*)(seqData + nodeTblOff + (size_t)destIdx * 4u);
        if (*(const uint32_t*)(destNode + 4) == targetId) {
            ++(*outDepth);
            return edge;
        }
        uint32_t destFlags = *(const uint32_t*)destNode;
        if ((destFlags & 0x10000u) != 0 &&
            (*(const uint8_t*)(destNode + 0x34) & 1u) != 0 &&
            *(const uint32_t*)(destNode + 0x3c) == targetId) {
            ++(*outDepth);
            return edge;
        }
        if ((destFlags & 4u) != 0) {
            hasBridge = true;
        }
    }
    if (!hasBridge) {
        return NULL;
    }
    const uint8_t* bestEdge = NULL;
    for (uint32_t i = 0; i < *(const uint32_t*)(curNode + 0x2c); ++i) {
        const uint8_t* edge = edges + (size_t)i * 0x10u;
        const uint8_t* nodeTbl = seqData + *(const uint32_t*)(seqData + 0x28);
        uint32_t destIdx = *(const uint32_t*)(edge + 4);
        const uint8_t* destNode = seqData + *(const uint32_t*)(nodeTbl + (size_t)destIdx * 4u);
        if ((*(const uint8_t*)destNode & 4u) != 0) {
            uint32_t subDepth = 0;
            if (FindTransitionEdge(seqData, destNode, targetId, &subDepth) != NULL) {
                if (bestEdge == NULL || subDepth < bestDepth) {
                    bestEdge = edge;
                    bestDepth = subDepth;
                }
            }
        }
    }
    if (bestEdge == NULL) {
        return NULL;
    }
    *outDepth += bestDepth + 1u;
    return bestEdge;
}

// FUNCTION: KTSL2 0x1403d5720
int32_t SeqPlayerImpl::GetPlaybackSample(uint32_t* outSamples) {
    for (SeqSlot* slot = m_activeSlots.m_tail; slot != NULL; slot = slot->m_prev) {
        if (slot->m_children[0]->GetPlaybackSample(outSamples) == 0) {
            return 0;
        }
    }
    return -46;
}

// FUNCTION: KTSL2 0x1403d5790
int32_t SeqPlayerImpl::GetPlaybackPos(float* out1, uint32_t* out2) {
    for (SeqSlot* slot = m_activeSlots.m_tail; slot != NULL; slot = slot->m_prev) {
        if (slot->m_children[0]->GetPlaybackPos(out1, out2) == 0) {
            return 0;
        }
    }
    return -46;
}

// FUNCTION: KTSL2 0x1403d5830
uint32_t SeqOwner::GetAssetId() const {
    if ((m_flags & 4u) == 0 && m_bankAsset != NULL) {
        return m_bankAsset->m_id30;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d5850
int32_t SeqOwner::GetStreamInfo(uint32_t* out0, bool* out1, uint32_t* out2) const {
    if (out0 != NULL) {
        *out0 = m_u7c;
    }
    if (out1 != NULL) {
        *out1 = ((m_b78 >> 1) & 1u) != 0;
    }
    if (out2 != NULL) {
        *out2 = m_u80;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d5890
int32_t SeqOwner::GetSlotSnapshot(uint32_t slotId, uint32_t* outStateId, void* outSnap) const {
    if (slotId >= m_slotCap) {
        return -1;
    }
    SeqSlot* slot = m_activeSlots.m_head;
    while (slot != NULL) {
        if (slot->m_slotId == slotId) {
            if (outStateId != NULL) {
                *outStateId = slot->m_targetId;
            }
            if (outSnap != NULL) {
                slot->m_children[0]->GetSnapshot(outSnap);
                if ((*(const uint8_t*)outSnap & 2u) == 0) {
                    for (uint32_t i = 1; i < 2; ++i) {
                        SoundPlayerImpl* ch = slot->m_children[i];
                        if (ch == NULL) {
                            break;
                        }
                        ch->GetSnapshot(outSnap);
                        if ((*(const uint8_t*)outSnap & 2u) != 0) {
                            break;
                        }
                    }
                }
            }
            return 0;
        }
        slot = slot->m_next;
    }
    return -46;
}

// FUNCTION: KTSL2 0x1403d5970
float SeqOwner::CalcPriority(CompressorBusInfo** buses) const {
    if (m_state == 3 || m_state == 4) {
        return 0.0f;
    }
    float total = 0.0f;
    for (SeqSlot* slot = m_activeSlots.m_head; slot != NULL; slot = slot->m_next) {
        SoundPlayerImpl* ch = slot->m_children[0];
        uint32_t type = *(const uint32_t*)((const uint8_t*)ch + 8);
        float p;
        switch (type) {
        case 1: {
            SoundOwner* so = (ch != NULL) ? reinterpret_cast<SoundOwner*>((uint8_t*)ch - 0x48) : NULL;
            p = so->CalcPriority(buses);
            break;
        }
        case 2: {
            EffectOwner* eo = (ch != NULL) ? reinterpret_cast<EffectOwner*>((uint8_t*)ch - 0x48) : NULL;
            p = eo->GetPriorityScore();
            break;
        }
        case 4: {
            SeqOwner* sq = (ch != NULL) ? reinterpret_cast<SeqOwner*>((uint8_t*)ch - 0x48) : NULL;
            p = sq->CalcPriority(buses);
            break;
        }
        default:
            continue;
        }
        if (p < 0.0f) {
            return -1.0f;
        }
        total += p;
    }
    return total;
}

// FUNCTION: KTSL2 0x1403d5a90
int32_t SeqOwner::StopAll(void* freeListSound, void* freeListEffect, bool immediate) {
    if (m_state >= 0) {
        if (m_state > 1) {
            if (m_state != 3) {
                if (m_state == 4) {
                    return -4;
                }
            } else {
                return 0;
            }
        } else {
            immediate = true;
        }
    }
    SeqSlot* slot = m_activeSlots.m_head;
    while (slot != NULL) {
        uint32_t idx = 0;
        uint32_t bitPos = 16;
        while (bitPos < 20) {
            SoundPlayerImpl** pch = &slot->m_children[idx];
            SoundPlayerImpl* ch = *pch;
            if (ch == NULL) {
                break;
            }
            uint32_t type = *(const uint32_t*)((const uint8_t*)ch + 8);
            int32_t err = -1;
            switch (type) {
            case 1:
                err = reinterpret_cast<SoundOwner*>((uint8_t*)ch - 0x48)->StopAll(freeListSound, immediate);
                break;
            case 2:
                err = reinterpret_cast<EffectOwner*>((uint8_t*)ch - 0x48)->StopAll(freeListEffect, immediate);
                break;
            case 4:
                err = reinterpret_cast<SeqOwner*>((uint8_t*)ch - 0x48)->StopAll(freeListSound, freeListEffect, immediate);
                break;
            default:
                break;
            }
            if (err == 0) {
                (*pch)->m_state = 3;
                if (((*pch)->m_flags & 1u) != 0) {
                    (*pch)->m_flags &= ~1u;
                }
                *(void**)((uint8_t*)*pch + 0x10) = NULL;
                if (idx < 1) {
                    uint32_t j = idx;
                    uint32_t bp = bitPos;
                    SoundPlayerImpl** p = pch;
                    do {
                        *p = slot->m_children[++j];
                        slot->m_flags &= ~(3u << bp);
                        if (*p == NULL) {
                            goto next_child_check;
                        }
                        bp += 2;
                        ++p;
                    } while (bp < 18);
                }
                slot->m_children[1] = NULL;
                slot->m_flags &= 0xfff3ffffu;
            } else {
                ++idx;
                bitPos += 2;
            }
        next_child_check:;
        }
        SeqSlot* nextSlot = slot->m_next;
        if (slot->m_children[0] == NULL) {
            m_activeSlots.Remove(slot);
            SeqResetSlot(slot);
            SeqPushBack(&m_freeSlots, slot);
        }
        slot = nextSlot;
    }
    return (m_activeSlots.m_count > 0) ? -2 : 0;
}

// FUNCTION: KTSL2 0x1403d5e50
int32_t SeqOwner::CheckFadeOutDone() {
    switch (m_state) {
    case 3:
        return 0;
    case 4:
        return -4;
    default:
        break;
    }
    for (SeqSlot* slot = m_activeSlots.m_head; slot != NULL; slot = slot->m_next) {
        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = slot->m_children[i];
            if (ch == NULL) {
                break;
            }
            if ((uint32_t)ch->m_state <= 2u) {
                return -2;
            }
        }
    }
    SeqSlot* slot = SeqPopFront(&m_activeSlots);
    while (slot != NULL) {
        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = slot->m_children[i];
            if (ch == NULL) {
                break;
            }
            if ((slot->m_children[i]->m_flags & 1u) != 0) {
                slot->m_children[i]->m_flags &= ~1u;
            }
            *(void**)((uint8_t*)slot->m_children[i] + 0x10) = NULL;
            slot->m_children[i] = NULL;
        }
        SeqResetSlot(slot);
        SeqPushBack(&m_freeSlots, slot);
        slot = SeqPopFront(&m_activeSlots);
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d6080
int32_t SeqOwner::ReleaseAssets() {
    if ((m_flags & 4u) != 0) {
        return 0;
    }
    if (m_state != 3 && m_state != 4) {
        return -2;
    }
    if (m_bankAsset != NULL) {
        _InterlockedDecrement(&m_bankAsset->m_refCount);
    }
    for (SeqSlot* slot = m_activeSlots.m_head; slot != NULL; slot = slot->m_next) {
        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = slot->m_children[i];
            if (ch == NULL) {
                break;
            }
            uint32_t type = *(const uint32_t*)((const uint8_t*)ch + 8);
            switch (type) {
            case 1:
                reinterpret_cast<SoundOwner*>((uint8_t*)ch - 0x48)->ReleaseAssets();
                break;
            case 2:
                reinterpret_cast<EffectOwner*>((uint8_t*)ch - 0x48)->ReleaseAssets();
                break;
            case 4:
                reinterpret_cast<SeqOwner*>((uint8_t*)ch - 0x48)->ReleaseAssets();
                break;
            default:
                break;
            }
        }
    }
    m_flags |= 4u;
    return 0;
}

// FUNCTION: KTSL2 0x1403d6170
int32_t SeqOwner::ReleaseUnusedBanks(EffAssetBankMap* bankMap, EffAssetFreeList* freeList) {
    if (m_state == 2) {
        return -2;
    }
    for (SeqSlot* slot = m_activeSlots.m_head; slot != NULL; slot = slot->m_next) {
        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = slot->m_children[i];
            if (ch == NULL) {
                break;
            }
            uint32_t type = *(const uint32_t*)((const uint8_t*)ch + 8);
            switch (type) {
            case 1:
                reinterpret_cast<SoundOwner*>((uint8_t*)ch - 0x48)->ReleaseUnusedBanks(
                    reinterpret_cast<AssetBankMap*>(bankMap), reinterpret_cast<AssetFreeList*>(freeList));
                break;
            case 2:
                reinterpret_cast<EffectOwner*>((uint8_t*)ch - 0x48)->ReleaseUnusedBanks(bankMap, freeList);
                break;
            case 4:
                reinterpret_cast<SeqOwner*>((uint8_t*)ch - 0x48)->ReleaseUnusedBanks(bankMap, freeList);
                break;
            default:
                break;
            }
        }
    }
    if (m_state == 4) {
        RefCountedAsset* a0 = m_holder120.SetAsset(NULL);
        if (a0 != NULL) {
            SeqRemoveBankNode(bankMap, freeList, a0);
        }
        RefCountedAsset* a1 = m_holder178.SetAsset(NULL);
        if (a1 != NULL) {
            SeqRemoveBankNode(bankMap, freeList, a1);
        }
        RefCountedAsset* a2 = m_holder1d0.SetAsset(NULL);
        if (a2 != NULL) {
            SeqRemoveBankNode(bankMap, freeList, a2);
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403d6430
bool SeqSlot::ShiftChild(uint32_t idx) {
    if (m_children[idx] == NULL) {
        return false;
    }
    for (uint32_t i = idx + 1; i < 2; ++i) {
        SoundPlayerImpl* nextCh = m_children[i];
        if (nextCh == NULL) {
            break;
        }
        m_children[i] = m_children[i - 1];
        m_children[i - 1] = nextCh;
        uint32_t shift = i * 2u + 14u;
        uint32_t oldFlags = m_flags;
        m_flags &= ~(0xfu << shift);
        uint32_t moved = ((oldFlags << 2) & (3u << (shift + 2u))) | ((oldFlags >> 2) & (3u << shift));
        m_flags |= moved;
    }
    return true;
}

// FUNCTION: KTSL2 0x1403d6510
int32_t SeqOwner::SpawnChildPlayer(void* engineCtx, uint32_t soundId, uint32_t subKey,
                                   bool flag1, bool flag2, float startPos, float fadeInTime,
                                   uint32_t curveType, float volScale,
                                   SoundPlayerImpl** outPlayer, uint32_t* outHandle) {
    uint32_t chMask = 0;
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        chMask |= (uint32_t)(1 << m_trackBusMap[i]);
    }
    bool skipBankOverride = false;
    const uint8_t* seqData = (const uint8_t*)m_bankAsset->m_data;
    if (*(const uint32_t*)seqData == 0xf13bd2a9u && (*(const uint8_t*)(seqData + 0xc) & 4u) != 0) {
        skipBankOverride = true;
    }
    RefCountedAsset* asset = m_holder1d0.m_asset;
    uint32_t assetId = (asset != NULL) ? asset->m_id30 : 0u;
    SoundOwnerSub278* sub = m_sub278;
    uint32_t subId = (sub != NULL) ? *(const uint32_t*)((const uint8_t*)sub + 0x28) : 0u;

    uint32_t flags = m_seqFlags & 0xffff3fbeu;
    if (subKey != 0) {
        flags |= 0x4000u;
    }
    if (fadeInTime >= 0.0f) {
        flags |= 0x40u;
    }
    if (flag1) {
        flags |= 1u;
    }
    if (flag2) {
        flags |= 2u;
    }
    if (m_u68 != 0) {
        flags |= 0x40000u;
    }
    flags |= 4u;

    SeqPlayParamDesc desc;
    desc.flags = flags;
    desc.soundId = soundId;
    desc.chMask = chMask;
    desc.startPos = startPos;
    desc.volume = m_fadeRamp.m_current * m_ramp298.m_cur * m_holder1d0.m_ramp20.m_cur * volScale;
    desc.pitch = m_holder1d0.m_ramp40.m_cur;
    desc.lpf = m_holder1d0.m_f68;
    desc.hpf = m_holder1d0.m_f88;
    desc.assetId = assetId;
    desc.sub278Id = subId;
    desc.zero28 = 0;
    desc.u288 = m_u288;
    for (uint32_t i = 0; i < 8; ++i) {
        desc.busGains[i] = m_busRamps.ramps[i].m_cur;
    }
    desc.fadeInTime = fadeInTime;
    desc.u104 = m_u104;
    desc.subKey = subKey;
    desc.zero64 = 0;
    desc.zero68 = 0;
    desc.i280 = 0;
    desc.u68 = m_u68;
    desc.zero74 = 0;
    if ((flags & 0x20000u) != 0) {
        desc.i280 = (m_i280 >= 0) ? (uint32_t)m_i280 : 0u;
    }

    SoundPlayerImpl* child = NULL;
    uint32_t handle = 0;
    void* bankOverride = skipBankOverride ? NULL : *(void**)((uint8_t*)m_bankAsset + 0x48);
    int32_t err = SeqEngineCreateSoundInstance(
        engineCtx, &desc, static_cast<SeqPlayerImpl*>(this),
        bankOverride, asset, sub, NULL, NULL, curveType, &child, &handle);
    if (err == 0) {
        for (SeqParamItem* item = m_activeParams.m_head; item != NULL; item = item->m_next) {
            child->SetParam(item->m_paramId, item->m_value);
        }
        if (outPlayer != NULL) {
            *outPlayer = child;
        }
        if (outHandle != NULL) {
            if ((child->m_flags & 1u) == 0) {
                child->m_flags |= 1u;
            }
            *outHandle = handle;
        }
    }
    return err;
}

// FUNCTION: KTSL2 0x1403d6930
bool SeqSlotList::Remove(SeqSlot* node) {
    if (node == NULL) {
        return false;
    }
    --m_count;
    if (m_head == node) {
        SeqSlot* next = node->m_next;
        m_head = next;
        if (m_tail == node) {
            m_tail = NULL;
        } else {
            next->m_prev = NULL;
        }
    } else if (m_tail == node) {
        SeqSlot* prev = node->m_prev;
        m_tail = prev;
        prev->m_next = NULL;
    } else {
        node->m_prev->m_next = node->m_next;
        node->m_next->m_prev = node->m_prev;
    }
    node->m_next = NULL;
    node->m_prev = NULL;
    return true;
}

// FUNCTION: KTSL2 0x1403d69d0
bool SeqPlayerImpl::OnChildRemoved(SoundPlayerImpl* child) {
    SeqOwner* owner = reinterpret_cast<SeqOwner*>((uint8_t*)this - 0x48);
    void* expectedParent = (owner == NULL) ? NULL : static_cast<SeqPlayerImpl*>(this);
    if (*(void**)((uint8_t*)child + 0x10) != expectedParent) {
        return false;
    }
    for (SeqSlot* slot = m_activeSlots.m_head; slot != NULL; slot = slot->m_next) {
        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = slot->m_children[i];
            if (ch == NULL) {
                break;
            }
            if (ch == child) {
                *(void**)((uint8_t*)ch + 0x10) = NULL;
                if (i < 1) {
                    uint32_t j = i;
                    uint32_t bp = i * 2u + 16u;
                    SoundPlayerImpl** p = &slot->m_children[j];
                    do {
                        *p = slot->m_children[++j];
                        slot->m_flags &= ~(3u << bp);
                        if (*p == NULL) {
                            goto check_empty_slot;
                        }
                        bp += 2;
                        ++p;
                    } while (bp < 18);
                }
                slot->m_children[1] = NULL;
                slot->m_flags &= 0xfff3ffffu;
            check_empty_slot:
                if (slot->m_children[0] == NULL) {
                    m_activeSlots.Remove(slot);
                    SeqResetSlot(slot);
                    SeqPushBack(&m_freeSlots, slot);
                }
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: KTSL2 0x1403d6c30
void SeqOwner::ResetAllNodeProgress() {
    if (m_nodeProgress != NULL) {
        for (uint32_t i = 0; i < m_nodeCount; ++i) {
            m_nodeProgress[i] = -1.0f;
        }
    }
}

// FUNCTION: KTSL2 0x1403d6c80
void SeqOwner::ResetNodeProgressById(uint32_t nodeId) {
    if (m_nodeProgress == NULL) {
        return;
    }
    const uint8_t* seqData = (const uint8_t*)m_bankAsset->m_data;
    if (*(const uint32_t*)seqData != 0xf13bd2a9u) {
        return;
    }
    uint32_t count = *(const uint32_t*)(seqData + 0x24);
    uint32_t tblOff = *(const uint32_t*)(seqData + 0x28);
    for (uint32_t i = 0; i < count; ++i) {
        const uint8_t* node = seqData + *(const uint32_t*)(seqData + tblOff + (size_t)i * 4u);
        if (*(const uint32_t*)(node + 4) == nodeId ||
            ((*(const uint32_t*)node & 0x10000u) != 0 &&
             (*(const uint8_t*)(node + 0x34) & 1u) != 0 &&
             *(const uint32_t*)(node + 0x3c) == nodeId)) {
            m_nodeProgress[i] = -1.0f;
            return;
        }
    }
}

// FUNCTION: KTSL2 0x1403d6d30
void SeqPlayerImpl::SetParam(uint32_t paramId, float value) {
    for (SeqSlot* slot = m_activeSlots.m_head; slot != NULL; slot = slot->m_next) {
        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = slot->m_children[i];
            if (ch == NULL) {
                break;
            }
            ch->SetParam(paramId, value);
        }
    }
    for (SeqParamItem* item = m_activeParams.m_head; item != NULL; item = item->m_next) {
        if (item->m_paramId == paramId) {
            item->m_value = value;
            return;
        }
    }
    const uint8_t* seqData = (const uint8_t*)m_bankAsset->m_data;
    if (*(const uint32_t*)seqData == 0xf13bd2a9u) {
        uint32_t paramCount = *(const uint32_t*)(seqData + 0x20);
        if (paramCount == 0) {
            return;
        }
        if ((*(const uint8_t*)(seqData + 0xc) & 0x10u) != 0) {
            uint32_t off = *(const uint32_t*)(seqData + 0x38);
            if (off == 0) {
                return;
            }
            const uint32_t* ids = (const uint32_t*)(seqData + off);
            bool found = false;
            for (uint32_t i = 0; i < paramCount; ++i) {
                if (ids[i] == paramId) {
                    found = true;
                    break;
                }
            }
            if (!found) {
                return;
            }
        }
    }
    SeqParamItem* item = m_freeParams.PopFront();
    if (item == NULL) {
        return;
    }
    item->m_value = value;
    item->m_paramId = paramId;
    m_activeParams.PushBack(item);
}

// FUNCTION: KTSL2 0x1403d6f40
void SeqOwner::SetSeqPair(uint32_t a, uint32_t b) {
    m_cmdPending.SetPair(a, b);
}

// FUNCTION: KTSL2 0x1403d6f50
int32_t SeqPlayerImpl::SetDelay(uint32_t delay) {
    (void)delay;
    return -28;
}

// FUNCTION: KTSL2 0x1403d6f60
void SeqOwner::SetTrackGain(uint32_t idx, float a, float b) {
    m_busPending.SetBusGain(idx, a, b);
}

// FUNCTION: KTSL2 0x1403d6f70
void SeqOwner::SetTrackGains(uint32_t count, const uint32_t* ids, const float* vals, const float* times) {
    for (uint32_t i = 0; i < count; ++i) {
        float t = (times != NULL) ? times[i] : 0.0f;
        m_busPending.SetBusGain(ids[i], vals[i], t);
    }
}

// FUNCTION: KTSL2 0x1403d7020
void SeqPlayerImpl::UpdateSnapshot() {
    SeqSlot* lastSlot = NULL;
    for (SeqSlot* slot = m_activeSlots.m_head; slot != NULL; slot = slot->m_next) {
        slot->m_children[0]->GetSnapshot(slot->m_snapshot);
        if ((slot->m_snapshot[0] & 2u) == 0) {
            for (uint32_t i = 1; i < 2; ++i) {
                SoundPlayerImpl* ch = slot->m_children[i];
                if (ch == NULL) {
                    break;
                }
                ch->GetSnapshot(slot->m_snapshot);
                if ((slot->m_snapshot[0] & 2u) != 0) {
                    break;
                }
            }
        }
        lastSlot = slot;
    }
    if (lastSlot != NULL) {
        memcpy(m_snapshot, lastSlot->m_snapshot, sizeof(m_snapshot));
        uint32_t bankId = (m_bankAsset != NULL) ? m_bankAsset->m_id30 : 0u;
        *(uint32_t*)(m_snapshot + 0x04) = bankId;
        *(uint32_t*)(m_snapshot + 0x08) = m_u84;
        *(uint32_t*)(m_snapshot + 0x24) = lastSlot->m_targetId;
    } else {
        reinterpret_cast<SoundPlayerImpl*>(this)->UpdateSnapshot();
    }
    uint32_t nextId = m_curTargetId;
    if (m_nextTargetId != 0 && *(uint32_t*)(m_snapshot + 0x24) == m_curTargetId) {
        nextId = m_nextTargetId;
    }
    *(uint32_t*)(m_snapshot + 0x28) = nextId;
}

static __forceinline uint32_t SeqDecodeCurveHi(uint32_t flags) {
    uint32_t bits = flags & 0xf0u;
    if (bits == 0x10u) return 1u;
    if (bits == 0x20u) return 2u;
    if (bits == 0x30u) return 3u;
    return 0u;
}

static __forceinline uint32_t SeqDecodeCurveLo(uint32_t flags) {
    uint32_t bits = flags & 0xfu;
    if (bits == 1u) return 1u;
    if (bits == 2u) return 2u;
    if (bits == 3u) return 3u;
    return 0u;
}

// FUNCTION: KTSL2 0x1403d71c0
int32_t SeqOwner::Update(void* engineCtx, uint32_t sampleRate, uint32_t deltaSamples, uint32_t lookaheadSamples) {
    if (m_state != 2) {
        return -4;
    }

    bool volDirty = false;
    bool pitchDirty = false;
    bool lpfDirty = false;
    bool hpfDirty = false;
    uint32_t busDirtyMask = 0;
    bool stopTriggered = false;

    if (deltaSamples != 0) {
        if (m_ramp298.m_dur > 0) {
            m_ramp298.Step(deltaSamples);
            volDirty = true;
        }
        if (m_ramp298.m_cur > 0.0f) {
            if (m_fadeRamp.m_duration > 0) {
                m_fadeRamp.Step(deltaSamples);
                volDirty = true;
            }
            if (m_holder1d0.m_ramp20.m_dur > 0) {
                m_holder1d0.m_ramp20.Step(deltaSamples);
                volDirty = true;
            }
            if (m_holder1d0.m_ramp40.m_dur > 0) {
                m_holder1d0.m_ramp40.Step(deltaSamples);
                pitchDirty = true;
            }
            OwnerRamp20* lpfRamp = reinterpret_cast<OwnerRamp20*>((uint8_t*)&m_holder1d0 + 0x60);
            if (lpfRamp->m_dur > 0) {
                lpfRamp->Step(deltaSamples);
                lpfDirty = true;
            }
            OwnerRamp20* hpfRamp = reinterpret_cast<OwnerRamp20*>((uint8_t*)&m_holder1d0 + 0x80);
            if (hpfRamp->m_dur > 0) {
                hpfRamp->Step(deltaSamples);
                hpfDirty = true;
            }
            for (uint32_t i = 0; i < 8; ++i) {
                if (m_busRamps.ramps[i].m_dur > 0) {
                    m_busRamps.ramps[i].Step(deltaSamples);
                    busDirtyMask |= (1u << i);
                }
            }
            if (m_i2b8 >= 0 && m_i2b8 < m_i2bc) {
                if (m_i2bc < 0) {
                    m_i2bc = (int32_t)deltaSamples;
                } else {
                    m_i2bc += (int32_t)deltaSamples;
                }
                if (m_i2bc >= m_i2b8) {
                    stopTriggered = true;
                }
            }
        }
    }

    if ((m_dirtyFlags & 2u) != 0) {
        m_dirtyFlags &= ~2u;
        volDirty = true;
    }
    if ((m_dirtyFlags & 4u) != 0) {
        m_dirtyFlags &= ~4u;
        pitchDirty = true;
    }
    if ((m_dirtyFlags & 8u) != 0) {
        m_dirtyFlags &= ~8u;
        lpfDirty = true;
    }
    if ((m_dirtyFlags & 0x10u) != 0) {
        m_dirtyFlags &= ~0x10u;
        hpfDirty = true;
    }
    for (uint32_t i = 0; i < 8; ++i) {
        uint32_t bit = 0x1000u << i;
        if ((m_dirtyFlags & bit) != 0) {
            busDirtyMask |= (1u << i);
            m_dirtyFlags &= ~bit;
        }
    }

    bool isPaused = false;
    bool hardStop = false;
    if (m_ramp298.m_dur == 0 && m_ramp298.m_cur == 0.0f) {
        isPaused = true;
        if ((m_dirtyFlags & 0x20u) != 0) {
            hardStop = true;
        }
    }
    if (!hardStop) {
        if ((m_dirtyFlags & 1u) != 0) {
            stopTriggered = true;
        } else if (m_fadeRamp.m_duration == 0 && m_fadeRamp.m_current == 0.0f) {
            hardStop = true;
        }
    }

    if (!isPaused && m_nodeElapsed != NULL) {
        for (uint32_t i = 0; i < m_nodeCount; ++i) {
            if (m_nodeProgress[i] >= 0.0f) {
                m_nodeElapsed[i] += deltaSamples;
            }
        }
    }

    SeqSlot* slot = m_activeSlots.m_head;
    SeqSlot* lastAliveSlot = NULL;
    if (slot == NULL) {
        return -46;
    }

    while (slot != NULL) {
        SeqSlot* nextSlot = slot->m_next;
        if (slot->m_b99) {
            lastAliveSlot = slot;
            slot = nextSlot;
            continue;
        }
        if (hardStop) {
            for (uint32_t i = 0; i < 2; ++i) {
                SoundPlayerImpl* ch = slot->m_children[i];
                if (ch == NULL) {
                    break;
                }
                if ((uint32_t)ch->m_state <= 2u) {
                    ch->m_holder120.Set01(1u, 0.0f);
                    ch->m_holder178.Set01(1u, 0.0f);
                    ch->m_holder120.m_dirty &= ~1u;
                }
                if ((ch->m_flags & 1u) != 0) {
                    ch->m_flags &= ~1u;
                }
                *(void**)((uint8_t*)ch + 0x10) = NULL;
                slot->m_children[i] = NULL;
            }
            if (m_nodeProgress != NULL && slot->m_fA4 >= 0.0f) {
                m_nodeProgress[slot->m_nodeIdx] = slot->m_fA4;
                if (m_nodeElapsed != NULL) {
                    m_nodeElapsed[slot->m_nodeIdx] = 0;
                }
            }
            void* cb = *(void**)((uint8_t*)engineCtx + 0x180);
            if (cb != NULL) {
                (*(SeqCallbackVtbl**)cb)->onSlotEnd(
                    cb, *(const uint32_t*)((const uint8_t*)this + 0x28),
                    slot->m_slotId, slot->m_nodeId);
            }
            m_activeSlots.Remove(slot);
            SeqResetSlot(slot);
            SeqPushBack(&m_freeSlots, slot);
            slot = nextSlot;
            continue;
        }

        bool hasRunningChild = false;
        uint32_t idx = 0;
        uint32_t bitPos = 16;
        while (bitPos < 20) {
            SoundPlayerImpl* ch = slot->m_children[idx];
            if (ch == NULL) {
                break;
            }
            if (ch->m_state >= 0 && ch->m_state <= 2) {
                hasRunningChild = true;
                ++idx;
                bitPos += 2;
            } else if (ch->m_state == 3 || ch->m_state == 4) {
                if (!stopTriggered && slot->m_next == NULL && (slot->m_b98 || slot->m_prev != NULL)) {
                    ++idx;
                    bitPos += 2;
                } else {
                    if ((ch->m_flags & 1u) != 0) {
                        ch->m_flags &= ~1u;
                    }
                    *(void**)((uint8_t*)ch + 0x10) = NULL;
                    if (idx < 1) {
                        uint32_t j = idx;
                        uint32_t bp = bitPos;
                        SoundPlayerImpl** p = &slot->m_children[j];
                        while (bp < 18) {
                            *p = slot->m_children[++j];
                            slot->m_flags &= ~(3u << bp);
                            if (*p == NULL) {
                                goto next_prune;
                            }
                            bp += 2;
                            ++p;
                        }
                    }
                    slot->m_children[1] = NULL;
                    slot->m_flags &= 0xfff3ffffu;
                next_prune:;
                }
            } else {
                ++idx;
                bitPos += 2;
            }
        }

        if (slot->m_children[0] == NULL) {
            if (m_nodeProgress != NULL && slot->m_fA4 >= 0.0f) {
                m_nodeProgress[slot->m_nodeIdx] = slot->m_fA4;
                if (m_nodeElapsed != NULL) {
                    m_nodeElapsed[slot->m_nodeIdx] = 0;
                }
            }
            void* cb = *(void**)((uint8_t*)engineCtx + 0x180);
            if (cb != NULL) {
                (*(SeqCallbackVtbl**)cb)->onSlotEnd(
                    cb, *(const uint32_t*)((const uint8_t*)this + 0x28),
                    slot->m_slotId, slot->m_nodeId);
            }
            m_activeSlots.Remove(slot);
            SeqResetSlot(slot);
            SeqPushBack(&m_freeSlots, slot);
            slot = nextSlot;
            continue;
        }

        if (!hasRunningChild) {
            if (slot->m_b98) {
                slot->m_flags |= 0x20u;
                slot->m_b99 = true;
            }
            lastAliveSlot = slot;
            slot = nextSlot;
            continue;
        }

        bool needChildFlush = false;
        bool slotRampStepped = false;
        if (stopTriggered) {
            if ((slot->m_flags & 0x18u) == 0) {
                for (uint32_t i = 0; i < 2; ++i) {
                    SoundPlayerImpl* ch = slot->m_children[i];
                    if (ch == NULL) {
                        break;
                    }
                    if ((uint32_t)ch->m_state <= 2u) {
                        ch->m_holder120.Set01(((m_dirtyFlags & 0x20u) != 0) ? 6u : 0u, 0.0f);
                    }
                }
                slot->m_flags |= 0x10u;
                needChildFlush = true;
            }
        } else if ((slot->m_flags & 1u) != 0) {
            if (slot->m_uAC > deltaSamples) {
                slot->m_uAC -= deltaSamples;
            } else {
                slot->m_uAC = 0;
                slot->m_flags &= ~1u;
                if (slot->m_fB0 > 0.0f) {
                    slot->m_ramp.m_curveType = (int32_t)slot->m_uB4;
                    slot->m_ramp.m_start = slot->m_ramp.m_current;
                    slot->m_ramp.m_target = 0.0f;
                    slot->m_ramp.m_elapsed = 0;
                    slot->m_ramp.m_curvePower = 0.0f;
                    slot->m_ramp.m_duration = (uint32_t)((float)sampleRate * slot->m_ramp.m_current * slot->m_fB0);
                    slot->m_flags |= 2u;
                } else {
                    for (uint32_t i = 0; i < 2; ++i) {
                        SoundPlayerImpl* ch = slot->m_children[i];
                        if (ch == NULL) {
                            break;
                        }
                        if ((uint32_t)ch->m_state <= 2u) {
                            ch->m_holder120.Set01(1u, 0.0f);
                        }
                    }
                    slot->m_flags |= 8u;
                    needChildFlush = true;
                }
            }
        } else if ((slot->m_flags & 2u) != 0) {
            if (deltaSamples != 0 && slot->m_ramp.m_duration > 0) {
                slot->m_ramp.Step(deltaSamples);
            }
            if (slot->m_ramp.m_duration > 0) {
                slotRampStepped = true;
            } else {
                for (uint32_t i = 0; i < 2; ++i) {
                    SoundPlayerImpl* ch = slot->m_children[i];
                    if (ch == NULL) {
                        break;
                    }
                    if ((uint32_t)ch->m_state <= 2u) {
                        ch->m_holder120.Set01(1u, 0.0f);
                    }
                }
                slot->m_flags = (slot->m_flags & ~2u) | 8u;
                needChildFlush = true;
            }
        }

        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = slot->m_children[i];
            if (ch == NULL) {
                break;
            }
            if ((uint32_t)ch->m_state <= 2u) {
                if (volDirty || slotRampStepped) {
                    float vol = m_fadeRamp.m_current * m_ramp298.m_cur * m_holder1d0.m_ramp20.m_cur *
                                slot->m_ramp.m_current * slot->m_fA0;
                    ch->m_holder120.Set02(vol, 0.0f);
                    needChildFlush = true;
                }
                if (pitchDirty) {
                    ch->m_holder120.Set04(m_holder1d0.m_ramp40.m_cur, 0.0f);
                    needChildFlush = true;
                }
                if (lpfDirty) {
                    ch->m_holder120.Set08(m_holder1d0.m_f68, 0.0f);
                    needChildFlush = true;
                }
                if (hpfDirty) {
                    ch->m_holder120.Set10(m_holder1d0.m_f88, 0.0f);
                    needChildFlush = true;
                }
                if (busDirtyMask != 0) {
                    uint32_t type = *(const uint32_t*)((const uint8_t*)ch + 8);
                    if (type == 4) {
                        SeqOwner* sq = reinterpret_cast<SeqOwner*>((uint8_t*)ch - 0x48);
                        for (uint32_t b = 0; b < 8; ++b) {
                            if ((busDirtyMask & (1u << b)) != 0) {
                                sq->m_busPending.SetBusGain(b, m_busRamps.ramps[b].m_cur, 0.0f);
                            }
                        }
                    } else if (type == 2) {
                        EffectOwner* eo = reinterpret_cast<EffectOwner*>((uint8_t*)ch - 0x48);
                        for (uint32_t b = 0; b < 8; ++b) {
                            if ((busDirtyMask & (1u << b)) != 0) {
                                eo->SetTrackGain(b, m_busRamps.ramps[b].m_cur, 0.0f);
                            }
                        }
                    }
                }
            }
        }

        if (isPaused) {
            if ((slot->m_flags & 4u) == 0) {
                for (uint32_t i = 0; i < 2; ++i) {
                    SoundPlayerImpl* ch = slot->m_children[i];
                    if (ch == NULL) {
                        break;
                    }
                    if ((uint32_t)ch->m_state <= 2u) {
                        ch->m_holder120.Set100(0.0f);
                    }
                }
                slot->m_flags |= 4u;
                needChildFlush = true;
            }
        } else if ((slot->m_flags & 4u) != 0) {
            for (uint32_t i = 0; i < 2; ++i) {
                SoundPlayerImpl* ch = slot->m_children[i];
                if (ch == NULL) {
                    break;
                }
                if ((uint32_t)ch->m_state <= 2u) {
                    ch->m_holder120.Set200(0.0f);
                }
            }
            slot->m_flags &= ~4u;
            needChildFlush = true;
        }

        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = slot->m_children[i];
            if (ch == NULL) {
                break;
            }
            if (ch->GetPlaybackPos(&slot->m_fA4, &slot->m_uA8) == 0) {
                slot->m_flags |= 0x20u;
            }
            if ((uint32_t)ch->m_state <= 2u) {
                break;
            }
        }

        if (slot->m_fD8 > 0.0f) {
            uint32_t ci = 0;
            uint32_t bp = 16;
            while (bp < 20) {
                SoundPlayerImpl* ch = slot->m_children[ci];
                if (ch == NULL) {
                    break;
                }
                uint32_t subFlags = (slot->m_flags >> bp) & 3u;
                if ((subFlags & 2u) != 0) {
                    ++ci;
                    bp += 2;
                    continue;
                }
                float curPos = 0.0f;
                uint32_t curSamp = 0;
                if (ch->GetPlaybackPos(&curPos, &curSamp) == 0) {
                    if ((subFlags & 1u) != 0) {
                        float sr = (float)sampleRate;
                        uint32_t endSamp = (uint32_t)(sr * slot->m_fD8);
                        float thresh = (endSamp > lookaheadSamples) ? ((float)(endSamp - lookaheadSamples) / sr) : 0.0f;
                        if (curPos >= thresh) {
                            if ((uint32_t)ch->m_state <= 2u) {
                                if (slot->m_fE0 <= 0.0f) {
                                    ch->m_holder120.Set01(1u, 0.0f);
                                } else {
                                    uint32_t mode = slot->m_flags & 0xf00u;
                                    uint32_t cmd;
                                    if ((m_dirtyFlags & 0x20u) != 0) {
                                        cmd = (mode == 0x100u) ? 8u : (mode == 0x200u) ? 9u : (mode == 0x300u) ? 10u : 7u;
                                    } else {
                                        cmd = (mode == 0x100u) ? 3u : (mode == 0x200u) ? 4u : (mode == 0x300u) ? 5u : 2u;
                                    }
                                    ch->m_holder120.Set01(cmd, slot->m_fE0);
                                }
                                needChildFlush = true;
                            }
                            slot->m_flags |= (2u << bp);
                            if (slot->ShiftChild(ci)) {
                                continue;
                            }
                        }
                    } else {
                        float rem = slot->m_fD8 - curPos;
                        if (rem < 1.0f) {
                            uint32_t freeIdx = ci + 1;
                            while (freeIdx < 2 && slot->m_children[freeIdx] != NULL) {
                                ++freeIdx;
                            }
                            if (freeIdx < 2) {
                                uint32_t soundId = *(const uint32_t*)((const uint8_t*)ch->m_asset->m_data + 8);
                                uint32_t subKey = *(const uint32_t*)((const uint8_t*)ch + 0x3c);
                                uint32_t mode = slot->m_flags & 0xf00u;
                                uint32_t curve = (mode == 0x100u) ? 1u : (mode == 0x200u) ? 2u : (mode == 0x300u) ? 3u : 0u;
                                uint32_t handle = 0;
                                int32_t err = SpawnChildPlayer(
                                    engineCtx, soundId, subKey, false, true,
                                    slot->m_fD4, slot->m_fDC, curve, slot->m_fA0,
                                    &slot->m_children[freeIdx], &handle);
                                if (err == 0) {
                                    if (rem > 0.0f) {
                                        union { uint32_t u; float f; } pitchVal;
                                        pitchVal.u = 0;
                                        GetPlaybackSample(&pitchVal.u);
                                        float rate = exp2f(pitchVal.f);
                                        uint32_t delay = (uint32_t)((float)sampleRate * (rem / rate)) + slot->m_uA8;
                                        slot->m_children[freeIdx]->DispatchVfn38(delay);
                                    }
                                    slot->m_flags |= (1u << bp);
                                } else if (nextSlot != NULL) {
                                    SeqResetSlot(nextSlot);
                                    SeqPushFront(&m_freeSlots, nextSlot);
                                    nextSlot = NULL;
                                }
                            }
                        }
                    }
                }
                ++ci;
                bp += 2;
            }
        }

        if (needChildFlush) {
            for (uint32_t i = 0; i < 2; ++i) {
                SoundPlayerImpl* ch = slot->m_children[i];
                if (ch == NULL) {
                    break;
                }
                if ((uint32_t)ch->m_state <= 2u && (ch->m_holder120.m_dirty & 0x31fu) != 0) {
                    if ((ch->m_holder120.m_dirty & 1u) != 0) {
                        ch->m_holder178.Set01(ch->m_holder120.m_u04, ch->m_holder120.m_f08);
                    }
                    if ((ch->m_holder120.m_dirty & 2u) != 0) {
                        ch->m_holder178.Set02(ch->m_holder120.m_f0c, ch->m_holder120.m_f10);
                    }
                    if ((ch->m_holder120.m_dirty & 4u) != 0) {
                        ch->m_holder178.Set04(ch->m_holder120.m_f14, ch->m_holder120.m_f18);
                    }
                    if ((ch->m_holder120.m_dirty & 8u) != 0) {
                        ch->m_holder178.Set08(ch->m_holder120.m_f1c, ch->m_holder120.m_f20);
                    }
                    if ((ch->m_holder120.m_dirty & 0x10u) != 0) {
                        ch->m_holder178.Set10(ch->m_holder120.m_f24, ch->m_holder120.m_f28);
                    }
                    if ((ch->m_holder120.m_dirty & 0x100u) != 0) {
                        ch->m_holder178.Set100(ch->m_holder120.m_f50);
                    } else if ((ch->m_holder120.m_dirty & 0x200u) != 0) {
                        ch->m_holder178.Set200(ch->m_holder120.m_f50);
                    }
                    ch->m_holder120.m_dirty &= 0xfffffce0u;
                }
            }
        }

        lastAliveSlot = slot;
        slot = nextSlot;
    }

    if (lastAliveSlot == NULL) {
        return -46;
    }
    if (hardStop || m_freeSlots.m_count == 0) {
        return 0;
    }
    if (lastAliveSlot->m_targetId == m_curTargetId) {
        if (m_nextTargetId != 0) {
            m_curTargetId = m_nextTargetId;
            m_nextTargetId = 0;
        }
        return 0;
    }
    if (isPaused) {
        return 0;
    }

    if (lastAliveSlot->m_b99) {
        const uint8_t* seqData = (const uint8_t*)m_bankAsset->m_data;
        if (*(const uint32_t*)seqData != 0xf13bd2a9u) {
            return 0;
        }
        uint32_t nodeCount = *(const uint32_t*)(seqData + 0x24);
        uint32_t nodeIdx = 0;
        const uint8_t* nodeData = NULL;
        for (uint32_t i = 0; i < nodeCount; ++i) {
            uint32_t tblOff = *(const uint32_t*)(seqData + 0x28);
            const uint8_t* cand = seqData + *(const uint32_t*)(seqData + tblOff + (size_t)i * 4u);
            if (*(const uint32_t*)(cand + 4) == m_curTargetId ||
                ((*(const uint32_t*)cand & 0x10000u) != 0 &&
                 (*(const uint8_t*)(cand + 0x34) & 1u) != 0 &&
                 *(const uint32_t*)(cand + 0x3c) == m_curTargetId)) {
                nodeIdx = i;
                nodeData = cand;
                break;
            }
        }
        if (nodeData == NULL) {
            return 0;
        }
        SoundPlayerImpl* newChild = NULL;
        uint32_t handle = 0;
        int32_t err = SpawnChildPlayer(
            engineCtx, *(const uint32_t*)(nodeData + 8), *(const uint32_t*)(nodeData + 0xc),
            false, true, 0.0f, -1.0f, 0, *(const float*)(nodeData + 0x24),
            &newChild, &handle);
        if (err != 0) {
            return 0;
        }
        uint32_t prevTargetId = lastAliveSlot->m_targetId;
        if (m_nodeProgress != NULL && lastAliveSlot->m_fA4 >= 0.0f) {
            m_nodeProgress[lastAliveSlot->m_nodeIdx] = lastAliveSlot->m_fA4;
            if (m_nodeElapsed != NULL) {
                m_nodeElapsed[lastAliveSlot->m_nodeIdx] = 0;
            }
        }
        void* cb = *(void**)((uint8_t*)engineCtx + 0x180);
        if (cb != NULL) {
            (*(SeqCallbackVtbl**)cb)->onSlotEnd(
                cb, *(const uint32_t*)((const uint8_t*)this + 0x28),
                lastAliveSlot->m_slotId, lastAliveSlot->m_nodeId);
        }
        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = lastAliveSlot->m_children[i];
            if (ch == NULL) {
                break;
            }
            if ((ch->m_flags & 1u) != 0) {
                ch->m_flags &= ~1u;
            }
            *(void**)((uint8_t*)ch + 0x10) = NULL;
            lastAliveSlot->m_children[i] = NULL;
        }
        --m_activeSlots.m_count;
        if (m_activeSlots.m_head == lastAliveSlot) {
            m_activeSlots.m_head = lastAliveSlot->m_next;
            if (m_activeSlots.m_tail == lastAliveSlot) {
                m_activeSlots.m_tail = NULL;
            } else {
                lastAliveSlot->m_next->m_prev = NULL;
            }
        } else if (m_activeSlots.m_tail == lastAliveSlot) {
            m_activeSlots.m_tail = lastAliveSlot->m_prev;
            lastAliveSlot->m_prev->m_next = NULL;
        } else {
            lastAliveSlot->m_prev->m_next = lastAliveSlot->m_next;
            lastAliveSlot->m_next->m_prev = lastAliveSlot->m_prev;
        }
        lastAliveSlot->m_next = NULL;
        lastAliveSlot->m_prev = NULL;
        SeqResetSlot(lastAliveSlot);
        lastAliveSlot->m_children[0] = newChild;
        lastAliveSlot->m_targetId = m_curTargetId;
        lastAliveSlot->m_nodeId = *(const uint32_t*)(nodeData + 4);
        lastAliveSlot->m_nodeIdx = nodeIdx;
        lastAliveSlot->m_b99 = false;
        lastAliveSlot->m_b98 = (*(const uint8_t*)nodeData & 1u) != 0;
        lastAliveSlot->m_fA0 = *(const float*)(nodeData + 0x24);
        lastAliveSlot->m_fA4 = -1.0f;
        lastAliveSlot->m_uA8 = 0;
        *(void**)((uint8_t*)newChild + 0x10) = static_cast<SeqPlayerImpl*>(this);
        if ((*(const uint32_t*)nodeData & 0x10000u) != 0 &&
            (*(const uint8_t*)(nodeData + 0x34) & 2u) != 0) {
            lastAliveSlot->m_fD4 = *(const float*)(nodeData + 0x44);
            lastAliveSlot->m_fD8 = *(const float*)(nodeData + 0x48);
            lastAliveSlot->m_fDC = *(const float*)(nodeData + 0x4c);
            lastAliveSlot->m_fE0 = *(const float*)(nodeData + 0x50);
            uint32_t mode = *(const uint32_t*)(nodeData + 0x34) & 0xf0u;
            if (mode == 0x10u) {
                lastAliveSlot->m_flags |= 0x100u;
            } else if (mode == 0x20u) {
                lastAliveSlot->m_flags |= 0x200u;
            } else if (mode == 0x30u) {
                lastAliveSlot->m_flags |= 0x300u;
            }
        }
        SeqPushBack(&m_activeSlots, lastAliveSlot);
        if (cb != NULL) {
            (*(SeqCallbackVtbl**)cb)->onSlotTransition(
                cb, *(const uint32_t*)((const uint8_t*)this + 0x28),
                lastAliveSlot->m_slotId, lastAliveSlot->m_nodeId, 0.0f,
                lastAliveSlot->m_slotId, prevTargetId, -1.0f);
        }
        return 0;
    }

    if ((lastAliveSlot->m_flags & 0x20u) == 0) {
        return 0;
    }

    const uint8_t* seqData = (const uint8_t*)m_bankAsset->m_data;
    if (*(const uint32_t*)seqData != 0xf13bd2a9u) {
        return 0;
    }
    const uint8_t* nodeTbl = seqData + *(const uint32_t*)(seqData + 0x28);
    const uint8_t* curNode = seqData + *(const uint32_t*)(nodeTbl + (size_t)lastAliveSlot->m_nodeIdx * 4u);
    if (curNode == NULL) {
        return 0;
    }
    uint32_t depth = 0;
    const uint8_t* edge = FindTransitionEdge(seqData, curNode, m_curTargetId, &depth);
    if (edge == NULL) {
        return 0;
    }

    uint32_t destIdx = *(const uint32_t*)(edge + 4);
    const uint8_t* destNode = seqData + *(const uint32_t*)(seqData + *(const uint32_t*)(seqData + 0x28) + (size_t)destIdx * 4u);
    float destLoopStart = -1.0f;
    float destLoopEnd = -1.0f;
    if ((*(const uint32_t*)destNode & 0x10000u) != 0 && (*(const uint8_t*)(destNode + 0x34) & 2u) != 0) {
        destLoopStart = *(const float*)(destNode + 0x44);
        destLoopEnd = *(const float*)(destNode + 0x48);
    }

    float lookaheadSec = *(const float*)(seqData + 0x1c);
    if (lookaheadSec <= 0.0f) {
        lookaheadSec = 1.0f;
    }
    float curPos = lastAliveSlot->m_fA4;
    const uint8_t* rules = edge + *(const uint32_t*)(edge + 8);
    uint32_t ruleCount = *(const uint32_t*)(edge + 0xc);
    if (ruleCount == 0) {
        return 0;
    }

    float startPos = 0.0f;
    float fadeIn = 0.0f;
    float fadeOut = 0.0f;
    float newDelay = 0.0f;
    float oldDelay = 0.0f;
    uint32_t fadeInCurve = 0;
    uint32_t fadeOutCurve = 0;
    bool matched = false;

    for (uint32_t r = 0; r < ruleCount; ++r) {
        const uint8_t* rule = rules + (size_t)r * 0x1cu;
        uint32_t rFlags = *(const uint32_t*)rule;
        if ((rFlags & 0x100u) != 0) {
            float winStart = *(const float*)(rule + 4);
            float winEnd = *(const float*)(rule + 8);
            if (winStart <= curPos && curPos < winEnd) {
                bool useElapsed = false;
                bool useSaved = false;
                if (m_nodeElapsed != NULL && (rFlags & 0x80000u) != 0) {
                    if (m_nodeProgress[destIdx] >= 0.0f) {
                        useElapsed = true;
                    }
                } else if (m_nodeProgress != NULL && (rFlags & 0x40000u) != 0) {
                    if (m_nodeProgress[destIdx] >= 0.0f) {
                        useSaved = true;
                    }
                }
                if (useElapsed || useSaved) {
                    ++r;
                    while (r < ruleCount) {
                        const uint8_t* cand = rules + (size_t)r * 0x1cu;
                        if (*(const float*)(cand + 0xc) < 0.0f) {
                            rule = cand;
                            break;
                        }
                        ++r;
                    }
                    if (r == ruleCount) {
                        return 0;
                    }
                } else if ((rFlags & 0x4000u) != 0) {
                    m_rngSeed = m_rngSeed * 0x343fdULL + 0x269ec3ULL;
                    float rnd = (float)((m_rngSeed >> 16) & 0x7fffu) / 32767.0f;
                    while (*(const float*)(rule + 0x18) < rnd) {
                        ++r;
                        if (r == *(const uint32_t*)(edge + 0xc)) {
                            break;
                        }
                        rule = rules + (size_t)r * 0x1cu;
                    }
                    if (r == *(const uint32_t*)(edge + 0xc)) {
                        return 0;
                    }
                }
                fadeIn = *(const float*)(rule + 0x14);
                fadeOut = *(const float*)(rule + 0x10);
                if (useElapsed) {
                    uint32_t el = m_nodeElapsed[destIdx];
                    float base = m_nodeProgress[destIdx];
                    startPos = base + (float)(el / sampleRate) + (float)(el % sampleRate) / (float)sampleRate;
                    if (destLoopEnd > 0.0f && startPos >= destLoopEnd && base < destLoopEnd) {
                        float loopLen = destLoopEnd - destLoopStart;
                        startPos -= destLoopStart;
                        while (startPos >= loopLen) {
                            startPos -= loopLen;
                        }
                        startPos += destLoopStart;
                    }
                } else if (useSaved) {
                    startPos = m_nodeProgress[destIdx];
                } else {
                    startPos = *(const float*)(rule + 0xc);
                    if (startPos < 0.0f) {
                        startPos = 0.0f;
                    }
                }
                if (destLoopEnd > 0.0f) {
                    if (useElapsed || useSaved) {
                        float maxStart = destLoopEnd - 1.0f - fadeOut;
                        if (startPos <= destLoopEnd && startPos >= maxStart) {
                            startPos = (maxStart > 0.0f) ? maxStart : 0.0f;
                        }
                    } else {
                        if (startPos <= destLoopEnd && startPos >= destLoopEnd - 1.0f) {
                            return 0;
                        }
                    }
                }
                uint32_t selFlags = *(const uint32_t*)rule;
                newDelay = 0.0f;
                oldDelay = 0.0f;
                if ((selFlags & 0x1000u) != 0) {
                    if (fadeOut > fadeIn) {
                        newDelay = fadeOut - fadeIn;
                    } else {
                        oldDelay = fadeIn - fadeOut;
                    }
                } else if ((selFlags & 0x2000u) != 0) {
                    newDelay = fadeOut;
                }
                fadeInCurve = SeqDecodeCurveHi(selFlags);
                fadeOutCurve = SeqDecodeCurveLo(selFlags);
                matched = true;
                break;
            }
            if ((rFlags & 0xc4000u) != 0) {
                while (r + 1 < ruleCount) {
                    const uint8_t* nxt = rules + (size_t)(r + 1) * 0x1cu;
                    if (*(const float*)(nxt + 4) != winStart || *(const float*)(nxt + 8) != winEnd) {
                        break;
                    }
                    ++r;
                }
            }
        } else if ((rFlags & 0x200u) != 0) {
            float winStart = *(const float*)(rule + 4);
            float winEnd = *(const float*)(rule + 8);
            if (winStart <= curPos && curPos < winEnd) {
                if ((rFlags & 0x4000u) != 0) {
                    m_rngSeed = m_rngSeed * 0x343fdULL + 0x269ec3ULL;
                    float rnd = (float)((m_rngSeed >> 16) & 0x7fffu) / 32767.0f;
                    while (*(const float*)(rule + 0x18) < rnd) {
                        ++r;
                        if (r == *(const uint32_t*)(edge + 0xc)) {
                            break;
                        }
                        rule = rules + (size_t)r * 0x1cu;
                    }
                    if (r == *(const uint32_t*)(edge + 0xc)) {
                        return 0;
                    }
                }
                fadeIn = *(const float*)(rule + 0x14);
                fadeOut = *(const float*)(rule + 0x10);
                float baseOff = *(const float*)(rule + 0xc);
                if (baseOff <= 0.0f) {
                    baseOff = *(const float*)(destNode + 0x10);
                }
                startPos = (curPos - *(const float*)(rule + 4)) + baseOff + 0.5f;
                if (destLoopEnd > 0.0f) {
                    if (startPos >= destLoopEnd && baseOff < destLoopEnd) {
                        float loopLen = destLoopEnd - destLoopStart;
                        startPos -= destLoopStart;
                        while (startPos >= loopLen) {
                            startPos -= loopLen;
                        }
                        startPos += destLoopStart;
                    }
                    if (startPos <= destLoopEnd && startPos >= destLoopEnd - 1.0f) {
                        return 0;
                    }
                }
                uint32_t selFlags = *(const uint32_t*)rule;
                newDelay = 0.5f;
                oldDelay = 0.5f;
                if ((selFlags & 0x1000u) != 0) {
                    if (fadeOut > fadeIn) {
                        newDelay = (fadeOut - fadeIn) + 0.5f;
                    } else {
                        oldDelay = (fadeIn - fadeOut) + 0.5f;
                    }
                } else if ((selFlags & 0x2000u) != 0) {
                    newDelay = fadeOut + 0.5f;
                }
                fadeInCurve = SeqDecodeCurveHi(selFlags);
                fadeOutCurve = SeqDecodeCurveLo(selFlags);
                matched = true;
                break;
            }
            if ((rFlags & 0xc4000u) != 0) {
                while (r + 1 < ruleCount) {
                    const uint8_t* nxt = rules + (size_t)(r + 1) * 0x1cu;
                    if (*(const float*)(nxt + 4) != winStart || *(const float*)(nxt + 8) != winEnd) {
                        break;
                    }
                    ++r;
                }
            }
        } else {
            bool useElapsed = (m_nodeElapsed != NULL && (rFlags & 0x80000u) != 0 && m_nodeProgress[destIdx] >= 0.0f);
            bool useSaved = (m_nodeProgress != NULL && (rFlags & 0x40000u) != 0 && m_nodeProgress[destIdx] >= 0.0f);
            bool isSampleUnit = ((*(const uint32_t*)curNode >> 1) & 1u) != 0;
            bool hasLoop = isSampleUnit ? (*(const uint32_t*)(curNode + 0x20) != 0) : (*(const float*)(curNode + 0x20) > 0.0f);
            float winStart = *(const float*)(rule + 4);
            float winEnd = *(const float*)(rule + 8);
            float cueTime = winEnd;
            if ((rFlags & 0x1000u) != 0) {
                cueTime += (*(const float*)(rule + 0x14) - *(const float*)(rule + 0x10));
            } else if ((rFlags & 0x2000u) != 0) {
                cueTime -= *(const float*)(rule + 0x10);
            }
            bool cueHit = false;
            if (cueTime >= winStart) {
                float diff = -1.0f;
                bool ok = true;
                if (hasLoop) {
                    if (isSampleUnit) {
                        float sr = (float)(*(const uint32_t*)(curNode + 0x14));
                        uint32_t loopStartSamp = *(const uint32_t*)(curNode + 0x1c);
                        uint32_t cueSamp = (uint32_t)(sr * cueTime);
                        if (!useSaved && !useElapsed && *(const float*)(rule + 0xc) == 0.0f) {
                            uint32_t preSamp = (uint32_t)(sr * *(const float*)(destNode + 0x10));
                            if (cueSamp < preSamp) {
                                ok = false;
                            } else if (cueSamp >= loopStartSamp) {
                                cueSamp -= preSamp;
                                if (cueSamp < loopStartSamp) {
                                    ok = false;
                                }
                            } else {
                                cueSamp -= preSamp;
                            }
                        }
                        if (ok) {
                            uint32_t targetSamp = (uint32_t)((lookaheadSec + curPos) * sr);
                            if (cueSamp < targetSamp) {
                                if (cueSamp < loopStartSamp) {
                                    ok = false;
                                } else {
                                    cueSamp += *(const uint32_t*)(curNode + 0x20);
                                    if (cueSamp < targetSamp) {
                                        ok = false;
                                    }
                                }
                            }
                            if (ok) {
                                diff = (float)(cueSamp - targetSamp) / sr;
                            }
                        }
                    } else {
                        float loopStartSec = *(const float*)(curNode + 0x1c);
                        float adjCue = cueTime;
                        if (!useSaved && !useElapsed && *(const float*)(rule + 0xc) == 0.0f) {
                            bool wasGe = (adjCue >= loopStartSec);
                            adjCue -= *(const float*)(destNode + 0x10);
                            if (wasGe && adjCue < loopStartSec) {
                                ok = false;
                            }
                        }
                        if (ok) {
                            diff = adjCue - (lookaheadSec + curPos);
                            if (diff < 0.0f && adjCue >= loopStartSec) {
                                diff += *(const float*)(curNode + 0x20);
                            }
                        }
                    }
                } else {
                    float adjCue = cueTime;
                    if (!useSaved && !useElapsed && *(const float*)(rule + 0xc) == 0.0f) {
                        adjCue -= *(const float*)(destNode + 0x10);
                    }
                    diff = adjCue - (lookaheadSec + curPos);
                }
                if (ok && diff >= 0.0f && diff <= 0.3f) {
                    cueHit = true;
                }
            }

            if (cueHit) {
                if (useSaved || useElapsed) {
                    ++r;
                    while (r < ruleCount) {
                        const uint8_t* cand = rules + (size_t)r * 0x1cu;
                        if (*(const float*)(cand + 0xc) < 0.0f) {
                            rule = cand;
                            break;
                        }
                        ++r;
                    }
                    if (r == ruleCount) {
                        return 0;
                    }
                } else if ((rFlags & 0x4000u) != 0) {
                    m_rngSeed = m_rngSeed * 0x343fdULL + 0x269ec3ULL;
                    float rnd = (float)((m_rngSeed >> 16) & 0x7fffu) / 32767.0f;
                    while (*(const float*)(rule + 0x18) < rnd) {
                        ++r;
                        if (r == *(const uint32_t*)(edge + 0xc)) {
                            break;
                        }
                        rule = rules + (size_t)r * 0x1cu;
                    }
                    if (r == *(const uint32_t*)(edge + 0xc)) {
                        return 0;
                    }
                }
                fadeIn = *(const float*)(rule + 0x14);
                fadeOut = *(const float*)(rule + 0x10);
                if (useElapsed) {
                    uint32_t el = m_nodeElapsed[destIdx];
                    float base = m_nodeProgress[destIdx];
                    startPos = base + (float)(el / sampleRate) + (float)(el % sampleRate) / (float)sampleRate;
                    if (destLoopEnd > 0.0f && startPos >= destLoopEnd && base < destLoopEnd) {
                        float loopLen = destLoopEnd - destLoopStart;
                        startPos -= destLoopStart;
                        while (startPos >= loopLen) {
                            startPos -= loopLen;
                        }
                        startPos += destLoopStart;
                    }
                } else if (useSaved) {
                    startPos = m_nodeProgress[destIdx];
                } else {
                    startPos = *(const float*)(rule + 0xc);
                    if (startPos <= 0.0f) {
                        startPos = -*(const float*)(destNode + 0x10);
                    }
                }
                newDelay = *(const float*)(rule + 8);
                oldDelay = cueTime;
                if (hasLoop) {
                    if (newDelay < curPos) {
                        if (isSampleUnit) {
                            float sr = (float)(*(const uint32_t*)(curNode + 0x14));
                            uint32_t sNew = (uint32_t)(sr * newDelay);
                            uint32_t sCur = (uint32_t)(sr * curPos);
                            newDelay = (float)(sNew - sCur + *(const uint32_t*)(curNode + 0x20)) / sr;
                        } else {
                            newDelay = (newDelay + *(const float*)(curNode + 0x20)) - curPos;
                        }
                    } else {
                        newDelay -= curPos;
                    }
                    if (oldDelay < curPos) {
                        if (isSampleUnit) {
                            float sr = (float)(*(const uint32_t*)(curNode + 0x14));
                            uint32_t sOld = (uint32_t)(sr * oldDelay);
                            uint32_t sCur = (uint32_t)(sr * curPos);
                            oldDelay = (float)(sOld - sCur + *(const uint32_t*)(curNode + 0x20)) / sr;
                        } else {
                            oldDelay = (oldDelay + *(const float*)(curNode + 0x20)) - curPos;
                        }
                    } else {
                        oldDelay -= curPos;
                    }
                } else {
                    newDelay -= curPos;
                    oldDelay -= curPos;
                }
                if (startPos < 0.0f) {
                    newDelay += startPos;
                    if (newDelay <= lookaheadSec) {
                        return 0;
                    }
                    oldDelay += startPos;
                    if (oldDelay <= 0.0f) {
                        return 0;
                    }
                    startPos = 0.0f;
                } else {
                    if (newDelay <= lookaheadSec) {
                        return 0;
                    }
                }
                if (destLoopEnd > 0.0f) {
                    if (useElapsed || useSaved) {
                        float maxStart = destLoopEnd - 1.0f - fadeOut;
                        if (startPos <= destLoopEnd && startPos >= maxStart) {
                            startPos = (maxStart > 0.0f) ? maxStart : 0.0f;
                        }
                    } else {
                        if (startPos <= destLoopEnd && startPos >= destLoopEnd - 1.0f) {
                            return 0;
                        }
                    }
                }
                uint32_t selFlags = *(const uint32_t*)rule;
                fadeInCurve = SeqDecodeCurveHi(selFlags);
                fadeOutCurve = SeqDecodeCurveLo(selFlags);
                matched = true;
                break;
            }
            if ((rFlags & 0xc4000u) != 0) {
                while (r + 1 < ruleCount) {
                    const uint8_t* nxt = rules + (size_t)(r + 1) * 0x1cu;
                    if (*(const float*)(nxt + 4) != winStart || *(const float*)(nxt + 8) != winEnd) {
                        break;
                    }
                    ++r;
                }
            }
        }
    }

    if (!matched) {
        return 0;
    }

    SeqSlot* newSlot = SeqPopFront(&m_freeSlots);
    SeqResetSlot(newSlot);
    uint32_t childHandle = 0;
    int32_t err = SpawnChildPlayer(
        engineCtx, *(const uint32_t*)(destNode + 8), *(const uint32_t*)(destNode + 0xc),
        false, true, startPos, fadeIn, fadeInCurve, *(const float*)(destNode + 0x24),
        &newSlot->m_children[0], &childHandle);
    newSlot->m_flags = 0;
    if (err != 0) {
        SeqResetSlot(newSlot);
        SeqPushFront(&m_freeSlots, newSlot);
        return 0;
    }

    newSlot->m_targetId = (depth > 1u) ? *(const uint32_t*)(destNode + 4) : m_curTargetId;
    newSlot->m_nodeId = *(const uint32_t*)(destNode + 4);
    newSlot->m_nodeIdx = destIdx;
    newSlot->m_b99 = false;
    newSlot->m_b98 = (*(const uint8_t*)destNode & 1u) != 0;
    newSlot->m_fA0 = *(const float*)(destNode + 0x24);
    newSlot->m_fA4 = -1.0f;
    newSlot->m_uA8 = 0;
    *(void**)((uint8_t*)newSlot->m_children[0] + 0x10) = static_cast<SeqPlayerImpl*>(this);
    if ((*(const uint32_t*)destNode & 0x10000u) != 0 &&
        (*(const uint8_t*)(destNode + 0x34) & 2u) != 0) {
        newSlot->m_fD4 = *(const float*)(destNode + 0x44);
        newSlot->m_fD8 = *(const float*)(destNode + 0x48);
        newSlot->m_fDC = *(const float*)(destNode + 0x4c);
        newSlot->m_fE0 = *(const float*)(destNode + 0x50);
        uint32_t mode = *(const uint32_t*)(destNode + 0x34) & 0xf0u;
        if (mode == 0x10u) {
            newSlot->m_flags |= 0x100u;
        } else if (mode == 0x20u) {
            newSlot->m_flags |= 0x200u;
        } else if (mode == 0x30u) {
            newSlot->m_flags |= 0x300u;
        }
    }

    if (newDelay > 0.0f) {
        union { uint32_t u; float f; } pitchVal;
        pitchVal.u = 0;
        GetPlaybackSample(&pitchVal.u);
        float rate = exp2f(pitchVal.f);
        uint32_t delay = (uint32_t)((float)sampleRate * (newDelay / rate)) + lastAliveSlot->m_uA8;
        newSlot->m_children[0]->DispatchVfn38(delay);
    }

    if (oldDelay > 0.0f) {
        lastAliveSlot->m_flags |= 1u;
        lastAliveSlot->m_fB0 = fadeOut;
        lastAliveSlot->m_uAC = (uint32_t)((float)sampleRate * oldDelay);
        lastAliveSlot->m_uB4 = fadeOutCurve;
    } else if (fadeOut > 0.0f) {
        lastAliveSlot->m_ramp.m_curveType = (int32_t)fadeOutCurve;
        lastAliveSlot->m_ramp.m_start = lastAliveSlot->m_ramp.m_current;
        lastAliveSlot->m_ramp.m_target = 0.0f;
        lastAliveSlot->m_ramp.m_elapsed = 0;
        lastAliveSlot->m_ramp.m_curvePower = 0.0f;
        lastAliveSlot->m_ramp.m_duration = (uint32_t)((float)sampleRate * lastAliveSlot->m_ramp.m_current * fadeOut);
        lastAliveSlot->m_flags |= 2u;
    } else {
        for (uint32_t i = 0; i < 2; ++i) {
            SoundPlayerImpl* ch = lastAliveSlot->m_children[i];
            if (ch == NULL) {
                break;
            }
            ch->m_holder120.Set01(1u, 0.0f);
            ch->m_holder178.Set01(1u, 0.0f);
            ch->m_holder120.m_dirty &= ~1u;
        }
        lastAliveSlot->m_flags |= 8u;
    }

    SeqPushBack(&m_activeSlots, newSlot);
    void* cb = *(void**)((uint8_t*)engineCtx + 0x180);
    if (cb != NULL) {
        float prevTime = (oldDelay > 0.0f) ? (oldDelay + lastAliveSlot->m_fA4) : lastAliveSlot->m_fA4;
        (*(SeqCallbackVtbl**)cb)->onSlotTransition(
            cb, *(const uint32_t*)((const uint8_t*)this + 0x28),
            newSlot->m_slotId, newSlot->m_nodeId, startPos,
            lastAliveSlot->m_slotId, lastAliveSlot->m_targetId, prevTime);
    }
    return 0;
}

// ============================================================================
// Spatial Emitter Constructors (0x1403db300, 0x1403db5a0)
// ============================================================================

// FUNCTION: KTSL2 0x1403db5a0
SpatialEmitterBase::SpatialEmitterBase(uint32_t id, uint32_t shapeType, uint32_t maxListeners,
                                       EmitterListenerInfo* listenerInfo, ChannelRampState* rampState,
                                       float* distCache)
    : EmitterBaseA(id)
    , EmitterBaseB()
    , m_shapeType(shapeType)
    , m_maxListeners(maxListeners)
    , m_flags50(0)
    , m_basePose() {
    m_dirtyFlags = 0;
    m_activeListenerMask = 0;
    m_cachedListenerMask = 0;
    m_cachedParam = 0.0f;
    m_minDist = -1.0f;
    m_distCache = distCache;
    m_listenerInfo = listenerInfo;
    m_rampState = rampState;
    m_enabled = false;
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        m_distCache[i] = -1.0f;
    }
}

// FUNCTION: KTSL2 0x1403db300
EmitterBox::EmitterBox(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
                       ChannelRampState* rampState, void* workBuf, const DirectX::XMVECTOR* halfExtents)
    : SpatialEmitterBase(id, 3, maxListeners, listenerInfo, rampState,
                         reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(workBuf) + 3u) & ~static_cast<uintptr_t>(3u)))
    , m_halfExtents(*halfExtents)
    , m_prevPose()
    , m_transform()
    , m_caches(reinterpret_cast<SinglePointCache*>((reinterpret_cast<uintptr_t>(m_distCache + maxListeners) + 0xfu) & ~static_cast<uintptr_t>(0xfu)))
    , m_diagDivPi(XMVectorGetX(XMVector3Length(*halfExtents)) / 3.1415927f) {
    for (uint32_t i = 0; i < m_maxListeners; ++i) {
        new (&m_caches[i]) SinglePointCache();
    }
}

} // namespace ktsl2
