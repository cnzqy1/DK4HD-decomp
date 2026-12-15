#include "ktsl2_platform_audio.h"

namespace ktsl2 {

using namespace DirectX;

// ============================================================================
// Cluster E (0x14041ca80..0x140424360, 109 inv + 4 gap funcs)
// ============================================================================

static const GUID kClsidAudioReverb = {
    0x6a93130e, 0x1d53, 0x41d1, { 0xa9, 0xcf, 0xe7, 0x58, 0x80, 0x0b, 0xb1, 0x79 }
};
static const GUID kIidIUnknownE = {
    0x00000000, 0x0000, 0x0000, { 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 }
};

static inline bool IsValidBusChannels(uint32_t ch) {
    return ch == 2u || ch == 6u || ch == 8u;
}

static inline bool IsValidBusSampleRate(uint32_t sr) {
    return sr == 48000u;
}

static inline bool IsValidBusFormat(uint32_t ch, uint32_t sr) {
    if (!IsValidBusChannels(ch)) {
        return false;
    }
    return IsValidBusSampleRate(sr);
}

static inline bool IsPropertyDomainValid(uint32_t id) {
    uint32_t dom = id & 0xf000u;
    return dom == 0x4000u || dom == 0x8000u;
}

static inline HRESULT SubmixSetEffectChain(XAudio2SubmixVoice* sv, const Ktsl2XAudio2EffectChain* chain) {
    const Ktsl2XAudio2EffectChain* p = chain;
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(sv->m_voice);
    if (voice == NULL) {
        return S_FALSE;
    }
    if (chain->EffectCount == 0) {
        p = NULL;
    }
    return voice->SetEffectChain(p);
}

static inline uint32_t CalcRingSlotBytes(uint32_t sr) {
    return static_cast<uint32_t>((static_cast<uint64_t>(sr * 8u) * 4u) / 100u + 0x18u);
}

// FUNCTION: KTSL2 0x14041ca80
PlatformBusBase::PlatformBusBase(const BusConfig* cfg, void* workBuf, AudioMixer* mixer)
    : m_config(*cfg)
    , m_workBuf(workBuf)
    , m_mixer(mixer)
    , m_submixVoice(mixer->m_engine)
    , m_inChannels(0)
    , m_outChannels(0)
{
    m_lfeGain = reinterpret_cast<XAudioEngineImpl*>(m_mixer->m_engine)->m_lfeGain;
    for (int i = 0; i < 4; ++i) {
        m_outputs[i] = NULL;
        m_outputGains[i] = 0.0f;
    }
}

// FUNCTION: KTSL2 0x14041cb40
PlatformBus2::PlatformBus2(
    const BusConfig* cfg,
    void* workBuf,
    AudioMixer* mixer,
    uint32_t sampleRate,
    bool enableLookahead,
    bool enableMidSide) throw()
    : PlatformBusBase(cfg, workBuf, mixer)
    , m_dynXapo(NULL)
    , m_sidechainVoice(mixer->m_engine)
    , m_sidechainBuf(NULL)
    , m_outGain(1.0f)
    , m_modeFlags(0)
    , m_p1(1.0f)
    , m_p2(1.0f)
    , m_p3(0.0f)
    , m_p4(0.0f)
    , m_p5(0.0f)
    , m_p6(1.0f)
    , m_lpfFreq(300.0f)
    , m_hpfFreq(3000.0f)
    , m_sampleRate(static_cast<float>(sampleRate))
    , m_enableLookahead(enableLookahead)
    , m_enableMidSide(enableMidSide)
{
}

// FUNCTION: KTSL2 0x14041ccd0
PlatformBus5::PlatformBus5(
    const BusConfig* cfg,
    void* workBuf,
    AudioMixer* mixer,
    uint32_t sampleRate,
    bool enableLookahead,
    bool enableMidSide) throw()
    : PlatformBusBase(cfg, workBuf, mixer)
    , m_dynXapo(NULL)
    , m_sidechainVoice(mixer->m_engine)
    , m_sidechainBuf(NULL)
    , m_outGain(1.0f)
    , m_modeFlags(0)
    , m_p1(1.0f)
    , m_p2(1.0f)
    , m_p3(0.0f)
    , m_p4(0.0f)
    , m_p5(0.0f)
    , m_p6(1.0f)
    , m_lpfFreq(300.0f)
    , m_hpfFreq(3000.0f)
    , m_sampleRate(static_cast<float>(sampleRate))
    , m_enableLookahead(enableLookahead)
    , m_enableMidSide(enableMidSide)
    , m_gateActive(false)
    , m_sidechainTriggered(false)
{
}


// FUNCTION: KTSL2 0x14041ce70
PlatformBus4::PlatformBus4(const BusConfig* cfg, void* workBuf, AudioMixer* mixer) throw()
    : PlatformBusBase(cfg, workBuf, mixer)
    , m_threshold(1.0f)
    , m_holdSec(0.0f)
    , m_absPeak(0.0f)
    , m_isActive(false)
{
}

// FUNCTION: KTSL2 0x14041cf60
PlatformBus3::PlatformBus3(const BusConfig* cfg, void* workBuf, AudioMixer* mixer, uint32_t sampleRate) throw()
    : PlatformBusBase(cfg, workBuf, mixer)
    , m_sampleRate(static_cast<float>(sampleRate))
{
}

// FUNCTION: KTSL2 0x14041d040
PlatformBus7::PlatformBus7(const BusConfig* cfg, void* workBuf, AudioMixer* mixer) throw()
    : PlatformBusBase(cfg, workBuf, mixer)
{
}

// FUNCTION: KTSL2 0x14041d110
PlatformBus0::PlatformBus0(
    const BusConfig* cfg,
    void* workBuf,
    AudioMixer* mixer,
    float* peakBuf,
    float* rmsBuf,
    uint32_t busIdx,
    void* cbParamBuf,
    void* cbFunc,
    void* cbUserData)
    : PlatformBusBase(cfg, workBuf, mixer)
    , m_peakBuf(peakBuf)
    , m_rmsBuf(rmsBuf)
    , m_busIdx(busIdx)
    , m_cbParamBuf(cbParamBuf)
    , m_cbFunc(cbFunc)
    , m_cbUserData(cbUserData)
{
}

// FUNCTION: KTSL2 0x14041d280
PlatformBus6::PlatformBus6(
    const BusConfig* cfg,
    void* workBuf,
    AudioMixer* mixer,
    uint32_t sampleRate,
    bool enableLookahead) throw()
    : PlatformBusBase(cfg, workBuf, mixer)
    , m_sampleRate(static_cast<float>(sampleRate))
    , m_enableLookahead(enableLookahead)
    , m_modeFlags(0)
    , m_p1(1.0f)
    , m_p2(1.0f)
    , m_p3(0.0f)
    , m_p4(0.0f)
    , m_p5(0.0f)
    , m_p6(1.0f)
{
    m_outGain = 1.0f;
}

// FUNCTION: KTSL2 0x14041d3c0
PlatformBus1::PlatformBus1(const BusConfig* cfg, void* workBuf, AudioMixer* mixer) throw()
    : PlatformBusBase(cfg, workBuf, mixer)
{
}

// FUNCTION: KTSL2 0x14041d490
ScopedXapoDesc::ScopedXapoDesc()
    : pEffect(NULL)
{
}

// FUNCTION: KTSL2 0x14041d4a0
PlatformBusBase::~PlatformBusBase() {
}

// PlatformBus{2,5,0}::~PlatformBus{2,5,0} (0x14041d500/5a0/640) are implicitly generated above.

// FUNCTION: KTSL2 0x14041d6e0
ScopedXapoDesc::~ScopedXapoDesc() {
    if (pEffect != NULL) {
        pEffect->Release();
    }
}

// FUNCTION: KTSL2 0x14041dbe0
int32_t PlatformBusBase::DisconnectOutputs() {
    Ktsl2XAudio2VoiceSends emptySends = { 0, NULL };
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL) {
        if (FAILED(voice->SetOutputVoices(&emptySends))) {
            return -5;
        }
    }
    memset(m_outputs, 0, sizeof(m_outputs));
    return 0;
}

// FUNCTION: KTSL2 0x14041dc50
static bool ParseDynamicsParams(DynamicsParams* out, const BusDynProp* prop) {
    float p1 = prop->p1;
    if (p1 < 0.0f || p1 > 1.0f) return false;
    float p2 = prop->p2;
    if (p2 < 0.0f || p2 > 1.0f) return false;
    float p3 = prop->p3;
    if (p3 < 0.0f || p3 > 10.0f) return false;
    float p4 = prop->p4;
    if (p4 < 0.0f || p4 > 10.0f) return false;
    float p5 = prop->p5;
    if (p5 < 0.0f || p5 > 10.0f) return false;
    float p6 = prop->p6;
    if (p6 < 0.0f || p6 > 2.0f) return false;

    uint32_t mode = 0;
    switch (prop->modeFlags & 0xf000u) {
    case 0x1000u: mode = 0x1000u; break;
    case 0x2000u: mode = 0x2000u; break;
    default: break;
    }
    out->modeFlags = mode;
    out->invRatio = p2;
    out->kneeDb = p3;
    out->threshold = p1;
    out->attackSec = p4;
    out->releaseSec = p5;
    out->makeupGain = p6;
    return true;
}

// FUNCTION: KTSL2 0x14041dd90
int32_t Platform_CreateBus2(
    const BusConfig* bcfg,
    void* buf,
    const BusMemDesc2* desc,
    AudioMixer* mixer,
    IBusNode** outBus)
{
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    if (buf == NULL) {
        return -1;
    }
    if (mixer == NULL || outBus == NULL) {
        return -1;
    }
    uint8_t* raw = reinterpret_cast<uint8_t*>(buf);
    void* busMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw) + 7) & ~static_cast<uintptr_t>(7));
    PlatformBus2* bus = new (busMem) PlatformBus2(bcfg, buf, mixer, desc->sampleRate, desc->mode == 1u, desc->mode == 2u);
    uint32_t offset = 0x168u;
    bus->m_inChannels = desc->channelCount;
    bus->m_outChannels = desc->channelCount;

    HRESULT hr = bus->m_submixVoice.CreateSubmixVoice(desc->channelCount, desc->sampleRate, 0, desc->reserved08 + 1u, NULL);
    if (SUCCEEDED(hr) && desc->flagA) {
        bus->m_sidechainBuf = reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
        offset += GetMaxBlockFrames(desc->sampleRate) * desc->channelCount * 4u + 0x10u;
        void* copyXapoMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 7) & ~static_cast<uintptr_t>(7));
        offset += 0x58u;
        ScopedXapoDesc scDesc;
        scDesc.pEffect = static_cast<IXAPO*>(::new (copyXapoMem) CopyBufferXapo(bus->m_sidechainBuf));
        scDesc.InitialState = TRUE;
        scDesc.OutputChannels = desc->channelCount;
        XAUDIO2_EFFECT_CHAIN scChain;
        scChain.EffectCount = 1;
        scChain.pEffectDescriptors = reinterpret_cast<XAUDIO2_EFFECT_DESCRIPTOR*>(&scDesc);
        hr = bus->m_sidechainVoice.CreateSubmixVoice(desc->channelCount, desc->sampleRate, 0, desc->reserved08, &scChain);
    }
    if (SUCCEEDED(hr)) {
        ScopedXapoDesc descs[2];
        uint32_t fxCount = 0;
        if (desc->flagB) {
            void* meterMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
            descs[0].pEffect = static_cast<IXAPO*>(new (meterMem) MeterXapo());
            descs[0].InitialState = TRUE;
            descs[0].OutputChannels = bus->m_outChannels;
            bus->m_meterEffectIdx = 0;
            fxCount = 1;
            offset += 0x540u;
        } else {
            bus->m_meterEffectIdx = -1;
        }

        void* dynMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
        offset += 0x6d0u;
        uint32_t workSz = DynamicsXapo::CalcWorkBufSize(bus->m_enableLookahead, bus->m_enableMidSide, desc->channelCount, desc->sampleRate);
        void* dynWork = raw + offset;
        IUnknown* dynUnk = static_cast<IXAPO*>(::new (dynMem) DynamicsXapo(bus->m_enableLookahead, bus->m_enableMidSide, dynWork, workSz, bus->m_sidechainBuf, const_cast<float*>(&bus->m_outGain)));
        bus->m_dynXapo = dynUnk;
        descs[fxCount].pEffect = dynUnk;
        descs[fxCount].InitialState = TRUE;
        descs[fxCount].OutputChannels = bus->m_outChannels;
        bus->m_dynEffectIdx = static_cast<int32_t>(fxCount);
        ++fxCount;

        Ktsl2XAudio2EffectChain fxChain;
        fxChain.EffectCount = fxCount;
        fxChain.pEffectDescriptors = reinterpret_cast<Ktsl2XAudio2EffectDescriptor*>(descs);
        hr = SubmixSetEffectChain(&bus->m_submixVoice, &fxChain);

        if (SUCCEEDED(hr)) {
            BusDynMsProp initProp;
            initProp.next = NULL;
            initProp.modeFlags = 0;
            initProp.p1 = 1.0f;
            initProp.p2 = 1.0f;
            initProp.p3 = 0.0f;
            initProp.p4 = 0.0f;
            initProp.p5 = 0.0f;
            initProp.p6 = 1.0f;
            if (bus->m_enableMidSide) {
                initProp.id = 0x8005u;
                initProp.size = sizeof(BusDynMsProp);
                initProp.lpfFreq = 300.0f;
                initProp.hpfFreq = 3000.0f;
                if (bus->ApplyDynMsParams(&initProp) < 0) {
                    hr = E_FAIL;
                }
            } else {
                initProp.id = 0x8002u;
                initProp.size = sizeof(BusDynProp);
                hr = (bus->ApplyDynParams(&initProp) < 0) ? E_FAIL : hr;
            }
        }
    }
    if (FAILED(hr)) {
        bus->m_dynXapo = NULL;
        bus->Destroy(NULL);
        return -5;
    }
    if (bus->m_dynXapo != NULL) {
        bus->m_dynXapo->AddRef();
    }
    *outBus = reinterpret_cast<IBusNode*>(bus);
    return 0;
}

// FUNCTION: KTSL2 0x14041e2c0
int32_t Platform_CreateBus5(
    const BusConfig* bcfg,
    void* buf,
    const BusMemDesc2* desc,
    AudioMixer* mixer,
    IBusNode** outBus)
{
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    if (buf == NULL) {
        return -1;
    }
    if (mixer == NULL || outBus == NULL) {
        return -1;
    }
    uint8_t* raw = reinterpret_cast<uint8_t*>(buf);
    void* busMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw) + 7) & ~static_cast<uintptr_t>(7));
    PlatformBus5* bus = new (busMem) PlatformBus5(bcfg, buf, mixer, desc->sampleRate, desc->mode == 1u, desc->mode == 2u);
    uint32_t offset = 0x168u;
    bus->m_inChannels = desc->channelCount;
    bus->m_outChannels = desc->channelCount;

    HRESULT hr = bus->m_submixVoice.CreateSubmixVoice(desc->channelCount, desc->sampleRate, 0, desc->reserved08 + 1u, NULL);
    if (SUCCEEDED(hr) && desc->flagA) {
        bus->m_sidechainBuf = reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
        offset += GetMaxBlockFrames(desc->sampleRate) * desc->channelCount * 4u + 0x10u;
        void* copyXapoMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 7) & ~static_cast<uintptr_t>(7));
        offset += 0x58u;
        ScopedXapoDesc scDesc;
        scDesc.pEffect = static_cast<IXAPO*>(::new (copyXapoMem) CopyBufferXapo(bus->m_sidechainBuf));
        scDesc.InitialState = TRUE;
        scDesc.OutputChannels = desc->channelCount;
        XAUDIO2_EFFECT_CHAIN scChain;
        scChain.EffectCount = 1;
        scChain.pEffectDescriptors = reinterpret_cast<XAUDIO2_EFFECT_DESCRIPTOR*>(&scDesc);
        hr = bus->m_sidechainVoice.CreateSubmixVoice(desc->channelCount, desc->sampleRate, 0, desc->reserved08, &scChain);
    }
    if (SUCCEEDED(hr)) {
        ScopedXapoDesc descs[2];
        uint32_t fxCount = 0;
        if (desc->flagB) {
            void* meterMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
            descs[0].pEffect = static_cast<IXAPO*>(new (meterMem) MeterXapo());
            descs[0].InitialState = TRUE;
            descs[0].OutputChannels = bus->m_outChannels;
            bus->m_meterEffectIdx = 0;
            fxCount = 1;
            offset += 0x540u;
        } else {
            bus->m_meterEffectIdx = -1;
        }

        void* dynMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
        offset += 0x6d0u;
        uint32_t workSz = DynamicsXapo::CalcWorkBufSize(bus->m_enableLookahead, bus->m_enableMidSide, desc->channelCount, desc->sampleRate);
        void* dynWork = raw + offset;
        IUnknown* dynUnk = static_cast<IXAPO*>(::new (dynMem) DynamicsXapo(bus->m_enableLookahead, bus->m_enableMidSide, dynWork, workSz, bus->m_sidechainBuf, const_cast<float*>(&bus->m_outGain)));
        bus->m_dynXapo = dynUnk;
        descs[fxCount].pEffect = dynUnk;
        descs[fxCount].InitialState = TRUE;
        descs[fxCount].OutputChannels = bus->m_outChannels;
        bus->m_dynEffectIdx = static_cast<int32_t>(fxCount);
        ++fxCount;

        Ktsl2XAudio2EffectChain fxChain;
        fxChain.EffectCount = fxCount;
        fxChain.pEffectDescriptors = reinterpret_cast<Ktsl2XAudio2EffectDescriptor*>(descs);
        hr = SubmixSetEffectChain(&bus->m_submixVoice, &fxChain);

        if (SUCCEEDED(hr)) {
            BusDynMsProp initProp;
            initProp.next = NULL;
            initProp.modeFlags = 0;
            initProp.p1 = 1.0f;
            initProp.p2 = 1.0f;
            initProp.p3 = 0.0f;
            initProp.p4 = 0.0f;
            initProp.p5 = 0.0f;
            initProp.p6 = 1.0f;
            if (bus->m_enableMidSide) {
                initProp.id = 0x8005u;
                initProp.size = sizeof(BusDynMsProp);
                initProp.lpfFreq = 300.0f;
                initProp.hpfFreq = 3000.0f;
                if (bus->ApplyDynMsParams(&initProp) < 0) {
                    hr = E_FAIL;
                }
            } else {
                initProp.id = 0x8002u;
                initProp.size = sizeof(BusDynProp);
                hr = (bus->ApplyDynParams(&initProp) < 0) ? E_FAIL : hr;
            }
        }
    }
    if (FAILED(hr)) {
        bus->m_dynXapo = NULL;
        bus->Destroy(NULL);
        return -5;
    }
    if (bus->m_dynXapo != NULL) {
        bus->m_dynXapo->AddRef();
    }
    *outBus = reinterpret_cast<IBusNode*>(bus);
    return 0;
}

// FUNCTION: KTSL2 0x14041e7f0
int32_t Platform_CreateBus4(
    const BusConfig* bcfg,
    void* buf,
    const BusMemDescSimple* desc,
    AudioMixer* mixer,
    IBusNode** outBus)
{
    if (desc->channelCount != 1u) {
        return -24;
    }
    if (!IsValidBusSampleRate(desc->sampleRate)) {
        return -24;
    }
    if (buf == NULL) {
        return -1;
    }
    if (mixer == NULL) {
        return -1;
    }
    if (outBus == NULL) {
        return -1;
    }
    uint8_t* raw = reinterpret_cast<uint8_t*>(buf);
    void* busMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw) + 7) & ~static_cast<uintptr_t>(7));
    PlatformBus4* bus = new (busMem) PlatformBus4(bcfg, buf, mixer);
    bus->m_inChannels = desc->channelCount;
    bus->m_outChannels = desc->channelCount;

    HRESULT hr = bus->m_submixVoice.CreateSubmixVoice(desc->channelCount, desc->sampleRate, 0, desc->reserved08, NULL);
    if (SUCCEEDED(hr)) {
        void* peakMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + 0xd8) + 7) & ~static_cast<uintptr_t>(7));
        ScopedXapoDesc descs[1];
        descs[0].pEffect = static_cast<IXAPO*>(::new (peakMem) PeakHoldXapo(&bus->m_peakOut));
        descs[0].InitialState = TRUE;
        descs[0].OutputChannels = bus->m_outChannels;

        Ktsl2XAudio2EffectChain fxChain;
        fxChain.EffectCount = 1;
        fxChain.pEffectDescriptors = reinterpret_cast<Ktsl2XAudio2EffectDescriptor*>(descs);
        Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(bus->m_submixVoice.m_voice);
        if (voice == NULL) {
            hr = S_FALSE;
        } else {
            hr = voice->SetEffectChain(&fxChain);
        }
        if (SUCCEEDED(hr)) {
            BusPeakProp initProp;
            initProp.id = 0x8003u;
            initProp.size = sizeof(BusPeakProp);
            initProp.next = NULL;
            initProp.threshold = 1.0f;
            initProp.holdSec = 0.0f;
            if (bus->ApplyPeakParams(&initProp) < 0) {
                hr = E_FAIL;
            }
        }
    }
    if (FAILED(hr)) {
        bus->Destroy(NULL);
        return -5;
    }
    *outBus = reinterpret_cast<IBusNode*>(bus);
    return 0;
}

// FUNCTION: KTSL2 0x14041ea50
int32_t Platform_CreateBus3(
    const BusConfig* bcfg,
    void* buf,
    const BusMemDescSimple* desc,
    AudioMixer* mixer,
    IBusNode** outBus)
{
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    if (buf == NULL) {
        return -1;
    }
    if (mixer == NULL || outBus == NULL) {
        return -1;
    }
    uint8_t* raw = reinterpret_cast<uint8_t*>(buf);
    void* busMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw) + 7) & ~static_cast<uintptr_t>(7));
    PlatformBus3* bus = new (busMem) PlatformBus3(bcfg, buf, mixer, desc->sampleRate);
    bus->m_inChannels = desc->channelCount;
    bus->m_outChannels = desc->channelCount;
    InitDefaultEqBands(bus->m_bandSpecs, 4);

    HRESULT hr = bus->m_submixVoice.CreateSubmixVoice(desc->channelCount, desc->sampleRate, 0, desc->reserved08, NULL);
    if (SUCCEEDED(hr)) {
        void* eqMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + 0x160) + 15) & ~static_cast<uintptr_t>(15));
        ScopedXapoDesc descs[1];
        descs[0].pEffect = static_cast<IXAPO*>(::new (eqMem) FourBandEqXapo());
        descs[0].InitialState = TRUE;
        descs[0].OutputChannels = bus->m_outChannels;

        Ktsl2XAudio2EffectChain fxChain;
        fxChain.EffectCount = 1;
        fxChain.pEffectDescriptors = reinterpret_cast<Ktsl2XAudio2EffectDescriptor*>(descs);
        Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(bus->m_submixVoice.m_voice);
        if (voice == NULL) {
            hr = S_FALSE;
        } else {
            hr = voice->SetEffectChain(&fxChain);
        }
        if (SUCCEEDED(hr)) {
            BusEqProp initProp;
            initProp.id = 0x4001u;
            initProp.size = sizeof(BusEqProp);
            initProp.next = NULL;
            for (int i = 0; i < 4; ++i) {
                initProp.bands[i].type = 0;
                initProp.bands[i].freq = 1000.0f;
                initProp.bands[i].q = 1.0f;
                initProp.bands[i].gain = 1.0f;
            }
            if (bus->ApplyEqParams(&initProp) < 0) {
                hr = E_FAIL;
            }
        }
    }
    if (FAILED(hr)) {
        bus->Destroy(NULL);
        return -5;
    }
    *outBus = reinterpret_cast<IBusNode*>(bus);
    return 0;
}

// FUNCTION: KTSL2 0x14041ed30
int32_t Platform_CreateBus7(
    const BusConfig* bcfg,
    void* buf,
    const BusMemDesc7* desc,
    AudioMixer* mixer,
    IBusNode** outBus)
{
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    if (buf == NULL) {
        return -1;
    }
    if (mixer == NULL || outBus == NULL) {
        return -1;
    }
    uint8_t* raw = reinterpret_cast<uint8_t*>(buf);
    void* busMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw) + 7) & ~static_cast<uintptr_t>(7));
    PlatformBus7* bus = new (busMem) PlatformBus7(bcfg, buf, mixer);
    uint32_t offset = 0xd0u;
    bus->m_inChannels = desc->channelCount;
    bus->m_outChannels = desc->channelCount;

    int32_t err = bus->m_submixVoice.CreateSubmixVoice(desc->channelCount, desc->sampleRate, 0, desc->reserved08, NULL);
    if (err >= 0) {
        HRESULT hr = S_OK;
        {
            ScopedXapoDesc descs[3];
            uint32_t fxCount = 0;
            if (desc->flagA) {
                void* meterMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
                descs[0].pEffect = static_cast<IXAPO*>(new (meterMem) MeterXapo());
                descs[0].InitialState = TRUE;
                descs[0].OutputChannels = bus->m_outChannels;
                bus->m_meterEffectIdx = 0;
                fxCount = 1;
                offset = 0x610u;
            } else {
                bus->m_meterEffectIdx = -1;
            }

            if (desc->flagB) {
                uint32_t slotBytes = CalcRingSlotBytes(desc->sampleRate);
                uint8_t* slotData = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
                offset += slotBytes * 2u + 0x10u;
                RingCaptureBuffer* ring = reinterpret_cast<RingCaptureBuffer*>((reinterpret_cast<uintptr_t>(raw + offset) + 7) & ~static_cast<uintptr_t>(7));
                offset += 0x20u;
                if (ring != NULL) {
                    ring->buffer = slotData;
                    ring->maxSlots = 2u;
                    ring->slotBytes = slotBytes;
                    ring->count = 0;
                    ring->writeIdx = 0;
                    ring->pad16 = 0;
                }
                bus->m_ringBuf = ring;
                void* capMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 7) & ~static_cast<uintptr_t>(7));
                descs[fxCount].pEffect = static_cast<IXAPO*>(::new (capMem) RingCaptureXapo(ring));
                descs[fxCount].InitialState = TRUE;
                descs[fxCount].OutputChannels = bus->m_outChannels;
                bus->m_captureEffectIdx = static_cast<int32_t>(fxCount);
                ++fxCount;
                offset += 0x60u;
            } else {
                bus->m_ringBuf = NULL;
                bus->m_captureEffectIdx = -1;
            }

            void* muteMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 7) & ~static_cast<uintptr_t>(7));
            descs[fxCount].pEffect = static_cast<IXAPO*>(::new (muteMem) MuteXapo(&reinterpret_cast<XAudioEngineImpl*>(bus->m_mixer->m_engine)->m_muteFlag));
            descs[fxCount].InitialState = TRUE;
            descs[fxCount].OutputChannels = bus->m_outChannels;
            bus->m_muteEffectIdx = static_cast<int32_t>(fxCount);
            ++fxCount;

            Ktsl2XAudio2EffectChain fxChain;
            fxChain.EffectCount = fxCount;
            fxChain.pEffectDescriptors = reinterpret_cast<Ktsl2XAudio2EffectDescriptor*>(descs);
            const Ktsl2XAudio2EffectChain* chain = &fxChain;
            Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(bus->m_submixVoice.m_voice);
            if (voice != NULL) {
                if (fxChain.EffectCount == 0) {
                    chain = NULL;
                }
                hr = voice->SetEffectChain(chain);
            }

        }
        err = FAILED(hr) ? -5 : 0;
        if (err >= 0) {
            err = reinterpret_cast<XAudioEngineImpl*>(bus->m_mixer->m_engine)->SetVoiceOutputToMaster(
                reinterpret_cast<Ktsl2XAudio2Voice*>(bus->m_submixVoice.m_voice), desc->channelCount);
            bus->m_masterVolume = 1.0f;
        }
    }
    if (err < 0) {
        bus->Destroy(NULL);
        return err;
    }
    *outBus = reinterpret_cast<IBusNode*>(bus);
    return err;
}

// FUNCTION: KTSL2 0x14041f140
int32_t Platform_CreateBus0(
    const BusConfig* bcfg,
    void* buf,
    const BusMemDesc0* desc,
    AudioMixer* mixer,
    uint32_t busIdx,
    void* cbFunc,
    void* cbUserData,
    IBusNode** outBus)
{
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    if (buf == NULL) {
        return -1;
    }
    if (mixer == NULL || outBus == NULL) {
        return -1;
    }
    if (bcfg->subType == 2u || bcfg->subType == 3u || bcfg->subType == 5u) {
        if (!desc->flag0) {
            return -24;
        }
    } else {
        if (desc->flag0) {
            return -24;
        }
    }

    uint8_t* raw = reinterpret_cast<uint8_t*>(buf);
    uint32_t offset = 0;
    void* cbParamBuf = NULL;
    if (desc->flag2) {
        cbParamBuf = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw) + 3) & ~static_cast<uintptr_t>(3));
        memset(cbParamBuf, 0, 0x40);
        offset = 0x44u;
    }

    float* peakBuf = NULL;
    float* rmsBuf = NULL;
    if (desc->flag1) {
        peakBuf = reinterpret_cast<float*>((reinterpret_cast<uintptr_t>(raw + offset) + 3) & ~static_cast<uintptr_t>(3));
        rmsBuf = peakBuf + desc->channelCount;
        memset(peakBuf, 0, static_cast<size_t>(desc->channelCount) * 8u);
        offset += desc->channelCount * 8u + 4u;
    }

    void* busMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 7) & ~static_cast<uintptr_t>(7));
    PlatformBus0* bus = new (busMem) PlatformBus0(bcfg, buf, mixer, peakBuf, rmsBuf, busIdx, cbParamBuf, cbFunc, cbUserData);
    offset += 0x130u;
    bus->m_inChannels = desc->channelCount;
    bus->m_outChannels = desc->channelCount;

    HRESULT hr = bus->m_submixVoice.CreateSubmixVoice(desc->channelCount, desc->sampleRate, 0, desc->reserved08, NULL);
    if (SUCCEEDED(hr)) {
        ScopedXapoDesc descs[3];
        uint32_t fxCount = 0;
        if (desc->flag2) {
            void* cbXapoMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 7) & ~static_cast<uintptr_t>(7));
            descs[0].pEffect = static_cast<IXAPO*>(::new (cbXapoMem) CallbackXapo(&PlatformBus0::CallbackThunk, bus));
            descs[0].InitialState = TRUE;
            descs[0].OutputChannels = bus->m_outChannels;
            bus->m_cbEffectIdx = 0;
            fxCount = 1;
            offset += 0x150u;
        } else {
            bus->m_cbEffectIdx = -1;
        }

        if (desc->flag1) {
            void* meterMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
            descs[fxCount].pEffect = static_cast<IXAPO*>(new (meterMem) MeterXapo());
            descs[fxCount].InitialState = TRUE;
            descs[fxCount].OutputChannels = bus->m_outChannels;
            bus->m_meterEffectIdx = static_cast<int32_t>(fxCount);
            ++fxCount;
            offset += 0x540u;
        } else {
            bus->m_meterEffectIdx = -1;
        }

        if (desc->flag3) {
            uint32_t slotBytes = CalcRingSlotBytes(desc->sampleRate);
            uint8_t* slotData = reinterpret_cast<uint8_t*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
            offset += (slotBytes + 8u) * 2u;
            RingCaptureBuffer* ring = reinterpret_cast<RingCaptureBuffer*>((reinterpret_cast<uintptr_t>(raw + offset) + 7) & ~static_cast<uintptr_t>(7));
            offset += 0x20u;
            if (ring != NULL) {
                ring->buffer = slotData;
                ring->maxSlots = 2u;
                ring->slotBytes = slotBytes;
                ring->count = 0;
                ring->writeIdx = 0;
                ring->pad16 = 0;
            }
            bus->m_ringBuf = ring;
            void* capMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 7) & ~static_cast<uintptr_t>(7));
            descs[fxCount].pEffect = static_cast<IXAPO*>(::new (capMem) RingCaptureXapo(ring));
            descs[fxCount].InitialState = TRUE;
            descs[fxCount].OutputChannels = bus->m_outChannels;
            bus->m_captureEffectIdx = static_cast<int32_t>(fxCount);
            ++fxCount;
        } else {
            bus->m_ringBuf = NULL;
            bus->m_captureEffectIdx = -1;
        }

        Ktsl2XAudio2EffectChain fxChain;
        fxChain.EffectCount = fxCount;
        fxChain.pEffectDescriptors = reinterpret_cast<Ktsl2XAudio2EffectDescriptor*>(descs);
        hr = SubmixSetEffectChain(&bus->m_submixVoice, &fxChain);

    }
    if (FAILED(hr)) {
        bus->Destroy(NULL);
        return -5;
    }
    *outBus = reinterpret_cast<IBusNode*>(bus);
    return 0;
}

// FUNCTION: KTSL2 0x14041f660
int32_t Platform_CreateBus6(
    const BusConfig* bcfg,
    void* buf,
    const BusMemDesc6* desc,
    AudioMixer* mixer,
    IBusNode** outBus)
{
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    if (buf == NULL) {
        return -1;
    }
    if (mixer == NULL || outBus == NULL) {
        return -1;
    }
    uint8_t* raw = reinterpret_cast<uint8_t*>(buf);
    void* busMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw) + 7) & ~static_cast<uintptr_t>(7));
    PlatformBus6* bus = new (busMem) PlatformBus6(bcfg, buf, mixer, desc->sampleRate, desc->mode == 1u);
    bus->m_inChannels = desc->channelCount;
    bus->m_outChannels = desc->channelCount;
    InitDefaultEqBands(bus->m_bandSpecs, 4);

    HRESULT hr = bus->m_submixVoice.CreateSubmixVoice(desc->channelCount, desc->sampleRate, 0, desc->reserved08, NULL);
    if (SUCCEEDED(hr)) {
        ScopedXapoDesc descs[3];
        void* eqMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + 0x1e0) + 15) & ~static_cast<uintptr_t>(15));
        descs[0].pEffect = static_cast<IXAPO*>(::new (eqMem) FourBandEqXapo());
        descs[0].InitialState = TRUE;
        descs[0].OutputChannels = bus->m_outChannels;
        bus->m_eqEffectIdx = 0;
        uint32_t fxCount = 1;
        uint32_t offset = 0x720u;

        if (desc->flagA) {
            void* meterMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
            descs[1].pEffect = static_cast<IXAPO*>(new (meterMem) MeterXapo());
            descs[1].InitialState = TRUE;
            descs[1].OutputChannels = bus->m_outChannels;
            bus->m_meterEffectIdx = 1;
            fxCount = 2;
            offset = 0xc60u;
        } else {
            bus->m_meterEffectIdx = -1;
        }

        void* dynMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(raw + offset) + 15) & ~static_cast<uintptr_t>(15));
        offset += 0x6d0u;
        uint32_t workSz = DynamicsXapo::CalcWorkBufSize(bus->m_enableLookahead, false, desc->channelCount, desc->sampleRate);
        void* dynWork = raw + offset;
        descs[fxCount].pEffect = static_cast<IXAPO*>(::new (dynMem) DynamicsXapo(bus->m_enableLookahead, false, dynWork, workSz, NULL, const_cast<float*>(&bus->m_outGain)));
        descs[fxCount].InitialState = TRUE;
        descs[fxCount].OutputChannels = bus->m_outChannels;
        bus->m_dynEffectIdx = static_cast<int32_t>(fxCount);
        ++fxCount;

        Ktsl2XAudio2EffectChain fxChain;
        fxChain.EffectCount = fxCount;
        fxChain.pEffectDescriptors = reinterpret_cast<Ktsl2XAudio2EffectDescriptor*>(descs);
        hr = SubmixSetEffectChain(&bus->m_submixVoice, &fxChain);

        if (SUCCEEDED(hr)) {
            {
                BusEqProp eqProp;
                eqProp.id = 0x4001u;
                eqProp.size = sizeof(BusEqProp);
                eqProp.next = NULL;
                for (int i = 0; i < 4; ++i) {
                    eqProp.bands[i].type = 0;
                    eqProp.bands[i].freq = 1000.0f;
                    eqProp.bands[i].q = 1.0f;
                    eqProp.bands[i].gain = 1.0f;
                }
                if (bus->ApplyEqParams(&eqProp) < 0) {
                    hr = E_FAIL;
                }
            }
            if (SUCCEEDED(hr)) {
                BusDynProp dynProp;
                dynProp.id = 0x8002u;
                dynProp.size = sizeof(BusDynProp);
                dynProp.next = NULL;
                dynProp.modeFlags = 0;
                dynProp.p1 = 1.0f;
                dynProp.p2 = 1.0f;
                dynProp.p3 = 0.0f;
                dynProp.p4 = 0.0f;
                dynProp.p5 = 0.0f;
                dynProp.p6 = 1.0f;
                if (bus->ApplyDynParams(&dynProp) < 0) {
                    hr = E_FAIL;
                }
            }
        }
    }
    if (FAILED(hr)) {
        bus->Destroy(NULL);
        return -5;
    }
    *outBus = reinterpret_cast<IBusNode*>(bus);
    return 0;
}

// FUNCTION: KTSL2 0x14041faf0
int32_t Platform_CreateBus1(
    const BusConfig* bcfg,
    void* buf,
    const BusMemDescSimple* desc,
    AudioMixer* mixer,
    IBusNode** outBus)
{
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    if (buf == NULL) {
        return -1;
    }
    if (mixer == NULL || outBus == NULL) {
        return -1;
    }
    void* busMem = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(buf) + 7) & ~static_cast<uintptr_t>(7));
    PlatformBus1* bus = new (busMem) PlatformBus1(bcfg, buf, mixer);
    bus->m_inChannels = 2u;
    bus->m_outChannels = (desc->channelCount == 2u) ? 2u : 6u;

    ScopedXapoDesc descs[1];
    if (SUCCEEDED(CoCreateInstance(kClsidAudioReverb, NULL, CLSCTX_INPROC_SERVER, kIidIUnknownE, reinterpret_cast<void**>(&descs[0].pEffect)))) {
        descs[0].InitialState = TRUE;
        descs[0].OutputChannels = bus->m_outChannels;

        XAUDIO2_EFFECT_CHAIN fxChain;
        fxChain.EffectCount = 1;
        fxChain.pEffectDescriptors = reinterpret_cast<XAUDIO2_EFFECT_DESCRIPTOR*>(descs);
        if (SUCCEEDED(bus->m_submixVoice.CreateSubmixVoice(2u, desc->sampleRate, 0, desc->reserved08, &fxChain))) {
            BusReverbProp revProp;
            revProp.id = 0x8001u;
            revProp.size = sizeof(BusReverbProp);
            revProp.next = NULL;
            revProp.Room = -10000;
            revProp.RoomHF = 0;
            revProp.DecayTime = 1.0f;
            revProp.DecayHFRatio = 0.5f;
            revProp.Reflections = -10000;
            revProp.ReflectionsDelay = 0.02f;
            revProp.Reverb = -10000;
            revProp.ReverbDelay = 0.04f;
            revProp.Diffusion = 100.0f;
            revProp.Density = 100.0f;
            revProp.HFReference = 5000.0f;
            revProp.RoomRolloffFactor = 0.0f;
            if (bus->ApplyReverbParams(&revProp) >= 0) {
                *outBus = reinterpret_cast<IBusNode*>(bus);
                return 0;
            }
        }
    }
    bus->Destroy(NULL);
    return -5;
}

// FUNCTION: KTSL2 0x14041fdc0
void BuildChannelMixMatrix(int32_t srcCh, int32_t dstCh, float* matrix, float gain, float lfeGain) {
    memset(matrix, 0, static_cast<size_t>(srcCh * dstCh) * sizeof(float));
    if (gain == 0.0f) {
        return;
    }
    if (srcCh <= dstCh) {
        for (int32_t i = 0; i < srcCh; ++i) {
            matrix[i * srcCh + i] = gain;
        }
        return;
    }
    if (dstCh == 1) {
        for (int32_t i = 0; i < srcCh; ++i) {
            if (i != 3) {
                matrix[i] = gain;
            }
        }
        return;
    }
    matrix[0] = gain;
    if (dstCh == 2) {
        float g = gain * 0.7071f;
        float lg = g * lfeGain;
        matrix[2] = g;
        matrix[3] = lg;
        matrix[4] = g;
        matrix[srcCh + 1] = gain;
        matrix[srcCh + 2] = g;
        matrix[srcCh + 5] = g;
        matrix[srcCh + 3] = lg;
        if (srcCh >= 8) {
            matrix[6] = g;
            matrix[srcCh + 7] = g;
        }
        return;
    }
    matrix[srcCh + 1] = gain;
    matrix[srcCh * 2 + 2] = gain;
    matrix[srcCh * 3 + 3] = gain;
    matrix[srcCh * 4 + 4] = gain;
    matrix[srcCh * 5 + 5] = gain;
    matrix[srcCh * 4 + 6] = gain;
    matrix[srcCh * 5 + 7] = gain;
}

// FUNCTION: KTSL2 0x14041ffa0
int32_t PlatformBusBase::Destroy(void** outWorkBuf) {
    m_submixVoice.DestroyVoice();
    if (outWorkBuf != NULL) {
        *outWorkBuf = m_workBuf;
    }
    this->~PlatformBusBase();
    return 0;
}

// FUNCTION: KTSL2 0x140420010
int32_t PlatformBus2::Destroy(void** outWorkBuf) {
    if (m_dynXapo != NULL) {
        m_dynXapo->Release();
        m_dynXapo = NULL;
    }
    m_sidechainVoice.DestroyVoice();
    m_sidechainBuf = NULL;
    m_submixVoice.DestroyVoice();
    if (outWorkBuf != NULL) {
        *outWorkBuf = m_workBuf;
    }
    this->~PlatformBus2();
    return 0;
}

// FUNCTION: KTSL2 0x1404200d0
int32_t PlatformBus5::Destroy(void** outWorkBuf) {
    if (m_dynXapo != NULL) {
        m_dynXapo->Release();
        m_dynXapo = NULL;
    }
    m_sidechainVoice.DestroyVoice();
    m_sidechainBuf = NULL;
    m_submixVoice.DestroyVoice();
    if (outWorkBuf != NULL) {
        *outWorkBuf = m_workBuf;
    }
    this->~PlatformBus5();
    return 0;
}

// FUNCTION: KTSL2 0x140420190
int32_t PlatformBusBase::GetConfig(BusConfig* out) {
    if (out != NULL) {
        *out = m_config;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1404201c0
int32_t PlatformBusBase::GetOutputGain(uint32_t idx, float* outGain) {
    if (idx >= 4u) {
        return -1;
    }
    if (outGain != NULL) {
        *outGain = m_outputGains[idx];
    }
    return 0;
}

// FUNCTION: KTSL2 0x1404201f0
int32_t PlatformBusBase::GetRuntimeState(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    for (BusPropertyHeader* cur = prop; cur != NULL; cur = cur->next) {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -20;
            }
        } else {
            if (result >= 0) {
                result = -21;
            }
        }
    }
    return result;
}

// FUNCTION: KTSL2 0x140420250
int32_t PlatformBus2::GetRuntimeState(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -20;
            }
        } else if (cur->id != 0x8002u) {
            if (result >= 0) {
                result = -21;
            }
        } else if (cur->size < sizeof(BusLoudnessProp)) {
            if (result >= 0) {
                result = -1;
            }
        } else if (m_meterEffectIdx != -1) {
            MeterXapoLevelData data;
            BusLoudnessProp* dst = static_cast<BusLoudnessProp*>(cur);
            Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
            if (voice != NULL && FAILED(voice->GetEffectParameters(static_cast<UINT32>(m_meterEffectIdx), &data, sizeof(data)))) {
                dst->maxVal = 1.0f;
                memset(dst->peak, 0, sizeof(dst->peak));
            } else {
                dst->maxVal = m_outGain;
                uint32_t chCount = data.channelCount;
                for (uint32_t i = 0; i < m_outChannels; ++i) {
                    if (i < chCount) {
                        dst->peak[i] = data.peak[i];
                    }
                }
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}


// FUNCTION: KTSL2 0x1404203e0
int32_t PlatformBus5::GetRuntimeState(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -20;
            }
        } else if (cur->id != 0x8002u) {
            if (result >= 0) {
                result = -21;
            }
        } else if (cur->size < sizeof(BusLoudnessProp)) {
            if (result >= 0) {
                result = -1;
            }
        } else if (m_meterEffectIdx != -1) {
            MeterXapoLevelData data;
            BusLoudnessProp* dst = static_cast<BusLoudnessProp*>(cur);
            Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
            if (voice != NULL && FAILED(voice->GetEffectParameters(static_cast<UINT32>(m_meterEffectIdx), &data, sizeof(data)))) {
                dst->maxVal = 1.0f;
                memset(dst->peak, 0, sizeof(dst->peak));
            } else {
                dst->maxVal = m_outGain;
                uint32_t chCount = data.channelCount;
                for (uint32_t i = 0; i < m_outChannels; ++i) {
                    if (i < chCount) {
                        dst->peak[i] = data.peak[i];
                    }
                }
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}


// FUNCTION: KTSL2 0x140420570
int32_t PlatformBus4::GetRuntimeState(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -20;
            }
        } else if (cur->id != 0x8003u) {
            if (result >= 0) {
                result = -21;
            }
        } else if (cur->size < sizeof(BusPeakStateProp)) {
            if (result >= 0) {
                result = -1;
            }
        } else {
            BusPeakStateProp* dst = static_cast<BusPeakStateProp*>(cur);
            memcpy(&dst->absPeak, &m_absPeak, sizeof(dst->absPeak));
            dst->active = m_isActive;
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140420610
int32_t PlatformBus7::GetRuntimeState(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -20;
            }
        } else {
            switch (cur->id) {
            case 0x8000u: {
                if (cur->size < sizeof(BusMeterProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                    break;
                }
                if (m_meterEffectIdx != -1) {
                    MeterXapoLevelData data;
                    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
                    if (voice != NULL && FAILED(voice->GetEffectParameters(static_cast<UINT32>(m_meterEffectIdx), &data, sizeof(data)))) {
                        result = (result >= 0) ? -25 : result;
                        break;
                    }
                    BusMeterProp* dst = static_cast<BusMeterProp*>(cur);
                    for (uint32_t i = 0; i < m_outChannels; ++i) {
                        dst->peak[i] = data.peak[i];
                        dst->rms[i] = data.rms[i];
                    }
                    for (uint32_t i = m_outChannels; i < 8u; ++i) {
                        dst->rms[i] = 0.0f;
                        dst->peak[i] = 0.0f;
                    }
                }
                break;
            }
            case 0x8001u: {
                if (cur->size < sizeof(BusCaptureProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                    break;
                }
                BusCaptureProp* dst = static_cast<BusCaptureProp*>(cur);
                if (m_ringBuf == NULL || _InterlockedExchangeAdd(&m_ringBuf->count, 0) == 0) {
                    dst->capturedBytes = 0;
                    dst->capturedSamples = 0;
                    break;
                }
                const RingCaptureSlotHeader* slot = reinterpret_cast<const RingCaptureSlotHeader*>(
                    m_ringBuf->buffer + static_cast<uint32_t>(m_ringBuf->pad16) * m_ringBuf->slotBytes);
                if (dst->buffer != NULL) {
                    if (slot->validBytes != 0) {
                        if (dst->bufferSize < slot->validBytes) {
                            if (result >= 0) {
                                result = -7;
                            }
                        } else {
                            memcpy(dst->buffer, slot + 1, slot->validBytes);
                        }
                    } else {
                        uint32_t zeroBytes = slot->frames * slot->channels * 4u;
                        if (dst->bufferSize < zeroBytes) {
                            if (result >= 0) {
                                result = -7;
                            }
                        } else {
                            memset(dst->buffer, 0, zeroBytes);
                        }
                    }
                }
                if (result >= 0) {
                    dst->capturedBytes = slot->channels;
                    dst->capturedSamples = slot->frames;
                }
                RingCaptureBuffer* rb = m_ringBuf;
                ++rb->pad16;
                if (static_cast<uint32_t>(rb->pad16) >= rb->maxSlots) {
                    rb->pad16 = 0;
                }
                _InterlockedDecrement(&rb->count);
                break;
            }
            default:
                if (result >= 0) {
                    result = -21;
                }
                break;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140420930
int32_t PlatformBus0::GetRuntimeState(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -20;
            }
        } else {
            switch (cur->id) {
            case 0x8004u: {
                if (cur->size < sizeof(BusMeterProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                    break;
                }
                if (m_peakBuf == NULL || m_rmsBuf == NULL) {
                    if (result >= 0) {
                        result = -25;
                    }
                    break;
                }
                ScopedLock lock(m_meterLock);
                BusMeterProp* dst = static_cast<BusMeterProp*>(cur);
                for (uint32_t i = 0; i < m_outChannels; ++i) {
                    dst->peak[i] = m_peakBuf[i];
                    dst->rms[i] = m_rmsBuf[i];
                }
                for (uint32_t i = m_outChannels; i < 8u; ++i) {
                    dst->rms[i] = 0.0f;
                    dst->peak[i] = 0.0f;
                }
                break;
            }
            case 0x8005u: {
                if (cur->size < sizeof(BusCaptureProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                    break;
                }
                BusCaptureProp* dst = static_cast<BusCaptureProp*>(cur);
                if (m_ringBuf == NULL) {
                    if (result >= 0) {
                        result = -4;
                    }
                    break;
                }
                if (_InterlockedExchangeAdd(&m_ringBuf->count, 0) != 0) {
                    const RingCaptureSlotHeader* slot = reinterpret_cast<const RingCaptureSlotHeader*>(
                        m_ringBuf->buffer + static_cast<uint32_t>(m_ringBuf->pad16) * m_ringBuf->slotBytes);
                    if (dst->buffer != NULL) {
                        if (slot->validBytes != 0) {
                            if (dst->bufferSize < slot->validBytes) {
                                if (result >= 0) {
                                    result = -7;
                                }
                            } else {
                                memcpy(dst->buffer, slot + 1, slot->validBytes);
                            }
                        } else {
                            uint32_t zeroBytes = slot->frames * slot->channels * 4u;
                            if (dst->bufferSize < zeroBytes) {
                                if (result >= 0) {
                                    result = -7;
                                }
                            } else {
                                memset(dst->buffer, 0, zeroBytes);
                            }
                        }
                    }
                    if (result >= 0) {
                        dst->capturedBytes = slot->channels;
                        dst->capturedSamples = slot->frames;
                    }
                    RingCaptureBuffer* rb = m_ringBuf;
                    ++rb->pad16;
                    if (static_cast<uint32_t>(rb->pad16) >= rb->maxSlots) {
                        rb->pad16 = 0;
                    }
                    _InterlockedDecrement(&rb->count);
                } else {
                    dst->capturedBytes = 0;
                    dst->capturedSamples = 0;
                }
                break;
            }
            default:
                if (result >= 0) {
                    result = -21;
                }
                break;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140420c20
int32_t PlatformBus6::GetRuntimeState(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -20;
            }
        } else if (cur->id != 0x8002u) {
            if (result >= 0) {
                result = -21;
            }
        } else if (cur->size < sizeof(BusLoudnessProp)) {
            if (result >= 0) {
                result = -1;
            }
        } else if (m_meterEffectIdx != -1) {
            MeterXapoLevelData data;
            BusLoudnessProp* dst = static_cast<BusLoudnessProp*>(cur);
            Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
            if (voice != NULL && FAILED(voice->GetEffectParameters(static_cast<UINT32>(m_meterEffectIdx), &data, sizeof(data)))) {
                dst->maxVal = 1.0f;
                memset(dst->peak, 0, sizeof(dst->peak));
            } else {
                dst->maxVal = m_outGain;
                uint32_t chCount = data.channelCount;
                for (uint32_t i = 0; i < m_outChannels; ++i) {
                    if (i < chCount) {
                        dst->peak[i] = data.peak[i];
                    }
                }
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}


// FUNCTION: KTSL2 0x140420db0
uint32_t PlatformBusBase::GetInputChannels() {
    return m_inChannels;
}

// FUNCTION: KTSL2 0x140420dc0
XAudio2SubmixVoice* PlatformBusBase::GetInputVoice(PlatformBusBase*) {
    return &m_submixVoice;
}

// FUNCTION: KTSL2 0x140420dd0
XAudio2SubmixVoice* PlatformBus2::GetInputVoice(PlatformBusBase* srcBus) {
    if (srcBus != NULL &&
        srcBus->m_config.type == 0u &&
        (srcBus->m_config.subType == 2u || srcBus->m_config.subType == 3u || srcBus->m_config.subType == 5u) &&
        m_sidechainVoice.m_voice != NULL)
    {
        return &m_sidechainVoice;
    }
    return &m_submixVoice;
}

// FUNCTION: KTSL2 0x140420e20
XAudio2SubmixVoice* PlatformBus5::GetInputVoice(PlatformBusBase* srcBus) {
    if (srcBus != NULL &&
        srcBus->m_config.type == 0u &&
        (srcBus->m_config.subType == 2u || srcBus->m_config.subType == 3u || srcBus->m_config.subType == 5u) &&
        m_sidechainVoice.m_voice != NULL)
    {
        return &m_sidechainVoice;
    }
    return &m_submixVoice;
}

// FUNCTION: KTSL2 0x140420e70
int32_t PlatformBusBase::GetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    for (BusPropertyHeader* cur = prop; cur != NULL; cur = cur->next) {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else {
            if (result >= 0) {
                result = -19;
            }
        }
    }
    return result;
}

// FUNCTION: KTSL2 0x140420ed0
int32_t PlatformBus2::GetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else {
            switch (cur->id) {
            case 0x8002u: {
                if (cur->size < sizeof(BusDynProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                    break;
                }
                BusDynProp* dst = static_cast<BusDynProp*>(cur);
                dst->modeFlags = m_modeFlags;
                dst->p1 = m_p1;
                dst->p2 = m_p2;
                dst->p3 = m_p3;
                dst->p4 = m_p4;
                dst->p5 = m_p5;
                dst->p6 = m_p6;
                break;
            }
            case 0x8005u: {
                if (cur->size < sizeof(BusDynMsProp)) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                if (!m_enableMidSide) {
                    if (result == 0) {
                        result = -19;
                    }
                    break;
                }
                BusDynMsProp* dst = static_cast<BusDynMsProp*>(cur);
                dst->modeFlags = m_modeFlags;
                dst->p1 = m_p1;
                dst->p2 = m_p2;
                dst->p3 = m_p3;
                dst->p4 = m_p4;
                dst->p5 = m_p5;
                dst->p6 = m_p6;
                dst->lpfFreq = m_lpfFreq;
                dst->hpfFreq = m_hpfFreq;
                break;
            }
            default:
                if (result >= 0) {
                    result = -19;
                }
                break;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140421080
int32_t PlatformBus5::GetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else {
            switch (cur->id) {
            case 0x8002u: {
                if (cur->size < sizeof(BusDynProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                    break;
                }
                BusDynProp* dst = static_cast<BusDynProp*>(cur);
                dst->modeFlags = m_modeFlags;
                dst->p1 = m_p1;
                dst->p2 = m_p2;
                dst->p3 = m_p3;
                dst->p4 = m_p4;
                dst->p5 = m_p5;
                dst->p6 = m_p6;
                break;
            }
            case 0x8005u: {
                if (cur->size < sizeof(BusDynMsProp)) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                if (!m_enableMidSide) {
                    if (result == 0) {
                        result = -19;
                    }
                    break;
                }
                BusDynMsProp* dst = static_cast<BusDynMsProp*>(cur);
                dst->modeFlags = m_modeFlags;
                dst->p1 = m_p1;
                dst->p2 = m_p2;
                dst->p3 = m_p3;
                dst->p4 = m_p4;
                dst->p5 = m_p5;
                dst->p6 = m_p6;
                dst->lpfFreq = m_lpfFreq;
                dst->hpfFreq = m_hpfFreq;
                break;
            }
            default:
                if (result >= 0) {
                    result = -19;
                }
                break;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140421230
int32_t PlatformBus4::GetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else if (cur->id != 0x8003u) {
            if (result >= 0) {
                result = -19;
            }
        } else if (cur->size < sizeof(BusPeakProp)) {
            if (result >= 0) {
                result = -1;
            }
        } else {
            BusPeakProp* dst = static_cast<BusPeakProp*>(cur);
            memcpy(&dst->threshold, &m_threshold, sizeof(dst->threshold));
            memcpy(&dst->holdSec, &m_holdSec, sizeof(dst->holdSec));
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x1404212d0
int32_t PlatformBus3::GetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else if (cur->id != 0x4001u) {
            if (result >= 0) {
                result = -19;
            }
        } else if (cur->size < sizeof(BusEqProp)) {
            if (result >= 0) {
                result = -1;
            }
        } else {
            BusEqProp* dst = static_cast<BusEqProp*>(cur);
            memcpy(dst->bands, m_bandSpecs, sizeof(m_bandSpecs));
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140421390
int32_t PlatformBus7::GetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else {
            switch (cur->id) {
            case 0x4000u:
                if (cur->size < sizeof(BusMuteProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                } else {
                    static_cast<BusMuteProp*>(cur)->flag = 0;
                }
                break;
            case 0x8004u:
                if (cur->size < sizeof(BusVolumeProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                } else {
                    memcpy(&static_cast<BusVolumeProp*>(cur)->volume, &m_masterVolume, sizeof(m_masterVolume));
                }
                break;
            default:
                if (result >= 0) {
                    result = -19;
                }
                break;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140421450
int32_t PlatformBus0::GetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result == 0) {
                result = -18;
            }
        } else if (cur->id != 0x8000u) {
            if (result == 0) {
                result = -19;
            }
        } else if (cur->size < sizeof(BusCallbackParamProp)) {
            if (result == 0) {
                result = -1;
            }
        } else if (m_cbParamBuf == NULL) {
            result = -4;
        } else {
            memcpy(static_cast<BusCallbackParamProp*>(cur)->data, m_cbParamBuf, 0x40);
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140421510
int32_t PlatformBus6::GetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else {
            switch (cur->id) {
            case 0x4001u:
                if (cur->size < sizeof(BusEqProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                } else {
                    memcpy(static_cast<BusEqProp*>(cur)->bands, m_bandSpecs, sizeof(m_bandSpecs));
                }
                break;
            case 0x8002u:
                if (cur->size < sizeof(BusDynProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                } else {
                    BusDynProp* dst = static_cast<BusDynProp*>(cur);
                    dst->modeFlags = m_modeFlags;
                    dst->p1 = m_p1;
                    dst->p2 = m_p2;
                    dst->p3 = m_p3;
                    dst->p4 = m_p4;
                    dst->p5 = m_p5;
                    dst->p6 = m_p6;
                }
                break;
            default:
                if (result >= 0) {
                    result = -19;
                }
                break;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140421670
int32_t PlatformBus1::GetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else if (cur->id != 0x8001u) {
            if (result >= 0) {
                result = -19;
            }
        } else if (cur->size < sizeof(BusReverbProp)) {
            if (result >= 0) {
                result = -1;
            }
        } else {
            BusReverbProp* dst = static_cast<BusReverbProp*>(cur);
            dst->Room = m_i3dl2Params.Room;
            dst->RoomHF = m_i3dl2Params.RoomHF;
            dst->DecayTime = m_i3dl2Params.DecayTime;
            dst->DecayHFRatio = m_i3dl2Params.DecayHFRatio;
            dst->Reflections = m_i3dl2Params.Reflections;
            dst->ReflectionsDelay = m_i3dl2Params.ReflectionsDelay;
            dst->Reverb = m_i3dl2Params.Reverb;
            dst->ReverbDelay = m_i3dl2Params.ReverbDelay;
            dst->Diffusion = m_i3dl2Params.Diffusion;
            dst->Density = m_i3dl2Params.Density;
            dst->HFReference = m_i3dl2Params.HFReference;
            dst->RoomRolloffFactor = m_i3dl2Params.RoomRolloffFactor;
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x1404217a0
XAudioEngine* PlatformBusBase::GetEngine() {
    return m_mixer->m_engine;
}

// FUNCTION: KTSL2 0x1404217c0
void InitDefaultEqBands(EqBandSpec* bands, size_t count) {
    EqBandSpec* b = bands;
    for (size_t i = 0; i < count; ++i, ++b) {
        switch (i) {
        case 0:
            b->type = 6;
            b->freq = 80.0f;
            b->q = 0.0f;
            b->gain = 1.0f;
            break;
        case 1:
            b->type = 8;
            b->freq = 900.0f;
            b->q = 1.7f;
            b->gain = 1.0f;
            break;
        case 2:
            b->type = 8;
            b->freq = 2500.0f;
            b->q = 1.8f;
            b->gain = 1.0f;
            break;
        case 3:
            b->type = 7;
            b->freq = 5000.0f;
            b->q = 0.0f;
            b->gain = 1.0f;
            break;
        default:
            b->type = 0;
            b->freq = 24000.0f;
            b->q = 1.0f;
            b->gain = 1.0f;
            break;
        }
    }
}

// FUNCTION: KTSL2 0x1404218a0
int32_t PlatformBusBase::PreUpdate() {
    return 0;
}

// FUNCTION: KTSL2 0x1404218b0
int32_t PlatformBus4::PreUpdate() {
    union {
        float f;
        uint32_t u;
    } bits;
    bits.f = m_peakOut;
    m_isActive = static_cast<bool>(~(bits.u >> 31) & 1);
    m_absPeak = static_cast<float>(fabs(static_cast<double>(bits.f)));

    uint32_t i = 0;
    do {
        if (m_outputs[i] != NULL) {
            static_cast<PlatformBus5*>(m_outputs[i])->SetTrigger(m_isActive);
        }
        ++i;
    } while (i < 4u);
    return 0;
}

// FUNCTION: KTSL2 0x140421940
int32_t PlatformBusBase::PostUpdate() {
    return 0;
}

// FUNCTION: KTSL2 0x140421950
int32_t PlatformBus5::PostUpdate() {
    bool triggered = m_sidechainTriggered;
    m_sidechainTriggered = false;
    if (triggered) {
        if (m_gateActive) {
            return 0;
        }
    } else {
        if (!m_gateActive) {
            return 0;
        }
    }
    m_gateActive = triggered;
    DynamicsParams params;
    params.modeFlags = m_dynParams.modeFlags;
    params.invRatio = m_p2;
    params.kneeDb = m_p3;
    params.threshold = m_p1;
    params.attackSec = m_p4;
    params.releaseSec = m_p5;
    params.makeupGain = m_p6;
    if (m_enableMidSide) {
        CalcLowPassFilter2(&params.filterA, m_lpfFreq / m_sampleRate, 0.707f);
        CalcHighPassFilter2(&params.filterB, m_hpfFreq / m_sampleRate, 0.707f);
    } else {
        params.filterA.enabled = 0;
        params.filterA.coeff[0] = 1.0f;
        params.filterA.coeff[1] = 0.0f;
        params.filterA.coeff[2] = 0.0f;
        params.filterA.coeff[3] = 0.0f;
        params.filterA.coeff[4] = 0.0f;
        params.filterB.enabled = 0;
        params.filterB.coeff[0] = 1.0f;
        params.filterB.coeff[1] = 0.0f;
        params.filterB.coeff[2] = 0.0f;
        params.filterB.coeff[3] = 0.0f;
        params.filterB.coeff[4] = 0.0f;
    }
    m_dynParams = params;
    if (!m_gateActive) {
        m_dynParams.invRatio = 1.0f;
    }
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetEffectParameters(static_cast<UINT32>(m_dynEffectIdx), &m_dynParams, sizeof(m_dynParams), 0))) {
        return -5;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140421b80
int32_t PlatformBus0::PostUpdate() {
    if (m_peakBuf == NULL || m_rmsBuf == NULL || m_meterEffectIdx == -1) {
        return 0;
    }
    MeterXapoLevelData data;
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->GetEffectParameters(static_cast<UINT32>(m_meterEffectIdx), &data, sizeof(data)))) {
        return -5;
    }
    ScopedLock lock(m_meterLock);
    for (uint32_t i = 0; i < m_outChannels; ++i) {
        if (i < data.channelCount) {
            m_peakBuf[i] = data.peak[i];
            m_rmsBuf[i] = data.rms[i];
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x140421cd0
int32_t Platform_GetBus2MemorySize(const BusMemDesc2* desc) {
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    uint32_t size = 0x168u;
    if (desc->flagB) {
        size += 0x540u;
    }
    size += 0x6d0u + DynamicsXapo::CalcWorkBufSize(desc->mode == 1u, desc->mode == 2u, desc->channelCount, desc->sampleRate);
    if (desc->flagA) {
        uint32_t ch = desc->channelCount;
        size += ch * GetMaxBlockFrames(desc->sampleRate) * 4u + 0x68u;
    }
    return static_cast<int32_t>(size);
}

// FUNCTION: KTSL2 0x140421da0
int32_t Platform_GetBus5MemorySize(const BusMemDesc2* desc) {
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    uint32_t size = 0x168u;
    if (desc->flagB) {
        size += 0x540u;
    }
    size += 0x6d0u + DynamicsXapo::CalcWorkBufSize(desc->mode == 1u, desc->mode == 2u, desc->channelCount, desc->sampleRate);
    if (desc->flagA) {
        uint32_t ch = desc->channelCount;
        size += ch * GetMaxBlockFrames(desc->sampleRate) * 4u + 0x68u;
    }
    return static_cast<int32_t>(size);
}

// FUNCTION: KTSL2 0x140421e70
int32_t Platform_GetBus4MemorySize(const BusMemDescSimple* desc) {
    if (desc->channelCount != 1u) {
        return -24;
    }
    if (!IsValidBusSampleRate(desc->sampleRate)) {
        return -24;
    }
    return 0x180;
}

// FUNCTION: KTSL2 0x140421ea0
int32_t Platform_GetBus3MemorySize(const BusMemDescSimple* desc) {
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    return 0x6a0;
}

// FUNCTION: KTSL2 0x140421ee0
int32_t Platform_GetBus7MemorySize(const BusMemDesc7* desc) {
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    uint32_t size = 0xd0u;
    if (desc->flagA) {
        size += 0x540u;
    }
    if (desc->flagB) {
        size += static_cast<uint32_t>((static_cast<uint64_t>(desc->sampleRate * 8u) * 4u) / 100u) * 2u + 0xc0u;
    }
    return static_cast<int32_t>(size + 0x40u);
}

// FUNCTION: KTSL2 0x140421f80
int32_t Platform_GetBus0MemorySize(const BusMemDesc0* desc) {
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    uint32_t size = 0x130u;
    if (desc->flag1) {
        size = desc->channelCount * 8u + 0x674u;
    }
    if (desc->flag2) {
        size += 0x194u;
    }
    if (desc->flag3) {
        size += static_cast<uint32_t>((static_cast<uint64_t>(desc->sampleRate * 8u) * 4u) / 100u) * 2u + 0xc0u;
    }
    return static_cast<int32_t>(size);
}

// FUNCTION: KTSL2 0x140422030
int32_t Platform_GetBus6MemorySize(const BusMemDesc6* desc) {
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    uint32_t size = DynamicsXapo::CalcWorkBufSize(desc->mode == 1u, false, desc->channelCount, desc->sampleRate) + 0xdf0u;
    if (desc->flagA) {
        size += 0x540u;
    }
    return static_cast<int32_t>(size);
}

// FUNCTION: KTSL2 0x1404220b0
int32_t Platform_GetBus1MemorySize(const BusMemDescSimple* desc) {
    if (!IsValidBusFormat(desc->channelCount, desc->sampleRate)) {
        return -24;
    }
    return 0x120;
}

// FUNCTION: KTSL2 0x1404220f0
void ConvertReverbParamsToNative(const Ktsl2ReverbI3DL2Params* in, Ktsl2ReverbNativeParams* out) {
    out->RearDelay = 5;
    out->PositionLeft = 6;
    out->PositionRight = 6;
    out->PositionMatrixLeft = 27;
    out->PositionMatrixRight = 27;
    out->RoomSize = 100.0f;
    out->LowEQCutoff = 4;
    out->HighEQCutoff = 6;

    out->RoomFilterMain = static_cast<float>(in->Room) / 100.0f;
    out->RoomFilterHF = static_cast<float>(in->RoomHF) / 100.0f;

    if (in->DecayHFRatio >= 1.0f) {
        int32_t index = static_cast<int32_t>(-4.0 * log10(static_cast<double>(in->DecayHFRatio)));
        if (index < -8) {
            index = -8;
        }
        out->LowEQGain = static_cast<BYTE>((index < 0) ? (index + 8) : 8);
        out->HighEQGain = 8;
        out->DecayTime = in->DecayTime * in->DecayHFRatio;
    } else {
        int32_t index = static_cast<int32_t>(4.0 * log10(static_cast<double>(in->DecayHFRatio)));
        if (index < -8) {
            index = -8;
        }
        out->LowEQGain = 8;
        out->HighEQGain = static_cast<BYTE>((index < 0) ? (index + 8) : 8);
        out->DecayTime = in->DecayTime;
    }

    float reflDelay = in->ReflectionsDelay * 1000.0f;
    if (reflDelay >= 300.0f) {
        reflDelay = 299.0f;
    } else if (reflDelay < 1.0f) {
        reflDelay = 1.0f;
    }
    out->ReflectionsDelay = static_cast<UINT32>(reflDelay);

    float revDelay = in->ReverbDelay * 1000.0f;
    if (revDelay >= 85.0f) {
        revDelay = 84.0f;
    }
    out->ReverbDelay = static_cast<BYTE>(revDelay);

    out->ReflectionsGain = static_cast<float>(in->Reflections) / 100.0f;
    out->ReverbGain = static_cast<float>(in->Reverb) / 100.0f;
    BYTE diff = static_cast<BYTE>(in->Diffusion * 15.0f / 100.0f);
    out->EarlyDiffusion = diff;
    out->LateDiffusion = diff;
    out->Density = in->Density;
    out->RoomFilterFreq = in->HFReference;
    out->WetDryMix = in->WetDryMix;
}

// FUNCTION: KTSL2 0x140422300
int32_t PlatformBus2::ApplyDynParams(const BusDynProp* prop) {
    DynamicsParams params;
    if (!ParseDynamicsParams(&params, prop)) {
        return -24;
    }
    params.filterA.enabled = 0;
    params.filterA.coeff[0] = 1.0f;
    params.filterA.coeff[1] = 0.0f;
    params.filterA.coeff[2] = 0.0f;
    params.filterA.coeff[3] = 0.0f;
    params.filterA.coeff[4] = 0.0f;
    params.filterB.enabled = 0;
    params.filterB.coeff[0] = 1.0f;
    params.filterB.coeff[1] = 0.0f;
    params.filterB.coeff[2] = 0.0f;
    params.filterB.coeff[3] = 0.0f;
    params.filterB.coeff[4] = 0.0f;
    DynamicsParams* dst = &m_dynParams;
    *dst = params;
    UINT32 fxIdx = static_cast<UINT32>(m_dynEffectIdx);
    uint32_t opSet = reinterpret_cast<XAudioEngineImpl*>(m_submixVoice.m_engine)->m_commitOpSet;
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetEffectParameters(fxIdx, &m_dynParams, sizeof(m_dynParams), opSet))) {
        return -5;
    }
    m_modeFlags = prop->modeFlags;
    m_p1 = prop->p1;
    m_p2 = prop->p2;
    m_p3 = prop->p3;
    m_p4 = prop->p4;
    m_p5 = prop->p5;
    m_p6 = prop->p6;
    return 0;
}

// FUNCTION: KTSL2 0x140422470
int32_t PlatformBus2::ApplyDynMsParams(const BusDynMsProp* prop) {
    DynamicsParams params;
    if (!ParseDynamicsParams(&params, prop)) {
        return -24;
    }
    CalcLowPassFilter2(&params.filterA, prop->lpfFreq / m_sampleRate, 0.707f);
    CalcHighPassFilter2(&params.filterB, prop->hpfFreq / m_sampleRate, 0.707f);
    DynamicsParams* dst = &m_dynParams;
    *dst = params;
    UINT32 fxIdx = static_cast<UINT32>(m_dynEffectIdx);
    uint32_t opSet = reinterpret_cast<XAudioEngineImpl*>(m_submixVoice.m_engine)->m_commitOpSet;
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetEffectParameters(fxIdx, &m_dynParams, sizeof(m_dynParams), opSet))) {
        return -5;
    }
    m_modeFlags = prop->modeFlags;
    m_p1 = prop->p1;
    m_p2 = prop->p2;
    m_p3 = prop->p3;
    m_p4 = prop->p4;
    m_p5 = prop->p5;
    m_p6 = prop->p6;
    m_lpfFreq = prop->lpfFreq;
    m_hpfFreq = prop->hpfFreq;
    return 0;
}

// FUNCTION: KTSL2 0x140422630
int32_t PlatformBus5::ApplyDynParams(const BusDynProp* prop) {
    DynamicsParams params;
    if (!ParseDynamicsParams(&params, prop)) {
        return -24;
    }
    params.filterA.enabled = 0;
    params.filterA.coeff[0] = 1.0f;
    params.filterA.coeff[1] = 0.0f;
    params.filterA.coeff[2] = 0.0f;
    params.filterA.coeff[3] = 0.0f;
    params.filterA.coeff[4] = 0.0f;
    params.filterB.enabled = 0;
    params.filterB.coeff[0] = 1.0f;
    params.filterB.coeff[1] = 0.0f;
    params.filterB.coeff[2] = 0.0f;
    params.filterB.coeff[3] = 0.0f;
    params.filterB.coeff[4] = 0.0f;
    m_dynParams = params;
    if (!m_gateActive) {
        m_dynParams.invRatio = 1.0f;
    }
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetEffectParameters(static_cast<UINT32>(m_dynEffectIdx), &m_dynParams, sizeof(m_dynParams), 0))) {
        return -5;
    }
    m_modeFlags = prop->modeFlags;
    m_p1 = prop->p1;
    m_p2 = prop->p2;
    m_p3 = prop->p3;
    m_p4 = prop->p4;
    m_p5 = prop->p5;
    m_p6 = prop->p6;
    return 0;
}

// FUNCTION: KTSL2 0x1404227b0
int32_t PlatformBus5::ApplyDynMsParams(const BusDynMsProp* prop) {
    DynamicsParams params;
    if (!ParseDynamicsParams(&params, prop)) {
        return -24;
    }
    CalcLowPassFilter2(&params.filterA, prop->lpfFreq / m_sampleRate, 0.707f);
    CalcHighPassFilter2(&params.filterB, prop->hpfFreq / m_sampleRate, 0.707f);
    m_dynParams = params;
    if (!m_gateActive) {
        m_dynParams.invRatio = 1.0f;
    }
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetEffectParameters(static_cast<UINT32>(m_dynEffectIdx), &m_dynParams, sizeof(m_dynParams), 0))) {
        return -5;
    }
    m_modeFlags = prop->modeFlags;
    m_p1 = prop->p1;
    m_p2 = prop->p2;
    m_p3 = prop->p3;
    m_p4 = prop->p4;
    m_p5 = prop->p5;
    m_p6 = prop->p6;
    m_lpfFreq = prop->lpfFreq;
    m_hpfFreq = prop->hpfFreq;
    return 0;
}

// FUNCTION: KTSL2 0x140422980
int32_t PlatformBus4::ApplyPeakParams(const BusPeakProp* prop) {
    if (prop->threshold < 0.0f || prop->threshold > 1.0f) {
        return -24;
    }
    if (prop->holdSec < 0.0f || prop->holdSec > 10.0f) {
        return -24;
    }
    m_peakParams.holdSec = prop->holdSec;
    m_peakParams.threshold = prop->threshold;
    uint32_t opSet = reinterpret_cast<XAudioEngineImpl*>(m_submixVoice.m_engine)->m_commitOpSet;
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetEffectParameters(0, &m_peakParams, sizeof(m_peakParams), opSet))) {
        return -5;
    }
    m_threshold = prop->threshold;
    m_holdSec = prop->holdSec;
    return 0;
}

// FUNCTION: KTSL2 0x140422a70
int32_t PlatformBus3::ApplyEqParams(const BusEqProp* prop) {
    FourBandEqParams eq;
    float sr = m_sampleRate;
    for (size_t i = 0; i < 4; ++i) {
        if (!CalcFilterParamsFromSpec(&eq.band[i], &prop->bands[i], sr)) {
            return -24;
        }
    }
    FourBandEqParams* dst = &m_eqParams;
    *dst = eq;
    uint32_t opSet = reinterpret_cast<XAudioEngineImpl*>(m_submixVoice.m_engine)->m_commitOpSet;
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetEffectParameters(0, &m_eqParams, sizeof(m_eqParams), opSet))) {
        return -5;
    }
    memcpy(m_bandSpecs, prop->bands, sizeof(m_bandSpecs));
    return 0;
}

// FUNCTION: KTSL2 0x140422c10
int32_t PlatformBus6::ApplyDynParams(const BusDynProp* prop) {
    DynamicsParams params;
    if (!ParseDynamicsParams(&params, prop)) {
        return -24;
    }
    params.filterA.enabled = 0;
    params.filterA.coeff[0] = 1.0f;
    params.filterA.coeff[1] = 0.0f;
    params.filterA.coeff[2] = 0.0f;
    params.filterA.coeff[3] = 0.0f;
    params.filterA.coeff[4] = 0.0f;
    params.filterB.enabled = 0;
    params.filterB.coeff[0] = 1.0f;
    params.filterB.coeff[1] = 0.0f;
    params.filterB.coeff[2] = 0.0f;
    params.filterB.coeff[3] = 0.0f;
    params.filterB.coeff[4] = 0.0f;
    DynamicsParams* dst = &m_dynParams;
    *dst = params;

    UINT32 fxIdx = static_cast<UINT32>(m_dynEffectIdx);
    uint32_t opSet = reinterpret_cast<XAudioEngineImpl*>(m_submixVoice.m_engine)->m_commitOpSet;
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetEffectParameters(fxIdx, &m_dynParams, sizeof(m_dynParams), opSet))) {
        return -5;
    }
    m_modeFlags = prop->modeFlags;
    m_p1 = prop->p1;
    m_p2 = prop->p2;
    m_p3 = prop->p3;
    m_p4 = prop->p4;
    m_p5 = prop->p5;
    m_p6 = prop->p6;
    return 0;
}

// FUNCTION: KTSL2 0x140422d80
int32_t PlatformBus6::ApplyEqParams(const BusEqProp* prop) {
    FourBandEqParams eq;
    float sr = m_sampleRate;
    for (size_t i = 0; i < 4; ++i) {
        if (!CalcFilterParamsFromSpec(&eq.band[i], &prop->bands[i], sr)) {
            return -24;
        }
    }
    FourBandEqParams* dst = &m_eqParams;
    *dst = eq;
    UINT32 fxIdx = static_cast<UINT32>(m_eqEffectIdx);
    uint32_t opSet = reinterpret_cast<XAudioEngineImpl*>(m_submixVoice.m_engine)->m_commitOpSet;
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetEffectParameters(fxIdx, &m_eqParams, sizeof(m_eqParams), opSet))) {

        return -5;
    }
    memcpy(m_bandSpecs, prop->bands, sizeof(m_bandSpecs));
    return 0;
}

// FUNCTION: KTSL2 0x140422f30
int32_t PlatformBus1::ApplyReverbParams(const BusReverbProp* prop) {
    if (prop->Room < -10000 || prop->Room > 0) return -24;
    if (prop->RoomHF < -10000 || prop->RoomHF > 0) return -24;
    if (prop->DecayTime < 0.1f || prop->DecayTime > 20.0f) return -24;
    if (prop->DecayHFRatio < 0.1f || prop->DecayHFRatio > 2.0f) return -24;
    if (prop->Reflections < -10000 || prop->Reflections > 1000) return -24;
    if (prop->ReflectionsDelay < 0.0f || prop->ReflectionsDelay > 0.3f) return -24;
    if (prop->Reverb < -10000 || prop->Reverb > 2000) return -24;
    if (prop->ReverbDelay < 0.0f || prop->ReverbDelay > 0.1f) return -24;
    if (prop->Diffusion < 0.0f || prop->Diffusion > 100.0f) return -24;
    if (prop->Density < 0.0f || prop->Density > 100.0f) return -24;
    if (prop->HFReference < 20.0f || prop->HFReference > 20000.0f) return -24;
    if (prop->RoomRolloffFactor < 0.0f || prop->RoomRolloffFactor > 10.0f) return -24;

    Ktsl2ReverbI3DL2Params i3dl2;
    i3dl2.WetDryMix = 100.0f;
    i3dl2.Room = prop->Room;
    i3dl2.RoomHF = prop->RoomHF;
    i3dl2.RoomRolloffFactor = prop->RoomRolloffFactor;
    i3dl2.DecayTime = prop->DecayTime;
    i3dl2.DecayHFRatio = prop->DecayHFRatio;
    i3dl2.Reflections = prop->Reflections;
    i3dl2.ReflectionsDelay = prop->ReflectionsDelay;
    i3dl2.Reverb = prop->Reverb;
    i3dl2.ReverbDelay = prop->ReverbDelay;
    i3dl2.Diffusion = prop->Diffusion;
    i3dl2.Density = prop->Density;
    i3dl2.HFReference = prop->HFReference;

    Ktsl2ReverbNativeParams native;
    ConvertReverbParamsToNative(&i3dl2, &native);
    switch (m_config.subType) {
    case 1u:
        native.ReverbGain = -100.0f;
        break;
    case 2u:
        native.ReflectionsGain = -100.0f;
        break;
    default:
        break;
    }
    m_nativeParams = native;
    uint32_t opSet = reinterpret_cast<XAudioEngineImpl*>(m_submixVoice.m_engine)->m_commitOpSet;
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetEffectParameters(0, &m_nativeParams, sizeof(m_nativeParams), opSet))) {
        return -5;
    }
    m_i3dl2Params = i3dl2;
    return 0;
}

// FUNCTION: KTSL2 0x1404232b0
int32_t PlatformBusBase::SetOutputGain(uint32_t idx, float gain) {
    if (idx == 0xffffffffu) {
        for (uint32_t i = 0; i < 4u; ++i) {
            if (m_outputs[i] != NULL) {
                SetOutputGain(i, gain);
            }
        }
        return 0;
    }
    if (idx >= 4u) {
        return -1;
    }
    if (m_outputGains[idx] == gain) {
        return 0;
    }
    int32_t err = ApplyOutputMatrix(idx, gain);
    if (err != 0) {
        return err;
    }
    m_outputGains[idx] = gain;
    return 0;
}

// FUNCTION: KTSL2 0x140423390
int32_t PlatformBus4::SetOutputGain(uint32_t idx, float gain) {
    if (idx == 0xffffffffu) {
        for (uint32_t i = 0; i < 4u; ++i) {
            if (m_outputs[i] != NULL) {
                m_outputGains[i] = gain;
            }
        }
        return 0;
    }
    if (idx >= 4u) {
        return -1;
    }
    m_outputGains[idx] = gain;
    return 0;
}

// FUNCTION: KTSL2 0x140423410
int32_t PlatformBusBase::SetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    for (BusPropertyHeader* cur = prop; cur != NULL; cur = cur->next) {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else {
            if (result >= 0) {
                result = -19;
            }
        }
    }
    return result;
}

// FUNCTION: KTSL2 0x140423470
int32_t PlatformBus2::SetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else {
            switch (cur->id) {
            case 0x8002u: {
                if (cur->size < sizeof(BusDynProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                    break;
                }
                int32_t err = ApplyDynParams(static_cast<const BusDynProp*>(cur));
                if (result >= 0) {
                    result = err;
                }
                break;
            }
            case 0x8005u: {
                if (cur->size < sizeof(BusDynMsProp)) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                if (!m_enableMidSide) {
                    if (result == 0) {
                        result = -19;
                    }
                    break;
                }
                int32_t err = ApplyDynMsParams(static_cast<const BusDynMsProp*>(cur));
                if (result >= 0) {
                    result = err;
                }
                break;
            }
            default:
                if (result >= 0) {
                    result = -19;
                }
                break;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140423590
int32_t PlatformBus5::SetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else {
            switch (cur->id) {
            case 0x8002u: {
                if (cur->size < sizeof(BusDynProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                    break;
                }
                int32_t err = ApplyDynParams(static_cast<const BusDynProp*>(cur));
                if (result >= 0) {
                    result = err;
                }
                break;
            }
            case 0x8005u: {
                if (cur->size < sizeof(BusDynMsProp)) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                if (!m_enableMidSide) {
                    if (result == 0) {
                        result = -19;
                    }
                    break;
                }
                int32_t err = ApplyDynMsParams(static_cast<const BusDynMsProp*>(cur));
                if (result >= 0) {
                    result = err;
                }
                break;
            }
            default:
                if (result >= 0) {
                    result = -19;
                }
                break;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x1404236b0
int32_t PlatformBus4::SetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else if (cur->id != 0x8003u) {
            if (result >= 0) {
                result = -19;
            }
        } else if (cur->size < sizeof(BusPeakProp)) {
            if (result >= 0) {
                result = -1;
            }
        } else {
            int32_t err = ApplyPeakParams(static_cast<const BusPeakProp*>(cur));
            if (result >= 0) {
                result = err;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140423780
int32_t PlatformBus3::SetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else if (cur->id != 0x4001u) {
            if (result >= 0) {
                result = -19;
            }
        } else if (cur->size < sizeof(BusEqProp)) {
            if (result >= 0) {
                result = -1;
            }
        } else {
            int32_t err = ApplyEqParams(static_cast<const BusEqProp*>(cur));
            if (result >= 0) {
                result = err;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140423850
int32_t PlatformBus7::SetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 1) {
                result = -18;
            }
        } else {
            switch (cur->id) {
            case 0x4000u:
                if (cur->size < sizeof(BusMuteProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                    break;
                }
                if (static_cast<const BusMuteProp*>(cur)->flag != 0) {
                    if (result >= 0) {
                        result = -1;
                    }
                }
                break;
            case 0x8004u: {
                if (cur->size < sizeof(BusVolumeProp)) {
                    return -1;
                }
                const BusVolumeProp* vp = static_cast<const BusVolumeProp*>(cur);
                if (m_masterVolume != vp->volume) {
                    float vols[8];
                    uint32_t ch = m_outChannels;
                    for (uint32_t i = 0; i < ch; ++i) {
                        vols[i] = vp->volume;
                    }
                    uint32_t opSet = reinterpret_cast<XAudioEngineImpl*>(m_submixVoice.m_engine)->m_commitOpSet;
                    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
                    if (voice != NULL && FAILED(voice->SetChannelVolumes(ch, vols, opSet))) {
                        if (result >= 0) {
                            result = -5;
                        }
                        break;
                    }
                    m_masterVolume = vp->volume;
                }
                break;
            }
            default:
                if (result >= 0) {
                    result = -19;
                }
                break;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140423a00
int32_t PlatformBus0::SetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result == 0) {
                result = -18;
            }
        } else if (cur->id != 0x8000u) {
            if (result == 0) {
                result = -19;
            }
        } else if (cur->size < sizeof(BusCallbackParamProp)) {
            if (result == 0) {
                result = -1;
            }
        } else if (m_cbParamBuf == NULL) {
            result = -4;
        } else {
            memcpy(m_cbParamBuf, static_cast<const BusCallbackParamProp*>(cur)->data, 0x40);
            void* paramBuf = m_cbParamBuf;
            uint32_t opSet = reinterpret_cast<XAudioEngineImpl*>(m_submixVoice.m_engine)->m_commitOpSet;
            Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
            if (voice != NULL && FAILED(voice->SetEffectParameters(0, paramBuf, 0x40, opSet))) {
                return -5;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140423b60
int32_t PlatformBus6::SetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else {
            switch (cur->id) {
            case 0x4001u: {
                if (cur->size < sizeof(BusEqProp)) {
                    if (result >= 0) {
                        result = -1;
                    }
                    break;
                }
                int32_t err = ApplyEqParams(static_cast<const BusEqProp*>(cur));
                if (result >= 0) {
                    result = err;
                }
                break;
            }
            case 0x8002u: {
                if (cur->size < sizeof(BusDynProp)) {
                    if (result >= 1) {
                        result = -1;
                    }
                    break;
                }
                int32_t err = ApplyDynParams(static_cast<const BusDynProp*>(cur));
                if (result >= 0) {
                    result = err;
                }
                break;
            }
            default:
                if (result >= 0) {
                    result = -19;
                }
                break;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140423c70
int32_t PlatformBus1::SetParams(BusPropertyHeader* prop) {
    if (prop == NULL) {
        return -1;
    }
    int32_t result = 0;
    BusPropertyHeader* cur = prop;
    do {
        if (!IsPropertyDomainValid(cur->id)) {
            if (result >= 0) {
                result = -18;
            }
        } else if (cur->id != 0x8001u) {
            if (result >= 0) {
                result = -19;
            }
        } else if (cur->size < sizeof(BusReverbProp)) {
            if (result >= 0) {
                result = -1;
            }
        } else {
            int32_t err = ApplyReverbParams(static_cast<const BusReverbProp*>(cur));
            if (result >= 0) {
                result = err;
            }
        }
        BusPropertyHeader* nxt = cur->next;
        cur = nxt;
        if (nxt == NULL) {
            break;
        }
    } while (true);
    return result;
}

// FUNCTION: KTSL2 0x140423d40
int32_t PlatformBusBase::ApplyOutputMatrix(uint32_t idx, float gain) {
    PlatformBusBase* dstBus = m_outputs[idx];
    if (dstBus != NULL) {
        uint32_t dstCh = dstBus->GetInputChannels();
        float matrix[64];
        BuildChannelMixMatrix(static_cast<int32_t>(m_outChannels), static_cast<int32_t>(dstCh), matrix, gain, m_lfeGain);
        XAudio2SubmixVoice* dstVoiceWrap = dstBus->GetInputVoice(this);
        uint32_t srcCh = m_outChannels;
        Ktsl2XAudio2Voice* dstVoice = reinterpret_cast<Ktsl2XAudio2Voice*>(dstVoiceWrap->m_voice);
        uint32_t opSet = reinterpret_cast<XAudioEngineImpl*>(m_submixVoice.m_engine)->m_commitOpSet;
        Ktsl2XAudio2Voice* srcVoice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
        if (srcVoice != NULL && FAILED(srcVoice->SetOutputMatrix(dstVoice, srcCh, dstCh, matrix, opSet))) {
            return -5;
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x140423e60
int32_t PlatformBus5::SetTrigger(bool triggered) {
    if (triggered) {
        m_sidechainTriggered = true;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140423e80
__declspec(noinline) int32_t PlatformBusBase::ConnectOutputs(uint32_t count, PlatformBusBase** targets) {
    if (count < 1u) {
        return -1;
    }
    if (count > 4u || targets == NULL) {
        return -1;
    }
    Ktsl2XAudio2SendDescriptor descs[4];
    for (uint32_t i = 0; i < count; ++i) {
        if (targets[i] == NULL) {
            return -1;
        }
        descs[i].Flags = 0;
        descs[i].pOutputVoice = reinterpret_cast<Ktsl2XAudio2Voice*>(targets[i]->GetInputVoice(this)->m_voice);
    }
    Ktsl2XAudio2VoiceSends sends;
    sends.SendCount = count;
    sends.pSends = descs;
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice != NULL && FAILED(voice->SetOutputVoices(&sends))) {
        return -5;
    }
    for (uint32_t i = 0; i < count; ++i) {
        m_outputs[i] = targets[i];
        ApplyOutputMatrix(i, 1.0f);
        m_outputGains[i] = 1.0f;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140424040
int32_t PlatformBus4::ConnectOutputs(uint32_t count, PlatformBusBase** targets) {
    if (count < 1u) {
        return -1;
    }
    if (count > 4u || targets == NULL) {
        return -1;
    }
    for (uint32_t i = 0; i < count; ++i) {
        PlatformBusBase* tgt = targets[i];
        if (tgt == NULL) {
            return -1;
        }
        BusConfig cfg;
        int32_t err = tgt->GetConfig(&cfg);
        if (err != 0) {
            return err;
        }
        if (cfg.type != 5u) {
            return -1;
        }
        m_outputs[i] = tgt;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140424120
int32_t PlatformBus7::ConnectOutputs(uint32_t, PlatformBusBase**) {
    return -15;
}

// FUNCTION: KTSL2 0x140424130
int32_t PlatformBus0::ConnectOutputs(uint32_t count, PlatformBusBase** targets) {
    if ((m_config.subType == 2u || m_config.subType == 3u || m_config.subType == 5u) &&
        targets != NULL)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (targets[i] == NULL) {
                return -1;
            }
            BusConfig cfg;
            int32_t err = targets[i]->GetConfig(&cfg);
            if (err != 0) {
                return err;
            }
            if (cfg.type == 2u) {
                switch (cfg.subType) {
                case 2u:
                case 3u:
                case 6u:
                case 7u:
                case 10u:
                case 11u:
                    break;
                default:
                    return -15;
                }
            } else if (cfg.type == 5u) {
                switch (cfg.subType) {
                case 2u:
                case 3u:
                case 6u:
                case 7u:
                case 10u:
                case 11u:
                    break;
                default:
                    return -15;
                }
            } else {
                return -15;
            }
        }
    }
    return PlatformBusBase::ConnectOutputs(count, targets);
}

// FUNCTION: KTSL2 0x1404242c0
HRESULT PlatformBus5::PushDynParams(const DynamicsParams* params) {
    m_dynParams = *params;
    if (!m_gateActive) {
        m_dynParams.invRatio = 1.0f;
    }
    UINT32 fxIdx = static_cast<UINT32>(m_dynEffectIdx);
    Ktsl2XAudio2Voice* voice = reinterpret_cast<Ktsl2XAudio2Voice*>(m_submixVoice.m_voice);
    if (voice == NULL) {
        return S_FALSE;
    }
    return voice->SetEffectParameters(fxIdx, &m_dynParams, sizeof(m_dynParams), 0);
}

// FUNCTION: KTSL2 0x140424360
void PlatformBus0::CallbackThunk(void* ctx, float* buf, uint32_t channels, uint32_t frames, const void* params) {
    PlatformBus0* self = reinterpret_cast<PlatformBus0*>(ctx);
    typedef void (*Bus0UserFn)(AudioMixer*, uint32_t, float*, uint32_t, uint32_t, const void*, void*);
    Bus0UserFn fn = reinterpret_cast<Bus0UserFn>(self->m_cbFunc);
    if (fn != NULL) {
        fn(self->m_mixer, self->m_busIdx, buf, channels, frames, params, self->m_cbUserData);
    }
}

} // namespace ktsl2
