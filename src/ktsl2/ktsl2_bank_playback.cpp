#include "ktsl2_bank_playback.h"
#include "ktsl2_dsp.h"
#include <vorbis/vorbisfile.h>
#include <xaudio2.h>
#include <math.h>
#include <intrin.h>
#include <errno.h>
#include <stdio.h>

namespace ktsl2 {

// GLOBAL: KTSL2 0x14068b820 (head +0x08 = 0x14068b828, tail +0x10 = 0x14068b830, count +0x18 = 0x14068b838)
static IntrusiveList<MixerPool> g_GlobalMixerPoolList;
// GLOBAL: KTSL2 0x14068b840
static CriticalSectionLock g_GlobalMixerPoolLock;
struct GlobalBusDesc {
    char name[32];          // +0x00
    uint32_t channelMask;   // +0x20
    uint32_t pad24;         // +0x24
    uint32_t flags;         // +0x28
    uint32_t reserved[9];   // +0x2c
};
static_assert(sizeof(GlobalBusDesc) == 0x50, "GlobalBusDesc size");

struct GlobalAudioInfoData {
    uint32_t size;          // +0x00
    uint32_t pad04;         // +0x04
    uint32_t channels;      // +0x08
    uint32_t unk0c;         // +0x0c
    uint32_t busCount;      // +0x10
    uint32_t pad14;         // +0x14
    GlobalBusDesc* busDescs;// +0x18
    uint32_t sampleRate;    // +0x20
    uint32_t reserved[9];   // +0x24
};
static_assert(sizeof(GlobalAudioInfoData) == 0x48, "GlobalAudioInfoData size");

// GLOBAL: KTSL2 0x14068b880
static GlobalBusDesc g_MasteringBusDesc = {
    "Mastering", 7, 0, 1, { 0 }
};
// GLOBAL: KTSL2 0x14068b8d0
static GlobalAudioInfoData g_GlobalAudioInfo = {
    0x48, 0, 8, 1, 1, 0, &g_MasteringBusDesc, 48000, { 0 }
};

// ============================================================================
// MixerPool & AudioMixer (0x14037ae00..0x140382503)
// ============================================================================

// FUNCTION: KTSL2 0x14037ae40
MixerPool::MixerPool(void* workBuf)
    : m_workBuf(workBuf)
    , m_mixers(NULL)
    , m_mixerCount(0) {}

// FUNCTION: KTSL2 0x14037af10
AudioMixer::AudioMixer(void* workBuf)
    : m_workBuf(workBuf)
    , m_engine(NULL)
    , m_flag60(1)
    , m_buses(NULL)
    , m_busCount(0)
    , m_cb0Func(NULL)
    , m_cb0User(NULL)
    , m_cb1Func(NULL)
    , m_cb1User(NULL) {}

// FUNCTION: KTSL2 0x14037b080
MixerPool::~MixerPool() {}

// FUNCTION: KTSL2 0x14037b110
AudioMixer::~AudioMixer() {
    if (m_engine != NULL) {
        Platform_EngineDestroy(m_engine, NULL);
        m_engine = NULL;
    }
}

// FUNCTION: KTSL2 0x14037b3f0
int32_t AudioMixer::Update() {
    for (uint32_t i = 0; i < m_busCount; ++i) {
        IBusNode* bus = m_buses[i];
        if (bus != NULL) {
            bus->PreUpdate();
        }
    }
    Platform_EngineUpdate(m_engine);
    for (uint32_t i = 0; i < m_busCount; ++i) {
        IBusNode* bus = m_buses[i];
        if (bus != NULL) {
            bus->PostUpdate(0);
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037b490
int32_t CreateMixerPool(MixerConfig* cfg, void* workBuf, MixerPool** outPool) {
    if (outPool == NULL) {
        return -1;
    }
    uintptr_t aligned = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    MixerPool* pool = new ((void*)aligned) MixerPool(workBuf);
    int32_t err = pool->Initialize(cfg, (char*)workBuf + 0xb0);
    if (err != 0) {
        pool->~MixerPool();
        return err;
    }
    *outPool = pool;
    return 0;
}

// FUNCTION: KTSL2 0x14037b540
int32_t CreateAudioMixer(MixerConfig* cfg, void* workBuf, AudioMixer** outMixer) {
    if (outMixer == NULL) {
        return -1;
    }
    uintptr_t aligned = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    void* subBuf = (char*)workBuf + 0xe0;
    AudioMixer* mixer = new ((void*)aligned) AudioMixer(workBuf);
    int32_t err = mixer->Initialize(cfg, subBuf);
    if (err != 0) {
        mixer->~AudioMixer();
        return err;
    }
    *outMixer = mixer;
    return 0;
}

// FUNCTION: KTSL2 0x14037b5f0
int32_t CreateGlobalMixerPool(MixerConfig* cfg, void* workBuf, uint32_t workBufSize, MixerPool** outPool) {
    if (outPool == NULL) {
        return -1;
    }
    int32_t reqSize = Bank_GetMixerPoolMemorySize(cfg);
    if (reqSize < 0) {
        return reqSize;
    }
    if (workBuf == NULL || workBufSize < (uint32_t)reqSize) {
        return -7;
    }
    ScopedLock lock(g_GlobalMixerPoolLock);
    if (g_GlobalMixerPoolList.m_count >= 1) {
        return -10;
    }
    MixerPool* pool;
    int32_t err = CreateMixerPool(cfg, workBuf, &pool);
    if (err != 0) {
        return err;
    }
    g_GlobalMixerPoolList.PushBack(pool);
    *outPool = pool;
    return 0;
}

// FUNCTION: KTSL2 0x14037b750
int32_t MixerPool::AcquireMixer(AudioMixer** outMixer) {
    if (outMixer == NULL) {
        return -1;
    }
    ScopedLock lock(m_lock);
    AudioMixer* mixer = m_freeList.PopFront();
    if (mixer == NULL) {
        return -11;
    }
    m_activeList.PushBack(mixer);
    *outMixer = mixer;
    return 0;
}

// FUNCTION: KTSL2 0x14037b850
int32_t AudioMixer::CreateSourceVoice(
    void** outVoice,
    const void* waveFormat,
    uint32_t flags,
    float maxFreqRatio,
    void* callback,
    uint32_t sendCount,
    const int8_t* busIndices,
    const uint8_t* busChannels) {
    XAudioEngine* eng;
    if (this == NULL || (eng = m_engine) == NULL) {
        return (int32_t)E_INVALIDARG;
    }
    XAUDIO2_SEND_DESCRIPTOR sends[4];
    uint32_t actualSends = 0;
    for (uint32_t i = 0; i < sendCount; ++i) {
        IBusNode* bus = NULL;
        if (GetBus((uint32_t)(int32_t)busIndices[i], &bus) == 0) {
            if (bus->GetChannelCount() == busChannels[i]) {
                if (actualSends >= 4) {
                    return (int32_t)E_INVALIDARG;
                }
                sends[actualSends].Flags = 0;
                sends[actualSends].pOutputVoice = (IXAudio2Voice*)bus->m_xaudioVoice;
                ++actualSends;
            }
        }
    }
    XAUDIO2_VOICE_SENDS sendList;
    sendList.SendCount = actualSends;
    sendList.pSends = sends;
    uint32_t devInv = eng->m_deviceInvalid;
    if (devInv != 0) {
        return (int32_t)XAUDIO2_E_DEVICE_INVALIDATED;
    }
    IXAudio2* xa = (IXAudio2*)eng->m_xaudio2;
    if (xa != NULL) {
        xa->AddRef();
    }
    return ((IXAudio2*)eng->m_xaudio2)->CreateSourceVoice(
        (IXAudio2SourceVoice**)outVoice,
        (const WAVEFORMATEX*)waveFormat,
        flags,
        maxFreqRatio,
        (IXAudio2VoiceCallback*)callback,
        &sendList,
        NULL);
}

// FUNCTION: KTSL2 0x14037ba70
int32_t DestroyMixerPoolDirect(MixerPool* pool, void** outBuf) {
    void* buf = pool->m_workBuf;
    int32_t err = pool->Finalize();
    if (err != 0) {
        return err;
    }
    pool->~MixerPool();
    if (outBuf != NULL) {
        *outBuf = buf;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037bad0
int32_t DestroyAudioMixerDirect(AudioMixer* mixer, void** outBuf) {
    void* buf = mixer->m_workBuf;
    int32_t err = mixer->Finalize();
    if (err != 0) {
        return err;
    }
    mixer->~AudioMixer();
    if (outBuf != NULL) {
        *outBuf = buf;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037bb30
int32_t DestroyGlobalMixerPool(MixerPool* pool, void** outBuf) {
    if (pool == NULL) {
        return -1;
    }
    ScopedLock lock(g_GlobalMixerPoolLock);
    g_GlobalMixerPoolList.Remove(pool);
    void* buf = pool->m_workBuf;
    int32_t err = pool->Finalize();
    if (err != 0) {
        return err;
    }
    pool->~MixerPool();
    if (outBuf != NULL) {
        *outBuf = buf;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037bc90
int32_t MixerPool::ReleaseMixer(AudioMixer* mixer) {
    if (mixer == NULL) {
        return -1;
    }
    ScopedLock lock(m_lock);
    if (!m_activeList.Contains(mixer)) {
        return -1;
    }
    // the original calls the MixerPool instance (0x140382110; the node layout is the same)
    reinterpret_cast<IntrusiveList<MixerPool>*>(&m_activeList)->Remove(reinterpret_cast<MixerPool*>(mixer));
    m_freeList.PushBack(mixer);
    return 0;
}

// FUNCTION: KTSL2 0x14037bd80
void AudioMixer_DestroyVoice(AudioMixer* mixer, void* voice) {
    if (mixer != NULL && mixer->m_engine != NULL && voice != NULL) {
        typedef void (*DestroyFn)(void*);
        void** vtbl = *(void***)voice;
        ((DestroyFn)vtbl[0x90 / 8])(voice);
    }
}

// FUNCTION: KTSL2 0x14037bdb0
int32_t MixerPool::Finalize() {
    ScopedLock lock(m_lock);
    for (AudioMixer* cur = m_activeList.m_head; cur != NULL; cur = cur->m_next) {
        ScopedLock mixerLock(cur->m_lock);
        if (cur->m_listA.m_count > 0) {
            return -2;
        }
    }
    while (m_freeList.m_count > 0) {
        m_freeList.PopFront();
    }
    for (uint32_t i = 0; i < m_mixerCount; ++i) {
        AudioMixer* mixer = m_mixers[i];
        if (mixer->Finalize() == 0) {
            mixer->~AudioMixer();
        }
    }
    m_activeList.ClearRaw();
    m_freeList.ClearRaw();
    m_mixers = NULL;
    m_mixerCount = 0;
    return 0;
}

// FUNCTION: KTSL2 0x14037bf60
int32_t AudioMixer::Finalize() {
    ScopedLock lock(m_lock);
    for (uint32_t i = 0; i < m_busCount; ++i) {
        IBusNode* bus = m_buses[i];
        if (bus != NULL) {
            bus->StopAndDisconnect();
        }
    }
    for (uint32_t i = 0; i < m_busCount; ++i) {
        IBusNode* bus = m_buses[i];
        if (bus != NULL) {
            bus->Destroy(NULL);
            m_buses[i] = NULL;
        }
    }
    m_buses = NULL;
    m_busCount = 0;
    if (m_engine != NULL) {
        Platform_EngineDestroy(m_engine, NULL);
        m_engine = NULL;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037c090
int32_t FinalizeGlobalAudio() {
    ScopedLock lock(g_GlobalMixerPoolLock);
    if (g_GlobalMixerPoolList.m_count > 0) {
        return -2;
    }
    return Platform_FinalizeAudio();
}

// FUNCTION: KTSL2 0x14037c110
int32_t AudioMixer::GetBus(uint32_t index, IBusNode** outBus) {
    ScopedLock lock(m_lock);
    if (index >= m_busCount) {
        return -1;
    }
    if (outBus != NULL) {
        *outBus = m_buses[index];
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037c1a0
uint32_t AudioMixer::GetBusCount() {
    ScopedLock lock(m_lock);
    return m_busCount;
}

namespace {
struct BusDepthHelper {
    MixerConfig* m_cfg;     // +0x00
    uint32_t m_depths[16];  // +0x08

    explicit BusDepthHelper(MixerConfig* cfg) : m_cfg(cfg) {
        memset(m_depths, 0, sizeof(m_depths));
    }

    uint32_t ComputeDepth(uint32_t busIdx);
};
} // namespace

// FUNCTION: KTSL2 0x14037c1f0
uint32_t BusDepthHelper::ComputeDepth(uint32_t busIdx) {
    uint32_t& slot = m_depths[busIdx];
    uint32_t depth = slot;
    if (depth != 0) {
        return depth;
    }
    BusConfig* bus = &m_cfg->buses[busIdx];
    uint32_t maxChild = 0;
    for (uint32_t i = 0; i < bus->inputCount; ++i) {
        int32_t src = bus->inputs[i];
        if (src >= 0) {
            uint32_t d = ComputeDepth((uint32_t)src);
            if (maxChild < d) {
                maxChild = d;
            }
        }
    }
    depth = maxChild + 1;
    slot = depth;
    return depth;
}

// FUNCTION: KTSL2 0x14037c290
void* GetGlobalAudioInfo() {
    return &g_GlobalAudioInfo;
}

// FUNCTION: KTSL2 0x14037c2a0
int32_t AudioSync_ReturnZeroA() {
    return 0;
}

// FUNCTION: KTSL2 0x14037c2b0
int32_t AudioSync_ReturnZero(void*) {
    return 0;
}

// FUNCTION: KTSL2 0x14037c2c0
int32_t AudioMixer::GetProperty(MixerParamHeader* param) {
    if (param == NULL) {
        return -1;
    }
    int32_t err = 0;
    MixerParamHeader* cur = param;
    MixerParamHeader* next;
    do {
        uint32_t cat = cur->id & 0xf000;
        if (cat != 0x1000 && cat != 0x2000) {
            if (err != 0) {
                err = -20;
            }
        } else if (cur->id != 0x1000) {
            if (err != 0) {
                err = -21;
            }
        } else if (cur->size < sizeof(MixerRateParam)) {
            if (err != 0) {
                err = -1;
            }
        } else {
            ScopedLock lock(m_lock);
            MixerRateParam* rp = (MixerRateParam*)cur;
            XAudioEngine* eng = m_engine;
            rp->sampleRate = eng->m_sampleRate;
            rp->samplesPer10ms = eng->m_sampleRate / 100;
        }
        next = cur->next;
        cur = next;
    } while (next != NULL);
    return err;
}

// FUNCTION: KTSL2 0x14037c3e0
int32_t AudioMixer::GetCallback(MixerParamHeader* param) {
    if (param == NULL) {
        return -1;
    }
    int32_t err = 0;
    MixerParamHeader* cur = param;
    MixerParamHeader* next;
    do {
        uint32_t cat = cur->id & 0xf000;
        if (cat != 0x1000 && cat != 0x2000) {
            if (err != 0) {
                err = -18;
            }
        } else {
            switch (cur->id) {
            case 0x1000:
                if (cur->size < sizeof(MixerCallbackParam)) {
                    if (err != 0) {
                        err = -1;
                    }
                } else {
                    ScopedLock lock(m_lock);
                    MixerCallbackParam* cp = (MixerCallbackParam*)cur;
                    cp->func = m_cb0Func;
                    cp->userData = m_cb0User;
                }
                break;
            case 0x1001:
                if (cur->size < sizeof(MixerCallbackParam)) {
                    if (err != 0) {
                        err = -1;
                    }
                } else {
                    ScopedLock lock(m_lock);
                    MixerCallbackParam* cp = (MixerCallbackParam*)cur;
                    cp->func = m_cb1Func;
                    cp->userData = m_cb1User;
                }
                break;
            default:
                if (err != 0) {
                    err = -19;
                }
                break;
            }
        }
        next = cur->next;
        cur = next;
    } while (next != NULL);
    return err;
}

// FUNCTION: KTSL2 0x14037c550
float AudioMixer::GetSampleRateFloat() const {
    if (this == NULL || m_engine == NULL) {
        return 48000.0f;
    }
    return (float)m_engine->m_sampleRate;
}

// FUNCTION: KTSL2 0x14037c580
XAudioEngine* AudioMixer::GetEngine() const {
    if (this == NULL) {
        return NULL;
    }
    return m_engine;
}

// FUNCTION: KTSL2 0x14037c590
XAudioEngine* AudioMixer::GetEngineSafe() const {
    if (this == NULL) {
        return NULL;
    }
    return m_engine;
}

// FUNCTION: KTSL2 0x14037c5a0
int32_t MixerPool::Initialize(MixerConfig* cfg, void* workBuf) {
    int32_t mixerSize = Bank_GetAudioMixerMemorySize(cfg);
    if (mixerSize < 0) {
        return -4;
    }
    ScopedLock lock(m_lock);
    uintptr_t arrAddr = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    m_mixers = (AudioMixer**)arrAddr;
    for (uint32_t i = 0; i < cfg->mixerCount; ++i) {
        m_mixers[i] = NULL;
    }
    uint8_t* basePtr = (uint8_t*)workBuf + cfg->mixerCount * sizeof(AudioMixer*);
    m_mixerCount = 0;
    uint32_t i = 0;
    if (cfg->mixerCount > 0) {
        uint32_t offset = 0;
        do {
            int32_t err = CreateAudioMixer(cfg, basePtr + 8 + offset, &m_mixers[i]);
            if (err != 0) {
                while (i != 0) {
                    --i;
                    AudioMixer* mixer = m_mixers[i];
                    if (mixer->Finalize() == 0) {
                        mixer->~AudioMixer();
                    }
                }
                m_activeList.ClearRaw();
                m_freeList.ClearRaw();
                m_mixerCount = 0;
                return err;
            }
            m_freeList.PushBack(m_mixers[i]);
            ++m_mixerCount;
            ++i;
            offset += (uint32_t)mixerSize;
        } while (i < cfg->mixerCount);
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037c850
int32_t AudioMixer::Initialize(MixerConfig* cfg, void* workBuf) {
    for (uint32_t i = 0; i < cfg->busCount; ++i) {
        if (cfg->buses[i].type > 7) {
            return -1;
        }
    }
    int32_t valErr = Platform_ValidateMixerConfig(cfg);
    if (valErr != 0) {
        return valErr;
    }

    ScopedLock lock(m_lock);
    uintptr_t arrAddr = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    m_buses = (IBusNode**)arrAddr;
    m_busCount = cfg->busCount;
    memset(m_buses, 0, (size_t)m_busCount * sizeof(IBusNode*));

    uint8_t* basePtr = (uint8_t*)workBuf + 8;
    uint8_t* ptr = basePtr + (size_t)m_busCount * sizeof(IBusNode*);
    int32_t err = Platform_GetEngineMemorySize(cfg);
    if (err < 0) {
        Finalize();
        return err;
    }
    uint32_t engSize = (uint32_t)err;

    {
        EngineCallbacks cbs;
        cbs.cb0 = &AudioMixer::Callback0Thunk;
        cbs.cb0User = this;
        cbs.cb1 = &AudioMixer::Callback1Thunk;
        cbs.cb1User = this;
        XAudioEngine* eng = NULL;
        err = Platform_CreateEngine(cfg, ptr, engSize, &cbs, &eng);
        if (err < 0) {
            Finalize();
            return err;
        }
        if (eng->m_masterVoice != NULL) {
            ((IXAudio2Voice*)eng->m_masterVoice)->SetVolume(1.0f, 0);
        }
        m_engine = eng;
    }
    ptr += engSize;

    BusDepthHelper depthHelper(cfg);

#define INIT_BUS0_CASE(varName, subVal, f0, f1, f2, f3, arg38, arg40)           \
    BusMemDesc0 varName(cfg->channelCount, cfg->sampleRate, (f0), (f1), (f2), (f3)); \
    err = Platform_GetBus0MemorySize(&varName);                                 \
    if (err < 0) { Finalize(); return err; }                                    \
    {                                                                           \
        uint32_t busSz = (uint32_t)err;                                         \
        for (uint32_t i = 0; i < cfg->busCount; ++i) {                          \
            BusConfig* bcfg = &cfg->buses[i];                                   \
            if (bcfg->type == 0 && bcfg->subType == (subVal)) {                 \
                uint32_t d = depthHelper.ComputeDepth(i);                       \
                varName.reserved08 = (0x100u - d) << 8;                         \
                err = Platform_CreateBus0(bcfg, ptr, &varName, this, i, (arg38), (arg40), &m_buses[i]); \
                if (err != 0) { Finalize(); return err; }                       \
                ptr += busSz;                                                   \
            }                                                                   \
        }                                                                       \
    }

    INIT_BUS0_CASE(d0_7, 7, false, true,  true,  false, cfg->field38, cfg->field40)
    INIT_BUS0_CASE(d0_6, 6, false, false, true,  false, cfg->field38, cfg->field40)
    INIT_BUS0_CASE(d0_5, 5, true,  true,  false, true,  NULL, NULL)
    INIT_BUS0_CASE(d0_4, 4, false, true,  false, true,  NULL, NULL)
    INIT_BUS0_CASE(d0_3, 3, true,  true,  false, false, NULL, NULL)
    INIT_BUS0_CASE(d0_2, 2, true,  false, false, false, NULL, NULL)
    INIT_BUS0_CASE(d0_1, 1, false, true,  false, false, NULL, NULL)
#undef INIT_BUS0_CASE

    // Type 0, subType 0 (with validation)
    BusMemDesc0 d0_0(cfg->channelCount, cfg->sampleRate, false, false, false, false);
    err = Platform_GetBus0MemorySize(&d0_0);
    if (err < 0) { Finalize(); return err; }
    {
        uint32_t busSz = (uint32_t)err;
        for (uint32_t i = 0; i < cfg->busCount; ++i) {
            BusConfig* bcfg = &cfg->buses[i];
            if (bcfg->type == 0) {
                switch (bcfg->subType) {
                case 0: {
                    uint32_t d = depthHelper.ComputeDepth(i);
                    d0_0.reserved08 = (0x100u - d) << 8;
                    int32_t ret = Platform_CreateBus0(bcfg, ptr, &d0_0, this, i, NULL, NULL, &m_buses[i]);
                    if (ret != 0) { Finalize(); return ret; }
                    ptr += busSz;
                    break;
                }
                case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                    break;
                default:
                    Finalize();
                    return -1;
                }
            }
        }
    }

    // Type 1
    BusMemDescSimple d1(cfg->channelCount, cfg->sampleRate);
    err = Platform_GetBus1MemorySize(&d1);
    if (err < 0) { Finalize(); return err; }
    {
        uint32_t busSz = (uint32_t)err;
        for (uint32_t i = 0; i < cfg->busCount; ++i) {
            BusConfig* bcfg = &cfg->buses[i];
            if (bcfg->type == 1) {
                uint32_t d = depthHelper.ComputeDepth(i);
                d1.reserved08 = (0x100u - d) << 8;
                err = Platform_CreateBus1(bcfg, ptr, &d1, this, &m_buses[i]);
                if (err != 0) { Finalize(); return err; }
                ptr += busSz;
            }
        }
    }

#define INIT_BUS25_CASE(varName, typeVal, subVal, modeVal, fA, fB, getSizeFn, createFn) \
    BusMemDesc2 varName(cfg->channelCount, cfg->sampleRate, (modeVal), (fA), (fB)); \
    err = getSizeFn(&varName);                                                  \
    if (err < 0) { Finalize(); return err; }                                    \
    {                                                                           \
        uint32_t busSz = (uint32_t)err;                                         \
        for (uint32_t i = 0; i < cfg->busCount; ++i) {                          \
            BusConfig* bcfg = &cfg->buses[i];                                   \
            if (bcfg->type == (typeVal) && bcfg->subType == (subVal)) {         \
                uint32_t d = depthHelper.ComputeDepth(i);                       \
                varName.reserved08 = (0x100u - d) << 8;                         \
                err = createFn(bcfg, ptr, &varName, this, &m_buses[i]);         \
                if (err != 0) { Finalize(); return err; }                       \
                ptr += busSz;                                                   \
            }                                                                   \
        }                                                                       \
    }

    // Type 2: subTypes 3, 2, 7, 6, 5, 4, 11, 10, 9, 8, 1, 0
    INIT_BUS25_CASE(d2_3,  2,  3, 0, true,  true,  Platform_GetBus2MemorySize, Platform_CreateBus2)
    INIT_BUS25_CASE(d2_2,  2,  2, 0, true,  false, Platform_GetBus2MemorySize, Platform_CreateBus2)
    INIT_BUS25_CASE(d2_7,  2,  7, 2, true,  true,  Platform_GetBus2MemorySize, Platform_CreateBus2)
    INIT_BUS25_CASE(d2_6,  2,  6, 2, true,  false, Platform_GetBus2MemorySize, Platform_CreateBus2)
    INIT_BUS25_CASE(d2_5,  2,  5, 2, false, true,  Platform_GetBus2MemorySize, Platform_CreateBus2)
    INIT_BUS25_CASE(d2_4,  2,  4, 2, false, false, Platform_GetBus2MemorySize, Platform_CreateBus2)
    INIT_BUS25_CASE(d2_11, 2, 11, 1, true,  true,  Platform_GetBus2MemorySize, Platform_CreateBus2)
    INIT_BUS25_CASE(d2_10, 2, 10, 1, true,  false, Platform_GetBus2MemorySize, Platform_CreateBus2)
    INIT_BUS25_CASE(d2_9,  2,  9, 1, false, true,  Platform_GetBus2MemorySize, Platform_CreateBus2)
    INIT_BUS25_CASE(d2_8,  2,  8, 1, false, false, Platform_GetBus2MemorySize, Platform_CreateBus2)
    INIT_BUS25_CASE(d2_1,  2,  1, 0, false, true,  Platform_GetBus2MemorySize, Platform_CreateBus2)

    BusMemDesc2 d2_0(cfg->channelCount, cfg->sampleRate, 0, false, false);
    err = Platform_GetBus2MemorySize(&d2_0);
    if (err < 0) { Finalize(); return err; }
    {
        uint32_t busSz = (uint32_t)err;
        for (uint32_t i = 0; i < cfg->busCount; ++i) {
            BusConfig* bcfg = &cfg->buses[i];
            if (bcfg->type == 2) {
                switch (bcfg->subType) {
                case 0: {
                    uint32_t d = depthHelper.ComputeDepth(i);
                    d2_0.reserved08 = (0x100u - d) << 8;
                    int32_t ret = Platform_CreateBus2(bcfg, ptr, &d2_0, this, &m_buses[i]);
                    if (ret != 0) { Finalize(); return ret; }
                    ptr += busSz;
                    break;
                }
                case 1: case 2: case 3: case 4: case 5:
                case 6: case 7: case 8: case 9: case 10: case 11:
                    break;
                default:
                    Finalize();
                    return -1;
                }
            }
        }
    }

    // Type 3
    BusMemDescSimple d3(cfg->channelCount, cfg->sampleRate);
    err = Platform_GetBus3MemorySize(&d3);
    if (err < 0) { Finalize(); return err; }
    {
        uint32_t busSz = (uint32_t)err;
        for (uint32_t i = 0; i < cfg->busCount; ++i) {
            BusConfig* bcfg = &cfg->buses[i];
            if (bcfg->type == 3) {
                uint32_t d = depthHelper.ComputeDepth(i);
                d3.reserved08 = (0x100u - d) << 8;
                err = Platform_CreateBus3(bcfg, ptr, &d3, this, &m_buses[i]);
                if (err != 0) { Finalize(); return err; }
                ptr += busSz;
            }
        }
    }

    // Type 4
    BusMemDescSimple d4(1, cfg->sampleRate);
    err = Platform_GetBus4MemorySize(&d4);
    if (err < 0) { Finalize(); return err; }
    {
        uint32_t busSz = (uint32_t)err;
        for (uint32_t i = 0; i < cfg->busCount; ++i) {
            BusConfig* bcfg = &cfg->buses[i];
            if (bcfg->type == 4) {
                uint32_t d = depthHelper.ComputeDepth(i);
                d4.reserved08 = (0x100u - d) << 8;
                err = Platform_CreateBus4(bcfg, ptr, &d4, this, &m_buses[i]);
                if (err != 0) { Finalize(); return err; }
                ptr += busSz;
            }
        }
    }

    // Type 5: subTypes 3, 2, 7, 6, 5, 4, 11, 10, 9, 8, 1, 0
    INIT_BUS25_CASE(d5_3,  5,  3, 0, true,  true,  Platform_GetBus5MemorySize, Platform_CreateBus5)
    INIT_BUS25_CASE(d5_2,  5,  2, 0, true,  false, Platform_GetBus5MemorySize, Platform_CreateBus5)
    INIT_BUS25_CASE(d5_7,  5,  7, 2, true,  true,  Platform_GetBus5MemorySize, Platform_CreateBus5)
    INIT_BUS25_CASE(d5_6,  5,  6, 2, true,  false, Platform_GetBus5MemorySize, Platform_CreateBus5)
    INIT_BUS25_CASE(d5_5,  5,  5, 2, false, true,  Platform_GetBus5MemorySize, Platform_CreateBus5)
    INIT_BUS25_CASE(d5_4,  5,  4, 2, false, false, Platform_GetBus5MemorySize, Platform_CreateBus5)
    INIT_BUS25_CASE(d5_11, 5, 11, 1, true,  true,  Platform_GetBus5MemorySize, Platform_CreateBus5)
    INIT_BUS25_CASE(d5_10, 5, 10, 1, true,  false, Platform_GetBus5MemorySize, Platform_CreateBus5)
    INIT_BUS25_CASE(d5_9,  5,  9, 1, false, true,  Platform_GetBus5MemorySize, Platform_CreateBus5)
    INIT_BUS25_CASE(d5_8,  5,  8, 1, false, false, Platform_GetBus5MemorySize, Platform_CreateBus5)
    INIT_BUS25_CASE(d5_1,  5,  1, 0, false, true,  Platform_GetBus5MemorySize, Platform_CreateBus5)
#undef INIT_BUS25_CASE

    BusMemDesc2 d5_0(cfg->channelCount, cfg->sampleRate, 0, false, false);
    err = Platform_GetBus5MemorySize(&d5_0);
    if (err < 0) { Finalize(); return err; }
    {
        uint32_t busSz = (uint32_t)err;
        for (uint32_t i = 0; i < cfg->busCount; ++i) {
            BusConfig* bcfg = &cfg->buses[i];
            if (bcfg->type == 5) {
                switch (bcfg->subType) {
                case 0: {
                    uint32_t d = depthHelper.ComputeDepth(i);
                    d5_0.reserved08 = (0x100u - d) << 8;
                    int32_t ret = Platform_CreateBus5(bcfg, ptr, &d5_0, this, &m_buses[i]);
                    if (ret != 0) { Finalize(); return ret; }
                    ptr += busSz;
                    break;
                }
                case 1: case 2: case 3: case 4: case 5:
                case 6: case 7: case 8: case 9: case 10: case 11:
                    break;
                default:
                    Finalize();
                    return -1;
                }
            }
        }
    }

    // Type 6: subTypes 3, 2, 1, 0
#define INIT_BUS6_CASE(varName, subVal, modeVal, fA)                            \
    BusMemDesc6 varName(cfg->channelCount, cfg->sampleRate, (modeVal), (fA));   \
    err = Platform_GetBus6MemorySize(&varName);                                 \
    if (err < 0) { Finalize(); return err; }                                    \
    {                                                                           \
        uint32_t busSz = (uint32_t)err;                                         \
        for (uint32_t i = 0; i < cfg->busCount; ++i) {                          \
            BusConfig* bcfg = &cfg->buses[i];                                   \
            if (bcfg->type == 6 && bcfg->subType == (subVal)) {                 \
                uint32_t d = depthHelper.ComputeDepth(i);                       \
                varName.reserved08 = (0x100u - d) << 8;                         \
                err = Platform_CreateBus6(bcfg, ptr, &varName, this, &m_buses[i]); \
                if (err != 0) { Finalize(); return err; }                       \
                ptr += busSz;                                                   \
            }                                                                   \
        }                                                                       \
    }

    INIT_BUS6_CASE(d6_3, 3, 1, true)
    INIT_BUS6_CASE(d6_2, 2, 1, false)
    INIT_BUS6_CASE(d6_1, 1, 0, true)
#undef INIT_BUS6_CASE

    BusMemDesc6 d6_0(cfg->channelCount, cfg->sampleRate, 0, false);
    err = Platform_GetBus6MemorySize(&d6_0);
    if (err < 0) { Finalize(); return err; }
    {
        uint32_t busSz = (uint32_t)err;
        for (uint32_t i = 0; i < cfg->busCount; ++i) {
            BusConfig* bcfg = &cfg->buses[i];
            if (bcfg->type == 6) {
                switch (bcfg->subType) {
                case 0: {
                    uint32_t d = depthHelper.ComputeDepth(i);
                    d6_0.reserved08 = (0x100u - d) << 8;
                    int32_t ret = Platform_CreateBus6(bcfg, ptr, &d6_0, this, &m_buses[i]);
                    if (ret != 0) { Finalize(); return ret; }
                    ptr += busSz;
                    break;
                }
                case 1: case 2: case 3:
                    break;
                default:
                    Finalize();
                    return -1;
                }
            }
        }
    }

    // Type 7: subTypes 1, 0
    bool flag17 = ((cfg->flags >> 17) & 1) != 0;
    BusMemDesc7 d7_1(cfg->channelCount, cfg->sampleRate, true, flag17);
    err = Platform_GetBus7MemorySize(&d7_1);
    if (err < 0) { Finalize(); return err; }
    {
        uint32_t busSz = (uint32_t)err;
        for (uint32_t i = 0; i < cfg->busCount; ++i) {
            BusConfig* bcfg = &cfg->buses[i];
            if (bcfg->type == 7 && bcfg->subType == 1) {
                uint32_t d = depthHelper.ComputeDepth(i);
                d7_1.reserved08 = (0x100u - d) << 8;
                err = Platform_CreateBus7(bcfg, ptr, &d7_1, this, &m_buses[i]);
                if (err != 0) { Finalize(); return err; }
                ptr += busSz;
            }
        }
    }

    BusMemDesc7 d7_0(cfg->channelCount, cfg->sampleRate, false, flag17);
    err = Platform_GetBus7MemorySize(&d7_0);
    if (err < 0) { Finalize(); return err; }
    {
        uint32_t busSz = (uint32_t)err;
        for (uint32_t i = 0; i < cfg->busCount; ++i) {
            BusConfig* bcfg = &cfg->buses[i];
            if (bcfg->type == 7) {
                if (bcfg->subType != 1) {
                    if (bcfg->subType != 0) {
                        Finalize();
                        return -1;
                    }
                    uint32_t d = depthHelper.ComputeDepth(i);
                    d7_0.reserved08 = (0x100u - d) << 8;
                    err = Platform_CreateBus7(bcfg, ptr, &d7_0, this, &m_buses[i]);
                    if (err != 0) { Finalize(); return err; }
                    ptr += busSz;
                }
            }
        }
    }

    for (uint32_t i = 0; i < cfg->busCount; ++i) {
        IBusNode* bus = m_buses[i];
        if (bus != NULL) {
            IBusNode* targets[4];
            BusConfig* bcfg = &cfg->buses[i];
            uint32_t targetCount = 0;
            for (uint32_t j = 0; j < bcfg->inputCount; ++j) {
                int32_t idx = bcfg->inputs[j];
                if (idx >= 0) {
                    IBusNode* target = m_buses[idx];
                    if (target != NULL) {
                        targets[targetCount++] = target;
                    }
                }
            }
            if (targetCount != 0) {
                bus->ConnectOutputs(targetCount, targets);
            }
        }
    }

    return 0;
}

// FUNCTION: KTSL2 0x140380580
int32_t InitializeGlobalAudio() {
    ScopedLock lock(g_GlobalMixerPoolLock);
    if (g_GlobalMixerPoolList.m_count > 0) {
        return -16;
    }
    return Platform_InitializeAudio();
}

// FUNCTION: KTSL2 0x140380600
void AudioMixer::SetMute(bool mute) {
    float vol = mute ? 0.0f : 1.0f;
    IXAudio2Voice* master = (IXAudio2Voice*)m_engine->m_masterVoice;
    if (master != NULL) {
        master->SetVolume(vol, 0);
    }
}

// FUNCTION: KTSL2 0x140380640
int32_t GetMixerPoolMemorySizeInner(const MixerConfig* cfg) {
    if (cfg->mixerCount == 0 || cfg->mixerCount > 1) {
        return -1;
    }
    uint32_t arrSize = cfg->mixerCount * sizeof(AudioMixer*);
    int32_t mixerSize = Bank_GetAudioMixerMemorySize(cfg);
    if (mixerSize < 0) {
        return mixerSize;
    }
    return (int32_t)(arrSize + 0xb8 + cfg->mixerCount * (uint32_t)mixerSize);
}

static __forceinline uint32_t CountBusSubType(const MixerConfig* cfg, uint32_t type, uint32_t subType) {
    uint32_t count = 0;
    for (uint32_t i = 0; i < cfg->busCount; ++i) {
        if (cfg->buses[i].type == type && cfg->buses[i].subType == subType) {
            ++count;
        }
    }
    return count;
}

static __forceinline uint32_t CountBusType(const MixerConfig* cfg, uint32_t type) {
    uint32_t count = 0;
    for (uint32_t i = 0; i < cfg->busCount; ++i) {
        if (cfg->buses[i].type == type) {
            ++count;
        }
    }
    return count;
}

static __forceinline int32_t CountBus0Sub0(const MixerConfig* cfg, uint32_t* outCnt) {
    uint32_t cnt = 0;
    for (uint32_t i = 0; i < cfg->busCount; ++i) {
        if (cfg->buses[i].type == 0) {
            switch (cfg->buses[i].subType) {
            case 0:
                ++cnt;
                break;
            case 1: case 2: case 3: case 4: case 5: case 6: case 7:
                break;
            default:
                return -1;
            }
        }
    }
    *outCnt = cnt;
    return 0;
}

static __forceinline int32_t CountBus25Sub0(const MixerConfig* cfg, uint32_t type, uint32_t* outCnt) {
    uint32_t cnt = 0;
    for (uint32_t i = 0; i < cfg->busCount; ++i) {
        if (cfg->buses[i].type == type) {
            switch (cfg->buses[i].subType) {
            case 0:
                ++cnt;
                break;
            case 1: case 2: case 3: case 4: case 5:
            case 6: case 7: case 8: case 9: case 10: case 11:
                break;
            default:
                return -1;
            }
        }
    }
    *outCnt = cnt;
    return 0;
}

static __forceinline int32_t CountBus6Sub0(const MixerConfig* cfg, uint32_t* outCnt) {
    uint32_t cnt = 0;
    for (uint32_t i = 0; i < cfg->busCount; ++i) {
        if (cfg->buses[i].type == 6) {
            switch (cfg->buses[i].subType) {
            case 0:
                ++cnt;
                break;
            case 1: case 2: case 3:
                break;
            default:
                return -1;
            }
        }
    }
    *outCnt = cnt;
    return 0;
}

static __forceinline int32_t CountBus7Sub0(const MixerConfig* cfg, uint32_t* outCnt) {
    uint32_t cnt = 0;
    for (uint32_t i = 0; i < cfg->busCount; ++i) {
        const BusConfig* b = &cfg->buses[i];
        if (b->type == 7 && b->subType != 1) {
            if (b->subType != 0) {
                return -1;
            }
            ++cnt;
        }
    }
    *outCnt = cnt;
    return 0;
}

// FUNCTION: KTSL2 0x1403806a0
int32_t Bank_GetAudioMixerMemorySize(const MixerConfig* cfg) {
    if (cfg->channelCount == 0 || cfg->channelCount > 8) {
        return -1;
    }
    if (cfg->busCount > 16) {
        return -1;
    }
    if (cfg->sampleRate != 48000) {
        return -1;
    }
    uint32_t total = cfg->busCount * sizeof(IBusNode*) + 0xe8;
    int32_t engSize = Platform_GetEngineMemorySize(cfg);
    if (engSize < 0) {
        return engSize;
    }
    total += engSize;

    for (uint32_t i = 0; i < cfg->busCount; ++i) {
        if (cfg->buses[i].type > 7) {
            return -1;
        }
    }
    int32_t err = Platform_ValidateMixerConfig(cfg);
    if (err != 0) {
        return err;
    }

    // Type 0: subTypes 7, 6, 5, 4, 3, 2, 1, 0
    {
        uint32_t cnt = CountBusSubType(cfg, 0, 7);
        if (cnt != 0) {
            BusMemDesc0 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.flag0 = 0;
            d.flag1 = 1;
            d.flag2 = 1;
            d.flag3 = 0;
            int32_t sz = Platform_GetBus0MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 0, 6);
        if (cnt != 0) {
            BusMemDesc0 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.flag0 = 0;
            d.flag1 = 0;
            d.flag2 = 1;
            d.flag3 = 0;
            int32_t sz = Platform_GetBus0MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 0, 5);
        if (cnt != 0) {
            BusMemDesc0 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.flag0 = 1;
            d.flag1 = 1;
            d.flag2 = 0;
            d.flag3 = 1;
            int32_t sz = Platform_GetBus0MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 0, 4);
        if (cnt != 0) {
            BusMemDesc0 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.flag0 = 0;
            d.flag1 = 1;
            d.flag2 = 0;
            d.flag3 = 1;
            int32_t sz = Platform_GetBus0MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 0, 3);
        if (cnt != 0) {
            BusMemDesc0 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.flag0 = 1;
            d.flag1 = 1;
            d.flag2 = 0;
            d.flag3 = 0;
            int32_t sz = Platform_GetBus0MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 0, 2);
        if (cnt != 0) {
            BusMemDesc0 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.flag0 = 1;
            d.flag1 = 0;
            d.flag2 = 0;
            d.flag3 = 0;
            int32_t sz = Platform_GetBus0MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 0, 1);
        if (cnt != 0) {
            BusMemDesc0 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.flag0 = 0;
            d.flag1 = 1;
            d.flag2 = 0;
            d.flag3 = 0;
            int32_t sz = Platform_GetBus0MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = 0;
        if (CountBus0Sub0(cfg, &cnt) != 0) {
            return -1;
        }
        if (cnt != 0) {
            BusMemDesc0 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.flag0 = 0;
            d.flag1 = 0;
            d.flag2 = 0;
            d.flag3 = 0;
            int32_t sz = Platform_GetBus0MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }

    // Type 1
    {
        uint32_t cnt = CountBusType(cfg, 1);
        if (cnt != 0) {
            BusMemDescSimple d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            int32_t sz = Platform_GetBus1MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }

    // Type 2: subTypes 3, 2, 7, 6, 5, 4, 11, 10, 9, 8, 1, 0
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 3);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 0;
            d.flagA = 1;
            d.flagB = 1;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 2);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 0;
            d.flagA = 1;
            d.flagB = 0;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 7);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 2;
            d.flagA = 1;
            d.flagB = 1;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 6);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 2;
            d.flagA = 1;
            d.flagB = 0;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 5);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 2;
            d.flagA = 0;
            d.flagB = 1;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 4);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 2;
            d.flagA = 0;
            d.flagB = 0;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 11);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 1;
            d.flagA = 1;
            d.flagB = 1;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 10);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 1;
            d.flagA = 1;
            d.flagB = 0;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 9);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 1;
            d.flagA = 0;
            d.flagB = 1;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 8);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 1;
            d.flagA = 0;
            d.flagB = 0;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 2, 1);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 0;
            d.flagA = 0;
            d.flagB = 1;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }
    {
        uint32_t cnt = 0;
        if (CountBus25Sub0(cfg, 2, &cnt) != 0) {
            return -1;
        }
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 0;
            d.flagA = 0;
            d.flagB = 0;
            int32_t sz = Platform_GetBus2MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }

    // Type 3
    {
        uint32_t cnt = CountBusType(cfg, 3);
        if (cnt != 0) {
            BusMemDescSimple d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            int32_t sz = Platform_GetBus3MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }

    // Type 4
    {
        uint32_t cnt = CountBusType(cfg, 4);
        if (cnt != 0) {
            BusMemDescSimple d;
            d.channelCount = 1;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            int32_t sz = Platform_GetBus4MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }

    // Type 5: subTypes 3, 2, 7, 6, 5, 4, 11, 10, 9, 8, 1, 0
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 3);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 0;
            d.flagA = 1;
            d.flagB = 1;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 2);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 0;
            d.flagA = 1;
            d.flagB = 0;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 7);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 2;
            d.flagA = 1;
            d.flagB = 1;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 6);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 2;
            d.flagA = 1;
            d.flagB = 0;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 5);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 2;
            d.flagA = 0;
            d.flagB = 1;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 4);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 2;
            d.flagA = 0;
            d.flagB = 0;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 11);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 1;
            d.flagA = 1;
            d.flagB = 1;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 10);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 1;
            d.flagA = 1;
            d.flagB = 0;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 9);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 1;
            d.flagA = 0;
            d.flagB = 1;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 8);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 1;
            d.flagA = 0;
            d.flagB = 0;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 5, 1);
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 0;
            d.flagA = 0;
            d.flagB = 1;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = 0;
        if (CountBus25Sub0(cfg, 5, &cnt) != 0) {
            return -1;
        }
        if (cnt != 0) {
            BusMemDesc2 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 0;
            d.flagA = 0;
            d.flagB = 0;
            int32_t sz = Platform_GetBus5MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }

    // Type 6: subTypes 3, 2, 1, 0
    {
        uint32_t cnt = CountBusSubType(cfg, 6, 3);
        if (cnt != 0) {
            BusMemDesc6 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 1;
            d.flagA = 1;
            int32_t sz = Platform_GetBus6MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 6, 2);
        if (cnt != 0) {
            BusMemDesc6 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 1;
            d.flagA = 0;
            int32_t sz = Platform_GetBus6MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = CountBusSubType(cfg, 6, 1);
        if (cnt != 0) {
            BusMemDesc6 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 0;
            d.flagA = 1;
            int32_t sz = Platform_GetBus6MemorySize(&d);
            if (sz < 0) return sz;
            cnt *= sz;
            total += cnt;
        }
    }
    {
        uint32_t cnt = 0;
        if (CountBus6Sub0(cfg, &cnt) != 0) {
            return -1;
        }
        if (cnt != 0) {
            BusMemDesc6 d;
            d.channelCount = cfg->channelCount;
            d.sampleRate = cfg->sampleRate;
            d.reserved08 = 0;
            d.mode = 0;
            d.flagA = 0;
            int32_t sz = Platform_GetBus6MemorySize(&d);
            if (sz < 0) return sz;
            total += cnt * sz;
        }
    }

    // Type 7: subTypes 1, 0
    {
        bool flag17 = ((cfg->flags >> 17) & 1) != 0;
        {
            uint32_t cnt = CountBusSubType(cfg, 7, 1);
            if (cnt != 0) {
                BusMemDesc7 d;
                d.channelCount = cfg->channelCount;
                d.sampleRate = cfg->sampleRate;
                d.reserved08 = 0;
                d.flagA = 1;
                d.flagB = flag17;
                int32_t sz = Platform_GetBus7MemorySize(&d);
                if (sz < 0) return sz;
                total += cnt * sz;
            }
        }
        {
            uint32_t cnt = 0;
            if (CountBus7Sub0(cfg, &cnt) != 0) {
                return -1;
            }
            if (cnt != 0) {
                BusMemDesc7 d;
                d.channelCount = cfg->channelCount;
                d.sampleRate = cfg->sampleRate;
                d.reserved08 = 0;
                d.flagA = 0;
                d.flagB = flag17;
                int32_t sz = Platform_GetBus7MemorySize(&d);
                if (sz < 0) return sz;
                total += cnt * sz;
            }
        }
    }

    return (int32_t)total;
}

// FUNCTION: KTSL2 0x140382090
int32_t Bank_GetMixerPoolMemorySize(const MixerConfig* cfg) {
    if (cfg->structSize != 0x48) {
        return -1;
    }
    return GetMixerPoolMemorySizeInner(cfg);
}

// FUNCTION: KTSL2 0x140382110
template <>
bool IntrusiveList<MixerPool>::Remove(MixerPool* item) {
    if (!item) return false;
    --m_count;
    if (m_head == item) {
        m_head = item->m_next;
        if (m_tail == item) {
            m_tail = NULL;
        } else {
            m_head->m_prev = NULL;
        }
    } else if (m_tail == item) {
        m_tail = item->m_prev;
        m_tail->m_next = NULL;
    } else {
        item->m_prev->m_next = item->m_next;
        item->m_next->m_prev = item->m_prev;
    }
    item->m_next = NULL;
    item->m_prev = NULL;
    return true;
}

// FUNCTION: KTSL2 0x1403821b0
int32_t AudioMixer::SetCallback(MixerParamHeader* param) {
    if (param == NULL) {
        return -1;
    }
    int32_t err = 0;
    MixerParamHeader* cur = param;
    MixerParamHeader* next;
    do {
        uint32_t cat = cur->id & 0xf000;
        if (cat != 0x1000 && cat != 0x2000) {
            if (err != 0) {
                err = -18;
            }
        } else {
            switch (cur->id) {
            case 0x1000:
                if (cur->size < sizeof(MixerCallbackParam)) {
                    if (err != 0) {
                        err = -1;
                    }
                } else {
                    ScopedLock lock(m_lock);
                    MixerCallbackParam* cp = (MixerCallbackParam*)cur;
                    m_cb0Func = cp->func;
                    m_cb0User = cp->userData;
                }
                break;
            case 0x1001:
                if (cur->size < sizeof(MixerCallbackParam)) {
                    if (err != 0) {
                        err = -1;
                    }
                } else {
                    ScopedLock lock(m_lock);
                    MixerCallbackParam* cp = (MixerCallbackParam*)cur;
                    m_cb1Func = cp->func;
                    m_cb1User = cp->userData;
                }
                break;
            default:
                if (err != 0) {
                    err = -19;
                }
                break;
            }
        }
        next = cur->next;
        cur = next;
    } while (next != NULL);
    return err;
}

// FUNCTION: KTSL2 0x140382320
int32_t AudioMixer::Start() {
    ScopedLock lock(m_lock);
    if (m_flag60 != 0) {
        m_engine->StartEngine();
        m_flag60 = 0;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140382390
int32_t XAudioEngine::StartEngine() {
    m_lock.Lock();
    int32_t hr;
    if (m_xaudio2 != NULL) {
        if (m_restartFlag != 0) {
            ((IXAudio2*)m_xaudio2)->StartEngine();
        }
        hr = ((IXAudio2*)m_xaudio2)->StartEngine();
    } else {
        hr = (int32_t)CO_E_NOTINITIALIZED;
    }
    m_lock.Unlock();
    return hr;
}

inline void XAudioEngine::StopEngine() {
    m_lock.Lock();
    if (m_xaudio2 != NULL) {
        ((IXAudio2*)m_xaudio2)->StopEngine();
    }
    m_lock.Unlock();
}

// FUNCTION: KTSL2 0x140382410
int32_t AudioMixer::Stop() {
    ScopedLock lock(m_lock);
    if (m_flag60 == 0) {
        m_engine->StopEngine();
        m_flag60 = 1;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403824d0
void AudioMixer::Callback1Thunk(AudioMixer* mixer) {
    typedef void (*CallbackFn)(AudioMixer*, int32_t, void*);
    if (mixer->m_cb1Func != NULL) {
        ((CallbackFn)mixer->m_cb1Func)(mixer, 0, mixer->m_cb1User);
    }
}

// FUNCTION: KTSL2 0x1403824f0
void AudioMixer::Callback0Thunk(AudioMixer* mixer) {
    typedef void (*CallbackFn)(AudioMixer*, void*);
    if (mixer->m_cb0Func != NULL) {
        ((CallbackFn)mixer->m_cb0Func)(mixer, mixer->m_cb0User);
    }
}

// ============================================================================
// ThreadWrapper (0x140382510..0x1403825c5)
// ============================================================================

// FUNCTION: KTSL2 0x140382510
__declspec(noinline) ThreadWrapper::ThreadWrapper(uint32_t stackSize) {
    // Original inlined a Ktsl2Thread member ctor (hThread/func/arg = NULL) before
    // m_stackSize; going through a local pointer reproduces that store order.
    Ktsl2Thread* thread = &m_thread;
    thread->m_hThread = NULL;
    thread->m_func = NULL;
    thread->m_arg = NULL;
    m_stackSize = stackSize;
    thread->Init();
}

// FUNCTION: KTSL2 0x140382540
ThreadWrapper::~ThreadWrapper() {
    unsigned int exitCode;
    m_thread.Join(&exitCode);
}

// FUNCTION: KTSL2 0x140382570
int32_t ThreadWrapper::Create(unsigned int (*func)(void*), void* arg, uint32_t flags, int32_t priority, const wchar_t* name) {
    return m_thread.Create(func, arg, flags, priority, m_stackSize, name);
}

// FUNCTION: KTSL2 0x1403825a0
bool ThreadWrapper::IsValid() const {
    return m_thread.IsValid();
}

// FUNCTION: KTSL2 0x1403825b0
int32_t ThreadWrapper::Join(uint32_t* outExitCode) {
    return m_thread.Join(outExitCode);
}

// FUNCTION: KTSL2 0x1403825c0
int32_t ThreadWrapper::Resume() {
    return m_thread.Resume();
}

// ============================================================================
// BlowfishContext (0x1403825d0..0x140382f64)
// ============================================================================

// GLOBAL: KTSL2 0x1405c8cf0
static const uint32_t kBlowfishInitP[18] = {
    0x243F6A88u, 0x85A308D3u, 0x13198A2Eu, 0x03707344u, 0xA4093822u, 0x299F31D0u,
    0x082EFA98u, 0xEC4E6C89u, 0x452821E6u, 0x38D01377u, 0xBE5466CFu, 0x34E90C6Cu,
    0xC0AC29B7u, 0xC97C50DDu, 0x3F84D5B5u, 0xB5470917u, 0x9216D5D9u, 0x8979FB1Bu,
};

// GLOBAL: KTSL2 0x1405c8d40
static const uint32_t kBlowfishInitS[1024] = {
    0xD1310BA6u, 0x98DFB5ACu, 0x2FFD72DBu, 0xD01ADFB7u, 0xB8E1AFEDu, 0x6A267E96u, 0xBA7C9045u, 0xF12C7F99u,
    0x24A19947u, 0xB3916CF7u, 0x0801F2E2u, 0x858EFC16u, 0x636920D8u, 0x71574E69u, 0xA458FEA3u, 0xF4933D7Eu,
    0x0D95748Fu, 0x728EB658u, 0x718BCD58u, 0x82154AEEu, 0x7B54A41Du, 0xC25A59B5u, 0x9C30D539u, 0x2AF26013u,
    0xC5D1B023u, 0x286085F0u, 0xCA417918u, 0xB8DB38EFu, 0x8E79DCB0u, 0x603A180Eu, 0x6C9E0E8Bu, 0xB01E8A3Eu,
    0xD71577C1u, 0xBD314B27u, 0x78AF2FDAu, 0x55605C60u, 0xE65525F3u, 0xAA55AB94u, 0x57489862u, 0x63E81440u,
    0x55CA396Au, 0x2AAB10B6u, 0xB4CC5C34u, 0x1141E8CEu, 0xA15486AFu, 0x7C72E993u, 0xB3EE1411u, 0x636FBC2Au,
    0x2BA9C55Du, 0x741831F6u, 0xCE5C3E16u, 0x9B87931Eu, 0xAFD6BA33u, 0x6C24CF5Cu, 0x7A325381u, 0x28958677u,
    0x3B8F4898u, 0x6B4BB9AFu, 0xC4BFE81Bu, 0x66282193u, 0x61D809CCu, 0xFB21A991u, 0x487CAC60u, 0x5DEC8032u,
    0xEF845D5Du, 0xE98575B1u, 0xDC262302u, 0xEB651B88u, 0x23893E81u, 0xD396ACC5u, 0x0F6D6FF3u, 0x83F44239u,
    0x2E0B4482u, 0xA4842004u, 0x69C8F04Au, 0x9E1F9B5Eu, 0x21C66842u, 0xF6E96C9Au, 0x670C9C61u, 0xABD388F0u,
    0x6A51A0D2u, 0xD8542F68u, 0x960FA728u, 0xAB5133A3u, 0x6EEF0B6Cu, 0x137A3BE4u, 0xBA3BF050u, 0x7EFB2A98u,
    0xA1F1651Du, 0x39AF0176u, 0x66CA593Eu, 0x82430E88u, 0x8CEE8619u, 0x456F9FB4u, 0x7D84A5C3u, 0x3B8B5EBEu,
    0xE06F75D8u, 0x85C12073u, 0x401A449Fu, 0x56C16AA6u, 0x4ED3AA62u, 0x363F7706u, 0x1BFEDF72u, 0x429B023Du,
    0x37D0D724u, 0xD00A1248u, 0xDB0FEAD3u, 0x49F1C09Bu, 0x075372C9u, 0x80991B7Bu, 0x25D479D8u, 0xF6E8DEF7u,
    0xE3FE501Au, 0xB6794C3Bu, 0x976CE0BDu, 0x04C006BAu, 0xC1A94FB6u, 0x409F60C4u, 0x5E5C9EC2u, 0x196A2463u,
    0x68FB6FAFu, 0x3E6C53B5u, 0x1339B2EBu, 0x3B52EC6Fu, 0x6DFC511Fu, 0x9B30952Cu, 0xCC814544u, 0xAF5EBD09u,
    0xBEE3D004u, 0xDE334AFDu, 0x660F2807u, 0x192E4BB3u, 0xC0CBA857u, 0x45C8740Fu, 0xD20B5F39u, 0xB9D3FBDBu,
    0x5579C0BDu, 0x1A60320Au, 0xD6A100C6u, 0x402C7279u, 0x679F25FEu, 0xFB1FA3CCu, 0x8EA5E9F8u, 0xDB3222F8u,
    0x3C7516DFu, 0xFD616B15u, 0x2F501EC8u, 0xAD0552ABu, 0x323DB5FAu, 0xFD238760u, 0x53317B48u, 0x3E00DF82u,
    0x9E5C57BBu, 0xCA6F8CA0u, 0x1A87562Eu, 0xDF1769DBu, 0xD542A8F6u, 0x287EFFC3u, 0xAC6732C6u, 0x8C4F5573u,
    0x695B27B0u, 0xBBCA58C8u, 0xE1FFA35Du, 0xB8F011A0u, 0x10FA3D98u, 0xFD2183B8u, 0x4AFCB56Cu, 0x2DD1D35Bu,
    0x9A53E479u, 0xB6F84565u, 0xD28E49BCu, 0x4BFB9790u, 0xE1DDF2DAu, 0xA4CB7E33u, 0x62FB1341u, 0xCEE4C6E8u,
    0xEF20CADAu, 0x36774C01u, 0xD07E9EFEu, 0x2BF11FB4u, 0x95DBDA4Du, 0xAE909198u, 0xEAAD8E71u, 0x6B93D5A0u,
    0xD08ED1D0u, 0xAFC725E0u, 0x8E3C5B2Fu, 0x8E7594B7u, 0x8FF6E2FBu, 0xF2122B64u, 0x8888B812u, 0x900DF01Cu,
    0x4FAD5EA0u, 0x688FC31Cu, 0xD1CFF191u, 0xB3A8C1ADu, 0x2F2F2218u, 0xBE0E1777u, 0xEA752DFEu, 0x8B021FA1u,
    0xE5A0CC0Fu, 0xB56F74E8u, 0x18ACF3D6u, 0xCE89E299u, 0xB4A84FE0u, 0xFD13E0B7u, 0x7CC43B81u, 0xD2ADA8D9u,
    0x165FA266u, 0x80957705u, 0x93CC7314u, 0x211A1477u, 0xE6AD2065u, 0x77B5FA86u, 0xC75442F5u, 0xFB9D35CFu,
    0xEBCDAF0Cu, 0x7B3E89A0u, 0xD6411BD3u, 0xAE1E7E49u, 0x00250E2Du, 0x2071B35Eu, 0x226800BBu, 0x57B8E0AFu,
    0x2464369Bu, 0xF009B91Eu, 0x5563911Du, 0x59DFA6AAu, 0x78C14389u, 0xD95A537Fu, 0x207D5BA2u, 0x02E5B9C5u,
    0x83260376u, 0x6295CFA9u, 0x11C81968u, 0x4E734A41u, 0xB3472DCAu, 0x7B14A94Au, 0x1B510052u, 0x9A532915u,
    0xD60F573Fu, 0xBC9BC6E4u, 0x2B60A476u, 0x81E67400u, 0x08BA6FB5u, 0x571BE91Fu, 0xF296EC6Bu, 0x2A0DD915u,
    0xB6636521u, 0xE7B9F9B6u, 0xFF34052Eu, 0xC5855664u, 0x53B02D5Du, 0xA99F8FA1u, 0x08BA4799u, 0x6E85076Au,
    0x4B7A70E9u, 0xB5B32944u, 0xDB75092Eu, 0xC4192623u, 0xAD6EA6B0u, 0x49A7DF7Du, 0x9CEE60B8u, 0x8FEDB266u,
    0xECAA8C71u, 0x699A17FFu, 0x5664526Cu, 0xC2B19EE1u, 0x193602A5u, 0x75094C29u, 0xA0591340u, 0xE4183A3Eu,
    0x3F54989Au, 0x5B429D65u, 0x6B8FE4D6u, 0x99F73FD6u, 0xA1D29C07u, 0xEFE830F5u, 0x4D2D38E6u, 0xF0255DC1u,
    0x4CDD2086u, 0x8470EB26u, 0x6382E9C6u, 0x021ECC5Eu, 0x09686B3Fu, 0x3EBAEFC9u, 0x3C971814u, 0x6B6A70A1u,
    0x687F3584u, 0x52A0E286u, 0xB79C5305u, 0xAA500737u, 0x3E07841Cu, 0x7FDEAE5Cu, 0x8E7D44ECu, 0x5716F2B8u,
    0xB03ADA37u, 0xF0500C0Du, 0xF01C1F04u, 0x0200B3FFu, 0xAE0CF51Au, 0x3CB574B2u, 0x25837A58u, 0xDC0921BDu,
    0xD19113F9u, 0x7CA92FF6u, 0x94324773u, 0x22F54701u, 0x3AE5E581u, 0x37C2DADCu, 0xC8B57634u, 0x9AF3DDA7u,
    0xA9446146u, 0x0FD0030Eu, 0xECC8C73Eu, 0xA4751E41u, 0xE238CD99u, 0x3BEA0E2Fu, 0x3280BBA1u, 0x183EB331u,
    0x4E548B38u, 0x4F6DB908u, 0x6F420D03u, 0xF60A04BFu, 0x2CB81290u, 0x24977C79u, 0x5679B072u, 0xBCAF89AFu,
    0xDE9A771Fu, 0xD9930810u, 0xB38BAE12u, 0xDCCF3F2Eu, 0x5512721Fu, 0x2E6B7124u, 0x501ADDE6u, 0x9F84CD87u,
    0x7A584718u, 0x7408DA17u, 0xBC9F9ABCu, 0xE94B7D8Cu, 0xEC7AEC3Au, 0xDB851DFAu, 0x63094366u, 0xC464C3D2u,
    0xEF1C1847u, 0x3215D908u, 0xDD433B37u, 0x24C2BA16u, 0x12A14D43u, 0x2A65C451u, 0x50940002u, 0x133AE4DDu,
    0x71DFF89Eu, 0x10314E55u, 0x81AC77D6u, 0x5F11199Bu, 0x043556F1u, 0xD7A3C76Bu, 0x3C11183Bu, 0x5924A509u,
    0xF28FE6EDu, 0x97F1FBFAu, 0x9EBABF2Cu, 0x1E153C6Eu, 0x86E34570u, 0xEAE96FB1u, 0x860E5E0Au, 0x5A3E2AB3u,
    0x771FE71Cu, 0x4E3D06FAu, 0x2965DCB9u, 0x99E71D0Fu, 0x803E89D6u, 0x5266C825u, 0x2E4CC978u, 0x9C10B36Au,
    0xC6150EBAu, 0x94E2EA78u, 0xA5FC3C53u, 0x1E0A2DF4u, 0xF2F74EA7u, 0x361D2B3Du, 0x1939260Fu, 0x19C27960u,
    0x5223A708u, 0xF71312B6u, 0xEBADFE6Eu, 0xEAC31F66u, 0xE3BC4595u, 0xA67BC883u, 0xB17F37D1u, 0x018CFF28u,
    0xC332DDEFu, 0xBE6C5AA5u, 0x65582185u, 0x68AB9802u, 0xEECEA50Fu, 0xDB2F953Bu, 0x2AEF7DADu, 0x5B6E2F84u,
    0x1521B628u, 0x29076170u, 0xECDD4775u, 0x619F1510u, 0x13CCA830u, 0xEB61BD96u, 0x0334FE1Eu, 0xAA0363CFu,
    0xB5735C90u, 0x4C70A239u, 0xD59E9E0Bu, 0xCBAADE14u, 0xEECC86BCu, 0x60622CA7u, 0x9CAB5CABu, 0xB2F3846Eu,
    0x648B1EAFu, 0x19BDF0CAu, 0xA02369B9u, 0x655ABB50u, 0x40685A32u, 0x3C2AB4B3u, 0x319EE9D5u, 0xC021B8F7u,
    0x9B540B19u, 0x875FA099u, 0x95F7997Eu, 0x623D7DA8u, 0xF837889Au, 0x97E32D77u, 0x11ED935Fu, 0x16681281u,
    0x0E358829u, 0xC7E61FD6u, 0x96DEDFA1u, 0x7858BA99u, 0x57F584A5u, 0x1B227263u, 0x9B83C3FFu, 0x1AC24696u,
    0xCDB30AEBu, 0x532E3054u, 0x8FD948E4u, 0x6DBC3128u, 0x58EBF2EFu, 0x34C6FFEAu, 0xFE28ED61u, 0xEE7C3C73u,
    0x5D4A14D9u, 0xE864B7E3u, 0x42105D14u, 0x203E13E0u, 0x45EEE2B6u, 0xA3AAABEAu, 0xDB6C4F15u, 0xFACB4FD0u,
    0xC742F442u, 0xEF6ABBB5u, 0x654F3B1Du, 0x41CD2105u, 0xD81E799Eu, 0x86854DC7u, 0xE44B476Au, 0x3D816250u,
    0xCF62A1F2u, 0x5B8D2646u, 0xFC8883A0u, 0xC1C7B6A3u, 0x7F1524C3u, 0x69CB7492u, 0x47848A0Bu, 0x5692B285u,
    0x095BBF00u, 0xAD19489Du, 0x1462B174u, 0x23820E00u, 0x58428D2Au, 0x0C55F5EAu, 0x1DADF43Eu, 0x233F7061u,
    0x3372F092u, 0x8D937E41u, 0xD65FECF1u, 0x6C223BDBu, 0x7CDE3759u, 0xCBEE7460u, 0x4085F2A7u, 0xCE77326Eu,
    0xA6078084u, 0x19F8509Eu, 0xE8EFD855u, 0x61D99735u, 0xA969A7AAu, 0xC50C06C2u, 0x5A04ABFCu, 0x800BCADCu,
    0x9E447A2Eu, 0xC3453484u, 0xFDD56705u, 0x0E1E9EC9u, 0xDB73DBD3u, 0x105588CDu, 0x675FDA79u, 0xE3674340u,
    0xC5C43465u, 0x713E38D8u, 0x3D28F89Eu, 0xF16DFF20u, 0x153E21E7u, 0x8FB03D4Au, 0xE6E39F2Bu, 0xDB83ADF7u,
    0xE93D5A68u, 0x948140F7u, 0xF64C261Cu, 0x94692934u, 0x411520F7u, 0x7602D4F7u, 0xBCF46B2Eu, 0xD4A20068u,
    0xD4082471u, 0x3320F46Au, 0x43B7D4B7u, 0x500061AFu, 0x1E39F62Eu, 0x97244546u, 0x14214F74u, 0xBF8B8840u,
    0x4D95FC1Du, 0x96B591AFu, 0x70F4DDD3u, 0x66A02F45u, 0xBFBC09ECu, 0x03BD9785u, 0x7FAC6DD0u, 0x31CB8504u,
    0x96EB27B3u, 0x55FD3941u, 0xDA2547E6u, 0xABCA0A9Au, 0x28507825u, 0x530429F4u, 0x0A2C86DAu, 0xE9B66DFBu,
    0x68DC1462u, 0xD7486900u, 0x680EC0A4u, 0x27A18DEEu, 0x4F3FFEA2u, 0xE887AD8Cu, 0xB58CE006u, 0x7AF4D6B6u,
    0xAACE1E7Cu, 0xD3375FECu, 0xCE78A399u, 0x406B2A42u, 0x20FE9E35u, 0xD9F385B9u, 0xEE39D7ABu, 0x3B124E8Bu,
    0x1DC9FAF7u, 0x4B6D1856u, 0x26A36631u, 0xEAE397B2u, 0x3A6EFA74u, 0xDD5B4332u, 0x6841E7F7u, 0xCA7820FBu,
    0xFB0AF54Eu, 0xD8FEB397u, 0x454056ACu, 0xBA489527u, 0x55533A3Au, 0x20838D87u, 0xFE6BA9B7u, 0xD096954Bu,
    0x55A867BCu, 0xA1159A58u, 0xCCA92963u, 0x99E1DB33u, 0xA62A4A56u, 0x3F3125F9u, 0x5EF47E1Cu, 0x9029317Cu,
    0xFDF8E802u, 0x04272F70u, 0x80BB155Cu, 0x05282CE3u, 0x95C11548u, 0xE4C66D22u, 0x48C1133Fu, 0xC70F86DCu,
    0x07F9C9EEu, 0x41041F0Fu, 0x404779A4u, 0x5D886E17u, 0x325F51EBu, 0xD59BC0D1u, 0xF2BCC18Fu, 0x41113564u,
    0x257B7834u, 0x602A9C60u, 0xDFF8E8A3u, 0x1F636C1Bu, 0x0E12B4C2u, 0x02E1329Eu, 0xAF664FD1u, 0xCAD18115u,
    0x6B2395E0u, 0x333E92E1u, 0x3B240B62u, 0xEEBEB922u, 0x85B2A20Eu, 0xE6BA0D99u, 0xDE720C8Cu, 0x2DA2F728u,
    0xD0127845u, 0x95B794FDu, 0x647D0862u, 0xE7CCF5F0u, 0x5449A36Fu, 0x877D48FAu, 0xC39DFD27u, 0xF33E8D1Eu,
    0x0A476341u, 0x992EFF74u, 0x3A6F6EABu, 0xF4F8FD37u, 0xA812DC60u, 0xA1EBDDF8u, 0x991BE14Cu, 0xDB6E6B0Du,
    0xC67B5510u, 0x6D672C37u, 0x2765D43Bu, 0xDCD0E804u, 0xF1290DC7u, 0xCC00FFA3u, 0xB5390F92u, 0x690FED0Bu,
    0x667B9FFBu, 0xCEDB7D9Cu, 0xA091CF0Bu, 0xD9155EA3u, 0xBB132F88u, 0x515BAD24u, 0x7B9479BFu, 0x763BD6EBu,
    0x37392EB3u, 0xCC115979u, 0x8026E297u, 0xF42E312Du, 0x6842ADA7u, 0xC66A2B3Bu, 0x12754CCCu, 0x782EF11Cu,
    0x6A124237u, 0xB79251E7u, 0x06A1BBE6u, 0x4BFB6350u, 0x1A6B1018u, 0x11CAEDFAu, 0x3D25BDD8u, 0xE2E1C3C9u,
    0x44421659u, 0x0A121386u, 0xD90CEC6Eu, 0xD5ABEA2Au, 0x64AF674Eu, 0xDA86A85Fu, 0xBEBFE988u, 0x64E4C3FEu,
    0x9DBC8057u, 0xF0F7C086u, 0x60787BF8u, 0x6003604Du, 0xD1FD8346u, 0xF6381FB0u, 0x7745AE04u, 0xD736FCCCu,
    0x83426B33u, 0xF01EAB71u, 0xB0804187u, 0x3C005E5Fu, 0x77A057BEu, 0xBDE8AE24u, 0x55464299u, 0xBF582E61u,
    0x4E58F48Fu, 0xF2DDFDA2u, 0xF474EF38u, 0x8789BDC2u, 0x5366F9C3u, 0xC8B38E74u, 0xB475F255u, 0x46FCD9B9u,
    0x7AEB2661u, 0x8B1DDF84u, 0x846A0E79u, 0x915F95E2u, 0x466E598Eu, 0x20B45770u, 0x8CD55591u, 0xC902DE4Cu,
    0xB90BACE1u, 0xBB8205D0u, 0x11A86248u, 0x7574A99Eu, 0xB77F19B6u, 0xE0A9DC09u, 0x662D09A1u, 0xC4324633u,
    0xE85A1F02u, 0x09F0BE8Cu, 0x4A99A025u, 0x1D6EFE10u, 0x1AB93D1Du, 0x0BA5A4DFu, 0xA186F20Fu, 0x2868F169u,
    0xDCB7DA83u, 0x573906FEu, 0xA1E2CE9Bu, 0x4FCD7F52u, 0x50115E01u, 0xA70683FAu, 0xA002B5C4u, 0x0DE6D027u,
    0x9AF88C27u, 0x773F8641u, 0xC3604C06u, 0x61A806B5u, 0xF0177A28u, 0xC0F586E0u, 0x006058AAu, 0x30DC7D62u,
    0x11E69ED7u, 0x2338EA63u, 0x53C2DD94u, 0xC2C21634u, 0xBBCBEE56u, 0x90BCB6DEu, 0xEBFC7DA1u, 0xCE591D76u,
    0x6F05E409u, 0x4B7C0188u, 0x39720A3Du, 0x7C927C24u, 0x86E3725Fu, 0x724D9DB9u, 0x1AC15BB4u, 0xD39EB8FCu,
    0xED545578u, 0x08FCA5B5u, 0xD83D7CD3u, 0x4DAD0FC4u, 0x1E50EF5Eu, 0xB161E6F8u, 0xA28514D9u, 0x6C51133Cu,
    0x6FD5C7E7u, 0x56E14EC4u, 0x362ABFCEu, 0xDDC6C837u, 0xD79A3234u, 0x92638212u, 0x670EFA8Eu, 0x406000E0u,
    0x3A39CE37u, 0xD3FAF5CFu, 0xABC27737u, 0x5AC52D1Bu, 0x5CB0679Eu, 0x4FA33742u, 0xD3822740u, 0x99BC9BBEu,
    0xD5118E9Du, 0xBF0F7315u, 0xD62D1C7Eu, 0xC700C47Bu, 0xB78C1B6Bu, 0x21A19045u, 0xB26EB1BEu, 0x6A366EB4u,
    0x5748AB2Fu, 0xBC946E79u, 0xC6A376D2u, 0x6549C2C8u, 0x530FF8EEu, 0x468DDE7Du, 0xD5730A1Du, 0x4CD04DC6u,
    0x2939BBDBu, 0xA9BA4650u, 0xAC9526E8u, 0xBE5EE304u, 0xA1FAD5F0u, 0x6A2D519Au, 0x63EF8CE2u, 0x9A86EE22u,
    0xC089C2B8u, 0x43242EF6u, 0xA51E03AAu, 0x9CF2D0A4u, 0x83C061BAu, 0x9BE96A4Du, 0x8FE51550u, 0xBA645BD6u,
    0x2826A2F9u, 0xA73A3AE1u, 0x4BA99586u, 0xEF5562E9u, 0xC72FEFD3u, 0xF752F7DAu, 0x3F046F69u, 0x77FA0A59u,
    0x80E4A915u, 0x87B08601u, 0x9B09E6ADu, 0x3B3EE593u, 0xE990FD5Au, 0x9E34D797u, 0x2CF0B7D9u, 0x022B8B51u,
    0x96D5AC3Au, 0x017DA67Du, 0xD1CF3ED6u, 0x7C7D2D28u, 0x1F9F25CFu, 0xADF2B89Bu, 0x5AD6B472u, 0x5A88F54Cu,
    0xE029AC71u, 0xE019A5E6u, 0x47B0ACFDu, 0xED93FA9Bu, 0xE8D3C48Du, 0x283B57CCu, 0xF8D56629u, 0x79132E28u,
    0x785F0191u, 0xED756055u, 0xF7960E44u, 0xE3D35E8Cu, 0x15056DD4u, 0x88F46DBAu, 0x03A16125u, 0x0564F0BDu,
    0xC3EB9E15u, 0x3C9057A2u, 0x97271AECu, 0xA93A072Au, 0x1B3F6D9Bu, 0x1E6321F5u, 0xF59C66FBu, 0x26DCF319u,
    0x7533D928u, 0xB155FDF5u, 0x03563482u, 0x8ABA3CBBu, 0x28517711u, 0xC20AD9F8u, 0xABCC5167u, 0xCCAD925Fu,
    0x4DE81751u, 0x3830DC8Eu, 0x379D5862u, 0x9320F991u, 0xEA7A90C2u, 0xFB3E7BCEu, 0x5121CE64u, 0x774FBE32u,
    0xA8B6E37Eu, 0xC3293D46u, 0x48DE5369u, 0x6413E680u, 0xA2AE0810u, 0xDD6DB224u, 0x69852DFDu, 0x09072166u,
    0xB39A460Au, 0x6445C0DDu, 0x586CDECFu, 0x1C20C8AEu, 0x5BBEF7DDu, 0x1B588D40u, 0xCCD2017Fu, 0x6BB4E3BBu,
    0xDDA26A7Eu, 0x3A59FF45u, 0x3E350A44u, 0xBCB4CDD5u, 0x72EACEA8u, 0xFA6484BBu, 0x8D6612AEu, 0xBF3C6F47u,
    0xD29BE463u, 0x542F5D9Eu, 0xAEC2771Bu, 0xF64E6370u, 0x740E0D8Du, 0xE75B1357u, 0xF8721671u, 0xAF537D5Du,
    0x4040CB08u, 0x4EB4E2CCu, 0x34D2466Au, 0x0115AF84u, 0xE1B00428u, 0x95983A1Du, 0x06B89FB4u, 0xCE6EA048u,
    0x6F3F3B82u, 0x3520AB82u, 0x011A1D4Bu, 0x277227F8u, 0x611560B1u, 0xE7933FDCu, 0xBB3A792Bu, 0x344525BDu,
    0xA08839E1u, 0x51CE794Bu, 0x2F32C9B7u, 0xA01FBAC9u, 0xE01CC87Eu, 0xBCC7D1F6u, 0xCF0111C3u, 0xA1E8AAC7u,
    0x1A908749u, 0xD44FBD9Au, 0xD0DADECBu, 0xD50ADA38u, 0x0339C32Au, 0xC6913667u, 0x8DF9317Cu, 0xE0B12B4Fu,
    0xF79E59B7u, 0x43F5BB3Au, 0xF2D519FFu, 0x27D9459Cu, 0xBF97222Cu, 0x15E6FC2Au, 0x0F91FC71u, 0x9B941525u,
    0xFAE59361u, 0xCEB69CEBu, 0xC2A86459u, 0x12BAA8D1u, 0xB6C1075Eu, 0xE3056A0Cu, 0x10D25065u, 0xCB03A442u,
    0xE0EC6E0Eu, 0x1698DB3Bu, 0x4C98A0BEu, 0x3278E964u, 0x9F1F9532u, 0xE0D392DFu, 0xD3A0342Bu, 0x8971F21Eu,
    0x1B0A7441u, 0x4BA3348Cu, 0xC5BE7120u, 0xC37632D8u, 0xDF359F8Du, 0x9B992F2Eu, 0xE60B6F47u, 0x0FE3F11Du,
    0xE54CDA54u, 0x1EDAD891u, 0xCE6279CFu, 0xCD3E7E6Fu, 0x1618B166u, 0xFD2C1D05u, 0x848FD2C5u, 0xF6FB2299u,
    0xF523F357u, 0xA6327623u, 0x93A83531u, 0x56CCCD02u, 0xACF08162u, 0x5A75EBB5u, 0x6E163697u, 0x88D273CCu,
    0xDE966292u, 0x81B949D0u, 0x4C50901Bu, 0x71C65614u, 0xE6C6C7BDu, 0x327A140Au, 0x45E1D006u, 0xC3F27B9Au,
    0xC9AA53FDu, 0x62A80F00u, 0xBB25BFE2u, 0x35BDD2F6u, 0x71126905u, 0xB2040222u, 0xB6CBCF7Cu, 0xCD769C2Bu,
    0x53113EC0u, 0x1640E3D3u, 0x38ABBD60u, 0x2547ADF0u, 0xBA38209Cu, 0xF746CE76u, 0x77AFA1C5u, 0x20756060u,
    0x85CBFE4Eu, 0x8AE88DD8u, 0x7AAAF9B0u, 0x4CF9AA7Eu, 0x1948C25Cu, 0x02FB8A8Cu, 0x01C36AE4u, 0xD6EBE1F9u,
    0x90D4F869u, 0xA65CDEA0u, 0x3F09252Du, 0xC208E69Fu, 0xB74E6132u, 0xCE77E25Bu, 0x578FDFE3u, 0x3AC372E6u,
};

namespace {
union BlowfishWord {
    uint32_t u32;
    uint8_t b[4];
};

union BlowfishBlock {
    uint64_t u64;
    struct {
        uint32_t lo;
        uint32_t hi;
    };
};
} // namespace

// FUNCTION: KTSL2 0x140382e80
static void Blowfish_EncryptRaw(const uint32_t* P, const uint32_t* S, const uint32_t* in, uint32_t* out) {
    uint32_t L = in[0] ^ P[0];
    uint32_t R = in[1];
    for (uint32_t i = 0; i < 16; i += 2) {
        uint32_t fL = ((S[(uint8_t)(L >> 24)] + S[256 + (uint8_t)(L >> 16)]) ^ S[512 + (uint8_t)(L >> 8)]) + S[768 + (uint8_t)L];
        R ^= P[i + 1] ^ fL;
        uint32_t fR = ((S[(uint8_t)(R >> 24)] + S[256 + (uint8_t)(R >> 16)]) ^ S[512 + (uint8_t)(R >> 8)]) + S[768 + (uint8_t)R];
        L ^= P[i + 2] ^ fR;
    }
    out[0] = R ^ P[17];
    out[1] = L;
}

// FUNCTION: KTSL2 0x1403825d0
void BlowfishContext::DecryptBlock(uint8_t* in, uint8_t* out) const {
    BlowfishWord L, R;
    L.b[0] = in[3];
    L.b[1] = in[2];
    L.b[2] = in[1];
    L.b[3] = in[0];
    R.b[0] = in[7];
    R.b[1] = in[6];
    R.b[2] = in[5];
    R.b[3] = in[4];
    L.u32 ^= P[17];
    for (uint32_t i = 0; i < 8; ++i) {
        uint32_t fL = ((S[L.b[3]] + S[256 + L.b[2]]) ^ S[512 + L.b[1]]) + S[768 + L.b[0]];
        R.u32 ^= fL ^ P[16 - i * 2];
        uint32_t fR = ((S[R.b[3]] + S[256 + R.b[2]]) ^ S[512 + R.b[1]]) + S[768 + R.b[0]];
        L.u32 ^= fR ^ P[15 - i * 2];
    }
    R.u32 ^= P[0];
    out[0] = R.b[3];
    out[1] = R.b[2];
    out[2] = R.b[1];
    out[3] = R.b[0];
    out[4] = L.b[3];
    out[5] = L.b[2];
    out[6] = L.b[1];
    out[7] = L.b[0];
}

// FUNCTION: KTSL2 0x1403827a0
void BlowfishContext::DecryptCBC(const uint8_t* in, uint8_t* out, uint32_t size, uint8_t* iv) const {
    BlowfishBlock curIv;
    curIv.u64 = *(const uint64_t*)iv;
    BlowfishBlock inBlk;
    BlowfishBlock outBlk;
    while (size >= 8) {
        inBlk.u64 = *(const uint64_t*)in;
        DecryptBlock((uint8_t*)&inBlk, (uint8_t*)&outBlk);
        outBlk.lo ^= curIv.lo;
        outBlk.hi ^= curIv.hi;
        *(uint64_t*)out = outBlk.u64;
        curIv.u64 = inBlk.u64;
        in += 8;
        out += 8;
        size -= 8;
    }
    if (size != 0) {
        memcpy(&inBlk, in, size);
        for (uint32_t i = size; i < 8; ++i) {
            ((uint8_t*)&inBlk)[i] = 0;
        }
        DecryptBlock((uint8_t*)&inBlk, (uint8_t*)&outBlk);
        outBlk.lo ^= curIv.lo;
        outBlk.hi ^= curIv.hi;
        memcpy(out, &outBlk, size);
        *(uint64_t*)iv = inBlk.u64;
    } else {
        *(uint64_t*)iv = curIv.u64;
    }
}

// FUNCTION: KTSL2 0x140382910
void BlowfishContext::EncryptBlock(uint8_t* in, uint8_t* out) const {
    BlowfishWord L, R;
    L.b[0] = in[3];
    L.b[1] = in[2];
    L.b[2] = in[1];
    L.b[3] = in[0];
    R.b[0] = in[7];
    R.b[1] = in[6];
    R.b[2] = in[5];
    R.b[3] = in[4];
    L.u32 ^= P[0];
    const uint32_t* s = S;
    for (uint32_t i = 0; i < 16; i += 2) {
        uint32_t fL = ((s[L.b[3]] + s[256 + L.b[2]]) ^ s[512 + L.b[1]]) + s[768 + L.b[0]];
        R.u32 ^= fL ^ P[i + 1];
        uint32_t fR = ((s[R.b[3]] + s[256 + R.b[2]]) ^ s[512 + R.b[1]]) + s[768 + R.b[0]];
        L.u32 ^= fR ^ P[i + 2];
    }
    R.u32 ^= P[17];
    out[0] = R.b[3];
    out[1] = R.b[2];
    out[2] = R.b[1];
    out[3] = R.b[0];
    out[4] = L.b[3];
    out[5] = L.b[2];
    out[6] = L.b[1];
    out[7] = L.b[0];
}

// FUNCTION: KTSL2 0x140382ae0
void BlowfishContext::EncryptCBC(const uint8_t* in, uint8_t* out, uint32_t size, uint8_t* iv) const {
    BlowfishBlock curIv;
    curIv.u64 = *(const uint64_t*)iv;
    BlowfishBlock inBlk;
    while (size >= 8) {
        memcpy(&inBlk, in, 8);
        for (uint32_t k = 0; k < 2; ++k) {
            ((uint32_t*)&curIv)[k] ^= ((const uint32_t*)&inBlk)[k];
        }
        EncryptBlock((uint8_t*)&curIv, (uint8_t*)&curIv);
        *(uint64_t*)out = curIv.u64;
        in += 8;
        out += 8;
        size -= 8;
    }
    if (size != 0) {
        memcpy(&inBlk, in, size);
        for (uint32_t i = size; i < 8; ++i) {
            ((uint8_t*)&inBlk)[i] = 0;
        }
        curIv.lo ^= inBlk.lo;
        curIv.hi ^= inBlk.hi;
        EncryptBlock((uint8_t*)&curIv, (uint8_t*)&curIv);
        *(uint64_t*)out = curIv.u64;
    }
    *(uint64_t*)iv = curIv.u64;
}

// FUNCTION: KTSL2 0x140382c10
int32_t BlowfishContext::SetKey(const uint8_t* key, uint32_t keyLen) {
    if (this == NULL || key == NULL || keyLen < 4 || keyLen > 56) {
        return -1;
    }
    memcpy(P, kBlowfishInitP, sizeof(P));
    memcpy(S, kBlowfishInitS, sizeof(S));
    uint32_t keyPos = 0;
    for (uint32_t i = 0; i < 18; ++i) {
        uint32_t data = 0;
        for (int j = 0; j < 4; ++j) {
            data = (data << 8) | key[keyPos % keyLen];
            ++keyPos;
        }
        P[i] ^= data;
    }
    uint32_t zero[2] = { 0, 0 };
    Blowfish_EncryptRaw(P, S, zero, &P[0]);
    for (uint32_t i = 0; i < 16; i += 2) {
        Blowfish_EncryptRaw(P, S, &P[i], &P[i + 2]);
    }
    Blowfish_EncryptRaw(P, S, &P[16], &S[0]);
    for (uint32_t i = 0; i < 1022; i += 2) {
        Blowfish_EncryptRaw(P, S, &S[i], &S[i + 2]);
    }
    return 0;
}

// ============================================================================
// MemorySoundBank (0x140382fa0..0x1403835df)
// ============================================================================

// FUNCTION: KTSL2 0x140382fa0
MemorySoundBank::MemorySoundBank(void* a2, void* a3, void* dataBuf, uint32_t dataSize)
    : m_field50(a2)
    , m_field58(a3)
    , m_dataBuf(dataBuf)
    , m_dataSize(dataSize)
    , m_field70(0)
    , m_field78(0)
    , m_flags(0)
    , m_field80(0)
    , m_field88(NULL) {
    m_streamHandle.m_reader.m_buf = dataBuf;
    m_streamHandle.m_reader.m_size = dataSize;
    m_streamHandle.m_refCount = 1;
    memset(m_dataBuf, 0, 4);
}

// FUNCTION: KTSL2 0x1403830d0
MemorySoundBank::~MemorySoundBank() {
}

// FUNCTION: KTSL2 0x1403832c0
LONG MemoryBankStreamHandle::AddRef() {
    return _InterlockedIncrement(&m_refCount);
}

// FUNCTION: KTSL2 0x1403832d0
int32_t MemoryBankReader::Unsupported20() {
    return -26;
}

// FUNCTION: KTSL2 0x1403832e0
int32_t MemoryBankReader::Unsupported28() {
    return -26;
}

// FUNCTION: KTSL2 0x1403832f0
uint32_t MemorySoundBank::GetDataSize() {
    return m_dataSize;
}

// FUNCTION: KTSL2 0x140383300
MemoryBankReader* MemoryBankStreamHandle::GetReader(int32_t* outErr) {
    if (outErr != NULL) {
        *outErr = 0;
    }
    return &m_reader;
}

// FUNCTION: KTSL2 0x140383320
uint32_t MemoryBankReader::GetSize() {
    return m_size;
}

// FUNCTION: KTSL2 0x140383330
int32_t MemoryBankReader::GetType() {
    return 2;
}

// FUNCTION: KTSL2 0x140383340
int32_t MemorySoundBank::GetHeaderInfo(KtsrHeaderInfo* outInfo) {
    ScopedLock lock(m_lock);
    if ((m_flags & 1) == 0) {
        return -4;
    }
    if ((m_flags & 4) != 0) {
        return -2;
    }
    const uint8_t* p = (const uint8_t*)m_dataBuf;
    if (p[0] != 'K' || p[1] != 'T' || p[2] != 'S' || p[3] != 'R') {
        return -52;
    }
    if (*(const uint16_t*)(p + 8) != 1) {
        return -54;
    }
    outInfo->field00 = *(const uint32_t*)(p + 4);
    outInfo->field04 = *(const uint16_t*)(p + 8);
    outInfo->field06 = *(const uint16_t*)(p + 10);
    outInfo->field08 = *(const uint32_t*)(p + 12);
    outInfo->field0c = *(const uint32_t*)(p + 24);
    outInfo->field10 = *(const uint32_t*)(p + 28);
    outInfo->field18 = *(const uint64_t*)(p + 16);
    return 0;
}

// FUNCTION: KTSL2 0x140383440
int32_t MemorySoundBank::LockData(void** outPtr, uint32_t* outSize) {
    if (outPtr == NULL || outSize == NULL) {
        return -1;
    }
    ScopedLock lock(m_lock);
    if ((m_flags & 1) == 0) {
        return -4;
    }
    if ((m_flags & 6) != 0) {
        return -2;
    }
    *outPtr = m_dataBuf;
    *outSize = m_dataSize;
    m_flags |= 4;
    return 0;
}

// FUNCTION: KTSL2 0x140383500
int32_t MemoryBankReader::Read(uint64_t offset, void* dst, uint64_t size, uint64_t* outRead) {
    if (offset >= m_size) {
        return -1;
    }
    if (offset + size > m_size) {
        size = m_size - offset;
    }
    memmove(dst, (const uint8_t*)m_buf + offset, size);
    if (outRead != NULL) {
        *outRead = size;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140383570
LONG MemoryBankStreamHandle::Release() {
    return _InterlockedDecrement(&m_refCount);
}

// FUNCTION: KTSL2 0x140383580
int32_t MemoryBankReader::Unsupported10() {
    return -26;
}

// FUNCTION: KTSL2 0x140383590
int32_t MemorySoundBank::UnlockData() {
    ScopedLock lock(m_lock);
    if ((m_flags & 4) == 0) {
        return -50;
    }
    m_flags &= ~4u;
    return 0;
}

// ============================================================================
// MemoryVoicePool / MemoryVoice / XAudio2SourceVoice (0x140383600..0x14038831b)
// ============================================================================

// GLOBAL: KTSL2 0x14068b928
static CriticalSectionLock g_MemoryVoicePoolLock;

#pragma pack(push, 1)
struct AdpcmCoefPair {
    int16_t iCoef1;
    int16_t iCoef2;
};

struct AdpcmWaveFormat7 {
    WAVEFORMATEX wfx;
    uint16_t wSamplesPerBlock;
    uint16_t wNumCoef;
    AdpcmCoefPair aCoef[7];
};
#pragma pack(pop)
static_assert(sizeof(AdpcmWaveFormat7) == 50, "AdpcmWaveFormat7 size");

// GLOBAL: KTSL2 0x14068b968
static AdpcmCoefPair g_AdpcmCoefs[7] = {
    { 256, 0 },
    { 512, -256 },
    { 0, 0 },
    { 192, 64 },
    { 240, 0 },
    { 460, -208 },
    { 392, -232 },
};

// GLOBAL: KTSL2 0x1405ca268
static const WAVEFORMATEX kPreallocWfxPcm = {
    1, 1, 48000, 96000, 2, 16, 0
};

// GLOBAL: KTSL2 0x1405ca280
static const WAVEFORMATEX kPreallocWfxFloat = {
    3, 1, 48000, 192000, 4, 32, 0
};

// GLOBAL: KTSL2 0x1405ca298
static const AdpcmWaveFormat7 kPreallocWfxAdpcm = {
    { 2, 1, 48000, 33000, 22, 4, 32 },
    32,
    7,
    {
        { 256, 0 },
        { 512, -256 },
        { 0, 0 },
        { 192, 64 },
        { 240, 0 },
        { 460, -208 },
        { 392, -232 },
    }
};

namespace {
struct EffectDescHolder {
    IUnknown* pEffect;
    BOOL InitialState;
    UINT32 OutputChannels;

    // FUNCTION: KTSL2 0x1403837d0
    EffectDescHolder() : pEffect(NULL) {}

    // FUNCTION: KTSL2 0x1403839c0
    ~EffectDescHolder() {
        if (pEffect != NULL) {
            pEffect->Release();
        }
    }
};
static_assert(sizeof(EffectDescHolder) == sizeof(XAUDIO2_EFFECT_DESCRIPTOR), "EffectDescHolder size");
} // namespace

// FUNCTION: KTSL2 0x140383600
MemoryVoicePool::MemoryVoicePool(void* workBuf, AudioMixer* mixer)
    : m_workBuf(workBuf)
    , m_mixer(mixer)
    , m_voices(NULL)
    , m_voiceCount(0) {}

// FUNCTION: KTSL2 0x1403836f0
MemoryVoice::MemoryVoice(void* workBuf, XAudioEngine* engine, uint32_t maxChannels)
    : m_workBuf(workBuf)
    , m_sourceVoice(engine)
    , m_cmdFlags(0)
    , m_stateFlags(0)
    , m_maxChannels(maxChannels)
    , m_volume(0.0f)
    , m_pitch(1.0f)
    , m_fadeInSec(0.0f)
    , m_fadeOutSec(0.0f)
    , m_stopFadeOverride(-1.0f)
    , m_autoFadeIn(false)
    , m_mutePending(false)
    , m_sendCount(0)
    , m_sends(NULL)
    , m_sendDescs(NULL)
    , m_filterCount(0)
    , m_filters(NULL) {
    m_wave.format = 0;
}

// FUNCTION: KTSL2 0x140383810
XAudio2VoiceBase::~XAudio2VoiceBase() {
    if (m_voice != NULL) {
        m_voice->DestroyVoice();
        m_voice = NULL;
    }
}

// FUNCTION: KTSL2 0x140383860
MemoryVoicePool::~MemoryVoicePool() {
    m_prev = NULL;
    m_next = NULL;
}

// FUNCTION: KTSL2 0x140383900
XAudio2SourceVoice::~XAudio2SourceVoice() {
    ReleaseVoice();
    DestroyCachedVoice();
}

// FUNCTION: KTSL2 0x140383d20
template <>
bool IntrusiveList<MemoryVoicePool>::PushBack(MemoryVoicePool* item) {
    if (!item) return false;
    if (item->m_prev != NULL || item->m_next != NULL) return false;
    if (m_tail != NULL) {
        item->m_prev = m_tail;
        m_tail->m_next = item;
    } else {
        m_head = item;
    }
    m_tail = item;
    ++m_count;
    return true;
}

// FUNCTION: KTSL2 0x140383d80
int32_t MemoryVoicePool::ApplyCommands() {
    ScopedLock lock(m_lock);
    for (MemoryVoice* cur = m_activeList.m_head; cur != NULL; cur = cur->m_next) {
        if (cur->m_cmdFlags != 0) {
            cur->Apply(m_mixer);
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x140383e20
int32_t MemoryVoice::Apply(AudioMixer* mixer) {
    float sampleRate = mixer->GetSampleRateFloat();
    if ((m_stateFlags & 0x40) != 0) {
        return 0;
    }
    if ((m_cmdFlags & 1) != 0) {
        bool startPaused = ((m_cmdFlags >> 6) & 1) != 0;
        m_cmdFlags = 0;

        uint32_t validSends = 0;
        for (uint32_t i = 0; i < m_sendCount; ++i) {
            IBusNode* bus = NULL;
            if (m_sends[i].busId != -1) {
                if (mixer->GetBus((uint32_t)m_sends[i].busId, &bus) == 0) {
                    if ((int32_t)bus->GetChannelCount() == m_sends[i].busChannels) {
                        m_sendDescs[validSends].Flags = 0;
                        m_sendDescs[validSends].pOutputVoice = (IXAudio2Voice*)bus->m_xaudioVoice;
                        ++validSends;
                    }
                }
            }
        }
        if (validSends == 0) {
            m_stateFlags = 2;
            return -5;
        }

        AdpcmWaveFormat7 wfx;
        memset(&wfx, 0, sizeof(wfx));
        wfx.wfx.nChannels = (uint16_t)m_wave.channels;
        wfx.wfx.nSamplesPerSec = m_wave.sampleRate;
        switch (m_wave.format) {
        case 1:
        case 3:
            wfx.wfx.wFormatTag = 1;
            wfx.wfx.nBlockAlign = (uint16_t)(wfx.wfx.nChannels * 2);
            wfx.wfx.nAvgBytesPerSec = wfx.wfx.nBlockAlign * wfx.wfx.nSamplesPerSec;
            wfx.wfx.wBitsPerSample = 16;
            wfx.wfx.cbSize = 0;
            break;
        case 4:
            wfx.wfx.wFormatTag = 3;
            wfx.wfx.nBlockAlign = (uint16_t)(wfx.wfx.nChannels * 4);
            wfx.wfx.nAvgBytesPerSec = wfx.wfx.nBlockAlign * wfx.wfx.nSamplesPerSec;
            wfx.wfx.wBitsPerSample = 32;
            wfx.wfx.cbSize = 0;
            break;
        case 0x1000:
            wfx.wfx.wFormatTag = 2;
            wfx.wfx.wBitsPerSample = 4;
            wfx.wfx.cbSize = 32;
            wfx.wfx.nBlockAlign = m_wave.extraWord0;
            wfx.wfx.nAvgBytesPerSec = (uint32_t)wfx.wfx.nBlockAlign * wfx.wfx.nSamplesPerSec / m_wave.extraWord1;
            wfx.wSamplesPerBlock = m_wave.extraWord1;
            wfx.wNumCoef = 7;
            memcpy(wfx.aCoef, g_AdpcmCoefs, sizeof(g_AdpcmCoefs));
            break;
        case 0x1001:
            wfx.wfx.nBlockAlign = m_wave.extraWord1;
            wfx.wfx.nAvgBytesPerSec = m_wave.avgBytesPerSec;
            wfx.wfx.wBitsPerSample = 16;
            wfx.wfx.cbSize = 0;
            break;
        default:
            return -37;
        }

        XAUDIO2_VOICE_SENDS sendList;
        sendList.SendCount = validSends;
        sendList.pSends = m_sendDescs;
        if (m_sourceVoice.AcquireVoice(&wfx.wfx, 0, 2.0f, &m_callback, &sendList, NULL) < 0) {
            m_stateFlags = 2;
            return -5;
        }

        {
            EffectDescHolder effectDescs[5];
            uint32_t effectCount = 0;
            for (uint32_t i = 0; i < m_filterCount; ++i) {
                uintptr_t addr = ((uintptr_t)m_filters[i].xapoStorage + 15) & ~(uintptr_t)15;
                FilterXapo* xapo = new ((void*)addr) FilterXapo();
                effectDescs[effectCount].pEffect = (IUnknown*)(IXAPO*)xapo;
                effectDescs[effectCount].InitialState = TRUE;
                effectDescs[effectCount].OutputChannels = m_wave.channels;
                m_filterEffectIdx[i] = (int32_t)effectCount;
                ++effectCount;
            }
            for (uint32_t i = m_filterCount; i < 4; ++i) {
                m_filterEffectIdx[i] = -1;
            }

            uintptr_t envAddr = ((uintptr_t)m_envelopeStorage + 7) & ~(uintptr_t)7;
            EnvelopeXapo* envXapo = new ((void*)envAddr) EnvelopeXapo(&m_envelopeGain, &MemoryVoice::EnvelopeStateCallback, this);
            effectDescs[effectCount].pEffect = (IUnknown*)(IXAPO*)envXapo;
            effectDescs[effectCount].InitialState = TRUE;
            effectDescs[effectCount].OutputChannels = m_wave.channels;
            m_envelopeEffectIdx = (int32_t)effectCount;
            ++effectCount;

            if (effectCount != 0) {
                XAUDIO2_EFFECT_CHAIN chain;
                chain.EffectCount = effectCount;
                chain.pEffectDescriptors = (XAUDIO2_EFFECT_DESCRIPTOR*)effectDescs;
                m_sourceVoice.SetEffectChain(&chain);
            }
        }

        for (uint32_t i = 0; i < m_sendCount; ++i) {
            uint32_t srcCh = m_wave.channels;
            uint32_t dstCh = (uint32_t)m_sends[i].busChannels;
            IBusNode* bus = NULL;
            if (m_sends[i].busId != -1) {
                if (mixer->GetBus((uint32_t)m_sends[i].busId, &bus) == 0) {
                    if (bus->GetChannelCount() == dstCh) {
                        uint32_t count = dstCh * srcCh;
                        if (count <= 8) {
                            m_sends[i].activeBusId = m_sends[i].busId;
                            m_sends[i].activeBusChannels = (int32_t)dstCh;
                            float scaledMatrix[8];
                            float gain = m_sends[i].sendLevel * m_volume;
                            for (uint32_t j = 0; j < count; ++j) {
                                scaledMatrix[j] = gain * m_sends[i].matrix[j];
                            }
                            m_sourceVoice.SetOutputMatrix(
                                (IXAudio2Voice*)bus->m_xaudioVoice,
                                srcCh,
                                dstCh,
                                scaledMatrix,
                                m_sourceVoice.m_engine->m_operationSet);
                        }
                    }
                }
            }
        }

        m_sampleOffsetAdjust = 0;
        XAUDIO2_BUFFER buf;
        buf.Flags = XAUDIO2_END_OF_STREAM;
        buf.AudioBytes = m_wave.dataSize;
        buf.pAudioData = (const BYTE*)m_wave.data;
        buf.PlayBegin = m_wave.playBegin;
        buf.PlayLength = 0;
        buf.LoopBegin = 0;
        buf.LoopLength = 0;
        buf.LoopCount = 0;
        buf.pContext = NULL;
        if (m_wave.loopBegin != 0xffffffffu) {
            buf.LoopBegin = m_wave.loopBegin;
            buf.LoopLength = m_wave.sampleCount - m_wave.loopBegin;
            buf.LoopCount = XAUDIO2_LOOP_INFINITE;
        }
        if (m_wave.playBegin != 0) {
            buf.PlayLength = m_wave.sampleCount - m_wave.playBegin;
        }

        HRESULT submitHr;
        if (m_wave.format == 0x1001) {
            const uint32_t* hdr = (const uint32_t*)m_wave.data;
            XAUDIO2_BUFFER_WMA wma;
            wma.PacketCount = hdr[0];
            wma.pDecodedPacketCumulativeBytes = &hdr[1];
            uint32_t hdrBytes = hdr[0] * 4 + 4;
            buf.pAudioData = (const BYTE*)m_wave.data + hdrBytes;
            buf.AudioBytes = m_wave.dataSize - hdrBytes;
            submitHr = m_sourceVoice.SubmitSourceBuffer(&buf, &wma);
        } else {
            submitHr = m_sourceVoice.SubmitSourceBuffer(&buf, NULL);
        }
        if (FAILED(submitHr)) {
            m_sourceVoice.ReleaseVoice();
            m_stateFlags = 2;
            return -5;
        }

        m_callback.m_playing = 1;
        *(volatile uint32_t*)&m_callback.m_fadeEnded = 0;

        m_sourceVoice.SetFrequencyRatio(m_pitch, m_sourceVoice.m_engine->m_operationSet);

        float fadeIn = m_fadeInSec;
        if (fadeIn < 0.001f) {
            if (m_autoFadeIn) {
                fadeIn = 0.005f;
            }
        }
        if (fadeIn > 0.0f) {
            m_fadeInPoint.durationSec = fadeIn;
            m_fadeInPoint.gain = 1.0f;
            m_fadeInParam.mode = 0;
            m_fadeInParam.count = 1;
            m_fadeInParam.points = &m_fadeInPoint;
            m_sourceVoice.SetEffectParameters(
                (UINT32)m_envelopeEffectIdx,
                &m_fadeInParam,
                sizeof(m_fadeInParam),
                m_sourceVoice.m_engine->m_operationSet);
            m_envelopeGain = 0.0f;
        } else {
            m_envelopeGain = 1.0f;
        }

        for (uint32_t i = 0; i < m_filterCount; ++i) {
            int32_t effIdx = m_filterEffectIdx[i];
            if (effIdx != -1) {
                FilterParams* fp = &m_filters[i].xapoParams;
                if (!Platform_CalcBiquadFilterParams(fp, &m_filters[i].desc, sampleRate)) {
                    Platform_ResetFilterParams(fp);
                }
                m_sourceVoice.SetEffectParameters(
                    (UINT32)effIdx,
                    fp,
                    sizeof(FilterParams),
                    m_sourceVoice.m_engine->m_operationSet);
            }
        }

        m_stateFlags = 1;
        if (startPaused) {
            m_stateFlags = 5;
        } else {
            if (FAILED(m_sourceVoice.Start(0, m_sourceVoice.m_engine->m_operationSet))) {
                m_sourceVoice.ReleaseVoice();
                m_callback.m_playing = 0;
                m_stateFlags = 2;
                return -5;
            }
        }
        m_stopFadeOverride = -1.0f;
        m_mutePending = false;
        return 0;
    }

    if ((m_cmdFlags & 8) != 0) {
        m_cmdFlags &= ~8u;
    }

    if ((m_cmdFlags & 2) != 0) {
        if ((m_stateFlags & 1) == 0) {
            m_cmdFlags = 0;
            m_stateFlags = 0;
            return 0;
        }
        if ((m_stateFlags & 0x20) == 0) {
            if ((m_stateFlags & 4) != 0) {
                if (!m_mutePending) {
                    m_sourceVoice.Stop(0, m_sourceVoice.m_engine->m_operationSet);
                    m_callback.m_playing = 0;
                }
            } else {
                m_sourceVoice.SetVolume(0.0f, m_sourceVoice.m_engine->m_operationSet);
                m_mutePending = true;
                m_muteFrame = mixer->m_engine->m_frameCount;
            }
            m_stateFlags = 0x21;
        }
        m_cmdFlags &= ~0xc6u;
    } else if ((m_cmdFlags & 4) != 0) {
        if ((m_stateFlags & 0x31) == 1) {
            float fadeOut = (m_stopFadeOverride < 0.0f) ? m_fadeOutSec : m_stopFadeOverride;
            if (fadeOut >= 0.001f) {
                m_fadeOutPoint.durationSec = fadeOut;
                m_fadeOutPoint.gain = 0.0f;
                m_fadeOutParam.mode = 1;
                m_fadeOutParam.count = 1;
                m_fadeOutParam.points = &m_fadeOutPoint;
                m_sourceVoice.SetEffectParameters(
                    (UINT32)m_envelopeEffectIdx,
                    &m_fadeOutParam,
                    sizeof(m_fadeOutParam),
                    m_sourceVoice.m_engine->m_operationSet);
            } else {
                if ((m_stateFlags & 4) != 0) {
                    if (!m_mutePending) {
                        m_sourceVoice.Stop(0, m_sourceVoice.m_engine->m_operationSet);
                        m_callback.m_playing = 0;
                    }
                } else {
                    m_sourceVoice.SetVolume(0.0f, m_sourceVoice.m_engine->m_operationSet);
                    m_mutePending = true;
                    m_muteFrame = mixer->m_engine->m_frameCount;
                }
            }
            m_stateFlags &= ~8u;
            m_stateFlags |= 0x10u;
        }
        m_cmdFlags &= ~0x0cu;
    }

    if ((m_cmdFlags & 0x40) != 0) {
        if ((m_stateFlags & 0x25) == 1) {
            m_sourceVoice.SetVolume(0.0f, m_sourceVoice.m_engine->m_operationSet);
            m_mutePending = true;
            m_muteFrame = mixer->m_engine->m_frameCount;
            m_stateFlags |= 4u;
        }
        m_cmdFlags &= ~0x40u;
    } else if ((m_cmdFlags & 0x80) != 0) {
        if ((m_stateFlags & 4) != 0) {
            m_sourceVoice.SetVolume(1.0f, m_sourceVoice.m_engine->m_operationSet);
            m_sourceVoice.Start(0, m_sourceVoice.m_engine->m_operationSet);
            m_mutePending = false;
            m_stateFlags &= ~4u;
        }
        m_cmdFlags &= ~0x80u;
    }

    bool routingChanged = false;
    for (uint32_t i = 0; i < m_sendCount; ++i) {
        if ((m_cmdFlags & (0x100000u << i)) != 0) {
            if (m_sends[i].busId != m_sends[i].activeBusId) {
                routingChanged = true;
                break;
            }
        }
    }

    if (routingChanged) {
        uint32_t validSends = 0;
        for (uint32_t i = 0; i < m_sendCount; ++i) {
            IBusNode* bus = NULL;
            if (m_sends[i].busId != -1) {
                if (mixer->GetBus((uint32_t)m_sends[i].busId, &bus) == 0) {
                    if ((int32_t)bus->GetChannelCount() == m_sends[i].busChannels) {
                        m_sendDescs[validSends].Flags = 0;
                        m_sendDescs[validSends].pOutputVoice = (IXAudio2Voice*)bus->m_xaudioVoice;
                        ++validSends;
                    }
                }
            }
        }
        if (validSends != 0) {
            XAUDIO2_VOICE_SENDS sendList;
            sendList.SendCount = validSends;
            sendList.pSends = m_sendDescs;
            m_sourceVoice.SetOutputVoices(&sendList);
            for (uint32_t i = 0; i < m_sendCount; ++i) {
                uint32_t srcCh = m_wave.channels;
                uint32_t dstCh = (uint32_t)m_sends[i].busChannels;
                IBusNode* bus = NULL;
                if (m_sends[i].busId != -1) {
                    if (mixer->GetBus((uint32_t)m_sends[i].busId, &bus) == 0) {
                        if (bus->GetChannelCount() == dstCh) {
                            uint32_t count = dstCh * srcCh;
                            if (count <= 8) {
                                float scaledMatrix[8];
                                float gain = m_sends[i].sendLevel * m_volume;
                                for (uint32_t j = 0; j < count; ++j) {
                                    scaledMatrix[j] = gain * m_sends[i].matrix[j];
                                }
                                m_sourceVoice.SetOutputMatrix(
                                    (IXAudio2Voice*)bus->m_xaudioVoice,
                                    srcCh,
                                    dstCh,
                                    scaledMatrix,
                                    m_sourceVoice.m_engine->m_operationSet);
                            }
                        }
                    }
                }
            }
        } else {
            XAUDIO2_VOICE_SENDS sendList;
            sendList.SendCount = 0;
            sendList.pSends = NULL;
            m_sourceVoice.SetOutputVoices(&sendList);
        }
    } else {
        for (uint32_t i = 0; i < m_sendCount; ++i) {
            if (((m_cmdFlags >> i) & 0x101000u) != 0) {
                uint32_t srcCh = m_wave.channels;
                uint32_t dstCh = (uint32_t)m_sends[i].busChannels;
                IBusNode* bus = NULL;
                if (m_sends[i].busId != -1) {
                    if (mixer->GetBus((uint32_t)m_sends[i].busId, &bus) == 0) {
                        if (bus->GetChannelCount() == dstCh) {
                            uint32_t count = dstCh * srcCh;
                            if (count <= 8) {
                                float scaledMatrix[8];
                                float gain = m_sends[i].sendLevel * m_volume;
                                for (uint32_t j = 0; j < count; ++j) {
                                    scaledMatrix[j] = gain * m_sends[i].matrix[j];
                                }
                                m_sourceVoice.SetOutputMatrix(
                                    (IXAudio2Voice*)bus->m_xaudioVoice,
                                    srcCh,
                                    dstCh,
                                    scaledMatrix,
                                    m_sourceVoice.m_engine->m_operationSet);
                            }
                        }
                    }
                }
            }
        }
    }
    m_cmdFlags &= 0xf0000fffu;

    if ((m_cmdFlags & 0x20) != 0) {
        m_sourceVoice.SetFrequencyRatio(m_pitch, m_sourceVoice.m_engine->m_operationSet);
        m_cmdFlags &= ~0x20u;
    }

    if ((m_cmdFlags & 0xf00) != 0) {
        for (uint32_t i = 0; i < m_filterCount; ++i) {
            if ((m_cmdFlags & (0x100u << i)) != 0) {
                int32_t effIdx = m_filterEffectIdx[i];
                if (effIdx != -1) {
                    FilterParams* fp = &m_filters[i].xapoParams;
                    if (!Platform_CalcBiquadFilterParams(fp, &m_filters[i].desc, sampleRate)) {
                        Platform_ResetFilterParams(fp);
                    }
                    m_sourceVoice.SetEffectParameters(
                        (UINT32)effIdx,
                        fp,
                        sizeof(FilterParams),
                        m_sourceVoice.m_engine->m_operationSet);
                }
            }
        }
        m_cmdFlags &= ~0xf00u;
    }

    return 0;
}

// FUNCTION: KTSL2 0x1403853d0
int32_t CreateMemoryVoicePool(const MemoryVoicePoolConfig* cfg, void* workBuf, MemoryVoicePool** outPool) {
    if (outPool == NULL) {
        return -1;
    }
    uintptr_t aligned = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    MemoryVoicePool* pool = new ((void*)aligned) MemoryVoicePool(workBuf, cfg->mixer);
    int32_t err = pool->Initialize(cfg, (char*)workBuf + 0xb8);
    if (err != 0) {
        pool->~MemoryVoicePool();
        return err;
    }
    *outPool = pool;
    return 0;
}

// FUNCTION: KTSL2 0x140385480
int32_t CreateMemoryVoice(const MemoryVoicePoolConfig* cfg, void* workBuf, MemoryVoice** outVoice) {
    if (outVoice == NULL) {
        return -1;
    }
    uintptr_t aligned = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    XAudioEngine* eng = cfg->mixer->m_engine;
    MemoryVoice* voice = new ((void*)aligned) MemoryVoice(workBuf, eng, cfg->maxChannels);
    int32_t err = voice->Initialize(cfg, (char*)workBuf + 0x2b0);
    if (err != 0) {
        voice->~MemoryVoice();
        return err;
    }
    *outVoice = voice;
    return 0;
}

// FUNCTION: KTSL2 0x140385550
int32_t XAudio2SourceVoice::AcquireVoice(
    const WAVEFORMATEX* wfx,
    uint32_t flags,
    float maxFreqRatio,
    IXAudio2VoiceCallback* callback,
    const XAUDIO2_VOICE_SENDS* sendList,
    const XAUDIO2_EFFECT_CHAIN* effectChain) {
    if (m_cachedVoice != NULL
        && m_cachedCallback == callback
        && m_cachedMaxFreqRatio >= maxFreqRatio
        && m_cachedFormatTag == wfx->wFormatTag
        && m_cachedChannels == wfx->nChannels) {
        HRESULT hr = m_cachedVoice->SetVolume(1.0f, 0);
        if (FAILED(hr)) {
            return hr;
        }
        hr = m_cachedVoice->SetSourceSampleRate(wfx->nSamplesPerSec);
        if (FAILED(hr)) {
            return hr;
        }
        hr = m_cachedVoice->SetOutputVoices(sendList);
        if (FAILED(hr)) {
            return hr;
        }
        hr = m_cachedVoice->SetEffectChain(effectChain);
        if (FAILED(hr)) {
            return hr;
        }
        XAUDIO2_VOICE_STATE state;
        m_cachedVoice->GetState(&state);
        m_samplesOffset = state.SamplesPlayed;
        m_voice = m_cachedVoice;
    } else {
        int32_t hr = CreateRawVoice(&m_dynamicVoice, wfx, flags, maxFreqRatio, callback, sendList, effectChain);
        if (hr < 0) {
            return hr;
        }
        m_samplesOffset = 0;
        m_voice = m_dynamicVoice;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403856e0
int32_t CreateGlobalMemoryVoicePool(const MemoryVoicePoolConfig* cfg, void* workBuf, uint32_t workBufSize, MemoryVoicePool** outPool) {
    if (outPool == NULL) {
        return -1;
    }
    int32_t reqSize = Bank_GetMemoryVoicePoolMemorySize(cfg);
    if (reqSize < 0) {
        return reqSize;
    }
    if (workBuf == NULL || workBufSize < (uint32_t)reqSize) {
        return -7;
    }
    ScopedLock globalLock(g_MemoryVoicePoolLock);
    AudioMixer* mixer = cfg->mixer;
    ScopedLock mixerLock(mixer->m_lock);
    if (mixer->m_listA.m_count >= 1) {
        return -10;
    }
    MemoryVoicePool* pool;
    int32_t err = CreateMemoryVoicePool(cfg, workBuf, &pool);
    if (err != 0) {
        return err;
    }
    mixer->m_listA.PushBack(pool);
    *outPool = pool;
    return 0;
}

// FUNCTION: KTSL2 0x140385840
int32_t MemoryVoicePool::AcquireVoice(MemoryVoice** outVoice) {
    if (outVoice == NULL) {
        return -1;
    }
    ScopedLock lock(m_lock);
    MemoryVoice* voice = m_freeList.PopFront();
    if (voice == NULL) {
        return -11;
    }
    m_activeList.PushBack(voice);
    *outVoice = voice;
    return 0;
}

// FUNCTION: KTSL2 0x140385950
int32_t XAudio2VoiceBase::CreateRawVoice(
    IXAudio2SourceVoice** outVoice,
    const WAVEFORMATEX* wfx,
    uint32_t flags,
    float maxFreqRatio,
    IXAudio2VoiceCallback* callback,
    const XAUDIO2_VOICE_SENDS* sendList,
    const XAUDIO2_EFFECT_CHAIN* effectChain) {
    if (m_voice != NULL) {
        m_voice->DestroyVoice();
        m_voice = NULL;
    }
    if (m_engine->m_deviceInvalid != 0) {
        return (int32_t)XAUDIO2_E_DEVICE_INVALIDATED;
    }
    XAudioEngine* eng = m_engine;
    IXAudio2* xa = (IXAudio2*)eng->m_xaudio2;
    if (xa != NULL) {
        xa->AddRef();
    }
    return ((IXAudio2*)eng->m_xaudio2)->CreateSourceVoice(
        outVoice,
        wfx,
        flags,
        maxFreqRatio,
        callback,
        sendList,
        effectChain);
}

// FUNCTION: KTSL2 0x140385a40
int32_t DestroyMemoryVoicePoolDirect(MemoryVoicePool* pool, void** outBuf) {
    void* buf = pool->m_workBuf;
    int32_t err = pool->Finalize();
    if (err != 0) {
        return err;
    }
    pool->~MemoryVoicePool();
    if (outBuf != NULL) {
        *outBuf = buf;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140385aa0
int32_t DestroyMemoryVoiceDirect(MemoryVoice* voice, void** outBuf) {
    void* buf = voice->m_workBuf;
    int32_t err = voice->Finalize();
    if (err != 0) {
        return err;
    }
    voice->~MemoryVoice();
    if (outBuf != NULL) {
        *outBuf = buf;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140385b00
int32_t DestroyGlobalMemoryVoicePool(MemoryVoicePool* pool, void** outBuf) {
    if (pool == NULL) {
        return -1;
    }
    ScopedLock globalLock(g_MemoryVoicePoolLock);
    AudioMixer* mixer = pool->m_mixer;
    ScopedLock mixerLock(mixer->m_lock);
    mixer->m_listA.Remove(pool);
    void* buf = pool->m_workBuf;
    int32_t err = pool->Finalize();
    if (err != 0) {
        return err;
    }
    pool->~MemoryVoicePool();
    if (outBuf != NULL) {
        *outBuf = buf;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140385c10
int32_t MemoryVoicePool::ReleaseVoice(MemoryVoice* voice) {
    if (voice == NULL) {
        return -1;
    }
    ScopedLock lock(m_lock);
    if (!m_activeList.Contains(voice)) {
        return -1;
    }
    m_activeList.Remove(voice);
    m_freeList.PushBack(voice);
    return 0;
}

// FUNCTION: KTSL2 0x140385d00
void XAudio2SourceVoice::ReleaseVoice() {
    IXAudio2SourceVoice* v = m_voice;
    if (v == NULL) {
        return;
    }
    if (v == m_cachedVoice) {
        m_voice = NULL;
        v->Stop(0, 0);
        v->FlushSourceBuffers();
        v->SetEffectChain(NULL);
        XAUDIO2_VOICE_SENDS sends;
        sends.SendCount = 0;
        sends.pSends = NULL;
        v->SetOutputVoices(&sends);
    } else {
        m_dynamicVoice = NULL;
        DestroyVoice();
    }
}

// FUNCTION: KTSL2 0x140385dd0
int32_t MemoryVoicePool::Finalize() {
    ScopedLock lock(m_lock);
    while (m_freeList.m_count > 0) {
        m_freeList.PopFront();
    }
    for (uint32_t i = 0; i < m_voiceCount; ++i) {
        MemoryVoice* v = m_voices[i];
        if (v->Finalize() == 0) {
            v->~MemoryVoice();
        }
    }
    m_activeList.ClearRaw();
    m_freeList.ClearRaw();
    m_voices = NULL;
    m_voiceCount = 0;
    return 0;
}

// FUNCTION: KTSL2 0x140385f20
int32_t MemoryVoice::Finalize() {
    m_sourceVoice.ReleaseVoice();
    m_sourceVoice.DestroyCachedVoice();
    m_cmdFlags = 0;
    m_stateFlags = 0;
    m_totalSamples = 0;
    m_currentSample = 0;
    m_sampleOffsetAdjust = 0;
    memset(&m_wave, 0, sizeof(m_wave));
    m_volume = 0.0f;
    m_pitch = 1.0f;
    m_fadeInSec = 0.0f;
    m_fadeOutSec = 0.0f;
    m_stopFadeOverride = -1.0f;
    m_autoFadeIn = false;
    m_mutePending = false;
    m_sendCount = 0;
    m_sends = NULL;
    m_filterCount = 0;
    m_filters = NULL;
    return 0;
}

// FUNCTION: KTSL2 0x140386020
int32_t MemoryVoice::GetState(MixerParamHeader* param) {
    if (param == NULL) {
        return -1;
    }
    int32_t err = 0;
    MixerParamHeader* cur = param;
    MixerParamHeader* next;
    do {
        uint32_t cat = cur->id & 0xf000;
        if (cat != 0x1000 && cat != 0x2000) {
            if (err == 0) {
                err = -20;
            }
        } else if (cur->id != 0x1000) {
            if (err == 0) {
                err = -21;
            }
        } else if (cur->size < sizeof(VoiceStateParam)) {
            if (err == 0) {
                err = -1;
            }
        } else {
            VoiceStateParam* sp = (VoiceStateParam*)cur;
            uint32_t st = m_stateFlags;
            sp->stateFlags = st;
            uint32_t cmd = m_cmdFlags;
            if ((cmd & 1) != 0) {
                sp->stateFlags = st | 9;
            } else if ((cmd & 4) != 0) {
                sp->stateFlags = st | 0x10;
            } else if ((cmd & 2) != 0) {
                sp->stateFlags = st | 0x20;
            }
            if ((m_cmdFlags & 0x40) != 0) {
                sp->stateFlags |= 4;
            } else if ((m_cmdFlags & 0x80) != 0) {
                sp->stateFlags &= ~4u;
            }
            sp->currentSample = m_currentSample;
            sp->totalSamples = m_totalSamples;
            sp->envelopeGain = m_envelopeGain;
        }
        next = cur->next;
        cur = next;
    } while (next != NULL);
    return err;
}

// FUNCTION: KTSL2 0x140386130
int32_t MemoryVoice::GetProperty(MixerParamHeader* param) {
    if (param == NULL) {
        return -1;
    }
    int32_t err = 0;
    MixerParamHeader* cur = param;
    MixerParamHeader* next;
    do {
        uint32_t cat = cur->id & 0xf000;
        if (cat != 0x1000 && cat != 0x2000) {
            if (err == 0) {
                err = -18;
            }
        } else {
            switch (cur->id) {
            case 0x1000:
                if (cur->size < sizeof(VoicePcmWaveParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoicePcmWaveParam* p = (VoicePcmWaveParam*)cur;
                    p->format = m_wave.format;
                    p->channels = m_wave.channels;
                    p->sampleRate = m_wave.sampleRate;
                    p->data = m_wave.data;
                    p->dataSize = m_wave.dataSize;
                    p->sampleCount = m_wave.sampleCount;
                    p->playBegin = m_wave.playBegin;
                    p->loopBegin = m_wave.loopBegin;
                }
                break;
            case 0x1001:
                if (cur->size < sizeof(VoiceFadeParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceFadeParam* p = (VoiceFadeParam*)cur;
                    p->fadeInSec = m_fadeInSec;
                    p->fadeOutSec = m_fadeOutSec;
                }
                break;
            case 0x1002:
                if (cur->size < sizeof(VoiceFloatParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceFloatParam* p = (VoiceFloatParam*)cur;
                    p->value = m_volume;
                }
                break;
            case 0x1003:
                if (cur->size < sizeof(VoiceFloatParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceFloatParam* p = (VoiceFloatParam*)cur;
                    p->value = m_pitch;
                }
                break;
            case 0x1004:
                if (cur->size < sizeof(VoiceSendMatrixParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceSendMatrixParam* p = (VoiceSendMatrixParam*)cur;
                    if (p->sendIndex >= m_sendCount) {
                        p->busId = -1;
                        p->srcChannels = 0;
                        p->dstChannels = 0;
                        p->sendLevel = 0.0f;
                        if (err == 0) {
                            err = -31;
                        }
                    } else {
                        uint32_t idx = p->sendIndex;
                        p->busId = m_sends[idx].busId;
                        uint32_t src = m_wave.channels;
                        p->srcChannels = src;
                        uint32_t dst = (uint32_t)m_sends[idx].busChannels;
                        p->dstChannels = dst;
                        p->sendLevel = m_sends[idx].sendLevel;
                        if (src != 0 && dst != 0) {
                            memcpy(p->matrix, m_sends[idx].matrix, (size_t)dst * (size_t)src * sizeof(float));
                        }
                    }
                }
                break;
            case 0x1005:
                if (cur->size < sizeof(VoiceFilterParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceFilterParam* p = (VoiceFilterParam*)cur;
                    if (p->filterIndex >= m_filterCount) {
                        p->enabled = 0;
                        p->desc.type = 0;
                        p->desc.freq = 1000.0f;
                        p->desc.q = 1.0f;
                        p->desc.gain = 1.0f;
                        if (err == 0) {
                            err = -32;
                        }
                    } else {
                        uint32_t idx = p->filterIndex;
                        p->enabled = m_filters[idx].enabled;
                        p->desc = m_filters[idx].desc;
                    }
                }
                break;
            case 0x2000:
                if (cur->size < sizeof(VoiceAdpcmWaveParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceAdpcmWaveParam* p = (VoiceAdpcmWaveParam*)cur;
                    p->data = m_wave.data;
                    p->dataSize = m_wave.dataSize;
                    p->channels = m_wave.channels;
                    p->sampleRate = m_wave.sampleRate;
                    p->sampleCount = m_wave.sampleCount;
                    p->playBegin = m_wave.playBegin;
                    p->loopBegin = m_wave.loopBegin;
                    p->blockAlign = m_wave.extraWord0;
                    p->samplesPerBlock = m_wave.extraWord1;
                }
                break;
            case 0x2001:
                if (cur->size < sizeof(VoiceXwmaWaveParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceXwmaWaveParam* p = (VoiceXwmaWaveParam*)cur;
                    p->data = m_wave.data;
                    p->dataSize = m_wave.dataSize;
                    p->channels = m_wave.channels;
                    p->sampleRate = m_wave.sampleRate;
                    p->sampleCount = m_wave.sampleCount;
                    p->playBegin = m_wave.playBegin;
                    p->formatTag = m_wave.extraWord0;
                    p->blockAlign = m_wave.extraWord1;
                    p->avgBytesPerSec = m_wave.avgBytesPerSec;
                }
                break;
            default:
                if (err == 0) {
                    err = -19;
                }
                break;
            }
        }
        next = cur->next;
        cur = next;
    } while (next != NULL);
    return err;
}

// FUNCTION: KTSL2 0x1403865f0
int32_t MemoryVoicePool::Initialize(const MemoryVoicePoolConfig* cfg, void* workBuf) {
    int32_t voiceSize = GetMemoryVoiceMemorySize(cfg);
    if (voiceSize < 0) {
        return -4;
    }
    ScopedLock lock(m_lock);
    uintptr_t arrAddr = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    m_voices = (MemoryVoice**)arrAddr;
    for (uint32_t i = 0; i < cfg->voiceCount; ++i) {
        m_voices[i] = NULL;
    }
    uint8_t* voiceMemBase = (uint8_t*)workBuf + 8 + (size_t)cfg->voiceCount * sizeof(MemoryVoice*);

    if (cfg->voiceCount != 0) {
        const WAVEFORMATEX* preWfx = NULL;
        switch (cfg->preallocFormat) {
        case 1:
        case 3:
            preWfx = &kPreallocWfxPcm;
            break;
        case 4:
            preWfx = &kPreallocWfxFloat;
            break;
        case 0x1000:
            preWfx = &kPreallocWfxAdpcm.wfx;
            break;
        default:
            break;
        }
        if (preWfx != NULL) {
            XAudioEngine* eng = m_mixer->m_engine;
            IXAudio2SourceVoice** tmpPtr = (IXAudio2SourceVoice**)voiceMemBase;
            uint32_t created = 0;
            for (; created < cfg->voiceCount; ++created, ++tmpPtr) {
                IXAudio2* xa = (IXAudio2*)eng->m_xaudio2;
                if (xa != NULL) {
                    xa->AddRef();
                }
                HRESULT hr = ((IXAudio2*)eng->m_xaudio2)->CreateSourceVoice(
                    tmpPtr,
                    preWfx,
                    0,
                    2.0f,
                    NULL,
                    NULL,
                    NULL);
                if (FAILED(hr)) {
                    break;
                }
            }
            while (created-- > 0) {
                --tmpPtr;
                (*tmpPtr)->DestroyVoice();
            }
        }
    }

    m_voiceCount = 0;
    for (int32_t i = 0; i < (int32_t)cfg->voiceCount; ++i) {
        int32_t err = CreateMemoryVoice(cfg, voiceMemBase + (uint32_t)(i * voiceSize), &m_voices[i]);
        if (err != 0) {
            while (i >= 0) {
                --i;
                MemoryVoice* v = m_voices[i];
                m_voices[i] = NULL;
                if (v->Finalize() == 0) {
                    v->~MemoryVoice();
                }
            }
            m_activeList.ClearRaw();
            m_freeList.ClearRaw();
            m_voiceCount = 0;
            return err;
        }
        m_freeList.PushBack(m_voices[i]);
        ++m_voiceCount;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140386970
int32_t MemoryVoice::Initialize(const MemoryVoicePoolConfig* cfg, void* workBuf) {
    m_cmdFlags = 0;
    m_stateFlags = 0;
    m_totalSamples = 0;
    m_currentSample = 0;
    m_sampleOffsetAdjust = 0;
    memset(&m_wave, 0, sizeof(m_wave));
    m_autoFadeIn = false;
    m_mutePending = false;

    m_volume = 1.0f;
    m_pitch = 1.0f;
    m_fadeInSec = 0.0f;
    m_fadeOutSec = 0.0f;
    m_stopFadeOverride = -1.0f;

    uint32_t sendCount = cfg->maxSends;
    m_sendCount = sendCount;
    m_sends = (VoiceSendSlot*)(((uintptr_t)workBuf + 7) & ~(uintptr_t)7);
    uint8_t* ptr = (uint8_t*)workBuf + ((size_t)sendCount * sizeof(VoiceSendSlot) + 8);
    float* matrixBase = (float*)(((uintptr_t)ptr + 3) & ~(uintptr_t)3);
    for (uint32_t i = 0; i < m_sendCount; ++i) {
        m_sends[i].activeBusId = -1;
        m_sends[i].activeBusChannels = -1;
        m_sends[i].busId = -1;
        m_sends[i].busChannels = -1;
        m_sends[i].sendLevel = 0.0f;
        m_sends[i].matrix = matrixBase + ((uint32_t)(i * m_maxChannels) * 8);
    }
    uint32_t sc = m_sendCount;
    ptr += (size_t)m_maxChannels * sc * 32 + 4;

    m_sendDescs = (XAUDIO2_SEND_DESCRIPTOR*)(((uintptr_t)ptr + 7) & ~(uintptr_t)7);
    memset(m_sendDescs, 0, (size_t)sc * sizeof(XAUDIO2_SEND_DESCRIPTOR));
    ptr += (size_t)m_sendCount * sizeof(XAUDIO2_SEND_DESCRIPTOR) + 8;

    m_filterCount = cfg->maxFilters;
    if (m_filterCount != 0) {
        m_filters = (VoiceFilterSlot*)(((uintptr_t)ptr + 3) & ~(uintptr_t)3);
        for (uint32_t i = 0; i < m_filterCount; ++i) {
            m_filters[i].enabled = 0;
            m_filters[i].desc.Reset();
        }
    } else {
        m_filters = NULL;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140386c10
int32_t MemoryVoice::StopWithFade(float fadeSec) {
    if ((m_cmdFlags & 6) != 0) {
        return 0;
    }
    if ((m_stateFlags & 0x21) == 1) {
        if ((m_cmdFlags & 1) != 0) {
            m_cmdFlags = 2;
            return 0;
        }
        if ((m_stateFlags & 0x10) == 0) {
            m_stopFadeOverride = fadeSec;
            m_cmdFlags |= 4;
        }
        return 0;
    }
    m_cmdFlags &= ~0x41u;
    return 0;
}

// FUNCTION: KTSL2 0x140386c70
void STDMETHODCALLTYPE MemoryVoiceCallback::OnBufferEnd(void*) {}

// FUNCTION: KTSL2 0x140386c80
void STDMETHODCALLTYPE MemoryVoiceCallback::OnBufferStart(void*) {}

// FUNCTION: KTSL2 0x140386c90
void STDMETHODCALLTYPE MemoryVoiceCallback::OnLoopEnd(void*) {}

// FUNCTION: KTSL2 0x140386ca0
void STDMETHODCALLTYPE MemoryVoiceCallback::OnStreamEnd() {
    m_playing = 0;
}

// FUNCTION: KTSL2 0x140386cb0
void STDMETHODCALLTYPE MemoryVoiceCallback::OnVoiceError(void*, HRESULT) {}

// FUNCTION: KTSL2 0x140386cc0
void STDMETHODCALLTYPE MemoryVoiceCallback::OnVoiceProcessingPassEnd() {}

// FUNCTION: KTSL2 0x140386cd0
void STDMETHODCALLTYPE MemoryVoiceCallback::OnVoiceProcessingPassStart(UINT32) {}

// FUNCTION: KTSL2 0x140386ce0
int32_t MemoryVoice::Pause() {
    m_cmdFlags &= ~0x80u;
    if ((m_cmdFlags & 2) != 0) {
        return 0;
    }
    if ((m_cmdFlags & 1) != 0 || ((m_stateFlags & 4) == 0 && (m_stateFlags & 0x21) == 1)) {
        m_cmdFlags |= 0x40u;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140386d20
int32_t MemoryVoice::Play(bool autoFadeIn) {
    if (m_wave.format == 0) {
        return -36;
    }
    m_cmdFlags = 1;
    m_autoFadeIn = autoFadeIn;
    return 0;
}

// FUNCTION: KTSL2 0x140386d50
int32_t GetMemoryVoicePoolMemorySizeInner(const MemoryVoicePoolConfig* cfg) {
    if (cfg->voiceCount == 0 || cfg->voiceCount > 1024) {
        return -1;
    }
    if (cfg->maxChannels == 0 || cfg->maxChannels > 8) {
        return -1;
    }
    if (cfg->maxSends == 0 || cfg->maxSends > 8) {
        return -1;
    }
    if (cfg->maxFilters > 4) {
        return -1;
    }
    int32_t voiceSize = GetMemoryVoiceMemorySize(cfg);
    if (voiceSize < 0) {
        return voiceSize;
    }
    return (int32_t)(((uint32_t)voiceSize + 8) * cfg->voiceCount + 0xc0);
}

// FUNCTION: KTSL2 0x140386dc0
int32_t GetMemoryVoiceMemorySize(const MemoryVoicePoolConfig* cfg) {
    uint32_t maxCh = cfg->maxChannels;
    if (maxCh == 0 || maxCh > 8) {
        return -1;
    }
    uint32_t maxSends = cfg->maxSends;
    if (maxSends == 0 || maxSends > 8) {
        return -1;
    }
    uint32_t maxFilters = cfg->maxFilters;
    if (maxFilters > 4) {
        return -1;
    }
    int32_t descBytes = (int32_t)maxSends * 12;
    int32_t matBytes = (int32_t)(maxSends * maxCh) * 32;
    int32_t sendBytes = (int32_t)maxSends * 32;
    int32_t filterBytes = (maxFilters != 0) ? (int32_t)(maxFilters * sizeof(VoiceFilterSlot) + 4) : 0;
    return descBytes + 0x2c4 + matBytes + sendBytes + filterBytes;
}

// FUNCTION: KTSL2 0x140386e50
int32_t Bank_GetMemoryVoicePoolMemorySize(const MemoryVoicePoolConfig* cfg) {
    if (cfg->structSize != sizeof(MemoryVoicePoolConfig)) {
        return -1;
    }
    return GetMemoryVoicePoolMemorySizeInner(cfg);
}

// FUNCTION: KTSL2 0x140386ee0
void MemoryVoice::EnvelopeStateCallback(void* ctx, uint32_t state) {
    if (ctx != NULL && state == 4) {
        ((MemoryVoice*)ctx)->m_callback.m_fadeEnded = 1;
    }
}

// FUNCTION: KTSL2 0x140386f00
template <>
bool IntrusiveList<MemoryVoicePool>::Remove(MemoryVoicePool* item) {
    if (!item) return false;
    --m_count;
    if (m_head == item) {
        m_head = item->m_next;
        if (m_tail == item) {
            m_tail = NULL;
        } else {
            m_head->m_prev = NULL;
        }
    } else if (m_tail == item) {
        m_tail = item->m_prev;
        m_tail->m_next = NULL;
    } else {
        item->m_prev->m_next = item->m_next;
        item->m_next->m_prev = item->m_prev;
    }
    item->m_next = NULL;
    item->m_prev = NULL;
    return true;
}

// FUNCTION: KTSL2 0x140386fa0
template <>
bool IntrusiveList<MemoryVoice>::Remove(MemoryVoice* item) {
    if (!item) return false;
    --m_count;
    if (m_head == item) {
        m_head = item->m_next;
        if (m_tail == item) {
            m_tail = NULL;
        } else {
            m_head->m_prev = NULL;
        }
    } else if (m_tail == item) {
        m_tail = item->m_prev;
        m_tail->m_next = NULL;
    } else {
        item->m_prev->m_next = item->m_next;
        item->m_next->m_prev = item->m_prev;
    }
    item->m_next = NULL;
    item->m_prev = NULL;
    return true;
}

// FUNCTION: KTSL2 0x140387040
int32_t MemoryVoice::Resume() {
    m_cmdFlags &= ~0x40u;
    if ((m_stateFlags & 4) != 0 && (m_cmdFlags & 3) == 0) {
        m_cmdFlags |= 0x80u;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140387070
int32_t MemoryVoice::SetProperty(MixerParamHeader* param) {
    if (param == NULL) {
        return -1;
    }
    int32_t err = 0;
    MixerParamHeader* cur = param;
    MixerParamHeader* next;
    do {
        uint32_t cat = cur->id & 0xf000;
        if (cat != 0x1000 && cat != 0x2000) {
            if (err == 0) {
                err = -18;
            }
        } else {
            switch (cur->id) {
            case 0x1000:
                if (cur->size < sizeof(VoicePcmWaveParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoicePcmWaveParam* p = (VoicePcmWaveParam*)cur;
                    m_totalSamples = 0;
                    m_currentSample = 0;
                    m_sampleOffsetAdjust = 0;
                    if (p->format < 1 || p->format > 4) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -37;
                        }
                    } else if (p->data == NULL || p->dataSize == 0 || p->sampleRate == 0) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -24;
                        }
                    } else if (p->channels == 0 || p->channels > m_maxChannels) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -33;
                        }
                    } else {
                        uint32_t bytesPerFrame = ((p->format == 4) ? 4u : 2u) * p->channels;
                        uint32_t maxSamples = p->dataSize / bytesPerFrame;
                        if (p->dataSize % bytesPerFrame != 0) {
                            memset(&m_wave, 0, 0x28);
                            if (err == 0) {
                                err = -24;
                            }
                        } else if (p->sampleCount > maxSamples
                            || p->playBegin >= p->sampleCount
                            || (p->loopBegin != 0xffffffffu && p->loopBegin >= p->sampleCount)) {
                            memset(&m_wave, 0, 0x28);
                            if (err == 0) {
                                err = -24;
                            }
                        } else {
                            m_wave.format = p->format;
                            m_wave.data = p->data;
                            m_wave.dataSize = p->dataSize;
                            m_wave.channels = p->channels;
                            m_wave.sampleRate = p->sampleRate;
                            m_wave.sampleCount = p->sampleCount;
                            m_wave.playBegin = p->playBegin;
                            m_wave.loopBegin = p->loopBegin;
                        }
                    }
                    m_totalSamples = m_wave.sampleCount;
                    m_currentSample = m_wave.playBegin;
                    m_sampleOffsetAdjust = 0;
                    m_volume = 1.0f;
                    m_pitch = 1.0f;
                    for (uint32_t i = 0; i < m_sendCount; ++i) {
                        m_sends[i].activeBusId = -1;
                        m_sends[i].activeBusChannels = -1;
                        m_sends[i].busId = -1;
                        m_sends[i].busChannels = -1;
                        m_sends[i].sendLevel = 1.0f;
                        memset(m_sends[i].matrix, 0, (size_t)(m_maxChannels * 8) * sizeof(float));
                    }
                    for (uint32_t i = 0; i < m_filterCount; ++i) {
                        m_filters[i].enabled = 0;
                        m_filters[i].desc.Reset();
                    }
                    if ((m_stateFlags & 0x21) == 1) {
                        m_cmdFlags = 2;
                    }
                }
                break;
            case 0x1001:
                if (cur->size < sizeof(VoiceFadeParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceFadeParam* p = (VoiceFadeParam*)cur;
                    if (m_fadeInSec != p->fadeInSec || m_fadeOutSec != p->fadeOutSec) {
                        m_fadeInSec = p->fadeInSec;
                        m_fadeOutSec = p->fadeOutSec;
                        if ((m_cmdFlags & 1) == 0 && (m_stateFlags & 1) != 0) {
                            m_cmdFlags |= 8u;
                        }
                    }
                }
                break;
            case 0x1002:
                if (cur->size < sizeof(VoiceFloatParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceFloatParam* p = (VoiceFloatParam*)cur;
                    if (m_volume != p->value) {
                        m_volume = p->value;
                        if ((m_cmdFlags & 1) == 0 && (m_stateFlags & 1) != 0) {
                            m_cmdFlags |= 0xff000u;
                        }
                    }
                }
                break;
            case 0x1003:
                if (cur->size < sizeof(VoiceFloatParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceFloatParam* p = (VoiceFloatParam*)cur;
                    if (m_pitch != p->value) {
                        m_pitch = p->value;
                        if ((m_cmdFlags & 1) == 0 && (m_stateFlags & 1) != 0) {
                            m_cmdFlags |= 0x20u;
                        }
                    }
                }
                break;
            case 0x1004:
                if (cur->size < sizeof(VoiceSendMatrixParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceSendMatrixParam* p = (VoiceSendMatrixParam*)cur;
                    if (p->sendIndex >= m_sendCount) {
                        if (err == 0) {
                            err = -31;
                        }
                    } else if (p->srcChannels == 0 || p->srcChannels != m_wave.channels || p->dstChannels == 0) {
                        if (err == 0) {
                            err = -33;
                        }
                    } else {
                        if (m_sends[p->sendIndex].busId == p->busId) {
                            if (m_sends[p->sendIndex].sendLevel != p->sendLevel) {
                                m_sends[p->sendIndex].sendLevel = p->sendLevel;
                                if ((m_cmdFlags & 1) == 0 && (m_stateFlags & 1) != 0) {
                                    m_cmdFlags |= (0x1000u << p->sendIndex);
                                }
                            }
                            uint32_t bytes = p->srcChannels * p->dstChannels * sizeof(float);
                            if (m_sends[p->sendIndex].busChannels != (int32_t)p->dstChannels) {
                                m_sends[p->sendIndex].busChannels = (int32_t)p->dstChannels;
                                memcpy(m_sends[p->sendIndex].matrix, p->matrix, bytes);
                                if ((m_cmdFlags & 1) == 0 && (m_stateFlags & 1) != 0) {
                                    m_cmdFlags |= (0x100000u << p->sendIndex);
                                }
                            } else if (memcmp(m_sends[p->sendIndex].matrix, p->matrix, bytes) != 0) {
                                memcpy(m_sends[p->sendIndex].matrix, p->matrix, bytes);
                                if ((m_cmdFlags & 1) == 0 && (m_stateFlags & 1) != 0) {
                                    m_cmdFlags |= (0x100000u << p->sendIndex);
                                }
                            }
                        } else {
                            m_sends[p->sendIndex].busId = p->busId;
                            m_sends[p->sendIndex].busChannels = (int32_t)p->dstChannels;
                            m_sends[p->sendIndex].sendLevel = p->sendLevel;
                            memcpy(m_sends[p->sendIndex].matrix, p->matrix, (size_t)(p->srcChannels * p->dstChannels) * sizeof(float));
                            if ((m_cmdFlags & 1) == 0 && (m_stateFlags & 1) != 0) {
                                m_cmdFlags |= (0x101000u << p->sendIndex);
                            }
                        }
                    }
                }
                break;
            case 0x1005:
                if (cur->size < sizeof(VoiceFilterParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceFilterParam* p = (VoiceFilterParam*)cur;
                    if (p->filterIndex >= m_filterCount) {
                        if (err == 0) {
                            err = -32;
                        }
                    } else {
                        m_filters[p->filterIndex].enabled = p->enabled;
                        m_filters[p->filterIndex].desc = p->desc;
                        if ((m_cmdFlags & 1) == 0 && (m_stateFlags & 1) != 0) {
                            m_cmdFlags |= (0x100u << p->filterIndex);
                        }
                    }
                }
                break;
            case 0x2000:
                if (cur->size < sizeof(VoiceAdpcmWaveParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceAdpcmWaveParam* p = (VoiceAdpcmWaveParam*)cur;
                    m_totalSamples = 0;
                    m_currentSample = 0;
                    m_sampleOffsetAdjust = 0;
                    if (p->data == NULL || p->dataSize == 0 || p->sampleRate == 0) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -24;
                        }
                    } else if (p->channels == 0 || p->channels > m_maxChannels) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -33;
                        }
                    } else if (p->blockAlign == 0 || p->dataSize % p->blockAlign != 0) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -24;
                        }
                    } else if (p->sampleCount > (p->dataSize / p->blockAlign) * p->samplesPerBlock) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -24;
                        }
                    } else if (p->playBegin >= p->sampleCount
                        || (p->loopBegin != 0xffffffffu && p->loopBegin >= p->sampleCount)) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -24;
                        }
                    } else {
                        m_wave.format = 0x1000;
                        m_wave.data = p->data;
                        m_wave.dataSize = p->dataSize;
                        m_wave.channels = p->channels;
                        m_wave.sampleRate = p->sampleRate;
                        m_wave.sampleCount = p->sampleCount;
                        m_wave.playBegin = p->playBegin;
                        m_wave.loopBegin = p->loopBegin;
                        m_wave.extraWord0 = p->blockAlign;
                        m_wave.extraWord1 = p->samplesPerBlock;
                        m_totalSamples = m_wave.sampleCount;
                        m_currentSample = m_wave.playBegin;
                        m_sampleOffsetAdjust = 0;
                        m_volume = 1.0f;
                        m_pitch = 1.0f;
                        for (uint32_t i = 0; i < m_sendCount; ++i) {
                            m_sends[i].activeBusId = -1;
                            m_sends[i].activeBusChannels = -1;
                            m_sends[i].busId = -1;
                            m_sends[i].busChannels = -1;
                            m_sends[i].sendLevel = 1.0f;
                            memset(m_sends[i].matrix, 0, (size_t)(m_maxChannels * 8) * sizeof(float));
                        }
                        for (uint32_t i = 0; i < m_filterCount; ++i) {
                            m_filters[i].enabled = 0;
                            m_filters[i].desc.Reset();
                        }
                        if ((m_stateFlags & 0x21) == 1) {
                            m_cmdFlags = 2;
                        }
                    }
                }
                break;
            case 0x2001:
                if (cur->size < sizeof(VoiceXwmaWaveParam)) {
                    if (err == 0) {
                        err = -1;
                    }
                } else {
                    VoiceXwmaWaveParam* p = (VoiceXwmaWaveParam*)cur;
                    m_totalSamples = 0;
                    m_currentSample = 0;
                    m_sampleOffsetAdjust = 0;
                    if (p->data == NULL || p->dataSize == 0 || p->sampleRate == 0) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -24;
                        }
                    } else if (p->channels == 0 || p->channels > m_maxChannels) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -33;
                        }
                    } else if (p->blockAlign == 0 || p->dataSize % p->blockAlign != 0) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -24;
                        }
                    } else if (p->playBegin >= p->sampleCount) {
                        memset(&m_wave, 0, 0x28);
                        if (err == 0) {
                            err = -24;
                        }
                    } else {
                        m_wave.format = 0x1001;
                        m_wave.data = p->data;
                        m_wave.dataSize = p->dataSize;
                        m_wave.channels = p->channels;
                        m_wave.sampleRate = p->sampleRate;
                        m_wave.sampleCount = p->sampleCount;
                        m_wave.playBegin = p->playBegin;
                        m_wave.loopBegin = 0xffffffffu;
                        m_wave.extraWord0 = p->formatTag;
                        m_wave.extraWord1 = p->blockAlign;
                        m_wave.avgBytesPerSec = p->avgBytesPerSec;
                        m_totalSamples = m_wave.sampleCount;
                        m_currentSample = m_wave.playBegin;
                        m_sampleOffsetAdjust = 0;
                        m_volume = 1.0f;
                        m_pitch = 1.0f;
                        m_autoFadeIn = false;
                        for (uint32_t i = 0; i < m_sendCount; ++i) {
                            m_sends[i].activeBusId = -1;
                            m_sends[i].activeBusChannels = -1;
                            m_sends[i].busId = -1;
                            m_sends[i].busChannels = -1;
                            m_sends[i].sendLevel = 1.0f;
                            memset(m_sends[i].matrix, 0, (size_t)(m_maxChannels * 8) * sizeof(float));
                        }
                        for (uint32_t i = 0; i < m_filterCount; ++i) {
                            m_filters[i].enabled = 0;
                            m_filters[i].desc.Reset();
                        }
                        if ((m_stateFlags & 0x21) == 1) {
                            m_cmdFlags = 2;
                        }
                    }
                }
                break;
            default:
                if (err == 0) {
                    err = -19;
                }
                break;
            }
        }
        next = cur->next;
        cur = next;
    } while (next != NULL);
    return err;
}

// FUNCTION: KTSL2 0x140387f70
int32_t MemoryVoice::Stop() {
    if ((m_cmdFlags & 2u) != 0) {
        return 0;
    } else if ((m_cmdFlags & 4u) != 0) {
        m_cmdFlags = 2;
    } else if ((m_stateFlags & 0x21u) == 1u) {
        m_cmdFlags = 2;
    } else {
        m_cmdFlags &= ~0x41u;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140387fb0
int32_t MemoryVoicePool::UpdateStates() {
    ScopedLock lock(m_lock);
    for (MemoryVoice* cur = m_activeList.m_head; cur != NULL; cur = cur->m_next) {
        if (cur->m_stateFlags != 0 || cur->m_cmdFlags != 0) {
            cur->UpdateState(m_mixer);
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x140388050
int32_t MemoryVoice::UpdateState(AudioMixer* mixer) {
    if (m_stateFlags == 0) {
        return 0;
    }
    if ((m_stateFlags & 0x40) != 0) {
        bool done = true;
        if (m_sourceVoice.m_cachedVoice != NULL && m_sourceVoice.m_cachedSubmitted) {
            XAUDIO2_VOICE_STATE st;
            st.BuffersQueued = 0;
            m_sourceVoice.m_cachedVoice->GetState(&st);
            done = (st.BuffersQueued == 0);
        }
        if (done) {
            m_sourceVoice.ReleaseVoice();
            m_stateFlags &= 2u;
        } else {
            if (m_sourceVoice.m_voice != NULL) {
                if (m_sourceVoice.m_voice != m_sourceVoice.m_cachedVoice || m_sourceVoice.m_cachedSubmitted) {
                    m_sourceVoice.m_voice->FlushSourceBuffers();
                }
            }
        }
        return 0;
    }
    if ((m_stateFlags & 2) != 0) {
        return 0;
    }

    XAUDIO2_VOICE_STATE state = { 0 };
    if (m_sourceVoice.m_voice != NULL) {
        m_sourceVoice.m_voice->GetState(&state);
        if (state.SamplesPlayed != 0) {
            state.SamplesPlayed -= m_sourceVoice.m_samplesOffset;
        }
    }

    uint32_t playing = m_callback.m_playing;
    uint32_t paused = (m_stateFlags >> 2) & 1;
    if ((m_stateFlags & 8) != 0) {
        if (playing != 0) {
            m_stateFlags &= ~8u;
            if (paused != 0) {
                if ((m_cmdFlags & 0x41) == 0x40) {
                    m_cmdFlags &= ~0x40u;
                }
            } else {
                if ((m_cmdFlags & 0x80) != 0) {
                    m_cmdFlags &= ~0x80u;
                }
            }
        } else if (state.SamplesPlayed > 0) {
            if ((m_cmdFlags & 1) == 0) {
                m_cmdFlags = 0;
            }
            m_stateFlags = 2;
        }
        return 0;
    }

    if (m_callback.m_fadeEnded != 0 && playing != 0) {
        if ((m_stateFlags & 0x30) != 0) {
            m_sourceVoice.Stop(0, m_sourceVoice.m_engine->m_operationSet);
            m_callback.m_playing = 0;
            playing = 0;
        }
        m_mutePending = false;
    }

    if (playing != 0) {
        if (m_mutePending) {
            if (mixer->m_engine->m_frameCount - m_muteFrame >= 1) {
                if ((m_stateFlags & 0x30) != 0) {
                    m_sourceVoice.Stop(0, m_sourceVoice.m_engine->m_operationSet);
                    m_callback.m_playing = 0;
                } else if ((m_stateFlags & 4) != 0) {
                    m_sourceVoice.Stop(0, m_sourceVoice.m_engine->m_operationSet);
                }
                m_mutePending = false;
            }
        }

        if (paused != 0) {
            if ((m_cmdFlags & 0x41) == 0x40) {
                m_cmdFlags &= ~0x40u;
            }
        } else {
            if ((m_cmdFlags & 0x80) != 0) {
                m_cmdFlags &= ~0x80u;
            }
        }

        uint64_t pos = m_wave.playBegin + state.SamplesPlayed;
        if (m_wave.loopBegin != 0xffffffffu) {
            if (pos >= m_totalSamples) {
                uint32_t loopLen = m_totalSamples - m_wave.loopBegin;
                pos = m_wave.loopBegin + (pos - m_wave.loopBegin) % loopLen;
            }
        } else {
            if (pos > m_totalSamples) {
                pos = m_totalSamples;
            }
        }
        m_currentSample = (uint32_t)pos;
        if (m_currentSample < m_sampleOffsetAdjust) {
            m_currentSample = 0;
        } else {
            m_currentSample -= m_sampleOffsetAdjust;
        }
    } else {
        if ((m_stateFlags & 0x30) != 0) {
            m_stateFlags = 0x40;
            if ((m_cmdFlags & 1) == 0) {
                m_cmdFlags = 0;
            }
        } else {
            m_currentSample = m_totalSamples;
            m_stateFlags = 0x42;
        }
    }
    return 0;
}

// =========================================================================
// OBJ 3-4 boundary helpers (0x1403883d0..0x140388575)
// =========================================================================

// FUNCTION: KTSL2 0x1403883d0
void VoiceCmdState::RequestFadeOut(VoiceCmdPacket* pkt, float fadeSec) {
    if (m_active && !m_stopping && !m_fadingOut) {
        pkt->flags |= 8u;
        pkt->fadeSec = fadeSec;
        m_fadingOut = true;
    }
}

// FUNCTION: KTSL2 0x140388400
void VoiceCmdState::RequestPause(VoiceCmdPacket* pkt) {
    if (m_active) {
        pkt->flags &= ~0x20u;
        pkt->flags |= 0x10u;
        m_paused = true;
    }
}

// FUNCTION: KTSL2 0x140388420
void VoiceCmdState::RequestResume(VoiceCmdPacket* pkt) {
    if (m_active) {
        pkt->flags &= ~0x10u;
        pkt->flags |= 0x20u;
        m_paused = false;
    }
}

// FUNCTION: KTSL2 0x140388440
void VoiceCmdState::RequestStop(VoiceCmdPacket* pkt) {
    if (m_active && !m_stopping) {
        pkt->flags = 4u;
        m_stopping = true;
    }
}

// FUNCTION: KTSL2 0x140388460
StreamFadeParam::StreamFadeParam(
    const EnvelopePointIn* fadeIn,
    uint32_t fadeInCnt,
    const EnvelopePointIn* fadeOut,
    uint32_t fadeOutCnt)
    : header(0x1001, sizeof(StreamFadeParam))
    , fadeInCount(0)
    , fadeOutCount(0)
{
    if (fadeInCnt != 0 && fadeIn != NULL && fadeInCnt <= 8) {
#pragma loop(no_vector)
        for (uint32_t i = 0; i < fadeInCnt; ++i) {
            fadeInPoints[i] = *(const StreamFadePoint*)&fadeIn[i];
        }
        fadeInCount = fadeInCnt;
    }
    if (fadeOutCnt != 0 && fadeOut != NULL && fadeOutCnt <= 8) {
#pragma loop(no_vector)
        for (uint32_t i = 0; i < fadeOutCnt; ++i) {
            fadeOutPoints[i] = *(const StreamFadePoint*)&fadeOut[i];
        }
        fadeOutCount = fadeOutCnt;
    }
}

// FUNCTION: KTSL2 0x140388570
void ClearOutPtr(void** outPtr) {
    memset(outPtr, 0, sizeof(*outPtr));
}

// =========================================================================
// OBJ 4: StreamVoicePool / StreamVoice / XAudio2SubmixVoice (0x140388580..0x14038e5fa)
// =========================================================================

static CriticalSectionLock g_StreamVoicePoolLock;

#pragma pack(push, 1)
struct StreamWaveFormatUnion {
    union {
        WAVEFORMATEX wfx;
        WAVEFORMATEXTENSIBLE wfxe;
        struct {
            WAVEFORMATEX wfx;
            uint16_t wSamplesPerBlock;
            uint16_t wNumCoef;
            int16_t aCoef[14];
        } adpcm;
    };
};
#pragma pack(pop)
static_assert(sizeof(StreamWaveFormatUnion) == 50, "StreamWaveFormatUnion size");

static const int16_t g_StreamAdpcmCoefs[14] = {
    256, 0,
    512, -256,
    0, 0,
    192, 64,
    240, 0,
    460, -208,
    392, -232
};

static const GUID kStreamSubtypePcm = {
    0x00000001, 0x0000, 0x0010, { 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 }
};

static const GUID kStreamSubtypeIeeeFloat = {
    0x00000003, 0x0000, 0x0010, { 0x80, 0x00, 0x00, 0xaa, 0x00, 0x38, 0x9b, 0x71 }
};

// FUNCTION: KTSL2 0x140388580
StreamVoicePool::StreamVoicePool(void* workBuf, AudioMixer* mixer)
    : m_workBuf(workBuf)
    , m_mixer(mixer)
    , m_voices(NULL)
    , m_voiceCount(0)
{
}

// FUNCTION: KTSL2 0x140388670
StreamVoice::StreamVoice(void* workBuf, XAudioEngine* engine, uint32_t maxStreams, uint32_t maxChannels)
    : m_workBuf(workBuf)
    , m_sourceVoice(engine)
    , m_submixVoice(engine)
    , m_cmdFlags(0)
    , m_stateFlags(0)
    , m_maxChannels(maxChannels)
    , m_maxStreams(maxStreams)
    , m_buffers(NULL)
    , m_bufferCount(0)
    , m_writeIdx(0)
    , m_submittedCount(0)
    , m_queuedCount(0)
    , m_eos(false)
    , m_samplesPlayed(0)
    , m_volume(0.0f)
    , m_pitch(1.0f)
    , m_fadeInCount(0)
    , m_fadeOutCount(0)
    , m_stopFadeOverride(-1.0f)
    , m_autoFadeIn(false)
    , m_waitFirstBuffer(false)
    , m_mutePending(false)
    , m_sendCount(0)
    , m_sends(NULL)
    , m_sendDescs(NULL)
    , m_meterStorage(NULL)
    , m_filterCount(0)
    , m_filters(NULL)
{
    m_wave.format = 0;
}

// FUNCTION: KTSL2 0x140388880
StreamVoicePool::~StreamVoicePool() {
}

// FUNCTION: KTSL2 0x140388910
StreamVoice::~StreamVoice() {
}

// FUNCTION: KTSL2 0x140388a00
XAudio2StreamSourceVoice::~XAudio2StreamSourceVoice() {
    DestroyVoice();
}

// FUNCTION: KTSL2 0x140388e10
template <>
bool IntrusiveList<StreamVoicePool>::PushBack(StreamVoicePool* item) {
    if (item == NULL || item->m_prev != NULL || item->m_next != NULL) {
        return false;
    }
    if (m_tail != NULL) {
        item->m_prev = m_tail;
        m_tail->m_next = item;
    } else {
        m_head = item;
    }
    m_tail = item;
    ++m_count;
    return true;
}

// FUNCTION: KTSL2 0x140388e70
int32_t StreamVoice::SubmitBuffers(MixerParamHeader* param, bool isEndOfStream) {
    if (param == NULL) {
        return -1;
    }
    if ((m_stateFlags & 1u) == 0) {
        return -46;
    }
    if (m_eos) {
        return -49;
    }
    uint32_t freeSlots = m_bufferCount - m_submittedCount - m_queuedCount;
    uint32_t writeIdx = m_writeIdx;
    uint32_t added = 0;
    while (param != NULL) {
        if (freeSlots == 0) {
            return -47;
        }
        switch (m_wave.format) {
        case 3:
        case 5:
        case 6:
        case 8:
        case 9:
        case 11:
        case 12: {
            if (param->id != 0x1000 || param->size < 0x20) {
                return -22;
            }
            StreamPcmBufferParam* p = (StreamPcmBufferParam*)param;
            if (p->data == NULL || (p->audioBytes % m_wave.ext.formatTag) != 0) {
                return -48;
            }
            m_buffers[writeIdx].state = 1;
            m_buffers[writeIdx].data = p->data;
            m_buffers[writeIdx].audioBytes = p->audioBytes;
            m_buffers[writeIdx].playBegin = 0;
            m_buffers[writeIdx].playLength = p->audioBytes / m_wave.ext.formatTag;
            m_buffers[writeIdx].xwmaDecodedBytes = 0;
            break;
        }
        case 0x1002: {
            if (param->id != 0x2000 || param->size < 0x38) {
                return -22;
            }
            StreamXwmaBufferParam* p = (StreamXwmaBufferParam*)param;
            if (p->data == NULL || (p->audioBytes % m_wave.ext.blockAlign) != 0) {
                return -48;
            }
            m_buffers[writeIdx].state = 1;
            m_buffers[writeIdx].data = p->data;
            m_buffers[writeIdx].audioBytes = p->audioBytes;
            m_buffers[writeIdx].playBegin = p->playBegin;
            m_buffers[writeIdx].playLength = p->playLength;
            m_buffers[writeIdx].xwmaDecodedBytes = p->decodedBytes;
            break;
        }
        default:
            return -37;
        }
        writeIdx = (writeIdx + 1) % m_bufferCount;
        --freeSlots;
        ++added;
        param = param->next;
    }
    m_queuedCount += added;
    m_writeIdx = writeIdx;
    if (isEndOfStream) {
        m_eos = true;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403891b0
int32_t StreamVoicePool::ApplyVoice(StreamVoice* voice) {
    ScopedLock lock(m_lock);
    if (!m_activeList.Contains(voice)) {
        return -1;
    }
    if (voice->m_cmdFlags == 0 && voice->m_streamVolDirtyMask == 0) {
        return 0;
    }
    return voice->Apply(m_mixer);
}

// FUNCTION: KTSL2 0x140389270
int32_t StreamVoicePool::ApplyCommands() {
    ScopedLock lock(m_lock);
    StreamVoice* cur = m_activeList.m_head;
    while (cur != NULL) {
        if (cur->m_cmdFlags != 0 || cur->m_streamVolDirtyMask != 0) {
            cur->Apply(m_mixer);
        }
        cur = cur->m_next;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038aee0
static __declspec(noinline) void ScaleAndReorderMatrix(
    float* dst,
    const float* src,
    uint32_t srcChannels,
    uint32_t dstChannels,
    uint32_t channelOrder,
    float scale)
{
    if (channelOrder == 1) {
        switch (srcChannels) {
        case 6:
            for (uint32_t i = 0; i < dstChannels; ++i) {
                dst[0] = src[0] * scale;
                dst[1] = src[2] * scale;
                dst[2] = src[1] * scale;
                dst[3] = src[4] * scale;
                dst[4] = src[5] * scale;
                dst[5] = src[3] * scale;
                src += 6;
                dst += 6;
            }
            return;
        case 8:
            for (uint32_t i = 0; i < dstChannels; ++i) {
                dst[0] = src[0] * scale;
                dst[1] = src[2] * scale;
                dst[2] = src[1] * scale;
                dst[3] = src[4] * scale;
                dst[4] = src[5] * scale;
                dst[5] = src[6] * scale;
                dst[6] = src[7] * scale;
                dst[7] = src[3] * scale;
                src += 8;
                dst += 8;
            }
            return;
        default:
            break;
        }
    }
    uint32_t count = srcChannels * dstChannels;
    for (uint32_t i = 0; i < count; ++i) {
        *dst++ = *src++ * scale;
    }
}

// FUNCTION: KTSL2 0x140389310
int32_t StreamVoice::Apply(AudioMixer* mixer) {
    float sampleRate = mixer->GetSampleRateFloat();
    if ((m_stateFlags & 0x40u) != 0) {
        return 0;
    }

    if ((m_cmdFlags & 1u) != 0) {
        bool startPaused = ((m_cmdFlags >> 6) & 1u) != 0;
        m_cmdFlags = 0;
        m_streamVolDirtyMask = 0;

        uint32_t validSends = 0;
        for (uint32_t i = 0; i < m_sendCount; ++i) {
            IBusNode* bus = NULL;
            int32_t busIdx = m_sends[i].busId;
            if (busIdx != -1 && mixer->GetBus((uint32_t)busIdx, &bus) == 0) {
                if (bus->GetChannelCount() == (uint32_t)m_sends[i].busChannels) {
                    m_sendDescs[validSends].Flags = 0;
                    m_sendDescs[validSends].pOutputVoice = (IXAudio2Voice*)bus->m_xaudioVoice;
                    ++validSends;
                }
            }
        }
        if (validSends == 0) {
            m_stateFlags = 2;
            return -5;
        }

        StreamWaveFormatUnion fmtBuf = {};
        uint16_t totalCh = (uint16_t)(m_wave.channels * m_wave.streamCount);
        fmtBuf.wfx.nChannels = totalCh;
        fmtBuf.wfx.nSamplesPerSec = m_wave.sampleRate;
        switch (m_wave.format) {
        case 3:
        case 5:
            fmtBuf.wfxe.Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
            fmtBuf.wfxe.Format.wBitsPerSample = 16;
            fmtBuf.wfxe.Format.cbSize = 22;
            fmtBuf.wfxe.Format.nBlockAlign = (uint16_t)(totalCh * 2);
            fmtBuf.wfxe.Format.nAvgBytesPerSec = (uint32_t)fmtBuf.wfxe.Format.nBlockAlign * m_wave.sampleRate;
            fmtBuf.wfxe.Samples.wValidBitsPerSample = (m_wave.ext.blockAlign != 0) ? m_wave.ext.blockAlign : 16;
            fmtBuf.wfxe.SubFormat = kStreamSubtypePcm;
            break;
        case 6:
        case 8:
            fmtBuf.wfxe.Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
            fmtBuf.wfxe.Format.wBitsPerSample = 24;
            fmtBuf.wfxe.Format.cbSize = 22;
            fmtBuf.wfxe.Format.nBlockAlign = (uint16_t)(totalCh * 3);
            fmtBuf.wfxe.Format.nAvgBytesPerSec = (uint32_t)fmtBuf.wfxe.Format.nBlockAlign * m_wave.sampleRate;
            fmtBuf.wfxe.Samples.wValidBitsPerSample = (m_wave.ext.blockAlign != 0) ? m_wave.ext.blockAlign : 24;
            fmtBuf.wfxe.SubFormat = kStreamSubtypePcm;
            break;
        case 9:
        case 11:
            fmtBuf.wfxe.Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
            fmtBuf.wfxe.Format.wBitsPerSample = 32;
            fmtBuf.wfxe.Format.cbSize = 22;
            fmtBuf.wfxe.Format.nBlockAlign = (uint16_t)(totalCh * 4);
            fmtBuf.wfxe.Format.nAvgBytesPerSec = (uint32_t)fmtBuf.wfxe.Format.nBlockAlign * m_wave.sampleRate;
            fmtBuf.wfxe.Samples.wValidBitsPerSample = (m_wave.ext.blockAlign != 0) ? m_wave.ext.blockAlign : 32;
            fmtBuf.wfxe.SubFormat = kStreamSubtypePcm;
            break;
        case 12:
            fmtBuf.wfxe.Format.wFormatTag = WAVE_FORMAT_EXTENSIBLE;
            fmtBuf.wfxe.Format.wBitsPerSample = 32;
            fmtBuf.wfxe.Format.cbSize = 22;
            fmtBuf.wfxe.Format.nBlockAlign = (uint16_t)(totalCh * 4);
            fmtBuf.wfxe.Format.nAvgBytesPerSec = (uint32_t)fmtBuf.wfxe.Format.nBlockAlign * m_wave.sampleRate;
            fmtBuf.wfxe.Samples.wValidBitsPerSample = 32;
            fmtBuf.wfxe.SubFormat = kStreamSubtypeIeeeFloat;
            break;
        case 0x1001:
            fmtBuf.adpcm.wfx.wFormatTag = 2;
            fmtBuf.adpcm.wfx.wBitsPerSample = 4;
            fmtBuf.adpcm.wfx.cbSize = 32;
            fmtBuf.adpcm.wfx.nBlockAlign = m_wave.ext.formatTag;
            fmtBuf.adpcm.wfx.nAvgBytesPerSec = (uint32_t)m_wave.ext.formatTag * m_wave.sampleRate / m_wave.ext.blockAlign;
            fmtBuf.adpcm.wSamplesPerBlock = m_wave.ext.blockAlign;
            fmtBuf.adpcm.wNumCoef = 7;
            memcpy(fmtBuf.adpcm.aCoef, g_StreamAdpcmCoefs, sizeof(g_StreamAdpcmCoefs));
            break;
        case 0x1002:
            fmtBuf.wfxe.Format.wFormatTag = m_wave.ext.formatTag;
            fmtBuf.wfxe.Format.wBitsPerSample = m_wave.ext.bitsPerSample;
            fmtBuf.wfxe.Format.nBlockAlign = m_wave.ext.blockAlign;
            fmtBuf.wfxe.Format.nAvgBytesPerSec = m_wave.ext.avgBytesPerSec;
            if (fmtBuf.wfxe.Format.wFormatTag == WAVE_FORMAT_EXTENSIBLE) {
                fmtBuf.wfxe.Format.cbSize = 22;
                fmtBuf.wfxe.Samples.wValidBitsPerSample = m_wave.ext.validBits;
                fmtBuf.wfxe.SubFormat = m_wave.ext.subFormat;
            }
            break;
        default:
            return -37;
        }

        XAUDIO2_VOICE_SENDS sendList;
        sendList.SendCount = validSends;
        sendList.pSends = m_sendDescs;

        if (m_wave.streamCount > 1) {
            if (FAILED(m_submixVoice.CreateSubmixVoice(m_wave.channels, 0, 0, 0, NULL))) {
                m_stateFlags = 2;
                return -5;
            }
            m_submixVoice.SetOutputVoices(&sendList);
        }

        XAUDIO2_SEND_DESCRIPTOR submixSend;
        submixSend.Flags = 0;
        submixSend.pOutputVoice = m_submixVoice.m_voice;
        if (m_submixVoice.m_voice != NULL) {
            sendList.SendCount = 1;
            sendList.pSends = &submixSend;
        }

        m_sourceVoice.DestroyVoice();
        XAudioEngine* eng = m_sourceVoice.m_engine;
        if (eng->m_deviceInvalid != 0) {
            m_stateFlags = 2;
            m_submixVoice.DestroyVoice();
            return -5;
        }
        if (eng->m_xaudio2 != NULL) {
            ((IXAudio2*)eng->m_xaudio2)->AddRef();
        }
        HRESULT hr = ((IXAudio2*)eng->m_xaudio2)->CreateSourceVoice(
            &m_sourceVoice.m_voice,
            &fmtBuf.wfx,
            0,
            2.0f,
            &m_callback,
            &sendList,
            NULL);
        if (FAILED(hr)) {
            m_stateFlags = 2;
            m_submixVoice.DestroyVoice();
            return -5;
        }
        m_sourceVoice.m_samplesOffset = 0;

        {
            EffectDescHolder effectDescs[6];
            uint32_t effectCount = 0;

            if (m_meterStorage != NULL) {
                MeterXapo* meter = new (m_meterStorage) MeterXapo();
                effectDescs[effectCount].pEffect = static_cast<IXAPO*>(meter);
                effectDescs[effectCount].InitialState = TRUE;
                effectDescs[effectCount].OutputChannels = m_wave.channels;
                m_meterEffectIdx = (int32_t)effectCount;
                ++effectCount;
            } else {
                m_meterEffectIdx = -1;
            }

            for (uint32_t i = 0; i < m_filterCount; ++i) {
                uintptr_t p = ((uintptr_t)&m_filters[i].xapoStorage[0] + 15) & ~(uintptr_t)15;
                FilterXapo* flt = new ((void*)p) FilterXapo();
                effectDescs[effectCount].pEffect = static_cast<IXAPO*>(flt);
                effectDescs[effectCount].InitialState = TRUE;
                effectDescs[effectCount].OutputChannels = m_wave.channels;
                m_filterEffectIdx[i] = (int32_t)effectCount;
                ++effectCount;
            }
            for (uint32_t i = m_filterCount; i < 4; ++i) {
                m_filterEffectIdx[i] = -1;
            }

            {
                uintptr_t p = ((uintptr_t)m_envelopeStorage + 7) & ~(uintptr_t)7;
                EnvelopeXapo* env = new ((void*)p) EnvelopeXapo(&m_envelopeGain, &StreamVoice::EnvelopeStateCallback, this);
                effectDescs[effectCount].pEffect = static_cast<IXAPO*>(env);
                effectDescs[effectCount].InitialState = TRUE;
                effectDescs[effectCount].OutputChannels = m_wave.channels;
                m_envelopeEffectIdx = (int32_t)effectCount;
                ++effectCount;
            }

            if (effectCount != 0) {
                XAUDIO2_EFFECT_CHAIN chain;
                chain.EffectCount = effectCount;
                chain.pEffectDescriptors = (XAUDIO2_EFFECT_DESCRIPTOR*)effectDescs;
                if (m_submixVoice.m_voice != NULL) {
                    m_submixVoice.SetEffectChain(&chain);
                } else {
                    m_sourceVoice.SetEffectChain(&chain);
                }
            }
        }

        if (m_submixVoice.m_voice != NULL) {
            uint32_t streamCount = m_wave.streamCount;
            uint32_t channels = m_wave.channels;
            uint32_t srcCh = channels * streamCount;
            float submixMatrix[128];
            memset(submixMatrix, 0, sizeof(float) * srcCh * channels);
            for (uint32_t s = 0; s < streamCount; ++s) {
                for (uint32_t c = 0; c < channels; ++c) {
                    submixMatrix[c * srcCh + s * channels + c] = 1.0f;
                }
            }
            m_sourceVoice.SetOutputMatrix(
                m_submixVoice.m_voice,
                srcCh,
                channels,
                submixMatrix,
                m_sourceVoice.m_engine->m_operationSet);
        }

        for (uint32_t i = 0; i < m_sendCount; ++i) {
            uint32_t srcCh = m_wave.channels;
            uint32_t dstCh = m_sends[i].busChannels;
            IBusNode* bus = NULL;
            int32_t busIdx = m_sends[i].busId;
            if (busIdx != -1 && mixer->GetBus((uint32_t)busIdx, &bus) == 0) {
                if (bus->GetChannelCount() == (uint32_t)dstCh && srcCh * dstCh <= 64) {
                    m_sends[i].activeBusId = m_sends[i].busId;
                    m_sends[i].activeBusChannels = dstCh;
                    float scaled[64];
                    ScaleAndReorderMatrix(
                        scaled,
                        m_sends[i].matrix,
                        srcCh,
                        dstCh,
                        m_wave.channelOrder,
                        m_volume * m_sends[i].sendLevel);
                    IXAudio2Voice* dstVoice = (IXAudio2Voice*)bus->m_xaudioVoice;
                    if (m_submixVoice.m_voice != NULL) {
                        m_submixVoice.SetOutputMatrix(dstVoice, srcCh, dstCh, scaled, m_submixVoice.m_engine->m_operationSet);
                    } else {
                        m_sourceVoice.SetOutputMatrix(dstVoice, srcCh, dstCh, scaled, m_sourceVoice.m_engine->m_operationSet);
                    }
                }
            }
        }

        UpdateChannelVolumes();
        m_sourceVoice.SetFrequencyRatio(m_pitch, m_sourceVoice.m_engine->m_operationSet);

        m_fadeInParam.count = m_fadeInCount;
        if (m_autoFadeIn && m_fadeInCount == 0) {
            m_fadeInParam.count = 1;
            m_fadeInEnvPoints[0].durationSec = 0.005f;
            m_fadeInEnvPoints[0].gain = 1.0f;
        } else {
            for (uint32_t i = 0; i < m_fadeInCount; ++i) {
                float t = m_fadeInPoints[i].time;
                m_fadeInEnvPoints[i].durationSec = (t < 0.001f) ? 0.001f : t;
                m_fadeInEnvPoints[i].gain = m_fadeInPoints[i].gain;
            }
        }
        m_fadeInParam.mode = 0;
        m_fadeInParam.points = m_fadeInEnvPoints;
        if (m_submixVoice.m_voice != NULL) {
            m_submixVoice.SetEffectParameters((UINT32)m_envelopeEffectIdx, &m_fadeInParam, sizeof(EnvelopeParam), m_submixVoice.m_engine->m_operationSet);
        } else {
            m_sourceVoice.SetEffectParameters((UINT32)m_envelopeEffectIdx, &m_fadeInParam, sizeof(EnvelopeParam), m_sourceVoice.m_engine->m_operationSet);
        }
        m_envelopeGain = (!m_autoFadeIn && m_fadeInCount == 0) ? 1.0f : 0.0f;

        for (uint32_t i = 0; i < m_filterCount; ++i) {
            int32_t effIdx = m_filterEffectIdx[i];
            if (effIdx != -1) {
                VoiceFilterSlot* slot = &m_filters[i];
                if (!Platform_CalcBiquadFilterParams(&slot->xapoParams, &slot->desc, sampleRate)) {
                    Platform_ResetFilterParams(&slot->xapoParams);
                }
                if (m_submixVoice.m_voice != NULL) {
                    m_submixVoice.SetEffectParameters((UINT32)effIdx, &slot->xapoParams, sizeof(FilterParams), m_submixVoice.m_engine->m_operationSet);
                } else {
                    m_sourceVoice.SetEffectParameters((UINT32)effIdx, &slot->xapoParams, sizeof(FilterParams), m_sourceVoice.m_engine->m_operationSet);
                }
            }
        }

        m_writeIdx = 0;
        m_submittedCount = 0;
        m_queuedCount = 0;
        m_eos = false;
        m_bufferRetired = false;
        m_samplesPlayed = 0;
        m_totalSubmittedSamples = 0;
        for (uint32_t i = 0; i < m_bufferCount; ++i) {
            m_buffers[i].state = 0;
        }

        m_callback.m_isPlaying = true;
        m_callback.m_envelopeStopped = false;
        m_stateFlags = 1;
        m_waitFirstBuffer = true;
        m_mutePending = false;
        if (startPaused) {
            m_stateFlags |= 4u;
        }
        m_stopFadeOverride = -1.0f;
        return 0;
    }

    if ((m_cmdFlags & 8u) != 0) {
        m_cmdFlags &= ~8u;
    }

    if ((m_cmdFlags & 2u) != 0) {
        if ((m_stateFlags & 1u) != 0) {
            if (!m_waitFirstBuffer && (m_stateFlags & 4u) == 0) {
                m_fadeOutEnvPoints[0].durationSec = 0.005f;
                m_fadeOutEnvPoints[0].gain = 0.0f;
                m_fadeOutParam.mode = 1;
                m_fadeOutParam.count = 1;
                m_fadeOutParam.points = m_fadeOutEnvPoints;
                SetTargetEffectParameters((uint32_t)m_envelopeEffectIdx, &m_fadeOutParam, sizeof(EnvelopeParam));
            } else if (!m_mutePending) {
                m_sourceVoice.Stop(0, m_sourceVoice.m_engine->m_operationSet);
                m_sourceVoice.FlushSourceBuffers();
                m_callback.m_isPlaying = false;
            }
            m_stateFlags = 0x21;
            m_cmdFlags &= ~0xc6u;
        } else {
            m_stateFlags = 0;
            m_streamVolDirtyMask = 0;
            m_cmdFlags = 0;
            return 0;
        }
    } else if ((m_cmdFlags & 4u) != 0) {
        if ((m_stateFlags & 0x31u) == 1u) {
            if (m_waitFirstBuffer) {
                m_fadeOutParam.count = 0;
            } else if (m_stopFadeOverride >= 0.0f) {
                if (m_stopFadeOverride < 0.001f) {
                    m_fadeOutParam.count = 0;
                } else {
                    m_fadeOutEnvPoints[0].durationSec = m_stopFadeOverride;
                    m_fadeOutEnvPoints[0].gain = 0.0f;
                    m_fadeOutParam.count = 1;
                }
            } else {
                m_fadeOutParam.count = m_fadeOutCount;
                for (uint32_t i = 0; i < m_fadeOutCount; ++i) {
                    float t = m_fadeOutPoints[i].time;
                    m_fadeOutEnvPoints[i].durationSec = (t < 0.001f) ? 0.001f : t;
                    m_fadeOutEnvPoints[i].gain = m_fadeOutPoints[i].gain;
                }
            }
            if (m_fadeOutParam.count != 0) {
                m_fadeOutParam.mode = 1;
                m_fadeOutParam.points = m_fadeOutEnvPoints;
                SetTargetEffectParameters((uint32_t)m_envelopeEffectIdx, &m_fadeOutParam, sizeof(EnvelopeParam));
            } else if (!m_waitFirstBuffer && (m_stateFlags & 4u) == 0) {
                m_fadeOutEnvPoints[0].durationSec = 0.005f;
                m_fadeOutEnvPoints[0].gain = 0.0f;
                m_fadeOutParam.count = 1;
                m_fadeOutParam.mode = 1;
                m_fadeOutParam.points = m_fadeOutEnvPoints;
                SetTargetEffectParameters((uint32_t)m_envelopeEffectIdx, &m_fadeOutParam, sizeof(EnvelopeParam));
            } else if (!m_mutePending) {
                m_sourceVoice.Stop(0, m_sourceVoice.m_engine->m_operationSet);
                m_sourceVoice.FlushSourceBuffers();
                m_callback.m_isPlaying = false;
            }
            m_stateFlags = (m_stateFlags & ~8u) | 0x10u;
        }
        m_cmdFlags &= ~0x0cu;
    }

    if ((m_cmdFlags & 0x40u) != 0) {
        if ((m_stateFlags & 0x25u) == 1u) {
            if (!m_waitFirstBuffer) {
                m_sourceVoice.SetVolume(0.0f, m_sourceVoice.m_engine->m_operationSet);
                m_mutePending = true;
                m_muteFrame = mixer->m_engine->m_frameCount;
            }
            m_stateFlags |= 4u;
        }
        m_cmdFlags &= ~0x40u;
    } else if ((m_cmdFlags & 0x80u) != 0) {
        if ((m_stateFlags & 4u) != 0) {
            if (!m_waitFirstBuffer) {
                m_sourceVoice.SetVolume(1.0f, m_sourceVoice.m_engine->m_operationSet);
                m_sourceVoice.Start(0, m_sourceVoice.m_engine->m_operationSet);
            }
            m_mutePending = false;
            m_stateFlags &= ~4u;
        }
        m_cmdFlags &= ~0x80u;
    }

    bool sendDestChanged = false;
    for (uint32_t i = 0; i < m_sendCount; ++i) {
        if ((m_cmdFlags & (0x100000u << i)) != 0) {
            if (m_sends[i].activeBusId != m_sends[i].busId) {
                sendDestChanged = true;
                break;
            }
        }
    }

    if (sendDestChanged) {
        uint32_t validSends = 0;
        for (uint32_t i = 0; i < m_sendCount; ++i) {
            IBusNode* bus = NULL;
            int32_t busIdx = m_sends[i].busId;
            if (busIdx != -1 && mixer->GetBus((uint32_t)busIdx, &bus) == 0) {
                if (bus->GetChannelCount() == (uint32_t)m_sends[i].busChannels) {
                    m_sendDescs[validSends].Flags = 0;
                    m_sendDescs[validSends].pOutputVoice = (IXAudio2Voice*)bus->m_xaudioVoice;
                    ++validSends;
                }
            }
        }
        if (validSends != 0) {
            XAUDIO2_VOICE_SENDS sendList;
            sendList.SendCount = validSends;
            sendList.pSends = m_sendDescs;
            if (m_submixVoice.m_voice != NULL) {
                m_submixVoice.SetOutputVoices(&sendList);
            } else {
                m_sourceVoice.SetOutputVoices(&sendList);
            }
            for (uint32_t i = 0; i < m_sendCount; ++i) {
                float streamScale = (m_submixVoice.m_voice != NULL) ? 1.0f : m_streamVolumes[0];
                uint32_t srcCh = m_wave.channels;
                uint32_t dstCh = m_sends[i].busChannels;
                IBusNode* bus = NULL;
                int32_t busIdx = m_sends[i].busId;
                if (busIdx != -1 && mixer->GetBus((uint32_t)busIdx, &bus) == 0) {
                    if (bus->GetChannelCount() == (uint32_t)dstCh && srcCh * dstCh <= 64) {
                        float scaled[64];
                        ScaleAndReorderMatrix(
                            scaled,
                            m_sends[i].matrix,
                            srcCh,
                            dstCh,
                            m_wave.channelOrder,
                            m_sends[i].sendLevel * m_volume * streamScale);
                        IXAudio2Voice* dstVoice = (IXAudio2Voice*)bus->m_xaudioVoice;
                        if (m_submixVoice.m_voice != NULL) {
                            m_submixVoice.SetOutputMatrix(dstVoice, srcCh, dstCh, scaled, m_submixVoice.m_engine->m_operationSet);
                        } else {
                            m_sourceVoice.SetOutputMatrix(dstVoice, srcCh, dstCh, scaled, m_sourceVoice.m_engine->m_operationSet);
                        }
                    }
                }
            }
        } else {
            XAUDIO2_VOICE_SENDS emptyList;
            emptyList.SendCount = 0;
            emptyList.pSends = NULL;
            if (m_submixVoice.m_voice != NULL) {
                m_submixVoice.SetOutputVoices(&emptyList);
            } else {
                m_sourceVoice.SetOutputVoices(&emptyList);
            }
        }
    } else {
        for (uint32_t i = 0; i < m_sendCount; ++i) {
            if (((m_cmdFlags >> i) & 0x101000u) != 0) {
                uint32_t srcCh = m_wave.channels;
                uint32_t dstCh = m_sends[i].busChannels;
                IBusNode* bus = NULL;
                int32_t busIdx = m_sends[i].busId;
                if (busIdx != -1 && mixer->GetBus((uint32_t)busIdx, &bus) == 0) {
                    if (bus->GetChannelCount() == (uint32_t)dstCh && srcCh * dstCh <= 64) {
                        float scaled[64];
                        ScaleAndReorderMatrix(
                            scaled,
                            m_sends[i].matrix,
                            srcCh,
                            dstCh,
                            m_wave.channelOrder,
                            m_sends[i].sendLevel * m_volume);
                        IXAudio2Voice* dstVoice = (IXAudio2Voice*)bus->m_xaudioVoice;
                        if (m_submixVoice.m_voice != NULL) {
                            m_submixVoice.SetOutputMatrix(dstVoice, srcCh, dstCh, scaled, m_submixVoice.m_engine->m_operationSet);
                        } else {
                            m_sourceVoice.SetOutputMatrix(dstVoice, srcCh, dstCh, scaled, m_sourceVoice.m_engine->m_operationSet);
                        }
                    }
                }
            }
        }
    }

    if ((m_streamVolDirtyMask & 0xffu) != 0) {
        UpdateChannelVolumes();
    }
    m_cmdFlags &= 0xf0000fffu;
    m_streamVolDirtyMask &= ~0xffu;

    if ((m_cmdFlags & 0x20u) != 0) {
        m_sourceVoice.SetFrequencyRatio(m_pitch, m_sourceVoice.m_engine->m_operationSet);
        m_cmdFlags &= ~0x20u;
    }

    if ((m_cmdFlags & 0xf00u) != 0) {
        for (uint32_t i = 0; i < m_filterCount; ++i) {
            if ((m_cmdFlags & (0x100u << i)) != 0) {
                int32_t effIdx = m_filterEffectIdx[i];
                if (effIdx != -1) {
                    VoiceFilterSlot* slot = &m_filters[i];
                    if (!Platform_CalcBiquadFilterParams(&slot->xapoParams, &slot->desc, sampleRate)) {
                        Platform_ResetFilterParams(&slot->xapoParams);
                    }
                    if (m_submixVoice.m_voice != NULL) {
                        m_submixVoice.SetEffectParameters((UINT32)effIdx, &slot->xapoParams, sizeof(FilterParams), m_submixVoice.m_engine->m_operationSet);
                    } else {
                        m_sourceVoice.SetEffectParameters((UINT32)effIdx, &slot->xapoParams, sizeof(FilterParams), m_sourceVoice.m_engine->m_operationSet);
                    }
                }
            }
        }
        m_cmdFlags &= ~0xf00u;
    }

    return 0;
}

// FUNCTION: KTSL2 0x14038a9f0
int32_t CreateStreamVoicePool(const StreamVoicePoolConfig* cfg, void* workBuf, StreamVoicePool** outPool) {
    if (outPool == NULL) {
        return -1;
    }
    uintptr_t aligned = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    StreamVoicePool* pool = new ((void*)aligned) StreamVoicePool(workBuf, cfg->mixer);
    int32_t err = pool->Initialize(cfg, (char*)workBuf + 0xb8);
    if (err != 0) {
        pool->~StreamVoicePool();
        return err;
    }
    *outPool = pool;
    return 0;
}

// FUNCTION: KTSL2 0x14038aaa0
int32_t CreateStreamVoice(const StreamVoicePoolConfig* cfg, void* workBuf, StreamVoice** outVoice) {
    if (outVoice == NULL) {
        return -1;
    }
    uintptr_t aligned = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    XAudioEngine* eng = cfg->mixer->m_engine;
    StreamVoice* voice = new ((void*)aligned) StreamVoice(
        workBuf,
        eng,
        cfg->maxStreams,
        cfg->maxChannels);
    int32_t err = voice->Initialize(cfg, (char*)workBuf + 0x408);
    if (err != 0) {
        voice->~StreamVoice();
        return err;
    }
    *outVoice = voice;
    return 0;
}

// FUNCTION: KTSL2 0x14038ab70
HRESULT XAudio2SubmixVoice::CreateSubmixVoice(
    uint32_t inputChannels,
    uint32_t inputSampleRate,
    uint32_t flags,
    uint32_t processingStage,
    const XAUDIO2_EFFECT_CHAIN* effectChain)
{
    DestroyVoice();
    if (inputSampleRate == 0) {
        inputSampleRate = m_engine->m_sampleRate;
    }
    auto* eng = m_engine;
    XAUDIO2_VOICE_SENDS emptySends;
    emptySends.SendCount = 0;
    emptySends.pSends = NULL;
    IXAudio2* xa = (IXAudio2*)eng->m_xaudio2;
    if (xa != NULL) {
        xa->AddRef();
    }
    return ((IXAudio2*)eng->m_xaudio2)->CreateSubmixVoice(
        &m_voice,
        inputChannels,
        inputSampleRate,
        flags,
        processingStage,
        &emptySends,
        effectChain);
}

// FUNCTION: KTSL2 0x14038ac70
int32_t CreateGlobalStreamVoicePool(
    const StreamVoicePoolConfig* cfg,
    void* workBuf,
    uint32_t workBufSize,
    StreamVoicePool** outPool)
{
    if (outPool == NULL) {
        return -1;
    }
    if (cfg->structSize != 0x28) {
        return -1;
    }
    int32_t reqSize = GetStreamVoicePoolMemorySizeInner(cfg);
    if (reqSize < 0) {
        return reqSize;
    }
    if (workBuf == NULL || workBufSize < (uint32_t)reqSize) {
        return -7;
    }
    ScopedLock globalLock(g_StreamVoicePoolLock);
    AudioMixer* mixer = cfg->mixer;
    ScopedLock mixerLock(mixer->m_lock);
    if (mixer->m_listB.m_count >= 16) {
        return -10;
    }
    StreamVoicePool* pool;
    int32_t err = CreateStreamVoicePool(cfg, workBuf, &pool);
    if (err != 0) {
        return err;
    }
    mixer->m_listB.PushBack(pool);
    *outPool = pool;
    return 0;
}

// FUNCTION: KTSL2 0x14038add0
int32_t StreamVoicePool::AcquireVoice(StreamVoice** outVoice) {
    if (outVoice == NULL) {
        return -1;
    }
    ScopedLock lock(m_lock);
    StreamVoice* voice = m_freeList.PopFront();
    if (voice == NULL) {
        return -11;
    }
    m_activeList.PushBack(voice);
    *outVoice = voice;
    return 0;
}

// FUNCTION: KTSL2 0x14038b610
int32_t DestroyStreamVoicePoolDirect(StreamVoicePool* pool, void** outBuf) {
    void* buf = pool->m_workBuf;
    int32_t err = pool->Finalize();
    if (err != 0) {
        return err;
    }
    pool->~StreamVoicePool();
    if (outBuf != NULL) {
        *outBuf = buf;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038b670
int32_t DestroyStreamVoiceDirect(StreamVoice* voice, void** outBuf) {
    void* buf = voice->m_workBuf;
    int32_t err = voice->Finalize();
    if (err != 0) {
        return err;
    }
    voice->~StreamVoice();
    if (outBuf != NULL) {
        *outBuf = buf;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038b6d0
int32_t DestroyGlobalStreamVoicePool(StreamVoicePool* pool, void** outBuf) {
    if (pool == NULL) {
        return -1;
    }
    ScopedLock globalLock(g_StreamVoicePoolLock);
    AudioMixer* mixer = pool->m_mixer;
    ScopedLock mixerLock(mixer->m_lock);
    mixer->m_listB.Remove(pool);
    void* buf = pool->m_workBuf;
    int32_t err = pool->Finalize();
    if (err != 0) {
        return err;
    }
    pool->~StreamVoicePool();
    if (outBuf != NULL) {
        *outBuf = buf;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038b7e0
int32_t StreamVoicePool::ReleaseVoice(StreamVoice* voice) {
    if (voice == NULL) {
        return -1;
    }
    ScopedLock lock(m_lock);
    StreamVoice* cur = m_activeList.m_head;
    while (cur != NULL) {
        if (cur == voice) {
            m_activeList.Remove(voice);
            m_freeList.PushBack(voice);
            return 0;
        }
        cur = cur->m_next;
    }
    return -1;
}

// FUNCTION: KTSL2 0x14038b8d0
int32_t StreamVoicePool::Finalize() {
    ScopedLock lock(m_lock);
    while (m_freeList.m_count > 0) {
        m_freeList.PopFront();
    }
    for (uint32_t i = 0; i < m_voiceCount; ++i) {
        StreamVoice* v = m_voices[i];
        if (v->Finalize() == 0) {
            v->~StreamVoice();
        }
    }
    m_activeList.m_tail = NULL;
    m_activeList.m_head = NULL;
    m_activeList.m_count = 0;
    m_freeList.m_tail = NULL;
    m_freeList.m_head = NULL;
    m_freeList.m_count = 0;
    m_voices = NULL;
    m_voiceCount = 0;
    return 0;
}

// FUNCTION: KTSL2 0x14038ba20
int32_t StreamVoice::Finalize() {
    m_sourceVoice.DestroyVoice();
    m_stateFlags = 0;
    m_streamVolDirtyMask = 0;
    m_cmdFlags = 0;
    m_buffers = NULL;
    m_bufferCount = 0;
    m_writeIdx = 0;
    m_submittedCount = 0;
    m_queuedCount = 0;
    m_eos = false;
    m_bufferRetired = false;
    m_samplesPlayed = 0;
    memset(&m_wave, 0, sizeof(m_wave));
    m_volume = 0.0f;
    for (int i = 0; i < 8; ++i) {
        m_streamVolumes[i] = 0.0f;
    }
    m_pitch = 1.0f;
    memset(m_fadeInPoints, 0, 0x80);
    m_fadeInCount = 0;
    m_fadeOutCount = 0;
    m_stopFadeOverride = -1.0f;
    m_autoFadeIn = false;
    m_waitFirstBuffer = false;
    m_mutePending = false;
    m_sendCount = 0;
    m_sends = NULL;
    m_filterCount = 0;
    m_filters = NULL;
    return 0;
}

// FUNCTION: KTSL2 0x14038bb70
int32_t StreamVoice::GetState(MixerParamHeader* param) {
    if (param == NULL) {
        return -1;
    }
    int32_t result = 0;
    MixerParamHeader* cur = param;
    MixerParamHeader* next;
    do {
        uint32_t id = cur->id;
        uint32_t group = id & 0xf000u;
        if (group != 0x1000u && group != 0x2000u) {
            if (result == 0) {
                result = -20;
            }
        } else {
            switch (id) {
            case 0x1000u: {
                if (cur->size < 0x28u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                StreamStateParam* p = (StreamStateParam*)cur;
                uint32_t st = m_stateFlags;
                p->stateFlags = st;
                uint32_t cmd = m_cmdFlags;
                if ((cmd & 1u) != 0) {
                    p->stateFlags = st | 9u;
                } else if ((cmd & 4u) != 0) {
                    p->stateFlags = st | 0x10u;
                } else if ((cmd & 2u) != 0) {
                    p->stateFlags = st | 0x20u;
                }
                if ((m_cmdFlags & 0x40u) != 0) {
                    p->stateFlags |= 4u;
                } else if ((m_cmdFlags & 0x80u) != 0) {
                    p->stateFlags &= ~4u;
                }
                uint32_t activeBufs = m_queuedCount + m_submittedCount;
                if (m_wave.format == 0x1002 && m_bufferRetired && activeBufs < m_bufferCount) {
                    ++activeBufs;
                }
                p->activeBuffers = activeBufs;
                p->samplesPlayed = m_samplesPlayed;
                p->envelopeGain = m_envelopeGain;
                break;
            }
            case 0x1001u: {
                if (cur->size < 0x50u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                StreamMeterParam* p = (StreamMeterParam*)cur;
                MeterParams meterOut = {};
                HRESULT hr = E_FAIL;
                if (m_meterEffectIdx != -1) {
                    if (m_submixVoice.m_voice != NULL) {
                        hr = m_submixVoice.GetEffectParameters((UINT32)m_meterEffectIdx, &meterOut, sizeof(meterOut));
                    } else {
                        hr = m_sourceVoice.GetEffectParameters((UINT32)m_meterEffectIdx, &meterOut, sizeof(meterOut));
                    }
                }
                memset(p->peakLevels, 0, sizeof(p->peakLevels));
                memset(p->rmsLevels, 0, sizeof(p->rmsLevels));
                if (SUCCEEDED(hr)) {
                    if (m_peakMeterEnabled) {
                        for (uint32_t c = 0; c < 8 && c < meterOut.channels; ++c) {
                            p->peakLevels[c] = meterOut.peak[c];
                        }
                    }
                    if (m_rmsMeterEnabled) {
                        for (uint32_t c = 0; c < 8 && c < meterOut.channels; ++c) {
                            p->rmsLevels[c] = meterOut.rms[c];
                        }
                    }
                }
                break;
            }
            default:
                if (result == 0) {
                    result = -21;
                }
                break;
            }
        }
        next = cur->next;
        cur = next;
    } while (next != NULL);
    return result;
}

// FUNCTION: KTSL2 0x14038be90
int32_t StreamVoice::GetProperty(MixerParamHeader* param) {
    if (param == NULL) {
        return -1;
    }
    int32_t result = 0;
    MixerParamHeader* cur = param;
    MixerParamHeader* next;
    do {
        uint32_t id = cur->id;
        uint32_t group = id & 0xf000u;
        if (group != 0x1000u && group != 0x2000u) {
            if (result == 0) {
                result = -18;
            }
        } else {
            switch (id) {
            case 0x1000u: {
                if (cur->size < 0x20u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                StreamPcmFormatParam* p = (StreamPcmFormatParam*)cur;
                p->format = m_wave.format;
                p->channels = m_wave.channels;
                p->sampleRate = m_wave.sampleRate;
                p->streamCount = m_wave.streamCount;
                break;
            }
            case 0x1001u: {
                if (cur->size < 0x98u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                StreamFadeParam* p = (StreamFadeParam*)cur;
                for (uint32_t i = 0; i < m_fadeInCount; ++i) {
                    p->fadeInPoints[i] = m_fadeInPoints[i];
                }
                for (uint32_t i = 0; i < m_fadeOutCount; ++i) {
                    p->fadeOutPoints[i] = m_fadeOutPoints[i];
                }
                p->fadeInCount = m_fadeInCount;
                p->fadeOutCount = m_fadeOutCount;
                break;
            }
            case 0x1002u: {
                if (cur->size < 0x18u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                VoiceFloatParam* p = (VoiceFloatParam*)cur;
                p->value = m_volume;
                break;
            }
            case 0x1003u: {
                if (cur->size < 0x18u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                VoiceFloatParam* p = (VoiceFloatParam*)cur;
                p->value = m_pitch;
                break;
            }
            case 0x1004u: {
                if (cur->size < 0x128u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                VoiceSendMatrixParam* p = (VoiceSendMatrixParam*)cur;
                if (p->sendIndex >= m_sendCount) {
                    p->busId = -1;
                    p->srcChannels = 0;
                    p->dstChannels = 0;
                    p->sendLevel = 0.0f;
                    if (result == 0) {
                        result = -31;
                    }
                    break;
                }
                uint32_t idx = p->sendIndex;
                p->busId = m_sends[idx].busId;
                p->srcChannels = m_wave.channels;
                p->dstChannels = m_sends[idx].busChannels;
                p->sendLevel = m_sends[idx].sendLevel;
                if (p->srcChannels != 0 && p->dstChannels != 0) {
                    memcpy(p->matrix, m_sends[idx].matrix, (size_t)p->dstChannels * (size_t)p->srcChannels * sizeof(float));
                }
                break;
            }
            case 0x1005u: {
                if (cur->size < 0x28u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                VoiceFilterParam* p = (VoiceFilterParam*)cur;
                if (p->filterIndex >= m_filterCount) {
                    p->enabled = 0;
                    p->desc.type = 0;
                    p->desc.freq = 1000.0f;
                    p->desc.q = 1.0f;
                    p->desc.gain = 1.0f;
                    if (result == 0) {
                        result = -32;
                    }
                    break;
                }
                uint32_t idx = p->filterIndex;
                p->enabled = m_filters[idx].enabled;
                p->desc = m_filters[idx].desc;
                break;
            }
            case 0x1006u: {
                if (cur->size < 0x18u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                StreamChannelVolumeParam* p = (StreamChannelVolumeParam*)cur;
                if (p->streamIndex >= m_maxStreams) {
                    p->volume = 0.0f;
                    if (result == 0) {
                        result = -35;
                    }
                    break;
                }
                p->volume = m_streamVolumes[p->streamIndex];
                break;
            }
            case 0x2000u: {
                if (cur->size < 0x30u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                StreamExtPcmFormatParam* p = (StreamExtPcmFormatParam*)cur;
                p->subType = 0x1000;
                p->channels = m_wave.channels;
                p->sampleRate = m_wave.sampleRate;
                p->streamCount = m_wave.streamCount;
                p->format = m_wave.format;
                p->validBits = m_wave.ext.blockAlign;
                p->field_28 = m_wave.field_10;
                p->channelOrder = m_wave.channelOrder;
                break;
            }
            case 0x2002u: {
                if (cur->size < 0x40u) {
                    if (result == 0) {
                        result = -1;
                    }
                    break;
                }
                StreamCustomWaveFormatParam* p = (StreamCustomWaveFormatParam*)cur;
                p->channels = m_wave.channels;
                p->sampleRate = m_wave.sampleRate;
                p->streamCount = m_wave.streamCount;
                p->fmtBlock = m_wave.ext;
                break;
            }
            default:
                if (result == 0) {
                    result = -19;
                }
                break;
            }
        }
        next = cur->next;
        cur = next;
    } while (next != NULL);
    return result;
}

// FUNCTION: KTSL2 0x14038c3c0
int32_t StreamVoice::ValidatePcmFormat(uint32_t fmt, const StreamPcmFormatParam* param) {
    int32_t err = 0;
    m_wave.field_10 = 0;
    m_wave.channelOrder = 0;
    switch (fmt) {
    case 3:
    case 5:
    case 6:
    case 8:
    case 9:
    case 11:
    case 12:
        if (param->sampleRate == 0) {
            err = -24;
        } else if (param->channels == 0 || param->channels > m_maxChannels) {
            err = -33;
        } else if (param->streamCount == 0 || param->streamCount > m_maxStreams || param->streamCount * param->channels > 16) {
            err = -35;
        } else {
            m_wave.format = fmt;
            m_wave.channels = param->channels;
            m_wave.sampleRate = param->sampleRate;
            m_wave.streamCount = param->streamCount;
            switch (fmt) {
            case 1:
            case 2:
                m_wave.ext.formatTag = (uint16_t)param->channels;
                break;
            case 3:
            case 4:
            case 5:
                m_wave.ext.formatTag = (uint16_t)(param->channels * 2);
                break;
            case 6:
            case 7:
            case 8:
                m_wave.ext.formatTag = (uint16_t)(param->channels * 3);
                break;
            case 9:
            case 10:
            case 11:
            case 12:
                m_wave.ext.formatTag = (uint16_t)(param->channels * 4);
                break;
            default:
                m_wave.ext.formatTag = 0;
                break;
            }
        }
        break;
    default:
        err = -37;
        break;
    }
    m_wave.ext.formatTag = (uint16_t)(m_wave.ext.formatTag * (uint16_t)m_wave.streamCount);
    if (err < 0) {
        memset(&m_wave, 0, 0x18);
    }
    return err;
}

// FUNCTION: KTSL2 0x14038c5f0
int32_t StreamVoicePool::Initialize(const StreamVoicePoolConfig* cfg, void* workBuf) {
    int32_t voiceSize = GetStreamVoiceMemorySize(cfg);
    if (voiceSize < 0) {
        return -4;
    }
    ScopedLock lock(m_lock);
    uintptr_t aligned = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    m_voices = (StreamVoice**)aligned;
    for (uint32_t i = 0; i < cfg->voiceCount; ++i) {
        m_voices[i] = NULL;
    }
    char* voiceBufBase = (char*)workBuf + cfg->voiceCount * sizeof(StreamVoice*);
    m_voiceCount = 0;
    for (int32_t i = 0; i < (int32_t)cfg->voiceCount; ++i) {
        int32_t err = CreateStreamVoice(cfg, voiceBufBase + (uint32_t)(i * voiceSize) + 8, &m_voices[i]);
        if (err != 0) {
            while (i >= 0) {
                --i;
                StreamVoice* v = m_voices[i];
                m_voices[i] = NULL;
                if (v->Finalize() == 0) {
                    v->~StreamVoice();
                }
            }
            m_activeList.m_tail = NULL;
            m_activeList.m_head = NULL;
            m_activeList.m_count = 0;
            m_freeList.m_tail = NULL;
            m_freeList.m_head = NULL;
            m_freeList.m_count = 0;
            m_voiceCount = 0;
            return err;
        }
        m_freeList.PushBack(m_voices[i]);
        ++m_voiceCount;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038c850
int32_t StreamVoice::Initialize(const StreamVoicePoolConfig* cfg, void* workBuf) {
    m_stateFlags = 0;
    m_streamVolDirtyMask = 0;
    m_cmdFlags = 0;
    uintptr_t p = ((uintptr_t)workBuf + 7) & ~(uintptr_t)7;
    m_buffers = (StreamBufferEntry*)p;
    m_bufferCount = cfg->bufferCount;
    memset(m_buffers, 0, (size_t)m_bufferCount * sizeof(StreamBufferEntry));
    char* cur = (char*)workBuf + (size_t)m_bufferCount * sizeof(StreamBufferEntry) + 8;

    m_writeIdx = 0;
    m_submittedCount = 0;
    m_queuedCount = 0;
    m_eos = false;
    m_bufferRetired = false;
    m_stallCount = 0;
    m_samplesPlayed = 0;
    m_prevSamplesPlayed = 0;
    memset(&m_wave, 0, sizeof(m_wave));
    m_volume = 1.0f;
    for (int i = 0; i < 8; ++i) {
        m_streamVolumes[i] = 1.0f;
    }
    m_pitch = 1.0f;
    memset(m_fadeInPoints, 0, 0x80);
    m_fadeInCount = 0;
    m_fadeOutCount = 0;
    m_stopFadeOverride = -1.0f;
    m_autoFadeIn = false;
    m_waitFirstBuffer = false;
    m_mutePending = false;

    m_sendCount = cfg->sendCount;
    m_sends = (VoiceSendSlot*)(((uintptr_t)cur + 7) & ~(uintptr_t)7);
    cur += (size_t)m_sendCount * sizeof(VoiceSendSlot) + 8;
    float* matrixBase = (float*)(((uintptr_t)cur + 3) & ~(uintptr_t)3);
    for (uint32_t i = 0; i < m_sendCount; ++i) {
        m_sends[i].activeBusId = -1;
        m_sends[i].activeBusChannels = 0xffffffffu;
        m_sends[i].busId = -1;
        m_sends[i].busChannels = 0;
        m_sends[i].sendLevel = 0.0f;
        m_sends[i].matrix = matrixBase + (size_t)(i * m_maxChannels * 8);
    }
    cur += (size_t)m_sendCount * (size_t)m_maxChannels * 32 + 4;
    m_sendDescs = (XAUDIO2_SEND_DESCRIPTOR*)(((uintptr_t)cur + 7) & ~(uintptr_t)7);
    memset(m_sendDescs, 0, (size_t)m_sendCount * sizeof(XAUDIO2_SEND_DESCRIPTOR));
    cur += (size_t)m_sendCount * sizeof(XAUDIO2_SEND_DESCRIPTOR) + 8;

    uint32_t filterCount = cfg->filterCount;
    m_filterCount = filterCount;
    if (filterCount != 0) {
        m_filters = (VoiceFilterSlot*)(((uintptr_t)cur + 3) & ~(uintptr_t)3);
        for (uint32_t i = 0; i < m_filterCount; ++i) {
            m_filters[i].enabled = 0;
            m_filters[i].desc.Reset();
        }
        cur += (size_t)m_filterCount * sizeof(VoiceFilterSlot) + 4;
    } else {
        m_filters = NULL;
    }

    if ((cfg->meterFlags & 3u) != 0) {
        m_meterStorage = (void*)(((uintptr_t)cur + 15) & ~(uintptr_t)15);
    } else {
        m_meterStorage = NULL;
    }
    m_peakMeterEnabled = (cfg->meterFlags & 1u) != 0;
    m_rmsMeterEnabled = ((cfg->meterFlags >> 1) & 1u) != 0;
    return 0;
}

// FUNCTION: KTSL2 0x14038cbf0
int32_t StreamVoice::StopWithFade(float fadeSec) {
    if ((m_cmdFlags & 6u) != 0) {
        return 0;
    }
    if ((m_stateFlags & 0x21u) == 1u) {
        if ((m_cmdFlags & 1u) != 0) {
            m_cmdFlags = 2;
            m_streamVolDirtyMask = 0;
            return 0;
        }
        if ((m_stateFlags & 0x10u) == 0) {
            m_stopFadeOverride = fadeSec;
            m_cmdFlags |= 4u;
        }
        return 0;
    }
    m_cmdFlags &= ~0x41u;
    return 0;
}

// FUNCTION: KTSL2 0x14038cc50
void STDMETHODCALLTYPE StreamVoiceCallback::OnBufferEnd(void* pBufferContext) {
    if (pBufferContext != NULL) {
        ((StreamBufferEntry*)pBufferContext)->state = 4;
    }
}

// FUNCTION: KTSL2 0x14038cc60
void STDMETHODCALLTYPE StreamVoiceCallback::OnBufferStart(void* pBufferContext) {
    if (pBufferContext != NULL) {
        ((StreamBufferEntry*)pBufferContext)->state = 3;
    }
}

// FUNCTION: KTSL2 0x14038cc70
void STDMETHODCALLTYPE StreamVoiceCallback::OnLoopEnd(void*) {
}

// FUNCTION: KTSL2 0x14038cc80
void STDMETHODCALLTYPE StreamVoiceCallback::OnStreamEnd() {
    m_isPlaying = false;
}

// FUNCTION: KTSL2 0x14038cc90
void STDMETHODCALLTYPE StreamVoiceCallback::OnVoiceError(void*, HRESULT) {
}

// FUNCTION: KTSL2 0x14038cca0
void STDMETHODCALLTYPE StreamVoiceCallback::OnVoiceProcessingPassEnd() {
}

// FUNCTION: KTSL2 0x14038ccb0
void STDMETHODCALLTYPE StreamVoiceCallback::OnVoiceProcessingPassStart(UINT32) {
}

// FUNCTION: KTSL2 0x14038ccc0
int32_t StreamVoice::Pause() {
    m_cmdFlags &= ~0x80u;
    if ((m_cmdFlags & 2u) != 0) {
        return 0;
    }
    if ((m_cmdFlags & 1u) != 0 || ((m_stateFlags & 4u) == 0 && (m_stateFlags & 0x21u) == 1u)) {
        m_cmdFlags |= 0x40u;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038cd00
int32_t StreamVoice::Play(bool autoFadeIn) {
    if (m_wave.format == 0) {
        return -36;
    }
    m_cmdFlags = 1;
    m_streamVolDirtyMask = 0;
    m_autoFadeIn = autoFadeIn;
    return 0;
}

// FUNCTION: KTSL2 0x14038cd30
int32_t GetStreamVoicePoolMemorySizeInner(const StreamVoicePoolConfig* cfg) {
    uint32_t voiceCount = cfg->voiceCount;
    if (voiceCount < 1 || voiceCount > 16) {
        return -1;
    }
    if (cfg->maxChannels < 1 || cfg->maxChannels > 8) {
        return -1;
    }
    if (cfg->maxStreams < 1 || cfg->maxStreams > 8) {
        return -1;
    }
    if (cfg->sendCount < 1 || cfg->sendCount > 8) {
        return -1;
    }
    if (cfg->filterCount > 4) {
        return -1;
    }
    if (cfg->bufferCount < 2 || cfg->bufferCount > 16) {
        return -1;
    }
    int32_t voiceSize = GetStreamVoiceMemorySize(cfg);
    if (voiceSize < 0) {
        return voiceSize;
    }
    return (voiceSize + 8) * (int32_t)voiceCount + 0xc0;
}

// FUNCTION: KTSL2 0x14038cdb0
int32_t GetStreamVoiceMemorySize(const StreamVoicePoolConfig* cfg) {
    uint32_t maxCh = cfg->maxChannels;
    if (maxCh < 1 || maxCh > 8) {
        return -1;
    }
    if (cfg->maxStreams < 1 || cfg->maxStreams > 8) {
        return -1;
    }
    uint32_t sendCount = cfg->sendCount;
    if (sendCount < 1 || sendCount > 8) {
        return -1;
    }
    uint32_t filterCount = cfg->filterCount;
    if (filterCount > 4) {
        return -1;
    }
    int32_t bufBytes = (int32_t)cfg->bufferCount * 32;
    int32_t sendSlotBytes = (int32_t)sendCount * 32;
    int32_t sendMatrixBytes = (int32_t)(sendCount * maxCh) * 32;
    int32_t sendDescBytes = (int32_t)sendCount * 12;
    int32_t filterBytes = (filterCount != 0) ? (int32_t)(filterCount * sizeof(VoiceFilterSlot) + 4) : 0;
    int32_t meterBytes = ((cfg->meterFlags & 3u) != 0) ? 0x540 : 0;
    return sendDescBytes + meterBytes + 0x424 + sendMatrixBytes + sendSlotBytes + bufBytes + filterBytes;
}

// FUNCTION: KTSL2 0x14038ce60
int32_t Bank_GetStreamVoicePoolMemorySize(const StreamVoicePoolConfig* cfg) {
    if (cfg->structSize != 0x28) {
        return -1;
    }
    return GetStreamVoicePoolMemorySizeInner(cfg);
}

// FUNCTION: KTSL2 0x14038ce80
void StreamVoice::EnvelopeStateCallback(void* ctx, uint32_t state) {
    if (ctx != NULL && state == 4) {
        ((StreamVoice*)ctx)->m_callback.m_envelopeStopped = true;
    }
}

// FUNCTION: KTSL2 0x14038cea0
template <>
bool IntrusiveList<StreamVoicePool>::Remove(StreamVoicePool* item) {
    if (item == NULL) {
        return false;
    }
    --m_count;
    if (m_head == item) {
        m_head = item->m_next;
        if (m_tail == item) {
            m_tail = NULL;
        } else {
            m_head->m_prev = NULL;
        }
    } else if (m_tail == item) {
        m_tail = item->m_prev;
        m_tail->m_next = NULL;
    } else {
        item->m_prev->m_next = item->m_next;
        item->m_next->m_prev = item->m_prev;
    }
    item->m_next = NULL;
    item->m_prev = NULL;
    return true;
}

// FUNCTION: KTSL2 0x14038cf40
template <>
bool IntrusiveList<StreamVoice>::Remove(StreamVoice* item) {
    if (item == NULL) {
        return false;
    }
    --m_count;
    if (m_head == item) {
        m_head = item->m_next;
        if (m_tail == item) {
            m_tail = NULL;
        } else {
            m_head->m_prev = NULL;
        }
    } else if (m_tail == item) {
        m_tail = item->m_prev;
        m_tail->m_next = NULL;
    } else {
        item->m_prev->m_next = item->m_next;
        item->m_next->m_prev = item->m_prev;
    }
    item->m_next = NULL;
    item->m_prev = NULL;
    return true;
}

// FUNCTION: KTSL2 0x14038cfe0
int32_t StreamVoice::Resume() {
    m_cmdFlags &= ~0x40u;
    if ((m_stateFlags & 4u) != 0 && (m_cmdFlags & 3u) == 0) {
        m_cmdFlags |= 0x80u;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038d010
void StreamVoice::SetTargetEffectParameters(uint32_t effectIdx, const void* params, uint32_t size) {
    IXAudio2Voice* voice;
    uint32_t opSet;
    if (m_submixVoice.m_voice != NULL) {
        opSet = m_submixVoice.m_engine->m_operationSet;
        voice = m_submixVoice.m_voice;
    } else {
        opSet = m_sourceVoice.m_engine->m_operationSet;
        voice = m_sourceVoice.m_voice;
    }
    if (voice != NULL) {
        voice->SetEffectParameters(effectIdx, params, size, opSet);
    }
}

// FUNCTION: KTSL2 0x14038d060
int32_t StreamVoice::SetProperty(MixerParamHeader* param) {
    if (param == NULL) {
        return -1;
    }
    int32_t result = 0;
    MixerParamHeader* cur = param;
    MixerParamHeader* next;
    do {
        uint32_t id = cur->id;
        uint32_t group = id & 0xf000u;
        if (group != 0x1000u && group != 0x2000u) {
            if (result == 0) {
                result = -18;
            }
        } else {
        switch (id) {
        case 0x1000u: {
            if (cur->size < 0x20u) {
                if (result == 0) {
                    result = -1;
                }
                break;
            }
            if ((m_stateFlags & 1u) != 0) {
                return -2;
            }
            StreamPcmFormatParam* p = (StreamPcmFormatParam*)cur;
            int32_t err = ValidatePcmFormat(p->format, p);
            if (err < 0) {
                if (result == 0) {
                    result = err;
                }
            } else {
                m_wave.field_10 = 0;
                m_wave.ext.blockAlign = 0;
                m_volume = 1.0f;
                for (int i = 0; i < 8; ++i) {
                    m_streamVolumes[i] = 1.0f;
                }
                m_pitch = 1.0f;
                m_autoFadeIn = false;
                m_waitFirstBuffer = false;
                for (uint32_t i = 0; i < m_sendCount; ++i) {
                    m_sends[i].activeBusId = -1;
                    m_sends[i].activeBusChannels = 0xffffffffu;
                    m_sends[i].busId = -1;
                    m_sends[i].busChannels = 0;
                    m_sends[i].sendLevel = 1.0f;
                    memset(m_sends[i].matrix, 0, (size_t)(m_maxChannels * 8) * sizeof(float));
                }
                for (uint32_t i = 0; i < m_filterCount; ++i) {
                    m_filters[i].enabled = 0;
                    auto& d = m_filters[i].desc;
                    d.type = 0;
                    d.freq = 1000.0f;
                    d.q = 1.0f;
                    d.gain = 1.0f;
                }
                m_submittedCount = 0;
                m_queuedCount = 0;
                m_samplesPlayed = 0;
                m_envelopeGain = 0.0f;
            }
            break;
        }
        case 0x1001u: {
            if (cur->size < 0x98u) {
                if (result == 0) {
                    result = -1;
                }
                break;
            }
            StreamFadeParam* p = (StreamFadeParam*)cur;
            bool changed = false;
            if (m_fadeInCount != p->fadeInCount) {
                m_fadeInCount = p->fadeInCount;
                for (uint32_t i = 0; i < m_fadeInCount; ++i) {
                    m_fadeInPoints[i] = p->fadeInPoints[i];
                }
                changed = true;
            } else {
                for (uint32_t i = 0; i < m_fadeInCount; ++i) {
                    if (m_fadeInPoints[i].time != p->fadeInPoints[i].time ||
                        m_fadeInPoints[i].gain != p->fadeInPoints[i].gain) {
                        m_fadeInPoints[i] = p->fadeInPoints[i];
                        changed = true;
                    }
                }
            }
            if (m_fadeOutCount != p->fadeOutCount) {
                m_fadeOutCount = p->fadeOutCount;
                for (uint32_t i = 0; i < m_fadeOutCount; ++i) {
                    m_fadeOutPoints[i] = p->fadeOutPoints[i];
                }
                changed = true;
            } else {
                for (uint32_t i = 0; i < m_fadeOutCount; ++i) {
                    if (m_fadeOutPoints[i].time != p->fadeOutPoints[i].time ||
                        m_fadeOutPoints[i].gain != p->fadeOutPoints[i].gain) {
                        m_fadeOutPoints[i] = p->fadeOutPoints[i];
                        changed = true;
                    }
                }
            }
            if (changed && (m_cmdFlags & 1u) == 0 && (m_stateFlags & 1u) != 0) {
                m_cmdFlags |= 8u;
            }
            break;
        }
        case 0x1002u: {
            if (cur->size < 0x18u) {
                if (result == 0) {
                    result = -1;
                }
                break;
            }
            VoiceFloatParam* p = (VoiceFloatParam*)cur;
            if (m_volume != p->value) {
                m_volume = p->value;
                if ((m_cmdFlags & 1u) == 0 && (m_stateFlags & 1u) != 0) {
                    m_cmdFlags |= 0xff000u;
                }
            }
            break;
        }
        case 0x1003u: {
            if (cur->size < 0x18u) {
                if (result == 0) {
                    result = -1;
                }
                break;
            }
            VoiceFloatParam* p = (VoiceFloatParam*)cur;
            if (m_pitch != p->value) {
                m_pitch = p->value;
                if ((m_cmdFlags & 1u) == 0 && (m_stateFlags & 1u) != 0) {
                    m_cmdFlags |= 0x20u;
                }
            }
            break;
        }
        case 0x1004u: {
            if (cur->size < 0x128u) {
                if (result == 0) {
                    result = -1;
                }
                break;
            }
            VoiceSendMatrixParam* p = (VoiceSendMatrixParam*)cur;
            if (p->sendIndex >= m_sendCount) {
                if (result == 0) {
                    result = -31;
                }
                break;
            }
            if (p->srcChannels == 0 || p->srcChannels != m_wave.channels || p->dstChannels == 0) {
                if (result == 0) {
                    result = -33;
                }
                break;
            }
            if (m_sends[p->sendIndex].busId == p->busId) {
                if (m_sends[p->sendIndex].sendLevel != p->sendLevel) {
                    m_sends[p->sendIndex].sendLevel = p->sendLevel;
                    if ((m_cmdFlags & 1u) == 0 && (m_stateFlags & 1u) != 0) {
                        m_cmdFlags |= (0x1000u << p->sendIndex);
                    }
                }
                uint32_t matBytes = p->srcChannels * p->dstChannels * sizeof(float);
                if ((uint32_t)m_sends[p->sendIndex].busChannels != p->dstChannels) {
                    m_sends[p->sendIndex].busChannels = p->dstChannels;
                    memcpy(m_sends[p->sendIndex].matrix, p->matrix, matBytes);
                    if ((m_cmdFlags & 1u) == 0 && (m_stateFlags & 1u) != 0) {
                        m_cmdFlags |= (0x100000u << p->sendIndex);
                    }
                } else if (memcmp(m_sends[p->sendIndex].matrix, p->matrix, matBytes) != 0) {
                    memcpy(m_sends[p->sendIndex].matrix, p->matrix, matBytes);
                    if ((m_cmdFlags & 1u) == 0 && (m_stateFlags & 1u) != 0) {
                        m_cmdFlags |= (0x100000u << p->sendIndex);
                    }
                }
            } else {
                m_sends[p->sendIndex].busId = p->busId;
                m_sends[p->sendIndex].busChannels = p->dstChannels;
                m_sends[p->sendIndex].sendLevel = p->sendLevel;
                memcpy(m_sends[p->sendIndex].matrix, p->matrix, (size_t)(p->srcChannels * p->dstChannels) * sizeof(float));
                if ((m_cmdFlags & 1u) == 0 && (m_stateFlags & 1u) != 0) {
                    m_cmdFlags |= (0x101000u << p->sendIndex);
                }
            }
            break;
        }
        case 0x1005u: {
            if (cur->size < 0x28u) {
                if (result == 0) {
                    result = -1;
                }
                break;
            }
            VoiceFilterParam* p = (VoiceFilterParam*)cur;
            if (p->filterIndex >= m_filterCount) {
                if (result == 0) {
                    result = -32;
                }
                break;
            }
            m_filters[p->filterIndex].enabled = p->enabled;
            m_filters[p->filterIndex].desc = p->desc;
            if ((m_cmdFlags & 1u) == 0 && (m_stateFlags & 1u) != 0) {
                m_cmdFlags |= (0x100u << p->filterIndex);
            }
            break;
        }
        case 0x1006u: {
            if (cur->size < 0x18u) {
                if (result == 0) {
                    result = -1;
                }
                break;
            }
            StreamChannelVolumeParam* p = (StreamChannelVolumeParam*)cur;
            if (p->streamIndex >= m_maxStreams) {
                if (result == 0) {
                    result = -35;
                }
                break;
            }
            if (m_streamVolumes[p->streamIndex] != p->volume) {
                m_streamVolumes[p->streamIndex] = p->volume;
                if ((m_cmdFlags & 1u) == 0 && (m_stateFlags & 1u) != 0) {
                    m_streamVolDirtyMask |= (1u << p->streamIndex);
                }
            }
            break;
        }
        case 0x2000u: {
            if (cur->size < 0x30u) {
                if (result == 0) {
                    result = -1;
                }
                break;
            }
            if ((m_stateFlags & 1u) != 0) {
                return -2;
            }
            StreamExtPcmFormatParam* p = (StreamExtPcmFormatParam*)cur;
            int32_t err = ValidatePcmFormat(p->format, (const StreamPcmFormatParam*)p);
            if (err < 0) {
                if (result == 0) {
                    result = err;
                }
                break;
            }
            m_wave.field_10 = p->field_28;
            m_wave.channelOrder = p->channelOrder;
            m_wave.ext.blockAlign = (uint16_t)p->validBits;
            m_volume = 1.0f;
            for (int i = 0; i < 8; ++i) {
                m_streamVolumes[i] = 1.0f;
            }
            m_pitch = 1.0f;
            m_autoFadeIn = false;
            m_waitFirstBuffer = false;
            for (uint32_t i = 0; i < m_sendCount; ++i) {
                m_sends[i].activeBusId = -1;
                m_sends[i].activeBusChannels = 0xffffffffu;
                m_sends[i].busId = -1;
                m_sends[i].busChannels = 0;
                m_sends[i].sendLevel = 1.0f;
                memset(m_sends[i].matrix, 0, (size_t)(m_maxChannels * 8) * sizeof(float));
            }
            for (uint32_t i = 0; i < m_filterCount; ++i) {
                m_filters[i].enabled = 0;
                auto& d = m_filters[i].desc;
                d.type = 0;
                d.freq = 1000.0f;
                d.q = 1.0f;
                d.gain = 1.0f;
            }
            m_submittedCount = 0;
            m_queuedCount = 0;
            m_samplesPlayed = 0;
            m_envelopeGain = 0.0f;
            break;
        }
        case 0x2002u: {
            if (cur->size < 0x40u) {
                if (result == 0) {
                    result = -1;
                }
                break;
            }
            if ((m_stateFlags & 1u) != 0) {
                return -2;
            }
            StreamCustomWaveFormatParam* p = (StreamCustomWaveFormatParam*)cur;
            if (p->sampleRate == 0) {
                memset(&m_wave, 0, 0x18);
                if (result == 0) {
                    result = -24;
                }
                break;
            }
            if (p->channels == 0 || p->channels > m_maxChannels) {
                memset(&m_wave, 0, 0x18);
                if (result == 0) {
                    result = -33;
                }
                break;
            }
            if (p->streamCount == 0 || p->streamCount > m_maxStreams) {
                memset(&m_wave, 0, 0x18);
                if (result == 0) {
                    result = -35;
                }
                break;
            }
            m_wave.format = 0x1002;
            m_wave.channels = p->channels;
            m_wave.sampleRate = p->sampleRate;
            m_wave.streamCount = p->streamCount;
            m_wave.field_10 = p->fmtBlock.channelMask;
            m_wave.channelOrder = 0;
            m_wave.ext = p->fmtBlock;
            m_volume = 1.0f;
            for (int i = 0; i < 8; ++i) {
                m_streamVolumes[i] = 1.0f;
            }
            m_pitch = 1.0f;
            m_autoFadeIn = false;
            m_waitFirstBuffer = false;
            for (uint32_t i = 0; i < m_sendCount; ++i) {
                m_sends[i].activeBusId = -1;
                m_sends[i].activeBusChannels = 0xffffffffu;
                m_sends[i].busId = -1;
                m_sends[i].busChannels = 0;
                m_sends[i].sendLevel = 1.0f;
                memset(m_sends[i].matrix, 0, (size_t)(m_maxChannels * 8) * sizeof(float));
            }
            for (uint32_t i = 0; i < m_filterCount; ++i) {
                m_filters[i].enabled = 0;
                auto& d = m_filters[i].desc;
                d.type = 0;
                d.freq = 1000.0f;
                d.q = 1.0f;
                d.gain = 1.0f;
            }
            m_submittedCount = 0;
            m_queuedCount = 0;
            m_samplesPlayed = 0;
            m_envelopeGain = 0.0f;
            break;
        }
        default:
            if (result == 0) {
                result = -19;
            }
            break;
        }
        }
        next = cur->next;
        cur = next;
    } while (next != NULL);
    return result;
}

// FUNCTION: KTSL2 0x14038de60
void StreamVoice::UpdateChannelVolumes() {
    float volumes[64];
    float* dst = volumes;
    for (uint32_t s = 0; s < m_wave.streamCount; ++s) {
        float vol = m_streamVolumes[s];
        for (uint32_t c = 0; c < m_wave.channels; ++c) {
            *dst++ = vol;
        }
    }
    uint32_t count = m_wave.channels * m_wave.streamCount;
    uint32_t opSet = m_sourceVoice.m_engine->m_operationSet;
    m_sourceVoice.SetChannelVolumes(count, volumes, opSet);
}

// FUNCTION: KTSL2 0x14038df70
int32_t StreamVoice::Stop() {
    if ((m_cmdFlags & 2u) != 0) {
        return 0;
    } else if ((m_cmdFlags & 4u) != 0) {
        m_cmdFlags = 2;
        m_streamVolDirtyMask = 0;
    } else if ((m_stateFlags & 0x21u) == 1u) {
        m_cmdFlags = 2;
        m_streamVolDirtyMask = 0;
    } else {
        m_cmdFlags &= ~0x41u;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038dfb0
int32_t StreamVoicePool::UpdateVoiceState(StreamVoice* voice) {
    ScopedLock lock(m_lock);
    if (!m_activeList.Contains(voice)) {
        return -1;
    }
    if (voice->m_stateFlags == 0 && voice->m_cmdFlags == 0) {
        return 0;
    }
    return voice->UpdateState(m_mixer);
}

// FUNCTION: KTSL2 0x14038e070
int32_t StreamVoicePool::UpdateStates() {
    ScopedLock lock(m_lock);
    StreamVoice* cur = m_activeList.m_head;
    while (cur != NULL) {
        if (cur->m_stateFlags != 0 || cur->m_cmdFlags != 0 || cur->m_streamVolDirtyMask != 0) {
            cur->UpdateState(m_mixer);
        }
        cur = cur->m_next;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038e120
int32_t StreamVoice::UpdateState(AudioMixer* mixer) {
    if (m_stateFlags == 0) {
        return 0;
    }

    if ((m_stateFlags & 0x40u) != 0) {
        bool drained = true;
        if (m_sourceVoice.m_voice != NULL) {
            XAUDIO2_VOICE_STATE st;
            st.BuffersQueued = 0;
            m_sourceVoice.m_voice->GetState(&st);
            drained = (st.BuffersQueued == 0);
        }
        if (!drained) {
            m_sourceVoice.FlushSourceBuffers();
            return 0;
        }
        m_sourceVoice.DestroyVoice();
        m_submixVoice.DestroyVoice();
        m_stateFlags &= 2u;
        for (uint32_t i = 0; i < m_bufferCount; ++i) {
            m_buffers[i].state = 0;
        }
        return 0;
    }

    if ((m_stateFlags & 2u) != 0) {
        return 0;
    }

    XAUDIO2_VOICE_STATE voiceState = { 0 };
    m_sourceVoice.GetState(&voiceState);
    if (m_samplesPlayed < voiceState.SamplesPlayed) {
        m_samplesPlayed = voiceState.SamplesPlayed;
    }

    bool isPlaying = m_callback.m_isPlaying;
    uint32_t paused = (m_stateFlags >> 2) & 1u;

    if ((m_stateFlags & 8u) != 0) {
        if (isPlaying) {
            m_stateFlags &= ~8u;
            if (paused != 0) {
                if ((m_cmdFlags & 0x41u) == 0x40u) {
                    m_cmdFlags &= ~0x40u;
                }
            } else {
                if ((m_cmdFlags & 0x80u) != 0) {
                    m_cmdFlags &= ~0x80u;
                }
            }
        } else if (voiceState.SamplesPlayed != 0) {
            if ((m_cmdFlags & 1u) == 0) {
                m_cmdFlags = 0;
            }
            m_stateFlags = 2;
        }
    } else {
        if (m_callback.m_envelopeStopped && isPlaying) {
            if ((m_stateFlags & 0x30u) != 0) {
                m_sourceVoice.Stop(0, m_sourceVoice.m_engine->m_operationSet);
                m_sourceVoice.FlushSourceBuffers();
                isPlaying = false;
                m_callback.m_isPlaying = false;
            }
            m_mutePending = false;
        }

        if (m_mutePending) {
            if (mixer->m_engine->m_frameCount - m_muteFrame >= 1) {
                if ((m_stateFlags & 0x30u) != 0) {
                    m_sourceVoice.Stop(0, m_sourceVoice.m_engine->m_operationSet);
                    m_sourceVoice.FlushSourceBuffers();
                    m_callback.m_isPlaying = false;
                    isPlaying = false;
                } else if ((m_stateFlags & 4u) != 0) {
                    m_sourceVoice.Stop(0, m_sourceVoice.m_engine->m_operationSet);
                }
                m_mutePending = false;
            }
        }

        if (isPlaying) {
            if (paused != 0) {
                if ((m_cmdFlags & 0x41u) == 0x40u) {
                    m_cmdFlags &= ~0x40u;
                }
            } else {
                if ((m_cmdFlags & 0x80u) != 0) {
                    m_cmdFlags &= ~0x80u;
                }
            }
        } else if ((m_stateFlags & 0x30u) != 0) {
            m_stateFlags = 0x40;
            if ((m_cmdFlags & 1u) == 0) {
                m_cmdFlags = 0;
                m_streamVolDirtyMask = 0;
            }
        } else {
            if (voiceState.SamplesPlayed < m_prevSamplesPlayed) {
                m_samplesPlayed = m_totalSubmittedSamples;
                m_stateFlags = 0x42;
            } else if (voiceState.SamplesPlayed == m_prevSamplesPlayed) {
                ++m_stallCount;
                if (m_stallCount > 5) {
                    m_samplesPlayed = m_totalSubmittedSamples;
                    m_stateFlags = 0x42;
                }
            } else {
                m_stallCount = 0;
            }
        }
    }

    m_prevSamplesPlayed = voiceState.SamplesPlayed;

    uint32_t readIdx = (m_bufferCount - m_submittedCount - m_queuedCount + m_writeIdx) % m_bufferCount;
    while (m_buffers[readIdx].state == 4) {
        m_buffers[readIdx].state = 0;
        --m_submittedCount;
        readIdx = (readIdx + 1) % m_bufferCount;
        m_bufferRetired = isPlaying;
    }

    if (isPlaying && m_queuedCount != 0) {
        uint32_t submitIdx = (m_bufferCount - m_queuedCount + m_writeIdx) % m_bufferCount;
        while (m_queuedCount > 0) {
            XAUDIO2_BUFFER xbuf;
            xbuf.Flags = (m_eos && m_queuedCount <= 1) ? XAUDIO2_END_OF_STREAM : 0;
            StreamBufferEntry* entry = &m_buffers[submitIdx];
            xbuf.AudioBytes = entry->audioBytes;
            xbuf.pAudioData = (const BYTE*)entry->data;
            xbuf.PlayBegin = entry->playBegin;
            xbuf.PlayLength = entry->playLength;
            xbuf.LoopBegin = 0;
            xbuf.LoopLength = 0;
            xbuf.LoopCount = 0;
            xbuf.pContext = entry;
            entry->state = 2;
            if (m_wave.format == 0x1002) {
                XAUDIO2_BUFFER_WMA wmaBuf;
                wmaBuf.PacketCount = 1;
                wmaBuf.pDecodedPacketCumulativeBytes = &entry->xwmaDecodedBytes;
                m_sourceVoice.SubmitSourceBuffer(&xbuf, &wmaBuf);
            } else {
                m_sourceVoice.SubmitSourceBuffer(&xbuf, NULL);
            }
            m_totalSubmittedSamples += entry->playLength;
            submitIdx = (submitIdx + 1) % m_bufferCount;
            --m_queuedCount;
            ++m_submittedCount;
        }
        if (m_waitFirstBuffer) {
            m_waitFirstBuffer = false;
            if ((m_stateFlags & 4u) == 0) {
                m_sourceVoice.Start(0, m_sourceVoice.m_engine->m_operationSet);
            }
        }
    }

    return 0;
}

// ============================================================================
// OBJ 5: Ktsl2FileCacher Base Methods, Ktsl2SoundFileCacher, Ktsl2SoundMemCacher
// (0x14038e730..0x140390351)
// ============================================================================

// ISoundCacherBase: ktsl2_dsp.h (the base of Ktsl2MemCacher and Ktsl2FileCacher as well)

struct __declspec(novtable) ISoundFileCacher : public ISoundCacherBase {
    virtual ~ISoundFileCacher();                                                        // 0x14038ea40
    virtual int AttachFile(Ktsl2FileStream* file, uint64_t offset, uint64_t size) = 0;  // +0xa0
    virtual Ktsl2FileStream* DetachFile() = 0;                                          // +0xa8
};

struct __declspec(novtable) ISoundMemCacher : public ISoundCacherBase {
    virtual ~ISoundMemCacher();                                                         // 0x14038ea50
    virtual int AttachMemory(void* ptr, uint64_t size) = 0;                             // +0xa0
    virtual void* DetachMemory(uint64_t* outSize) = 0;                                  // +0xa8
};

struct VkvsSynthHeader {
    uint32_t magic;             // +0x00 ('SVKV')
    uint32_t totalBytes;        // +0x04
    uint32_t headerSize;        // +0x08 (0x30)
    uint32_t streamCount;       // +0x0c
    uint32_t channelsPerStream; // +0x10
    uint32_t sampleRate;        // +0x14
    uint32_t bitsPerSample;     // +0x18 (16)
    uint32_t field1c;           // +0x1c
    uint32_t totalSamples;      // +0x20
    uint32_t loopStart;         // +0x24
    uint32_t loopLength;        // +0x28
    uint8_t flag2c;             // +0x2c
    uint8_t pad2d[3];           // +0x2d..+0x2f
};
static_assert(sizeof(VkvsSynthHeader) == 0x30, "VkvsSynthHeader size");

extern const uint64_t kCacherInvalidPos;

struct Ktsl2SoundMemCacher : public ISoundMemCacher, public Ktsl2MemCacher {
    void* m_preReadPtr;         // +0x58

    explicit Ktsl2SoundMemCacher(void* mem) : Ktsl2MemCacher(mem), m_preReadPtr(NULL) {}

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int SetRange(uint64_t start, uint64_t end, uint64_t loopPoint) { return Ktsl2MemCacher::SetRange(start, end, loopPoint); }
    virtual int GetRange(uint64_t* outStart, uint64_t* outEnd, uint64_t* outLoop) { return Ktsl2MemCacher::GetRange(outStart, outEnd, outLoop); }
    virtual int SetBlockAlign(uint32_t align) { return Ktsl2MemCacher::SetBlockAlign(align); }
    virtual bool IsCached() { return Ktsl2MemCacher::IsCached(); }
    virtual bool IsEof() { return Ktsl2MemCacher::IsEof(); }
    virtual uint64_t GetSize() { return Ktsl2MemCacher::GetSize(); }
    virtual int Seek(uint64_t pos) { return Ktsl2MemCacher::Seek(pos); }
    virtual int Advance(uint64_t delta) { return Ktsl2MemCacher::Advance(delta); }
    virtual uint64_t GetPos() { return Ktsl2MemCacher::GetPos(); }
    virtual uint64_t GetBufferCapacity() { return Ktsl2MemCacher::GetBufferCapacity(); }
    virtual uint64_t GetAvailableSize() { return Ktsl2MemCacher::GetAvailableSize(); }
    virtual void* GetBufferPtr(uint32_t* outSize) { return Ktsl2MemCacher::GetBufferPtr(outSize); }
    virtual int RequestRead(uint32_t size, uint32_t flags) { return Ktsl2MemCacher::RequestRead(size, flags); }
    virtual void CancelRead() { Ktsl2MemCacher::CancelRead(); }
    virtual int WaitRead(uint32_t timeoutMs) { return Ktsl2MemCacher::WaitRead(timeoutMs); }
    virtual int PollRead() { return Ktsl2MemCacher::PollRead(); }
    virtual int SetCallback(void (*cb)(int, void*), void* ctx) { return Ktsl2MemCacher::SetCallback(cb, ctx); }
    virtual ~Ktsl2SoundMemCacher() = default; // SDD 0x14038eab0
    virtual int RequestPreRead(uint64_t offset, uint32_t size); // 0x14038ffc0
    virtual void* GetPreReadPtr();                              // 0x14038f110
    virtual int AttachMemory(void* ptr, uint64_t size);         // 0x14038ec20
    virtual void* DetachMemory(uint64_t* outSize);              // 0x14038ef10
};
static_assert(sizeof(Ktsl2SoundMemCacher) == 0x60, "Ktsl2SoundMemCacher size");

struct Ktsl2SoundFileCacher : public ISoundFileCacher, public Ktsl2FileCacher {
    void* m_preReadPtr;             // +0x130 (Ktsl2FileCacher +0x128)
    uint32_t m_preReadOffset;       // +0x138 (+0x130)
    uint32_t m_usableBufSize;       // +0x13c (+0x134)
    OggVorbis_File m_vf;            // +0x140 (+0x138)
    uint64_t m_oggBaseOffset;       // +0x488 (+0x480)
    uint64_t m_oggDataSize;         // +0x490 (+0x488)
    uint64_t m_oggReadPos;          // +0x498 (+0x490)
    uint32_t m_formatMode;          // +0x4a0 (+0x498)
    VkvsSynthHeader m_vkvsHeader;   // +0x4a4 (+0x49c)
    int32_t m_cachedSampleIdx;      // +0x4d4 (+0x4cc)
    uint8_t m_sampleScratch[0x20];  // +0x4d8 (+0x4d0)

    Ktsl2SoundFileCacher(void* mem, const Ktsl2FileCacherConfig* cfg, void* cacheBuf, uint32_t cacheBufSize); // 0x14038e8a0

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int SetRange(uint64_t start, uint64_t end, uint64_t loopPoint) { return Ktsl2FileCacher::SetRange(start, end, loopPoint); }
    virtual int GetRange(uint64_t* outStart, uint64_t* outEnd, uint64_t* outLoop) { return Ktsl2FileCacher::GetRange(outStart, outEnd, outLoop); }
    virtual int SetBlockAlign(uint32_t align) { return Ktsl2FileCacher::SetBlockAlign(align); }
    virtual bool IsCached() { return Ktsl2FileCacher::IsCached(); }
    virtual bool IsEof() { return Ktsl2FileCacher::IsEof(); }
    virtual uint64_t GetSize() { return Ktsl2FileCacher::GetSize(); }
    virtual int Seek(uint64_t pos) { return Ktsl2FileCacher::Seek(pos); }
    virtual int Advance(uint64_t delta) { return Ktsl2FileCacher::Advance(delta); }
    virtual uint64_t GetPos() { return Ktsl2FileCacher::GetPos(); }
    virtual uint64_t GetBufferCapacity() { return Ktsl2FileCacher::GetBufferCapacity(); }
    virtual uint64_t GetAvailableSize() { return Ktsl2FileCacher::GetAvailableSize(); }
    virtual void* GetBufferPtr(uint32_t* outSize) { return Ktsl2FileCacher::GetBufferPtr(outSize); }
    virtual int RequestRead(uint32_t size, uint32_t flags) { return Ktsl2FileCacher::RequestRead(size, flags); }
    virtual void CancelRead() { Ktsl2FileCacher::CancelRead(); }
    virtual int WaitRead(uint32_t timeoutMs) { return Ktsl2FileCacher::WaitRead(timeoutMs); }
    virtual int PollRead() { return Ktsl2FileCacher::PollRead(); }
    virtual int SetCallback(void (*cb)(int, void*), void* ctx) { return Ktsl2FileCacher::SetCallback(cb, ctx); }
    virtual ~Ktsl2SoundFileCacher(); // 0x14038e9b0 (SDD 0x14038eba0)
    virtual int RequestPreRead(uint64_t offset, uint32_t size); // 0x140390000
    virtual void* GetPreReadPtr();                              // 0x14038f130
    virtual int AttachFile(Ktsl2FileStream* file, uint64_t offset, uint64_t size) { return Ktsl2FileCacher::AttachFile(file, offset, size); }
    virtual Ktsl2FileStream* DetachFile() { return Ktsl2FileCacher::DetachFile(); }

    virtual uint32_t GetMaxBufferSize();                                                            // 0x14038ef80
    virtual void OnAttach();                                                                        // 0x14038f2d0
    virtual void OnDetach();                                                                        // 0x14038f310
    virtual int PreRead(DspScopedLock* lock);                                                       // 0x14038f3a0
    virtual int ReadFromFile(uint64_t fileOffset, void* dst, uint64_t size, uint64_t* outRead);     // 0x14038fbc0

    static size_t OggRead(void* ptr, size_t size, size_t nmemb, void* datasource);                  // 0x14038f950
    static int OggSeek(void* datasource, ogg_int64_t offset, int whence);                           // 0x14038fac0
    static int OggClose(void* datasource);                                                          // 0x14038f930
    static long OggTell(void* datasource);                                                          // 0x14038fb60
};
static_assert(sizeof(Ktsl2SoundFileCacher) == 0x4f8, "Ktsl2SoundFileCacher size");
static_assert(offsetof(Ktsl2SoundFileCacher, m_preReadPtr) == 0x130, "Ktsl2SoundFileCacher::m_preReadPtr");
static_assert(offsetof(Ktsl2SoundFileCacher, m_vf) == 0x140, "Ktsl2SoundFileCacher::m_vf");
static_assert(offsetof(Ktsl2SoundFileCacher, m_oggBaseOffset) == 0x488, "Ktsl2SoundFileCacher::m_oggBaseOffset");
static_assert(offsetof(Ktsl2SoundFileCacher, m_formatMode) == 0x4a0, "Ktsl2SoundFileCacher::m_formatMode");
static_assert(offsetof(Ktsl2SoundFileCacher, m_vkvsHeader) == 0x4a4, "Ktsl2SoundFileCacher::m_vkvsHeader");
static_assert(offsetof(Ktsl2SoundFileCacher, m_cachedSampleIdx) == 0x4d4, "Ktsl2SoundFileCacher::m_cachedSampleIdx");
static_assert(offsetof(Ktsl2SoundFileCacher, m_sampleScratch) == 0x4d8, "Ktsl2SoundFileCacher::m_sampleScratch");

// FUNCTION: KTSL2 0x14038e730
Ktsl2FileCacher::Ktsl2FileCacher(void* mem, const Ktsl2FileCacherConfig* cfg, void* cacheBuf, uint32_t cacheBufSize)
    : m_mem(mem)
    , m_file(NULL)
    , m_thread(cfg->stackSize)
    , m_stopFlag(false)
    , m_lock()
    , m_wakeEvent(false, false, L"SFCReq")
    , m_doneEvent(true, true, L"SFCDone")
    , m_status(0)
    , m_buf((uint8_t*)cacheBuf)
    , m_bufTotalSize(cacheBufSize)
    , m_baseOffset(0)
    , m_fileSize(0)
    , m_rangeStart(0)
    , m_rangeEnd(0)
    , m_loopPoint(kCacherInvalidPos)
    , m_bufCapacity(0)
    , m_bufReadPos(0)
    , m_bufValidLen(0)
    , m_curPos(0)
    , m_reqPos(0)
    , m_reqLen(0)
    , m_reqFlags(0)
    , m_cb(NULL)
    , m_cbCtx(NULL) {
}

// FUNCTION: KTSL2 0x14038e8a0
Ktsl2SoundFileCacher::Ktsl2SoundFileCacher(
    void* mem, const Ktsl2FileCacherConfig* cfg, void* cacheBuf, uint32_t cacheBufSize)
    : Ktsl2FileCacher(mem, cfg, cacheBuf, cacheBufSize)
    , m_preReadPtr(NULL)
    , m_usableBufSize(cacheBufSize)
    , m_formatMode(0) {}

// FUNCTION: KTSL2 0x14038e930
Ktsl2FileCacher::~Ktsl2FileCacher() {}

// FUNCTION: KTSL2 0x14038e9b0
Ktsl2SoundFileCacher::~Ktsl2SoundFileCacher() {}

// FUNCTION: KTSL2 0x14038ea40
ISoundFileCacher::~ISoundFileCacher() {}

// FUNCTION: KTSL2 0x14038ea50
ISoundMemCacher::~ISoundMemCacher() {}

Ktsl2MemCacher::~Ktsl2MemCacher() {}

// FUNCTION: KTSL2 0x14038ec20
int Ktsl2SoundMemCacher::AttachMemory(void* ptr, uint64_t size) {
    m_preReadPtr = NULL;
    return Ktsl2MemCacher::AttachMemory(ptr, size);
}

// FUNCTION: KTSL2 0x14038ecb0
int CreateSoundMemCacher(void*, void* objMem, uint32_t objMemSize, Ktsl2SoundMemCacher** outCacher) {
    if (objMem == NULL || objMemSize == 0 || outCacher == NULL) {
        return -1;
    }
    void* aligned = (void*)(((uintptr_t)objMem + 7u) & ~7ULL);
    Ktsl2SoundMemCacher* obj = new (aligned) Ktsl2SoundMemCacher(objMem);
    *outCacher = obj;
    return 0;
}

// FUNCTION: KTSL2 0x14038ed70
int CreateSoundFileCacher(
    const Ktsl2FileCacherConfig* cfg,
    void* objMem,
    uint32_t objMemSize,
    void* cacheBuf,
    uint32_t cacheBufSize,
    Ktsl2SoundFileCacher** outCacher) {
    if (objMem == NULL || objMemSize == 0 || outCacher == NULL || cacheBuf == NULL || cacheBufSize == 0) {
        return -1;
    }
    uintptr_t alignedBuf = ((uintptr_t)cacheBuf + 15u) & ~15ULL;
    uintptr_t bufEnd = (uintptr_t)cacheBuf + cacheBufSize;
    if (alignedBuf >= bufEnd) {
        return -1;
    }
    uint32_t usableSize = (uint32_t)((bufEnd - alignedBuf) & ~15ULL);
    if (usableSize == 0) {
        return -1;
    }
    void* alignedObj = (void*)(((uintptr_t)objMem + 7u) & ~7ULL);
    Ktsl2SoundFileCacher* obj = new (alignedObj) Ktsl2SoundFileCacher(objMem, cfg, (void*)alignedBuf, usableSize);
    int ret = obj->Init(cfg);
    if (ret == 0) {
        *outCacher = obj;
    }
    return ret;
}

// FUNCTION: KTSL2 0x14038ee50
int DestroySoundMemCacher(Ktsl2SoundMemCacher* obj, void** outMem) {
    if (obj == NULL) {
        return -1;
    }
    if (outMem != NULL) {
        *outMem = obj->m_mem;
    }
    obj->~Ktsl2SoundMemCacher();
    return 0;
}

// FUNCTION: KTSL2 0x14038ee90
int DestroySoundFileCacher(Ktsl2SoundFileCacher* obj, void** outMem) {
    if (obj == NULL) {
        return -1;
    }
    void* mem = obj->m_mem;
    int ret = obj->Term();
    if (ret != 0) {
        return ret;
    }
    obj->~Ktsl2SoundFileCacher();
    if (outMem != NULL) {
        *outMem = mem;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038ef10
void* Ktsl2SoundMemCacher::DetachMemory(uint64_t* outSize) {
    m_preReadPtr = NULL;
    return Ktsl2MemCacher::DetachMemory(outSize);
}

// FUNCTION: KTSL2 0x14038ef70
uint32_t Ktsl2FileCacher::GetMaxBufferSize() {
    return m_bufTotalSize;
}

// FUNCTION: KTSL2 0x14038ef80
uint32_t Ktsl2SoundFileCacher::GetMaxBufferSize() {
    return m_usableBufSize;
}

// FUNCTION: KTSL2 0x14038f110
void* Ktsl2SoundMemCacher::GetPreReadPtr() {
    return m_preReadPtr;
}

// FUNCTION: KTSL2 0x14038f130
void* Ktsl2SoundFileCacher::GetPreReadPtr() {
    DspScopedLock lock(&m_lock);
    if (m_file == NULL) {
        return NULL;
    }
    return m_preReadPtr;
}

// 0x14038f1a0 is ISoundCacherBase::GetPreReadPtr (ktsl2_dsp.h), which Ktsl2FileCacher inherits

// FUNCTION: KTSL2 0x14038f2c0
void Ktsl2FileCacher::OnAttach() {}

// FUNCTION: KTSL2 0x14038f2d0
void Ktsl2SoundFileCacher::OnAttach() {
    m_preReadPtr = NULL;
    m_preReadOffset = 0;
    m_usableBufSize = m_bufTotalSize;
    m_formatMode = 0;
}

// FUNCTION: KTSL2 0x14038f300
void Ktsl2FileCacher::OnDetach() {}

// FUNCTION: KTSL2 0x14038f310
void Ktsl2SoundFileCacher::OnDetach() {
    m_usableBufSize = m_bufTotalSize;
    m_preReadPtr = NULL;
    m_preReadOffset = 0;
    switch (m_formatMode) {
    case 2:
    case 3:
        ov_clear(&m_vf);
        break;
    default:
        break;
    }
    m_formatMode = 0;
}

// FUNCTION: KTSL2 0x14038f390
int Ktsl2FileCacher::PreRead(DspScopedLock*) {
    return 0;
}

// FUNCTION: KTSL2 0x14038f3a0
int Ktsl2SoundFileCacher::PreRead(DspScopedLock* lock) {
    if (m_preReadOffset != 0) {
        uint64_t reqPos = m_reqPos;
        uint32_t reqLen = m_reqLen;
        uint32_t preOff = m_preReadOffset;
        uint8_t* dst = m_buf + preOff;
        lock->Unlock();
        uint64_t bytesRead;
        int ret = m_file->Read(m_baseOffset + reqPos, dst, reqLen, &bytesRead);
        lock->Lock();
        if (ret >= 0 && bytesRead == reqLen) {
            m_status = 0;
            m_preReadPtr = dst;
            m_usableBufSize = preOff;
        } else {
            m_status = -42;
        }
        m_bufCapacity = m_usableBufSize;
        m_preReadOffset = 0;
        m_reqPos = 0;
        m_reqLen = 0;
        m_reqFlags = 0;
        if (m_cb != NULL) {
            m_cb(-4, m_cbCtx);
        }
        return 0;
    }

    if (m_formatMode != 0) {
        switch (m_formatMode) {
        case 2:
        case 3:
            m_reqFlags = (m_vkvsHeader.channelsPerStream * m_vkvsHeader.streamCount) << 12;
            break;
        default:
            m_reqFlags = 0x8000;
            break;
        }
        return 0;
    }

    uint8_t hdr[0x20];
    uint64_t bytesRead;
    lock->Unlock();
    int ret = m_file->Read(m_baseOffset, hdr, sizeof(hdr), &bytesRead);
    lock->Lock();
    if (ret < 0) {
        return ret;
    }
    m_formatMode = 1;
    if (bytesRead < sizeof(hdr)) {
        return 0;
    }

    switch (*(const uint32_t*)(hdr + 0x00)) {
    case 0x53564f4bu: // 'KOVS'
        m_formatMode = 2;
        m_oggBaseOffset = 0x20;
        m_oggDataSize = *(const uint32_t*)(hdr + 0x04);
        break;
    case 0x5367674fu: // 'OggS'
        m_formatMode = 3;
        m_oggBaseOffset = 0;
        m_oggDataSize = m_fileSize - m_baseOffset;
        break;
    default:
        return 0;
    }

    ov_callbacks cbs;
    cbs.read_func = &Ktsl2SoundFileCacher::OggRead;
    cbs.seek_func = &Ktsl2SoundFileCacher::OggSeek;
    cbs.close_func = &Ktsl2SoundFileCacher::OggClose;
    cbs.tell_func = &Ktsl2SoundFileCacher::OggTell;
    m_oggReadPos = 0;
    m_cachedSampleIdx = -1;

    lock->Unlock();
    int ovRet = ov_open_callbacks(this, &m_vf, NULL, 0, cbs);
    lock->Lock();
    if (ovRet < 0) {
        m_formatMode = 1;
        return -4;
    }

    vorbis_info* vi = ov_info(&m_vf, -1);
    if (vi == NULL) {
        return -4;
    }
    ogg_int64_t totalPcm = ov_pcm_total(&m_vf, -1);
    if (totalPcm > (ogg_int64_t)0xffffffffULL) {
        return -4;
    }

    m_vkvsHeader.totalSamples = (uint32_t)totalPcm;
    m_vkvsHeader.streamCount = 1;
    m_vkvsHeader.channelsPerStream = (uint32_t)vi->channels;
    m_vkvsHeader.sampleRate = (uint32_t)vi->rate;
    m_vkvsHeader.bitsPerSample = 16;

    if (m_formatMode == 2) {
        uint32_t flags = *(const uint32_t*)(hdr + 0x10);
        if ((flags & 0x100u) != 0) {
            uint8_t sc = hdr[0x14];
            uint32_t streams = (sc != 0) ? (uint32_t)sc : 2u;
            m_vkvsHeader.streamCount = streams;
            m_vkvsHeader.channelsPerStream = m_vkvsHeader.channelsPerStream / streams;
        }
        m_vkvsHeader.field1c = *(const uint32_t*)(hdr + 0x0c);
        uint32_t loopStart = *(const uint32_t*)(hdr + 0x08);
        m_vkvsHeader.loopStart = loopStart;
        m_vkvsHeader.loopLength = ((flags & 1u) != 0) ? 0u : ((uint32_t)totalPcm - loopStart);
        m_vkvsHeader.flag2c = (uint8_t)((flags >> 4) & 1u);
    } else {
        m_vkvsHeader.field1c = 0;
        m_vkvsHeader.loopStart = 0;
        m_vkvsHeader.loopLength = 0;
        vorbis_comment* vc = ov_comment(&m_vf, -1);
        if (vc != NULL) {
            for (int i = 0; i < vc->comments; ++i) {
                uint32_t loopPos;
                if (sscanf_s(vc->user_comments[i], "LOOP=%u", &loopPos) == 1) {
                    m_vkvsHeader.loopStart = loopPos;
                    m_vkvsHeader.loopLength = m_vkvsHeader.totalSamples - loopPos;
                    break;
                }
            }
        }
        m_vkvsHeader.flag2c = 1;
    }

    m_vkvsHeader.headerSize = 0x30;
    m_vkvsHeader.magic = 0x53564b56u; // 'VKVS'
    uint32_t sampleBytes = ((m_vkvsHeader.bitsPerSample + 7u) >> 3) * m_vkvsHeader.streamCount * m_vkvsHeader.channelsPerStream;
    uint32_t totalBytes = sampleBytes * m_vkvsHeader.totalSamples + 0x30u;
    m_vkvsHeader.totalBytes = totalBytes;
    m_fileSize = totalBytes;
    return 0;
}

// FUNCTION: KTSL2 0x14038f930
int Ktsl2SoundFileCacher::OggClose(void*) {
    errno = 0;
    return 0;
}

// FUNCTION: KTSL2 0x14038f950
size_t Ktsl2SoundFileCacher::OggRead(void* ptr, size_t size, size_t nmemb, void* datasource) {
    Ktsl2SoundFileCacher* self = (Ktsl2SoundFileCacher*)datasource;
    if (self->m_file == NULL) {
        errno = EBADF;
        return 0;
    }
    if (self->m_oggReadPos >= self->m_oggDataSize) {
        errno = 0;
        return 0;
    }
    size_t req = size * nmemb;
    if (self->m_oggReadPos + req > self->m_oggDataSize) {
        req = (size_t)(self->m_oggDataSize - self->m_oggReadPos);
    }
    uint64_t got;
    if (self->m_file->Read(self->m_baseOffset + self->m_oggBaseOffset + self->m_oggReadPos, ptr, req, &got) < 0) {
        errno = EINVAL;
        return 0;
    }
    if (self->m_formatMode == 2 && self->m_oggReadPos < 0x100) {
        uint64_t xorCount = got;
        if (self->m_oggReadPos + xorCount > 0x100) {
            xorCount = 0x100 - self->m_oggReadPos;
        }
        uint8_t* dst = (uint8_t*)ptr;
        uint64_t pos = self->m_oggReadPos;
        do {
            *dst++ ^= (uint8_t)pos++;
            --xorCount;
        } while (xorCount != 0);
    }
    self->m_oggReadPos += (uint32_t)got;
    errno = 0;
    return (size_t)got;
}

// FUNCTION: KTSL2 0x14038fac0
int Ktsl2SoundFileCacher::OggSeek(void* datasource, ogg_int64_t offset, int whence) {
    Ktsl2SoundFileCacher* self = (Ktsl2SoundFileCacher*)datasource;
    if (self->m_file == NULL) {
        errno = EBADF;
        return -1;
    }
    ogg_int64_t target;
    switch (whence) {
    case SEEK_SET:
        target = offset;
        break;
    case SEEK_CUR:
        target = offset + (ogg_int64_t)self->m_oggReadPos;
        break;
    case SEEK_END:
        if (offset > 0) {
            errno = EINVAL;
            return -1;
        }
        target = offset + (ogg_int64_t)self->m_oggDataSize;
        break;
    default:
        errno = EINVAL;
        return -1;
    }
    if (target < 0 || target > (ogg_int64_t)self->m_oggDataSize) {
        errno = EINVAL;
        return -1;
    }
    self->m_oggReadPos = (uint64_t)target;
    errno = 0;
    return 0;
}

// FUNCTION: KTSL2 0x14038fb60
long Ktsl2SoundFileCacher::OggTell(void* datasource) {
    Ktsl2SoundFileCacher* self = (Ktsl2SoundFileCacher*)datasource;
    errno = 0;
    return (long)self->m_oggReadPos;
}

// FUNCTION: KTSL2 0x14038fb90
uint32_t GetSoundMemCacherMemorySize() {
    return 0x68;
}

// FUNCTION: KTSL2 0x14038fba0
uint32_t GetSoundFileCacherMemorySize() {
    return 0x500;
}

// FUNCTION: KTSL2 0x14038fbb0
int Ktsl2FileCacher::ReadFromFile(uint64_t fileOffset, void* dst, uint64_t size, uint64_t* outRead) {
    return m_file->Read(fileOffset, dst, size, outRead);
}

// FUNCTION: KTSL2 0x14038fbc0
int Ktsl2SoundFileCacher::ReadFromFile(uint64_t fileOffset, void* dst, uint64_t size, uint64_t* outRead) {
    switch (m_formatMode) {
    case 2:
    case 3:
        break;
    default:
        return m_file->Read(fileOffset, dst, size, outRead);
    }
    if (fileOffset < m_baseOffset) {
        return -4;
    }
    uint64_t relOff = fileOffset - m_baseOffset;
    uint64_t remaining = size;
    uint8_t* dstPtr = (uint8_t*)dst;
    uint64_t totalOut = 0;

    if (relOff < m_vkvsHeader.headerSize) {
        uint64_t copyLen = sizeof(VkvsSynthHeader) - relOff;
        if (copyLen > remaining) {
            copyLen = remaining;
        }
        memcpy(dstPtr, (const uint8_t*)&m_vkvsHeader + relOff, copyLen);
        relOff += copyLen;
        dstPtr += copyLen;
        remaining -= copyLen;
        totalOut = copyLen;
    }

    relOff -= m_vkvsHeader.headerSize;
    if (remaining != 0) {
        uint32_t frameBytes = ((m_vkvsHeader.bitsPerSample + 7u) >> 3) * m_vkvsHeader.channelsPerStream * m_vkvsHeader.streamCount;
        ogg_int64_t curPcm = ov_pcm_tell(&m_vf);
        if (curPcm < 0) {
            return -4;
        }
        uint64_t sampleIdx = relOff / frameBytes;
        uint64_t sampleRem = relOff % frameBytes;
        if (m_cachedSampleIdx == (int32_t)sampleIdx) {
            uint64_t take = frameBytes - sampleRem;
            memcpy(dstPtr, m_sampleScratch + (frameBytes - take), take);
            totalOut += take;
            relOff += take;
            dstPtr += take;
            remaining -= take;
            ++sampleIdx;
        }
        if (curPcm != (ogg_int64_t)sampleIdx) {
            if (ov_pcm_seek(&m_vf, (ogg_int64_t)sampleIdx) < 0) {
                return -4;
            }
        }
        uint64_t byteOff = relOff % frameBytes;
        if (byteOff != 0) {
            int bitstream;
            uint64_t take = frameBytes - byteOff;
            if (ov_read(&m_vf, (char*)m_sampleScratch, (int)frameBytes, 0, 2, 1, &bitstream) < 0) {
                return -4;
            }
            m_cachedSampleIdx = (int32_t)sampleIdx;
            memcpy(dstPtr, m_sampleScratch + (frameBytes - take), take);
            totalOut += take;
            relOff += take;
            dstPtr += take;
            remaining -= take;
        }
        while (remaining >= frameBytes) {
            int bitstream;
            long got = ov_read(&m_vf, (char*)dstPtr, (int)remaining, 0, 2, 1, &bitstream);
            if (got < 0) {
                return -4;
            }
            totalOut += got;
            relOff += got;
            dstPtr += got;
            remaining -= got;
        }
        if (remaining != 0) {
            int bitstream;
            if (ov_read(&m_vf, (char*)m_sampleScratch, (int)frameBytes, 0, 2, 1, &bitstream) < 0) {
                return -4;
            }
            m_cachedSampleIdx = (int32_t)(relOff / frameBytes);
            memcpy(dstPtr, m_sampleScratch, remaining);
            totalOut += remaining;
        }
    }

    if (outRead != NULL) {
        *outRead = totalOut;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14038ffc0
int Ktsl2SoundMemCacher::RequestPreRead(uint64_t offset, uint32_t size) {
    if (offset >= m_size || offset + size > m_size) {
        return -1;
    }
    m_preReadPtr = (uint8_t*)m_base + offset;
    return 0;
}

// FUNCTION: KTSL2 0x140390000
int Ktsl2SoundFileCacher::RequestPreRead(uint64_t offset, uint32_t size) {
    DspScopedLock lock(&m_lock);
    if (m_file == NULL) {
        return -39;
    }
    if (m_preReadPtr != NULL) {
        return -4;
    }
    if (size < 1 || size >= m_bufTotalSize) {
        return -1;
    }
    if (offset >= m_fileSize || offset + size > m_fileSize) {
        return -1;
    }
    uint32_t preOff = (m_bufTotalSize - size) & ~15u;
    if (preOff == 0) {
        return -7;
    }
    if (m_reqLen > 0) {
        return -2;
    }
    if (m_doneEvent.Poll() != 0) {
        return -2;
    }
    m_bufReadPos = 0;
    m_bufValidLen = 0;
    m_curPos = 0;
    m_preReadOffset = preOff;
    m_reqPos = offset;
    m_reqLen = size;
    m_status = -2;
    m_reqFlags = 0;
    m_doneEvent.Reset();
    m_wakeEvent.Signal();
    return 0;
}

// 0x1403901a0 is ISoundCacherBase::RequestPreRead (ktsl2_dsp.h), which Ktsl2FileCacher inherits

// ============================================================================
// OBJ 6: Stream Decoder Controller, BlowfishFileStream, PriorityVoiceList
// (0x140390370..0x1403918b7)
// ============================================================================

// StreamFileStream & BlowfishFileStream declared in ktsl2_bank_playback.h

struct StreamFileCacher {
    virtual int32_t SetRange(uint64_t start, uint64_t end, uint64_t loopPoint) = 0;         // +0x00
    virtual int32_t GetRange(uint64_t* outStart, uint64_t* outEnd, uint64_t* outLoop) = 0;  // +0x08
    virtual int32_t SetBlockAlign(uint32_t align) = 0;                                      // +0x10
    virtual bool IsCached() = 0;                                                            // +0x18
    virtual bool IsEof() = 0;                                                               // +0x20
    virtual uint64_t GetSize() = 0;                                                         // +0x28
    virtual int32_t Seek(uint64_t pos) = 0;                                                 // +0x30
    virtual int32_t Advance(uint64_t delta) = 0;                                            // +0x38
    virtual uint64_t GetPos() = 0;                                                          // +0x40
    virtual uint64_t GetBufferCapacity() = 0;                                               // +0x48
    virtual uint64_t GetAvailableSize() = 0;                                                // +0x50
    virtual void* GetBufferPtr(uint32_t* outSize) = 0;                                      // +0x58
    virtual int32_t RequestRead(uint32_t size, uint32_t flags) = 0;                         // +0x60
    virtual void CancelRead() = 0;                                                          // +0x68
    virtual int32_t WaitRead(uint32_t timeoutMs) = 0;                                       // +0x70
    virtual int32_t PollRead() = 0;                                                         // +0x78
    virtual int32_t SetCallback(void (*cb)(int32_t, void*), void* ctx) = 0;                 // +0x80
    virtual ~StreamFileCacher() {}                                                          // +0x88
    virtual int32_t RequestPreRead(uint64_t offset, uint32_t size) = 0;                     // +0x90
    virtual void* GetPreReadPtr() = 0;                                                      // +0x98
    virtual int32_t AttachFile(StreamFileStream* file, uint64_t offset, uint64_t size) = 0; // +0xa0
    virtual StreamFileStream* DetachFile() = 0;                                             // +0xa8
};

struct StreamDecodePacket {
    uint32_t type;          // +0x00 (0x1000 PCM, 0x2000 XWMA)
    uint32_t size;          // +0x04 (0x20 PCM, 0x38 XWMA)
    uint64_t reserved08;    // +0x08
    void* dataPtr;          // +0x10
    uint32_t dataSize;      // +0x18
    uint32_t extra1c;       // +0x1c
    uint32_t extra20;       // +0x20
    uint8_t pad24[0x14];    // +0x24..+0x37
    void* bufPtr;           // +0x38
    uint32_t bufCapacity;   // +0x40
    bool isEof;             // +0x44
    uint8_t pad45[3];       // +0x45..+0x47
};
static_assert(sizeof(StreamDecodePacket) == 0x48, "StreamDecodePacket size");

struct StreamPcmPacketInit {
    uint32_t type;          // +0x00
    uint32_t size;          // +0x04
    uint64_t reserved08;    // +0x08
    void* dataPtr;          // +0x10
    uint32_t dataSize;      // +0x18

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    StreamPcmPacketInit(void* ptr, uint32_t samplesPerBlock, uint32_t blockSize)
        : type(0x1000)
        , size(0x20)
        , reserved08(0)
        , dataPtr(ptr)
        , dataSize((0x800u / samplesPerBlock) * blockSize) {
    }
};

struct StreamXwmaPacketInit {
    uint32_t type;          // +0x00
    uint32_t size;          // +0x04
    uint64_t reserved08;    // +0x08
    void* dataPtr;          // +0x10
    uint32_t dataSize;      // +0x18
    uint32_t extra1c;       // +0x1c
    uint32_t extra20;       // +0x20

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    StreamXwmaPacketInit(void* ptr, uint32_t len)
        : type(0x2000)
        , size(0x38)
        , reserved08(0)
        , dataPtr(ptr)
        , dataSize(len)
        , extra1c(0)
        , extra20(0) {
    }
};

class IDecoder {
public:
    virtual int32_t Attach(StreamFileCacher* cacher) = 0;                   // +0x00
    virtual StreamFileCacher* Detach() = 0;                                 // +0x08
    virtual uint32_t GetState() = 0;                                        // +0x10
    virtual uint32_t Update() = 0;                                          // +0x18
    virtual uint32_t GetOutputFormat() = 0;                                 // +0x20
    virtual uint32_t GetChannelCount() = 0;                                 // +0x28
    virtual uint32_t GetSampleRate() = 0;                                   // +0x30
    virtual uint32_t GetSubFormat() = 0;                                    // +0x38
    virtual uint32_t GetSamplesPerBlock() = 0;                              // +0x40
    virtual uint32_t GetBlockSize() = 0;                                    // +0x48
    virtual uint32_t GetTotalSamples() = 0;                                 // +0x50
    virtual int32_t GetLoopInfo(uint32_t* outStart, uint32_t* outLen) = 0;  // +0x58
    virtual int32_t SetLoop(bool enable) = 0;                               // +0x60
    virtual float GetCacheRatio() = 0;                                      // +0x68
    virtual bool IsCached() = 0;                                            // +0x70
    virtual uint32_t GetCurrentSample() = 0;                                // +0x78
    virtual int32_t Seek(uint32_t sample) = 0;                              // +0x80
    virtual uint32_t GetReadableSamples(bool* outEof) = 0;                  // +0x88
    virtual int32_t Read(StreamDecodePacket* pkt, bool* outEof) = 0;        // +0x90
    virtual int32_t GetFormatInfo(void* outInfo, size_t infoSize) = 0;      // +0x98
    virtual int32_t Finalize(void** outMem) = 0;                            // +0xa0
};

struct AacDecoderConfig {
    uint32_t channels;      // +0x00
    uint32_t field04;       // +0x04
    union {
        const void* ptr08;
        struct {
            uint32_t field08;   // +0x08
            uint32_t field0c;   // +0x0c
        };
    };
};

uint32_t GetAacDecoderMemorySize(uint32_t maxChannels);  // 0x140434bf0
uint32_t GetKvsDecoderMemorySize();                      // 0x140434c10
uint32_t GetWavDecoderMemorySize();                      // 0x140434c20
uint32_t GetXwmaDecoderMemorySize();                     // 0x140434c30
int32_t CreateAacDecoder(void* mem, uint32_t memSize, const AacDecoderConfig* cfg, IDecoder** outDecoder); // 0x140430da0
int32_t CreateKvsDecoder(void* mem, uint32_t memSize, IDecoder** outDecoder);                               // 0x140430e30
int32_t CreateWavDecoder(void* mem, uint32_t memSize, IDecoder** outDecoder);                               // 0x140430ea0
int32_t CreateXwmaDecoder(void* mem, uint32_t memSize, IDecoder** outDecoder);                              // 0x140430f10
int32_t DestroyDecoder(IDecoder* decoder, void** outMem);                                                   // 0x140431300

struct StreamCmdPacket {
    uint32_t flags;         // +0x00
    uint8_t pad04[0x44];    // +0x04..+0x47
    float fadeSec;          // +0x48
};

struct StreamAssetHeader {
    uint32_t magic;         // +0x00
    uint32_t pad04;         // +0x04
    uint32_t pad08;         // +0x08
    uint32_t channels;      // +0x0c
    uint32_t codecHash;     // +0x10
};

struct StreamBufferCfg {
    uint8_t pad00[0x4c];    // +0x00..+0x4b
    uint32_t channels;      // +0x4c
    uint32_t streams;       // +0x50
};

struct StreamDecoderSlot {
    void* m_vtable00;               // +0x00
    StreamDecoderSlot* m_prev;      // +0x08
    StreamDecoderSlot* m_next;      // +0x10
    uint8_t pad18[0x10];            // +0x18..+0x27
    StreamVoice* m_voice;           // +0x28
    uint8_t pad30[0x10];            // +0x30..+0x3f
    bool m_active;                  // +0x40
    bool m_attached;                // +0x41
    bool m_ready;                   // +0x42
    bool m_paused;                  // +0x43
    bool m_stopping;                // +0x44
    bool m_fadingOut;               // +0x45
    bool m_decodeEof;               // +0x46
    uint8_t pad47[0x11];            // +0x47..+0x57
    StreamFileCacher* m_cacher;     // +0x58
    void* m_decoderMem;             // +0x60
    uint32_t m_decoderMemSize;      // +0x68
    uint32_t pad6c;                 // +0x6c
    IDecoder* m_decoder;            // +0x70
    bool m_externalDecoder;         // +0x78
    uint8_t pad79[7];               // +0x79..+0x7f
    BlowfishFileStream m_bfStream;  // +0x80..+0xb7
    uint8_t padb8[0x178];           // +0xb8..+0x22f
    StreamDecodePacket* m_packets;  // +0x230
    uint8_t pad238[0xe0];           // +0x238..+0x317
    volatile long m_filledCount;    // +0x318
    volatile long m_freeCount;      // +0x31c
    uint32_t m_inFlightCount;       // +0x320
    uint32_t m_submitIdx;           // +0x324
    uint32_t m_decodeIdx;           // +0x328
    bool m_eosSubmitted;            // +0x32c
    uint8_t pad32d[3];              // +0x32d..+0x32f

    void SubmitDecodedBuffers(uint32_t queuedOnVoice);                      // 0x140390370
    int32_t DisableDecoderLoop();                                           // 0x140390b20
    int32_t DecodeAvailable();                                              // 0x140390b40
    int32_t CheckDecoderState();                                            // 0x140390d30
    int32_t CheckReadyToPlay();                                             // 0x140390d70
    int32_t CheckReadyFlag();                                               // 0x140390e60
    void RequestFadeOut(StreamCmdPacket* pkt, float fadeSec);               // 0x140390e80
    void RequestPause(StreamCmdPacket* pkt);                                // 0x140390eb0
    void ResetRingCounters();                                               // 0x140391350
    void RequestResume(StreamCmdPacket* pkt);                               // 0x140391390
    int32_t SeekDecoder(uint32_t sample);                                   // 0x1403913b0
    int32_t SetExternalDecoder(IDecoder* decoder);                          // 0x1403913d0
    int32_t AttachFile(StreamFileStream* file, uint64_t offset, uint64_t size, uint64_t preReadSize); // 0x1403913f0
    int32_t AttachEncryptedFile(StreamFileStream* file, uint64_t offset, uint64_t size, uint64_t preReadSize, uint32_t encSize, BlowfishContext* bf); // 0x140391460
    void RequestStop(StreamCmdPacket* pkt);                                 // 0x140391530
    int32_t DetachAll();                                                    // 0x140391550
    int32_t CreateStreamDecoder(void* unused, const StreamAssetHeader* hdr);// 0x140391710
};
static_assert(sizeof(StreamDecoderSlot) == 0x330, "StreamDecoderSlot size");
static_assert(offsetof(StreamDecoderSlot, m_bfStream) == 0x80, "StreamDecoderSlot::m_bfStream");
static_assert(offsetof(StreamDecoderSlot, m_packets) == 0x230, "StreamDecoderSlot::m_packets");
static_assert(offsetof(StreamDecoderSlot, m_filledCount) == 0x318, "StreamDecoderSlot::m_filledCount");
static_assert(offsetof(StreamDecoderSlot, m_eosSubmitted) == 0x32c, "StreamDecoderSlot::m_eosSubmitted");

struct StreamSlotPool {
    void* m_owner;                  // +0x00
    StreamDecoderSlot* m_slots;     // +0x08
    uint32_t m_slotCount;           // +0x10
    uint32_t pad14;                 // +0x14
    void* m_vtable18;               // +0x18
    StreamDecoderSlot* m_head;      // +0x20
    StreamDecoderSlot* m_tail;      // +0x28
    uint32_t m_freeCount;           // +0x30

    int32_t Init(void* owner, StreamDecoderSlot* slots, uint32_t count); // 0x1403909d0
    int32_t Term(void** outOwner, StreamDecoderSlot** outSlots, uint32_t* outCount); // 0x140390a80
};

struct PriorityVoiceEntry {
    void* owner;        // +0x00
    void* item;         // +0x08
    void* extra;        // +0x10
    uint32_t orderId;   // +0x18
    int32_t priority;   // +0x1c
    float volume;       // +0x20
    uint32_t pad24;     // +0x24
};
static_assert(sizeof(PriorityVoiceEntry) == 0x28, "PriorityVoiceEntry size");

struct PriorityVoiceList {
    uint8_t pad00[0x38];            // +0x00..+0x37
    PriorityVoiceEntry* m_entries;  // +0x38
    uint32_t m_count;               // +0x40
    uint32_t pad44;                 // +0x44
    uint32_t m_capacity;            // +0x48

    void InsertSorted(void* owner, void* item, void* extra, uint32_t orderId, int32_t priority, bool sameOwnerFirst, float volume); // 0x140390440
    void RemoveByOwner(void* owner); // 0x1403911d0
    void RemoveByOwnerAndItem(void* owner, void* item); // 0x140391290
};

// FUNCTION: KTSL2 0x140390370
void StreamDecoderSlot::SubmitDecodedBuffers(uint32_t queuedOnVoice) {
    uint32_t inFlight = m_inFlightCount;
    if (inFlight > queuedOnVoice) {
        _InterlockedExchangeAdd(&m_freeCount, (long)(inFlight - queuedOnVoice));
        m_inFlightCount = queuedOnVoice;
    }
    while (m_filledCount > 0) {
        StreamDecodePacket* pkt = &m_packets[m_submitIdx];
        m_voice->SubmitBuffers((MixerParamHeader*)pkt, pkt->isEof);
        if (pkt->isEof) {
            m_eosSubmitted = true;
        }
        ++m_inFlightCount;
        _InterlockedDecrement(&m_filledCount);
        m_submitIdx = (m_submitIdx + 1) % 3;
    }
}

// FUNCTION: KTSL2 0x140390440
void PriorityVoiceList::InsertSorted(
    void* owner, void* item, void* extra, uint32_t orderId, int32_t priority, bool sameOwnerFirst, float volume) {
    uint32_t count = m_count;
    if (count == 0) {
        PriorityVoiceEntry* e = m_entries;
        e->orderId = orderId;
        e->priority = priority;
        e->volume = volume;
        e->owner = owner;
        e->item = item;
        e->extra = extra;
        ++m_count;
        return;
    }
    if (count >= m_capacity) {
        return;
    }

    for (uint32_t i = 0; i < count; ++i) {
        PriorityVoiceEntry* e = &m_entries[i];
        if (e->priority > priority) {
            continue;
        }
        if (e->priority < priority) {
            for (uint32_t j = count; j > i; --j) {
                m_entries[j] = m_entries[j - 1];
            }
            e->orderId = orderId;
            e->extra = extra;
            e->item = item;
            e->owner = owner;
            e->priority = priority;
            e->volume = volume;
            ++m_count;
            return;
        }
        float curVol = e->volume;
        if (volume >= 0.0f) {
            if (!(curVol >= 0.0f)) {
                continue;
            }
            if (curVol < volume) {
                for (uint32_t j = count; j > i; --j) {
                    m_entries[j] = m_entries[j - 1];
                }
                e->orderId = orderId;
                e->extra = extra;
                e->item = item;
                e->owner = owner;
                e->priority = priority;
                e->volume = volume;
                ++m_count;
                return;
            }
            if (curVol > volume) {
                continue;
            }
        } else {
            if (curVol >= 0.0f) {
                for (uint32_t j = count; j > i; --j) {
                    m_entries[j] = m_entries[j - 1];
                }
                e->orderId = orderId;
                e->extra = extra;
                e->item = item;
                e->owner = owner;
                e->priority = priority;
                e->volume = volume;
                ++m_count;
                return;
            }
        }

        if (sameOwnerFirst) {
            if (e->owner != owner) {
                continue;
            }
            while (e->owner == owner) {
                if (e->orderId > orderId) {
                    for (uint32_t j = count; j > i; --j) {
                        m_entries[j] = m_entries[j - 1];
                    }
                    e->orderId = orderId;
                    e->extra = extra;
                    e->item = item;
                    e->owner = owner;
                    e->priority = priority;
                    e->volume = volume;
                    ++m_count;
                    return;
                }
                ++i;
                if (i >= count) {
                    e[1].owner = owner;
                    e[1].item = item;
                    e[1].extra = extra;
                    e[1].orderId = orderId;
                    e[1].priority = priority;
                    e[1].volume = volume;
                    ++m_count;
                    return;
                }
                ++e;
            }
            for (uint32_t j = count; j > i; --j) {
                m_entries[j] = m_entries[j - 1];
            }
            e->orderId = orderId;
            e->extra = extra;
            e->item = item;
            e->owner = owner;
            e->priority = priority;
            e->volume = volume;
            ++m_count;
            return;
        } else {
            while (e->owner == owner) {
                if (e->orderId <= orderId) {
                    for (uint32_t j = count; j > i; --j) {
                        m_entries[j] = m_entries[j - 1];
                    }
                    e->orderId = orderId;
                    e->extra = extra;
                    e->item = item;
                    e->owner = owner;
                    e->priority = priority;
                    e->volume = volume;
                    ++m_count;
                    return;
                }
                ++i;
                if (i >= count) {
                    e[1].owner = owner;
                    e[1].item = item;
                    e[1].extra = extra;
                    e[1].orderId = orderId;
                    e[1].priority = priority;
                    e[1].volume = volume;
                    ++m_count;
                    return;
                }
                ++e;
            }
            for (uint32_t j = count; j > i; --j) {
                m_entries[j] = m_entries[j - 1];
            }
            e->orderId = orderId;
            e->extra = extra;
            e->item = item;
            e->owner = owner;
            e->priority = priority;
            e->volume = volume;
            ++m_count;
            return;
        }
    }

    PriorityVoiceEntry* tail = &m_entries[count];
    m_count = count + 1;
    tail->volume = volume;
    tail->owner = owner;
    tail->item = item;
    tail->extra = extra;
    tail->orderId = orderId;
    tail->priority = priority;
}

// FUNCTION: KTSL2 0x140390910
int32_t BlowfishFileStream::Attach(
    StreamFileStream* stream, uint64_t baseOffset, uint64_t size, uint64_t encryptedSize, BlowfishContext* bf) {
    if (m_stream != NULL) {
        return -4;
    }
    uint64_t totalSize = stream->GetSize();
    if (baseOffset >= totalSize || baseOffset + size > totalSize || encryptedSize != ((size + 7) & ~7ULL)) {
        return -1;
    }
    m_bf = bf;
    m_stream = stream;
    m_baseOffset = baseOffset;
    m_size = size;
    m_cachedBlockOffset = ~0ULL;
    return 0;
}

// FUNCTION: KTSL2 0x1403909d0
int32_t StreamSlotPool::Init(void* owner, StreamDecoderSlot* slots, uint32_t count) {
    if (m_owner != NULL) {
        return -38;
    }
    m_owner = owner;
    m_slots = slots;
    m_slotCount = count;
    StreamDecoderSlot* slot = slots;
    for (uint32_t i = 0; i < m_slotCount; ++i, ++slot) {
        if (slot != NULL && slot->m_prev == NULL && slot->m_next == NULL) {
            if (m_tail != NULL) {
                slot->m_prev = m_tail;
                m_tail->m_next = slot;
            } else {
                m_head = slot;
            }
            ++m_freeCount;
            m_tail = slot;
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x140390a50
StreamFileStream* BlowfishFileStream::Detach() {
    StreamFileStream* prev = m_stream;
    m_stream = NULL;
    m_baseOffset = 0;
    m_size = 0;
    m_bf = NULL;
    m_cachedBlockOffset = ~0ULL;
    return prev;
}

// FUNCTION: KTSL2 0x140390a80
int32_t StreamSlotPool::Term(void** outOwner, StreamDecoderSlot** outSlots, uint32_t* outCount) {
    if (m_owner == NULL) {
        return -39;
    }
    if (outOwner != NULL) {
        *outOwner = m_owner;
    }
    m_owner = NULL;
    if (outSlots != NULL) {
        *outSlots = m_slots;
    }
    m_slots = NULL;
    if (outCount != NULL) {
        *outCount = m_slotCount;
    }
    m_slotCount = 0;
    while (m_freeCount != 0) {
        StreamDecoderSlot* node = m_head;
        if (node != NULL) {
            --m_freeCount;
            StreamDecoderSlot* next = node->m_next;
            m_head = next;
            if (next != NULL) {
                next->m_prev = NULL;
            } else {
                m_tail = NULL;
            }
            node->m_prev = NULL;
            node->m_next = NULL;
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x140390b20
int32_t StreamDecoderSlot::DisableDecoderLoop() {
    if (m_decoder == NULL) {
        return -4;
    }
    return m_decoder->SetLoop(false);
}

// FUNCTION: KTSL2 0x140390b40
int32_t StreamDecoderSlot::DecodeAvailable() {
    if (m_decoder->Update() != 2) {
        return -4;
    }
    uint32_t outFmt = m_decoder->GetOutputFormat();
    uint32_t blockSize = m_decoder->GetBlockSize();
    uint32_t samplesPerBlock = m_decoder->GetSamplesPerBlock();
    while (!m_decodeEof && m_freeCount > 0) {
        StreamDecodePacket* pkt = &m_packets[m_decodeIdx];
        if (outFmt == 0x1002) {
            new (pkt) StreamXwmaPacketInit(pkt->bufPtr, pkt->bufCapacity);
        } else {
            new (pkt) StreamPcmPacketInit(pkt->bufPtr, samplesPerBlock, blockSize);
        }
        bool eof = false;
        if (m_decoder->Read(pkt, &eof) != 0 || pkt->size == 0) {
            break;
        }
        if (eof) {
            pkt->isEof = true;
            m_decodeEof = true;
        } else {
            pkt->isEof = false;
        }
        _InterlockedDecrement(&m_freeCount);
        _InterlockedIncrement(&m_filledCount);
        m_decodeIdx = (m_decodeIdx + 1) % 3;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140390d30
int32_t StreamDecoderSlot::CheckDecoderState() {
    uint32_t st = m_decoder->Update();
    if (st == 1) {
        return -2;
    }
    return (st != 2) ? -52 : 0;
}

// FUNCTION: KTSL2 0x140390d70
int32_t StreamDecoderSlot::CheckReadyToPlay() {
    if (!m_active) {
        return -4;
    }
    if (m_decoder->Update() != 2) {
        return -52;
    }
    bool eof = false;
    uint32_t readable = m_decoder->GetReadableSamples(&eof);
    uint32_t twoSec = m_decoder->GetSampleRate() * 2;
    if (!eof && readable < twoSec && m_decoder->GetCacheRatio() < 0.7f && !m_decoder->IsCached()) {
        return -2;
    }
    return (!m_ready) ? -2 : 0;
}

// FUNCTION: KTSL2 0x140390e60
int32_t StreamDecoderSlot::CheckReadyFlag() {
    if (!m_active) {
        return -4;
    }
    return (!m_ready) ? -2 : 0;
}

// FUNCTION: KTSL2 0x140390e80
void StreamDecoderSlot::RequestFadeOut(StreamCmdPacket* pkt, float fadeSec) {
    if (m_active && !m_stopping && !m_fadingOut) {
        pkt->flags |= 8u;
        pkt->fadeSec = fadeSec;
        m_fadingOut = true;
    }
}

// FUNCTION: KTSL2 0x140390eb0
void StreamDecoderSlot::RequestPause(StreamCmdPacket* pkt) {
    if (m_active) {
        pkt->flags &= ~0x20u;
        pkt->flags |= 0x10u;
        m_paused = true;
    }
}

// FUNCTION: KTSL2 0x140390ed0
int32_t BlowfishFileStream::Read(uint64_t offset, void* dst, uint64_t size, uint64_t* outRead) {
    if (m_stream == NULL || m_bf == NULL) {
        return -4;
    }
    if (offset > m_size) {
        return -1;
    }
    uint64_t avail = m_size - offset;
    if (size > avail) {
        size = avail;
    }
    if (size == 0) {
        if (outRead != NULL) {
            *outRead = 0;
        }
        return 0;
    }

    uint64_t totalRead = 0;
    uint8_t* dstPtr = (uint8_t*)dst;
    uint64_t headOff = offset & 7u;
    if (headOff != 0) {
        uint64_t blockOff = offset & ~7ULL;
        if (m_cachedBlockOffset != blockOff) {
            memset(m_blockBuf, 0, 8);
            uint64_t got = 0;
            if (m_stream->Read(m_baseOffset + blockOff, m_blockBuf, 8, &got) != 0 || got != 8) {
                return -42;
            }
            m_bf->DecryptBlock(m_blockBuf, m_blockBuf);
            m_cachedBlockOffset = blockOff;
        }
        uint64_t take = 8 - headOff;
        if (take > size) {
            take = size;
        }
        memcpy(dstPtr, m_blockBuf + headOff, (uint32_t)take);
        offset += take;
        dstPtr += take;
        size -= take;
        totalRead = take;
        if (size == 0) {
            if (outRead != NULL) {
                *outRead = totalRead;
            }
            return 0;
        }
    }

    uint64_t blocks = size >> 3;
    uint64_t alignedBytes = blocks * 8;
    m_cachedBlockOffset = ~0ULL;
    uint64_t got = 0;
    if (m_stream->Read(m_baseOffset + offset, dstPtr, alignedBytes, &got) != 0 || got != alignedBytes) {
        return -42;
    }
    for (uint64_t i = 0; i < blocks; ++i) {
        m_bf->DecryptBlock(dstPtr, dstPtr);
        dstPtr += 8;
        size -= 8;
    }
    totalRead += got;
    offset += got;

    if (size != 0) {
        memset(m_blockBuf, 0, 8);
        if (m_stream->Read(m_baseOffset + offset, m_blockBuf, 8, &got) != 0 || got != 8) {
            return -42;
        }
        m_bf->DecryptBlock(m_blockBuf, m_blockBuf);
        m_cachedBlockOffset = offset;
        memcpy(dstPtr, m_blockBuf, (uint32_t)size);
        totalRead += size;
    }

    if (outRead != NULL) {
        *outRead = totalRead;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1403911d0
void PriorityVoiceList::RemoveByOwner(void* owner) {
    uint32_t i = 0;
    while (i < m_count) {
        if (m_entries[i].owner == owner) {
            for (uint32_t j = i + 1; j < m_count; ++j) {
                m_entries[j - 1] = m_entries[j];
            }
            --m_count;
        } else {
            ++i;
        }
    }
}

// FUNCTION: KTSL2 0x140391290
void PriorityVoiceList::RemoveByOwnerAndItem(void* owner, void* item) {
    uint32_t i = 0;
    while (i < m_count) {
        if (m_entries[i].owner == owner && m_entries[i].item == item) {
            for (uint32_t j = i + 1; j < m_count; ++j) {
                m_entries[j - 1] = m_entries[j];
            }
            --m_count;
        } else {
            ++i;
        }
    }
}

// FUNCTION: KTSL2 0x140391350
void StreamDecoderSlot::ResetRingCounters() {
    _InterlockedExchange(&m_filledCount, 0);
    _InterlockedExchange(&m_freeCount, 3);
    m_inFlightCount = 0;
    m_submitIdx = 0;
    m_decodeIdx = 0;
    m_eosSubmitted = false;
}

// FUNCTION: KTSL2 0x140391390
void StreamDecoderSlot::RequestResume(StreamCmdPacket* pkt) {
    if (m_active) {
        pkt->flags &= ~0x10u;
        pkt->flags |= 0x20u;
        m_paused = false;
    }
}

// FUNCTION: KTSL2 0x1403913b0
int32_t StreamDecoderSlot::SeekDecoder(uint32_t sample) {
    if (m_decoder == NULL) {
        return -4;
    }
    return m_decoder->Seek(sample);
}

// FUNCTION: KTSL2 0x1403913d0
int32_t StreamDecoderSlot::SetExternalDecoder(IDecoder* decoder) {
    if (m_decoder != NULL) {
        return -4;
    }
    m_decoder = decoder;
    m_externalDecoder = true;
    return 0;
}

// FUNCTION: KTSL2 0x1403913f0
int32_t StreamDecoderSlot::AttachFile(
    StreamFileStream* file, uint64_t offset, uint64_t size, uint64_t preReadSize) {
    if (m_attached) {
        return -4;
    }
    int32_t ret = m_cacher->AttachFile(file, offset, size);
    if (ret != 0) {
        return ret;
    }
    if (preReadSize != 0) {
        ret = m_cacher->RequestRead((uint32_t)preReadSize, (uint32_t)preReadSize);
        if (ret != 0) {
            return ret;
        }
    }
    m_attached = true;
    return 0;
}

// FUNCTION: KTSL2 0x140391460
int32_t StreamDecoderSlot::AttachEncryptedFile(
    StreamFileStream* file, uint64_t offset, uint64_t size, uint64_t preReadSize, uint32_t encSize, BlowfishContext* bf) {
    if (m_attached) {
        return -4;
    }
    int32_t ret = m_bfStream.Attach(file, offset, size, encSize, bf);
    if (ret != 0) {
        return ret;
    }
    ret = m_cacher->AttachFile(&m_bfStream, 0, size);
    if (ret != 0) {
        return ret;
    }
    if (preReadSize != 0) {
        ret = m_cacher->RequestRead((uint32_t)preReadSize, (uint32_t)preReadSize);
        if (ret != 0) {
            return ret;
        }
    }
    m_attached = true;
    return 0;
}

// FUNCTION: KTSL2 0x140391530
void StreamDecoderSlot::RequestStop(StreamCmdPacket* pkt) {
    if (m_active && !m_stopping) {
        pkt->flags = 4;
        m_stopping = true;
    }
}

// FUNCTION: KTSL2 0x140391550
int32_t StreamDecoderSlot::DetachAll() {
    int32_t ret = 0;
    if (m_decoder != NULL) {
        m_decoder->Detach();
        if (m_decoder->Update() == 0) {
            if (!m_externalDecoder) {
                void* outMem;
                DestroyDecoder(m_decoder, &outMem);
            }
            m_decoder = NULL;
            m_externalDecoder = false;
        } else {
            ret = -2;
        }
    }
    if (m_attached) {
        if (m_cacher->PollRead() != -2) {
            StreamFileStream* detached = m_cacher->DetachFile();
            m_attached = false;
            if (detached == &m_bfStream) {
                m_bfStream.Detach();
            }
        } else {
            m_cacher->CancelRead();
            ret = -2;
        }
    }
    return ret;
}

// FUNCTION: KTSL2 0x140391660
uint32_t CalcStreamBufferSize(void*, void*, const StreamBufferCfg* cfg, uint32_t flags) {
    uint32_t ch = cfg->channels;
    uint32_t bytes = 0x18000;
    uint32_t streams = cfg->streams;
    if ((flags & 8u) != 0) {
        uint32_t v = ch << 13;
        if (v > bytes) {
            bytes = v;
        }
    } else if ((flags & 4u) != 0) {
        uint32_t v = ch << 12;
        if (v > bytes) {
            bytes = v;
        }
    }
    if (streams > 1) {
        bytes *= streams;
    }
    return (((bytes + 0x7ffu) >> 11) * 3u) << 11;
}

// FUNCTION: KTSL2 0x1403916c0
int32_t GetMaxStreamDecoderMemorySize() {
    int32_t maxSize = 0;
    int32_t s = (int32_t)GetWavDecoderMemorySize();
    if (s > maxSize) {
        maxSize = s;
    }
    s = (int32_t)GetXwmaDecoderMemorySize();
    if (s > maxSize) {
        maxSize = s;
    }
    s = (int32_t)GetKvsDecoderMemorySize();
    if (s > maxSize) {
        maxSize = s;
    }
    s = (int32_t)GetAacDecoderMemorySize(6);
    if (s > maxSize) {
        maxSize = s;
    }
    return maxSize;
}

// FUNCTION: KTSL2 0x140391710
int32_t StreamDecoderSlot::CreateStreamDecoder(void*, const StreamAssetHeader* hdr) {
    if (m_decoder != NULL) {
        return -4;
    }
    uint32_t magic = hdr->magic;
    const StreamAssetHeader* direct = (magic == 0x8d47ea3du) ? hdr : NULL;
    IDecoder* dec = NULL;
    AacDecoderConfig cfg;
    int32_t ret;
    if (direct != NULL) {
        uint32_t codec = direct->codecHash;
        if (codec == 0x2706b8u) {
            dec = NULL;
            ret = CreateKvsDecoder(m_decoderMem, m_decoderMemSize, &dec);
        } else if (codec == 0x1f70bdu) {
            dec = NULL;
            cfg.channels = direct->channels;
            cfg.field04 = 1;
            cfg.field08 = 0;
            cfg.field0c = 0;
            ret = CreateAacDecoder(m_decoderMem, m_decoderMemSize, &cfg, &dec);
        } else if (codec == 0x3b84d73u) {
            dec = NULL;
            ret = CreateXwmaDecoder(m_decoderMem, m_decoderMemSize, &dec);
        } else if (codec == 0x281674u) {
            dec = NULL;
            ret = CreateWavDecoder(m_decoderMem, m_decoderMemSize, &dec);
        } else {
            return -37;
        }
    } else if (
        magic == 0x6cfcf4a0u || magic == 0x7c002264u || magic == 0x7d43d038u ||
        magic == 0x9f5292dfu || magic == 0xd71f3a79u) {
        uint32_t codec = hdr->codecHash;
        if (codec == 0x2706b8u) {
            dec = NULL;
            ret = CreateKvsDecoder(m_decoderMem, m_decoderMemSize, &dec);
        } else if (codec == 0x1f70bdu) {
            dec = NULL;
            cfg.channels = hdr->channels;
            cfg.field04 = 1;
            cfg.field08 = 0;
            cfg.field0c = 0;
            ret = CreateAacDecoder(m_decoderMem, m_decoderMemSize, &cfg, &dec);
        } else if (codec == 0x3b84d73u) {
            dec = NULL;
            ret = CreateXwmaDecoder(m_decoderMem, m_decoderMemSize, &dec);
        } else if (codec == 0x281674u) {
            dec = NULL;
            ret = CreateWavDecoder(m_decoderMem, m_decoderMemSize, &dec);
        } else {
            return -37;
        }
    } else {
        return -4;
    }
    if (ret != 0) {
        return ret;
    }
    ret = dec->Attach(m_cacher);
    if (ret != 0) {
        DestroyDecoder(dec, NULL);
        return ret;
    }
    m_decoder = dec;
    return 0;
}

// ============================================================================
// OBJ 7 & OBJ 8: Sound Tree Nodes, Voice Limit, SoundPlayerImpl, Param Curves,
// AssetHolder58 / AssetHolderA8, Ramps (0x140391930..0x1403948fb)
// ============================================================================

struct SoundTreeNode {
    SoundTreeNode* m_parent;    // +0x08
    SoundTreeNode* m_left;      // +0x10
    SoundTreeNode* m_right;     // +0x18
    int32_t m_balance;          // +0x20
    uint32_t pad24;             // +0x24

    SoundTreeNode()
        : m_parent(NULL), m_left(NULL), m_right(NULL), m_balance(0) {}
    virtual ~SoundTreeNode(); // 0x1403919a0 (SDD 0x140391a10)
};
static_assert(sizeof(SoundTreeNode) == 0x28, "SoundTreeNode size");

struct SoundTreeNodeEx : public SoundTreeNode {
    SoundTreeNodeEx* m_dupNext; // +0x28

    SoundTreeNodeEx() : m_dupNext(NULL) {}
    virtual ~SoundTreeNodeEx(); // 0x1403919b0 (SDD 0x140391a50)
};
static_assert(sizeof(SoundTreeNodeEx) == 0x30, "SoundTreeNodeEx size");

struct SoundDataNode : public SoundTreeNodeEx {
    uint32_t m_id30;            // +0x30
    uint32_t pad34;             // +0x34
    const uint8_t* m_data;      // +0x38
    volatile long m_refCount;   // +0x40
    uint32_t pad44;             // +0x44

    SoundDataNode(uint32_t id, const uint8_t* data)
        : m_id30(id), m_data(data), m_refCount(0) {}
    virtual ~SoundDataNode(); // 0x140391990 (SDD 0x1403919d0)

    static void operator delete(void*) {}
};
static_assert(sizeof(SoundDataNode) == 0x48, "SoundDataNode size");

struct VoiceLimitLink;
struct SoundPlayerImpl;
struct VoiceLimitNode;

struct VoiceLimitLink {
    SoundPlayerImpl* m_player;  // +0x00
    VoiceLimitNode* m_list;     // +0x08
    VoiceLimitLink* m_prev;     // +0x10
    VoiceLimitLink* m_next;     // +0x18

    explicit VoiceLimitLink(SoundPlayerImpl* player)
        : m_player(player), m_list(NULL), m_prev(NULL), m_next(NULL) {}

    bool Unlink(VoiceLimitNode* list); // 0x1403926e0
};
static_assert(sizeof(VoiceLimitLink) == 0x20, "VoiceLimitLink size");

struct CompressorBusInfo;

struct VoiceLimitNode : public SoundDataNode {
    uint32_t m_limit;           // +0x48
    uint32_t m_activeCount;     // +0x4c
    VoiceLimitLink* m_head;     // +0x50
    VoiceLimitLink* m_tail;     // +0x58

    VoiceLimitNode(const uint8_t* data, uint32_t limit); // 0x140391930
    virtual ~VoiceLimitNode(); // 0x1403919c0 (SDD 0x140391a90)

    static void operator delete(void*) {}

    bool PushBack(SoundPlayerImpl* player); // 0x140391ad0
    bool Remove(SoundPlayerImpl* player);   // 0x1403927b0
    void EnforceLimit(void* a1, void* a2, CompressorBusInfo** buses); // 0x1403923d0
};
static_assert(sizeof(VoiceLimitNode) == 0x60, "VoiceLimitNode size");

struct CategoryStateEntry {
    uint8_t pad00[0x98];    // +0x00..+0x97
    float volume;           // +0x98
    uint32_t pad9c;         // +0x9c
};
static_assert(sizeof(CategoryStateEntry) == 0xa0, "CategoryStateEntry size");

struct DuckingStateEntry {
    uint8_t pad00[0x1c];    // +0x00..+0x1b
    float duckAmount;       // +0x1c
};
static_assert(sizeof(DuckingStateEntry) == 0x20, "DuckingStateEntry size");

struct CategoryTreeNode : public SoundDataNode {
    uint32_t m_pad48;           // +0x48
    uint32_t m_categoryMask;    // +0x4c
    float m_categoryVolume;     // +0x50
    uint32_t m_duckMask;        // +0x54
    float m_duckLevel;          // +0x58

    void UpdateVolumes(uint32_t dirtyCatMask, const CategoryStateEntry* cats, uint32_t catCount, const DuckingStateEntry* ducks, uint32_t duckCount); // 0x140391b30
};

struct BusIdTableEntry {
    uint32_t busId;         // +0x00
    uint32_t pad04;         // +0x04
    uint32_t pad08;         // +0x08
    uint8_t channelCount;   // +0x0c
    uint8_t pad0d[3];       // +0x0d..+0x0f
};
static_assert(sizeof(BusIdTableEntry) == 0x10, "BusIdTableEntry size");

struct BusRouteNode : public SoundDataNode {
    uint32_t m_pad48;           // +0x48
    uint32_t m_pad4c;           // +0x4c
    uint32_t m_busSlotCount;    // +0x50
    uint32_t m_pad54;           // +0x54
    uint8_t m_busIndices[16];   // +0x58

    __declspec(noinline) void ResolveSingle(uint32_t busCount, const BusIdTableEntry* buses); // 0x140391ef0
    void ResolveTree(uint32_t busCount, const BusIdTableEntry* buses);   // 0x140392110
    void ClearSingle();                                                  // 0x1403922b0
    void ClearTree();                                                    // 0x1403922e0
};

struct SendRouteNode : public SoundDataNode {
    uint8_t m_pad48[0x18];      // +0x48..+0x5f
    uint8_t* m_sendBusIdx;      // +0x60
    uint8_t* m_sendBusCh;       // +0x68

    void ResolveTree(uint32_t busCount, const BusIdTableEntry* buses);   // 0x1403921a0
    void ClearTree();                                                    // 0x140392350
};

struct RefCountedAsset {
    uint8_t pad_00[0x10];
    RefCountedAsset* m_left;    // +0x10
    RefCountedAsset* m_right;   // +0x18
    uint8_t pad_20[0x08];       // +0x20
    RefCountedAsset* m_dupNext; // +0x28
    uint32_t m_id30;            // +0x30
    uint32_t pad_34;            // +0x34
    const uint8_t* m_data;      // +0x38
    volatile long m_refCount;   // +0x40

    bool EvalOverride(void* rng, float* out); // 0x140393b80
};

struct SoundOwnerSub278 {
    void* m_vtable;             // +0x00
    uint8_t pad_08[0x20];       // +0x08..+0x27
    uint32_t m_id28;            // +0x28
    uint8_t pad_2c[0x24];       // +0x2c..+0x4f
    volatile long m_refCount;   // +0x50
};

struct SoundOwnerLink50 {
    uint8_t pad00[0x28];        // +0x00..+0x27
    uint32_t m_id28;            // +0x28
};

extern const uint8_t* Ktsr_FindLayerByKey(const uint8_t* entry, uint32_t key);     // 0x140336e20 (ktsl2_engine_core)
extern uint32_t GetKtsrEntryType(const uint8_t* entry);                            // 0x1404179c0 (ktsl2_platform_audio)
struct RandomParamEvaluator {
    float Evaluate(uint64_t* rngState);                                            // 0x1404171e0 (ktsl2_platform_audio)
};
extern float LogLerpFreq(float a, float b, float t, float minVal);                 // 0x14043f8f0 (ktsl2_codec_buffers)

static inline const uint8_t* Asset_FindSubRecord(const uint8_t* data, uint32_t idx) {
    return Ktsr_FindLayerByKey(data, idx);
}
static inline uint32_t Asset_GetSoundType(const uint8_t* data) {
    return GetKtsrEntryType(data);
}
static inline float EvalRandomRange(const void* rangeData, void* rng) {
    return reinterpret_cast<RandomParamEvaluator*>(const_cast<void*>(rangeData))->Evaluate(reinterpret_cast<uint64_t*>(rng));
}
static inline float LogFreqLerp(float startHz, float targetHz, float t, float minHz) {
    return LogLerpFreq(startHz, targetHz, t, minHz);
}

struct SoundParamDesc {
    uint16_t flags;         // +0x00
    uint16_t mode;          // +0x02
    uint32_t field04;       // +0x04
    uint32_t field08;       // +0x08
    uint32_t index;         // +0x0c
    uint32_t field10;       // +0x10
    uint32_t field14;       // +0x14

    SoundParamDesc() : flags(0), mode(0), field04(0), field08(0), index(0), field10(0), field14(0) {}
    SoundParamDesc(const RefCountedAsset* asset, uint32_t idx); // 0x1403927d0
};
static_assert(sizeof(SoundParamDesc) == 0x18, "SoundParamDesc size");

struct OwnerRampLinear {
    float m_cur;        // +0x08
    float m_start;      // +0x0c
    float m_target;     // +0x10
    uint32_t m_elapsed; // +0x14
    uint32_t m_dur;     // +0x18
    uint32_t pad1c;     // +0x1c

    explicit OwnerRampLinear(float initVal)
        : m_cur(initVal), m_start(initVal), m_target(initVal), m_elapsed(0), m_dur(0) {}
    virtual ~OwnerRampLinear() {} // SDD 0x140393540
    virtual float Step(uint32_t deltaSamples);
};
static_assert(sizeof(OwnerRampLinear) == 0x20, "OwnerRampLinear size");

struct OwnerRampLogFreq : public OwnerRampLinear {
    explicit OwnerRampLogFreq(float initVal) : OwnerRampLinear(initVal) {}
    virtual float Step(uint32_t deltaSamples); // 0x1403945b0
};
static_assert(sizeof(OwnerRampLogFreq) == 0x20, "OwnerRampLogFreq size");

struct AssetHolder58 {
    uint32_t m_dirty;           // +0x00
    uint32_t m_u04;             // +0x04
    float m_f08;                // +0x08
    float m_f0c;                // +0x0c
    float m_f10;                // +0x10
    float m_f14;                // +0x14
    float m_f18;                // +0x18
    float m_f1c;                // +0x1c
    float m_f20;                // +0x20
    float m_f24;                // +0x24
    float m_f28;                // +0x28
    uint32_t m_pad2c;           // +0x2c
    RefCountedAsset* m_p30;     // +0x30
    SoundOwnerSub278* m_p38;    // +0x38
    float m_f40;                // +0x40
    uint32_t m_pad44;           // +0x44
    void* m_p48;                // +0x48
    float m_f50;                // +0x50
    float m_f54;                // +0x54

    AssetHolder58(float f0c, float f14, float f1c, float f24, RefCountedAsset* p30, SoundOwnerSub278* p38, void* p48); // 0x140392a10

    void Set01(uint32_t a, float b);                // 0x140394210
    void Set02(float a, float b);                   // 0x140393e40
    void Set04(float a, float b);                   // 0x140394120
    void Set08(float a, float b);                   // 0x140393ff0
    void Set10(float a, float b);                   // 0x140393f60
    RefCountedAsset* SetAsset(RefCountedAsset* a);  // 0x140394060
    SoundOwnerSub278* SetSub278(SoundOwnerSub278* a); // 0x140393d80
    bool Set400(float a, bool b);                   // 0x140394190
    void Set80(void* a);                            // 0x1403941e0
    void Set100(float a);                           // 0x140393bf0
    void Set200(float a);                           // 0x140393c80
    void Set800(float a);                           // 0x140393d30
};
static_assert(sizeof(AssetHolder58) == 0x58, "AssetHolder58 size");

struct AssetHolderA8 {
    uint32_t m_dirty;           // +0x00
    uint32_t m_u04;             // +0x04
    float m_f08;                // +0x08
    float m_f0c;                // +0x0c
    float m_f10;                // +0x10
    float m_f14;                // +0x14
    float m_f18;                // +0x18
    uint32_t pad_1c;            // +0x1c
    OwnerRampLinear m_ramp20;   // +0x20..+0x3f
    OwnerRampLinear m_ramp40;   // +0x40..+0x5f
    OwnerRampLogFreq m_ramp60;  // +0x60..+0x7f
    OwnerRampLogFreq m_ramp80;  // +0x80..+0x9f
    RefCountedAsset* m_asset;   // +0xa0
    SoundOwnerSub278* m_p278;   // +0xa8
    uint32_t m_uB0;             // +0xb0
    uint32_t pad_b4;            // +0xb4
    void* m_pB8;                // +0xb8
    float m_fC0;                // +0xc0
    uint32_t pad_c4;            // +0xc4
    OwnerRampLinear m_rampC8;   // +0xc8..+0xe7
    int32_t m_iE8;              // +0xe8
    uint32_t m_uEC;             // +0xec
    float m_fF0;                // +0xf0
    uint32_t pad_f4;            // +0xf4

    AssetHolderA8(float r20, float r40, float r60, float r80, RefCountedAsset* asset, SoundOwnerSub278* sub278, void* pB8, bool muted, uint32_t uB0); // 0x1403933b0

    void Set01(uint32_t a, float b);                // 0x1403943e0
    void Set02(float a, uint32_t b);                // 0x140393ec0
    void Set04(float a, uint32_t b);                // 0x140394150
    void Set08(float a, uint32_t b);                // 0x140394020
    void Set10(float a, uint32_t b);                // 0x140393f90
    RefCountedAsset* SetAsset(RefCountedAsset* a);  // 0x1403940c0
    SoundOwnerSub278* SetSub278(SoundOwnerSub278* a); // 0x140393de0
    void Set80(void* a);                            // 0x140394200
    void Set100(uint32_t a);                        // 0x140393c10
    void Set200(uint32_t a);                        // 0x140393ca0
    void Set800(float a);                           // 0x140393d40
};
static_assert(sizeof(AssetHolderA8) == 0xf8, "AssetHolderA8 size");

// GLOBAL: KTSL2 0x1442ce654 (defined in ktsl2_data.cpp as g_activePlaybackFlag)
extern uint32_t g_activePlaybackFlag;

struct SoundPlayerImpl {
    virtual ~SoundPlayerImpl();                                     // [0] +0x00 (0x140309500 in ktsl2_engine_core)
    virtual void vfn_01() {}                                        // [1] +0x08
    virtual void SetParam(uint32_t id, float val) = 0;              // [2] +0x10
    virtual int32_t DispatchVfn38(uint32_t a1) = 0;                 // [3] +0x18
    virtual void vfn_04() {}                                        // [4] +0x20
    virtual int32_t GetPlaybackPos(float* out1, uint32_t* out2) = 0;// [5] +0x28
    virtual int32_t GetPlaybackSample(uint32_t* out1) = 0;          // [6] +0x30

    uint32_t m_soundType;           // +0x08
    uint32_t m_instanceId;          // +0x0c
    void* m_tag10;                  // +0x10
    int32_t m_state;                // +0x18
    uint32_t m_flags;               // +0x1c
    uint32_t m_u20;                 // +0x20
    uint32_t pad24;                 // +0x24
    RefCountedAsset* m_asset;       // +0x28
    SoundParamDesc m_paramDesc;     // +0x30..+0x47
    SoundPlayerImpl* m_link48Self;  // +0x48
    SoundOwnerLink50* m_link50;     // +0x50
    void* m_link58;                 // +0x58
    void* m_link60;                 // +0x60
    VoiceLimitLink m_limitLink;     // +0x68..+0x87
    struct CategoryLink88 {
        SoundPlayerImpl* m_self;
        void* m_node;
        void* m_prev;
        void* m_next;
        explicit CategoryLink88(SoundPlayerImpl* self)
            : m_self(self), m_node(NULL), m_prev(NULL), m_next(NULL) {}
    } m_catLink88;                  // +0x88..+0xa7
    uint32_t m_trackCount;          // +0xa8
    uint32_t padAC;                 // +0xac
    uint8_t* m_trackBusMap;         // +0xb0
    float m_fB8;                    // +0xb8
    uint32_t m_uBC;                 // +0xbc
    float m_fC0[4];                 // +0xc0..+0xcf
    uint32_t m_uD0;                 // +0xd0
    uint32_t padD4;                 // +0xd4
    AssetHolder58 m_holder120;      // +0xd8..+0x12f
    AssetHolder58 m_holder178;      // +0x130..+0x187
    AssetHolderA8 m_holder1d0;      // +0x188..+0x27f
    uint64_t m_u280;                // +0x280
    uint32_t m_u288;                // +0x288
    uint32_t pad28c;                // +0x28c
    uint32_t m_snapFlags;           // +0x290
    uint32_t m_snapAssetId;         // +0x294
    uint32_t m_snapParamIndex;      // +0x298
    uint32_t m_snapSoundType;       // +0x29c
    uint32_t m_snapTrackMask;       // +0x2a0
    uint32_t m_snapU2A4;            // +0x2a4
    float m_snapF2A8;               // +0x2a8
    float m_snapF2AC;               // +0x2ac
    float m_snapF2B0;               // +0x2b0
    uint32_t m_snapU2B4;            // +0x2b4
    uint32_t m_snapU2B8;            // +0x2b8
    float m_snapF2BC;               // +0x2bc
    float m_snapF2C0;               // +0x2c0
    float m_snapF2C4;               // +0x2c4
    float m_snapF2C8;               // +0x2c8
    float m_snapF2CC;               // +0x2cc
    float m_snapF2D0;               // +0x2d0
    uint32_t m_snapAsset30Id;       // +0x2d4
    uint32_t m_snapSub278Id;        // +0x2d8
    uint32_t m_snapLink50Id;        // +0x2dc
    void* m_snapP48;                // +0x2e0
    uint32_t m_u2E8;                // +0x2e8
    uint32_t m_u2EC;                // +0x2ec

    SoundPlayerImpl(
        uint8_t* trackBusBuf,
        RefCountedAsset* asset,
        const SoundParamDesc* paramDesc,
        void* tag10,
        uint32_t trackCount,
        const uint8_t* initTrackMap,
        float f0c,
        float f14,
        float f1c,
        float f24,
        RefCountedAsset* p30,
        SoundOwnerSub278* p38,
        float fB8,
        uint32_t uB0,
        void* p48,
        uint32_t initFlags,
        uint32_t optBC,
        uint32_t u20); // 0x140392ab0

    SoundPlayerImpl(
        uint8_t* trackBusBuf,
        uint32_t soundType,
        void* tag10,
        uint32_t trackCount,
        const uint8_t* initTrackMap,
        float f0c,
        float f14,
        float f1c,
        float f24,
        RefCountedAsset* p30,
        SoundOwnerSub278* p38,
        float fB8,
        void* p48,
        uint32_t initFlags,
        uint32_t optBC,
        uint32_t u20); // 0x140392f60

    int32_t SetStopFlag2E8(uint32_t val); // 0x140393d50
    void GetSnapshot(void* out) const;    // 0x1403939b0
    void UpdateSnapshot();                // 0x140394690
};
static_assert(offsetof(SoundPlayerImpl, m_limitLink) == 0x68, "SoundPlayerImpl::m_limitLink");
static_assert(offsetof(SoundPlayerImpl, m_holder120) == 0xd8, "SoundPlayerImpl::m_holder120");
static_assert(offsetof(SoundPlayerImpl, m_holder178) == 0x130, "SoundPlayerImpl::m_holder178");
static_assert(offsetof(SoundPlayerImpl, m_holder1d0) == 0x188, "SoundPlayerImpl::m_holder1d0");
static_assert(offsetof(SoundPlayerImpl, m_snapFlags) == 0x290, "SoundPlayerImpl::m_snapFlags");
static_assert(offsetof(SoundPlayerImpl, m_u2E8) == 0x2e8, "SoundPlayerImpl::m_u2E8");

struct SoundOwnerPrefix {
    virtual ~SoundOwnerPrefix() {}
    uint8_t pad_08[0x40];
};
static_assert(sizeof(SoundOwnerPrefix) == 0x48, "SoundOwnerPrefix size");

struct SoundOwner : public SoundOwnerPrefix, public SoundPlayerImpl {
    int32_t GetInfo(uint32_t* outA, bool* outB, uint32_t* outC) const;  // 0x1403a6830
    float CalcPriority(CompressorBusInfo** buses) const;                // 0x1403a6870
    int32_t StopAll(void* a1, bool immediate);                          // 0x1403a7140
};
static_assert(offsetof(SoundOwner, m_state) == 0x60, "SoundOwner::m_state");
static_assert(offsetof(SoundOwner, m_u2EC) == 0x334, "SoundOwner::m_u2EC");

struct EffectOwner {
    int32_t GetStreamInfo(uint32_t* out0, bool* out1, uint32_t* out2);  // 0x1403c5b50 (ktsl2_dsp_effects)
    float GetPriorityScore() const;                                     // 0x1403c5d00 (ktsl2_dsp_effects)
    int32_t StopAll(void* a1, bool immediate);                          // 0x1403c6150 (ktsl2_dsp_effects)
};

struct SeqOwner {
    int32_t GetStreamInfo(uint32_t* out0, bool* out1, uint32_t* out2) const; // 0x1403d5850 (ktsl2_dsp_effects)
    float CalcPriority(CompressorBusInfo** buses) const;                     // 0x1403d5970 (ktsl2_dsp_effects)
    int32_t StopAll(void* freeListSound, void* freeListEffect, bool immediate); // 0x1403d5a90 (ktsl2_dsp_effects)
};

struct SoundOwnerType23 : public SoundOwnerPrefix, public SoundPlayerImpl {
    int32_t GetInfo(uint32_t* outA, bool* outB, uint32_t* outC) const {
        return reinterpret_cast<EffectOwner*>(const_cast<SoundOwnerType23*>(this))->GetStreamInfo(outA, outB, outC);
    }
    float CalcPriority() const {
        return reinterpret_cast<const EffectOwner*>(this)->GetPriorityScore();
    }
    int32_t StopAll(void* a2, bool immediate) {
        return reinterpret_cast<EffectOwner*>(this)->StopAll(a2, immediate);
    }
};

struct SoundOwnerType4 : public SoundOwnerPrefix, public SoundPlayerImpl {
    int32_t GetInfo(uint32_t* outA, bool* outB, uint32_t* outC) const {
        return reinterpret_cast<const SeqOwner*>(this)->GetStreamInfo(outA, outB, outC);
    }
    float CalcPriority(CompressorBusInfo** buses) const {
        return reinterpret_cast<const SeqOwner*>(this)->CalcPriority(buses);
    }
    int32_t StopAll(void* a1, void* a2, bool immediate) {
        return reinterpret_cast<SeqOwner*>(this)->StopAll(a1, a2, immediate);
    }
};

struct ParamCurvePoint {
    float x;    // +0x00
    float y;    // +0x04
};

struct ParamCurveTable {
    uint32_t count;             // +0x00
    ParamCurvePoint points[1];  // +0x04
};

struct ParamCurveData {
    uint16_t type;          // +0x00
    uint16_t subType;       // +0x02
    uint32_t paramId;       // +0x04
    float defaultVal;       // +0x08
    uint32_t tableOffset;   // +0x0c

    float Evaluate(float x) const; // 0x140393a10
};

struct BusGainParamBlock {
    uint32_t dirtyMask;     // +0x00
    float gainA[8];         // +0x04..+0x23
    float gainB[8];         // +0x24..+0x43

    void SetBusGain(uint32_t idx, float a, float b); // 0x140393e70
};

struct BusRampArray {
    OwnerRampLinear ramps[8];

    void SetRamp(uint32_t idx, float target, uint32_t dur); // 0x140393f00
};

struct CommandPairBlock {
    uint32_t dirtyMask;     // +0x00
    uint32_t valA;          // +0x04
    uint32_t valB;          // +0x08

    void SetPair(uint32_t a, uint32_t b); // 0x1403941c0
};

// FUNCTION: KTSL2 0x140391930
VoiceLimitNode::VoiceLimitNode(const uint8_t* data, uint32_t limit)
    : SoundDataNode(*(const uint32_t*)(data + 0x0c), data)
    , m_limit(limit)
    , m_activeCount(0)
    , m_head(NULL)
    , m_tail(NULL) {}

// FUNCTION: KTSL2 0x140391990
SoundDataNode::~SoundDataNode() {}

// FUNCTION: KTSL2 0x1403919a0
SoundTreeNode::~SoundTreeNode() {}

// FUNCTION: KTSL2 0x1403919b0
SoundTreeNodeEx::~SoundTreeNodeEx() {}

// FUNCTION: KTSL2 0x1403919c0
VoiceLimitNode::~VoiceLimitNode() {}

// FUNCTION: KTSL2 0x140391ad0
bool VoiceLimitNode::PushBack(SoundPlayerImpl* player) {
    VoiceLimitLink* link = &player->m_limitLink;
    if (link->m_list != NULL) {
        return false;
    }
    if (m_tail != NULL) {
        m_tail->m_next = link;
        link->m_prev = m_tail;
    } else {
        m_head = link;
    }
    m_tail = link;
    link->m_list = this;
    ++m_activeCount;
    return true;
}

// FUNCTION: KTSL2 0x140391b30
void CategoryTreeNode::UpdateVolumes(
    uint32_t dirtyCatMask,
    const CategoryStateEntry* cats,
    uint32_t catCount,
    const DuckingStateEntry* ducks,
    uint32_t duckCount) {
    uint32_t catMask = m_categoryMask;
    if ((dirtyCatMask & catMask) != 0) {
        m_categoryVolume = 1.0f;
        for (uint32_t i = 0; i < catCount; ++i) {
            if ((catMask & (1u << i)) != 0) {
                m_categoryVolume *= cats[i].volume;
            }
        }
    }
    uint32_t duckMask = m_duckMask;
    m_duckLevel = 0.0f;
    if (duckMask != 0 && duckCount != 0) {
        for (uint32_t i = 0; i < duckCount; ++i) {
            if (((1u << i) & duckMask) != 0) {
                m_duckLevel = 1.0f - (1.0f - ducks[i].duckAmount) * (1.0f - m_duckLevel);
            }
        }
    }
    if (m_dupNext != NULL) {
        ((CategoryTreeNode*)m_dupNext)->UpdateVolumes(dirtyCatMask, cats, catCount, ducks, duckCount);
    }
    if (m_left != NULL) {
        ((CategoryTreeNode*)m_left)->UpdateVolumes(dirtyCatMask, cats, catCount, ducks, duckCount);
    }
    if (m_right != NULL) {
        ((CategoryTreeNode*)m_right)->UpdateVolumes(dirtyCatMask, cats, catCount, ducks, duckCount);
    }
}

static inline const uint8_t* AsBusMultiRouteRecord(const uint8_t* const* pData) {
    switch (*(const uint32_t*)*pData) {
    case 0xae4741deu:
    case 0xbfc43b5du:
        return *pData;
    default:
        return NULL;
    }
}

// FUNCTION: KTSL2 0x140391ef0
void BusRouteNode::ResolveSingle(uint32_t busCount, const BusIdTableEntry* buses) {
    const uint8_t* multi = AsBusMultiRouteRecord(&m_data);
    if (multi != NULL) {
        uint8_t resolved[16];
        uint32_t primaryId = *(const uint32_t*)(multi + 0x0c);
        resolved[0] = 0xff;
        for (uint32_t i = 0; i < busCount; ++i) {
            if (buses[i].busId == primaryId) {
                resolved[0] = (uint8_t)i;
                break;
            }
        }
        const uint32_t* extraIds = (const uint32_t*)(multi + *(const uint32_t*)(multi + 0x24));
        uint32_t extraCount = *(const uint32_t*)(multi + 0x20);
        uint8_t outCount = (resolved[0] < busCount) ? 1 : 0;
        for (uint32_t k = 1; k <= extraCount; ++k) {
            uint32_t id = extraIds[k - 1];
            uint8_t* dst = &resolved[outCount];
            *dst = 0xff;
            for (uint32_t i = 0; i < busCount; ++i) {
                if (buses[i].busId == id) {
                    *dst = (uint8_t)i;
                    break;
                }
            }
            if (*dst < busCount) {
                ++outCount;
            }
        }
        for (uint32_t i = 0; i < m_busSlotCount; ++i) {
            if (i < outCount) {
                m_busIndices[i] = resolved[i];
            } else {
                m_busIndices[i] = 0xff;
            }
        }
    } else {
        uint32_t primaryId = *(const uint32_t*)(m_data + 0x0c);
        uint8_t idx = 0xff;
        for (uint8_t i = 0; i < busCount; ++i) {
            if (buses[i].busId == primaryId) {
                idx = i;
                break;
            }
        }
        if (idx < busCount) {
            m_busIndices[0] = idx;
        }
    }
}

// FUNCTION: KTSL2 0x140392110
void BusRouteNode::ResolveTree(uint32_t busCount, const BusIdTableEntry* buses) {
    BusRouteNode* node = this;
    do {
        node->ResolveSingle(busCount, buses);
        if (node->m_dupNext != NULL) {
            ((BusRouteNode*)node->m_dupNext)->ResolveTree(busCount, buses);
        }
        if (node->m_left != NULL) {
            ((BusRouteNode*)node->m_left)->ResolveTree(busCount, buses);
        }
        node = (BusRouteNode*)node->m_right;
    } while (node != NULL);
}

// FUNCTION: KTSL2 0x1403921a0
void SendRouteNode::ResolveTree(uint32_t busCount, const BusIdTableEntry* buses) {
    SendRouteNode* node = this;
    do {
        const uint8_t* data = node->m_data;
        const uint32_t* sendIds = (const uint32_t*)(data + *(const uint32_t*)(data + 0x10));
        for (uint32_t i = 0; i < *(const uint32_t*)(data + 0x0c); ++i) {
            node->m_sendBusIdx[i] = 0xff;
            node->m_sendBusCh[i] = 0xff;
            for (uint32_t j = 0; j < busCount; ++j) {
                if (buses[j].busId == sendIds[i]) {
                    node->m_sendBusIdx[i] = (uint8_t)j;
                    node->m_sendBusCh[i] = buses[j].channelCount;
                    break;
                }
            }
        }
        if (node->m_dupNext != NULL) {
            ((SendRouteNode*)node->m_dupNext)->ResolveTree(busCount, buses);
        }
        if (node->m_left != NULL) {
            ((SendRouteNode*)node->m_left)->ResolveTree(busCount, buses);
        }
        node = (SendRouteNode*)node->m_right;
    } while (node != NULL);
}

// FUNCTION: KTSL2 0x1403922b0
void BusRouteNode::ClearSingle() {
    for (uint32_t i = 0; i < m_busSlotCount; ++i) {
        m_busIndices[i] = 0xff;
    }
}

// FUNCTION: KTSL2 0x1403922e0
void BusRouteNode::ClearTree() {
    for (uint32_t i = 0; i < m_busSlotCount; ++i) {
        m_busIndices[i] = 0xff;
    }
    if (m_dupNext != NULL) {
        ((BusRouteNode*)m_dupNext)->ClearTree();
    }
    if (m_left != NULL) {
        ((BusRouteNode*)m_left)->ClearTree();
    }
    if (m_right != NULL) {
        ((BusRouteNode*)m_right)->ClearTree();
    }
}

// FUNCTION: KTSL2 0x140392350
void SendRouteNode::ClearTree() {
    SendRouteNode* node = this;
    do {
        const uint8_t* data = node->m_data;
#pragma loop(no_vector)
        for (uint32_t i = 0; i < *(const uint32_t*)(data + 0x0c); ++i) {
            node->m_sendBusIdx[i] = 0xff;
            node->m_sendBusCh[i] = 0xff;
        }
        if (node->m_dupNext != NULL) {
            ((SendRouteNode*)node->m_dupNext)->ClearTree();
        }
        if (node->m_left != NULL) {
            ((SendRouteNode*)node->m_left)->ClearTree();
        }
        node = (SendRouteNode*)node->m_right;
    } while (node != NULL);
}

// FUNCTION: KTSL2 0x1403923d0
void VoiceLimitNode::EnforceLimit(void* a1, void* a2, CompressorBusInfo** buses) {
    if (m_limit == 0) {
        return;
    }
    while (m_activeCount > m_limit) {
        SoundPlayerImpl* victim = NULL;
        int32_t bestPrio = (int32_t)0x80000000;
        float bestVol = 0.0f;
        uint32_t playingCount = 0;

        for (VoiceLimitLink* cur = m_head; cur != NULL; cur = cur->m_next) {
            SoundPlayerImpl* player = cur->m_player;
            if (player->m_state != 2) {
                continue;
            }
            uint32_t prio = 0x80000000u;
            bool tieBreak = false;
            ++playingCount;
            float vol = 0.0f;
            switch ((int32_t)player->m_soundType) {
            case 1: {
                SoundOwner* owner = static_cast<SoundOwner*>(player);
                owner->GetInfo(&prio, &tieBreak, NULL);
                vol = owner->CalcPriority(buses);
                break;
            }
            case 2:
            case 3: {
                SoundOwnerType23* owner = static_cast<SoundOwnerType23*>(player);
                owner->GetInfo(&prio, &tieBreak, NULL);
                vol = owner->CalcPriority();
                break;
            }
            case 4: {
                SoundOwnerType4* owner = static_cast<SoundOwnerType4*>(player);
                owner->GetInfo(&prio, &tieBreak, NULL);
                vol = owner->CalcPriority(buses);
                break;
            }
            default:
                break;
            }

            if (victim != NULL) {
                int32_t sPrio = (int32_t)prio;
                if (sPrio > bestPrio) {
                    continue;
                }
                if (sPrio == bestPrio) {
                    if (bestVol >= 0.0f) {
                        if (vol < 0.0f || vol > bestVol) {
                            continue;
                        }
                        if (vol < bestVol) {
                        } else if (!tieBreak) {
                            continue;
                        }
                    } else {
                        if (!(vol > 0.0f) && !tieBreak) {
                            continue;
                        }
                    }
                }
            }
            bestPrio = (int32_t)prio;
            bestVol = vol;
            victim = player;
        }

        if (victim == NULL || playingCount <= m_limit) {
            break;
        }

        switch ((int32_t)victim->m_soundType) {
        case 1: {
            SoundOwner* owner = static_cast<SoundOwner*>(victim);
            owner->StopAll(a1, true);
            owner->m_u2EC = 9;
            owner->m_state = 3;
            break;
        }
        case 2:
        case 3: {
            SoundOwnerType23* owner = static_cast<SoundOwnerType23*>(victim);
            owner->StopAll(a2, true);
            owner->m_u2EC = 9;
            owner->m_state = 3;
            break;
        }
        case 4: {
            SoundOwnerType4* owner = static_cast<SoundOwnerType4*>(victim);
            owner->StopAll(a1, a2, true);
            owner->m_u2EC = 9;
            owner->m_state = 3;
            break;
        }
        default:
            break;
        }
    }
}

// FUNCTION: KTSL2 0x1403926e0
bool VoiceLimitLink::Unlink(VoiceLimitNode* list) {
    if (m_list != list) {
        return false;
    }
    if (list->m_head == this) {
        if (list->m_tail == this) {
            list->m_head = NULL;
            list->m_tail = NULL;
        } else {
            list->m_head = m_next;
            m_next->m_prev = NULL;
            m_next = NULL;
        }
    } else if (list->m_tail == this) {
        list->m_tail = m_prev;
        m_prev->m_next = NULL;
        m_prev = NULL;
    } else {
        m_prev->m_next = m_next;
        m_next->m_prev = m_prev;
        m_prev = NULL;
        m_next = NULL;
    }
    m_list = NULL;
    --list->m_activeCount;
    return true;
}

// FUNCTION: KTSL2 0x1403927b0
bool VoiceLimitNode::Remove(SoundPlayerImpl* player) {
    return player->m_limitLink.Unlink(this);
}

struct SoundParamRec368 {
    uint32_t magic;
    uint32_t u04;
    uint32_t u08;
    union {
        struct {
            uint32_t b0 : 1;
            uint32_t b1 : 1;
            uint32_t b2 : 1;
            uint32_t b3 : 1;
        };
        uint32_t raw;
    } bits;
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
};

struct SoundParamRecC18 {
    uint32_t u00;
    union {
        struct {
            uint32_t b0 : 1;
            uint32_t b1 : 1;
            uint32_t b2 : 1;
            uint32_t b3 : 1;
            uint32_t b4 : 1;
        };
        uint32_t raw;
    } bits;
    uint32_t f08;
    uint32_t f0c;
    uint32_t f10;
    uint32_t f14;
};

// FUNCTION: KTSL2 0x1403927d0
SoundParamDesc::SoundParamDesc(const RefCountedAsset* asset, uint32_t idx)
    : index(idx) {
    flags = 0;
    mode = 0;
    field04 = 0;
    field08 = 0;
    field10 = 0;
    field14 = 0;
    const uint8_t* data = asset->m_data;
    if (data == NULL) {
        flags = 1;
        return;
    }
    switch (*(const uint32_t*)data) {
    case 0x368c88bdu: {
        const SoundParamRec368* r = (const SoundParamRec368*)data;
        if ((r->bits.raw & 1u) != 0) {
            flags = 2u;
        }
        if (((uint8_t)(r->bits.raw >> 3) & 1u) != 0) {
            flags |= 0x10u;
        }
        if (((uint8_t)(r->bits.raw >> 2) & 1u) != 0) {
            flags |= 8u;
        }
        if (((uint8_t)(r->bits.raw >> 1) & 1u) != 0) {
            flags |= 4u;
        }
        field04 = r->f10;
        field08 = r->f14;
        field10 = r->f18;
        switch (r->bits.raw & 0x30u) {
        case 0x10u:
            mode = 1;
            field14 = r->f1c;
            break;
        case 0x20u:
            mode = 2;
            field14 = r->f1c;
            break;
        case 0x30u:
            mode = 3;
            field14 = r->f1c;
            break;
        default:
            break;
        }
        return;
    }
    case 0xc18ec4c9u: {
        const SoundParamRecC18* rec = (const SoundParamRecC18*)Asset_FindSubRecord(data, idx);
        if (rec == NULL) {
            flags = 1;
            return;
        }
        if (((uint8_t)(rec->bits.raw >> 1) & 1u) != 0) {
            flags = 2u;
        }
        if (((uint8_t)(rec->bits.raw >> 4) & 1u) != 0) {
            flags |= 0x10u;
        }
        if (((uint8_t)(rec->bits.raw >> 3) & 1u) != 0) {
            flags |= 8u;
        }
        if (((uint8_t)(rec->bits.raw >> 2) & 1u) != 0) {
            flags |= 4u;
        }
        field04 = rec->f08;
        field08 = rec->f0c;
        field10 = rec->f10;
        switch (rec->bits.raw & 0x60u) {
        case 0x20u:
            mode = 1;
            field14 = rec->f14;
            break;
        case 0x40u:
            mode = 2;
            field14 = rec->f14;
            break;
        case 0x60u:
            mode = 3;
            field14 = rec->f14;
            break;
        default:
            break;
        }
        return;
    }
    case 0xf13bd2a9u:
        flags = 0;
        field04 = 0;
        field08 = 0;
        return;
    default:
        flags = 1;
        return;
    }
}

// FUNCTION: KTSL2 0x140392a10
AssetHolder58::AssetHolder58(
    float f0c, float f14, float f1c, float f24, RefCountedAsset* p30, SoundOwnerSub278* p38, void* p48)
    : m_dirty(0)
    , m_u04(0)
    , m_f08(0.0f)
    , m_f0c(f0c)
    , m_f10(0.0f)
    , m_f14(f14)
    , m_f18(0.0f)
    , m_f1c(f1c)
    , m_f20(0.0f)
    , m_f24(f24)
    , m_f28(0.0f)
    , m_p30(p30)
    , m_p38(p38)
    , m_f40(-1.0f)
    , m_p48(p48)
    , m_f50(0.0f)
    , m_f54(0.0f) {
    if (p30 != NULL) {
        _InterlockedIncrement(&p30->m_refCount);
    }
    if (m_p38 != NULL) {
        _InterlockedIncrement(&m_p38->m_refCount);
    }
}

// FUNCTION: KTSL2 0x140392ab0
SoundPlayerImpl::SoundPlayerImpl(
    uint8_t* trackBusBuf,
    RefCountedAsset* asset,
    const SoundParamDesc* paramDesc,
    void* tag10,
    uint32_t trackCount,
    const uint8_t* initTrackMap,
    float f0c,
    float f14,
    float f1c,
    float f24,
    RefCountedAsset* p30,
    SoundOwnerSub278* p38,
    float fB8,
    uint32_t uB0,
    void* p48,
    uint32_t initFlags,
    uint32_t optBC,
    uint32_t u20)
    : m_soundType(GetKtsrEntryType(asset->m_data))
    , m_instanceId(++g_activePlaybackFlag)
    , m_tag10(tag10)
    , m_state(0)
    , m_flags(tag10 != NULL ? 0x2000u : 0u)
    , m_u20(u20)
    , m_asset(asset)
    , m_paramDesc(*paramDesc)
    , m_link48Self(this)
    , m_link50(NULL)
    , m_link58(NULL)
    , m_link60(NULL)
    , m_limitLink(this)
    , m_catLink88(this)
    , m_trackCount(trackCount)
    , m_trackBusMap(trackBusBuf)
    , m_fB8(fB8)
    , m_uBC((initFlags & 0x80u) != 0 ? optBC : 0u)
    , m_uD0(0)
    , m_holder120(f0c, f14, f1c, f24, p30, p38, p48)
    , m_holder178(f0c, f14, f1c, f24, p30, p38, p48)
    , m_holder1d0(f0c, f14, f1c, f24, p30, p38, p48, (initFlags & 1u) != 0, uB0)
    , m_u280(0)
    , m_u288(0)
    , m_u2E8(0)
    , m_u2EC(1) {
    for (uint32_t i = 0; i < trackCount; ++i) {
        m_trackBusMap[i] = initTrackMap[i];
    }
    m_fC0[0] = 1.0f;
    m_fC0[1] = 1.0f;
    m_fC0[2] = 1.0f;
    m_fC0[3] = 1.0f;
    if ((initFlags & 8u) != 0) {
        m_flags |= 0x10u;
    }
    if ((initFlags & 0x10u) != 0) {
        m_flags |= 0x20u;
    }
    if ((initFlags & 0x20u) != 0) {
        m_flags |= 0x40u;
    }
    if ((initFlags & 2u) != 0) {
        m_flags |= 0x80u;
    }
    if ((initFlags & 0x80u) != 0) {
        m_flags |= 0x100u;
    }
    if ((initFlags & 0x100u) != 0) {
        m_flags |= 0x200u;
    }
    if ((initFlags & 0x600u) != 0) {
        m_flags |= 0x400u;
    }
    if ((initFlags & 0x1800u) != 0) {
        m_flags |= 0x800u;
    }
    if ((initFlags & 0x2000u) != 0) {
        m_flags |= 0x1000u;
    }
}

// FUNCTION: KTSL2 0x140392f60
SoundPlayerImpl::SoundPlayerImpl(
    uint8_t* trackBusBuf,
    uint32_t soundType,
    void* tag10,
    uint32_t trackCount,
    const uint8_t* initTrackMap,
    float f0c,
    float f14,
    float f1c,
    float f24,
    RefCountedAsset* p30,
    SoundOwnerSub278* p38,
    float fB8,
    void* p48,
    uint32_t initFlags,
    uint32_t optBC,
    uint32_t u20)
    : m_soundType(soundType)
    , m_instanceId(++g_activePlaybackFlag)
    , m_tag10(tag10)
    , m_state(0)
    , m_flags(tag10 != NULL ? 0x2000u : 0u)
    , m_u20(u20)
    , m_asset(NULL)
    , m_paramDesc()
    , m_link48Self(this)
    , m_link50(NULL)
    , m_link58(NULL)
    , m_link60(NULL)
    , m_limitLink(this)
    , m_catLink88(this)
    , m_trackCount(trackCount)
    , m_trackBusMap(trackBusBuf)
    , m_fB8(fB8)
    , m_uBC((initFlags & 0x80u) != 0 ? optBC : 0u)
    , m_uD0(0)
    , m_holder120(f0c, f14, f1c, f24, p30, p38, p48)
    , m_holder178(f0c, f14, f1c, f24, p30, p38, p48)
    , m_holder1d0(f0c, f14, f1c, f24, p30, p38, p48, (initFlags & 1u) != 0, 0u)
    , m_u280(0)
    , m_u288(0)
    , m_u2E8(0)
    , m_u2EC(1) {
    for (uint32_t i = 0; i < trackCount; ++i) {
        m_trackBusMap[i] = initTrackMap[i];
    }
    m_fC0[0] = 1.0f;
    m_fC0[1] = 1.0f;
    m_fC0[2] = 1.0f;
    m_fC0[3] = 1.0f;
    if ((initFlags & 8u) != 0) {
        m_flags |= 0x10u;
    }
    if ((initFlags & 0x10u) != 0) {
        m_flags |= 0x20u;
    }
    if ((initFlags & 0x20u) != 0) {
        m_flags |= 0x40u;
    }
    if ((initFlags & 2u) != 0) {
        m_flags |= 0x80u;
    }
    if ((initFlags & 0x80u) != 0) {
        m_flags |= 0x100u;
    }
    if ((initFlags & 0x100u) != 0) {
        m_flags |= 0x200u;
    }
    if ((initFlags & 0x600u) != 0) {
        m_flags |= 0x400u;
    }
    if ((initFlags & 0x1800u) != 0) {
        m_flags |= 0x800u;
    }
    if ((initFlags & 0x2000u) != 0) {
        m_flags |= 0x1000u;
    }
}

// FUNCTION: KTSL2 0x1403933b0
AssetHolderA8::AssetHolderA8(
    float r20, float r40, float r60, float r80, RefCountedAsset* asset, SoundOwnerSub278* sub278, void* pB8, bool muted, uint32_t uB0)
    : m_dirty(0)
    , m_f0c(0.0f)
    , m_f10(0.0f)
    , m_f14(0.0f)
    , m_f18(0.0f)
    , m_ramp20(r20)
    , m_ramp40(r40)
    , m_ramp60(r60)
    , m_ramp80(r80)
    , m_asset(asset)
    , m_p278(sub278)
    , m_uB0(uB0)
    , m_pB8(pB8)
    , m_fC0(muted ? 0.0f : 1.0f)
    , m_rampC8(muted ? 0.0f : 1.0f)
    , m_iE8(-1)
    , m_uEC(0)
    , m_fF0(0.0f) {
    if (m_asset != NULL) {
        _InterlockedIncrement(&m_asset->m_refCount);
    }
    if (m_p278 != NULL) {
        _InterlockedIncrement(&m_p278->m_refCount);
    }
}

// FUNCTION: KTSL2 0x140393580
uint32_t ToDeferredStopMode(uint32_t mode) {
    switch ((int32_t)mode) {
    case 0: return 6;
    case 2: return 7;
    case 3: return 8;
    case 4: return 9;
    case 5: return 10;
    default: return mode;
    }
}

// FUNCTION: KTSL2 0x1403935d0
int32_t FindNthSetBit8(uint32_t mask, uint32_t n) {
    uint32_t m = (uint8_t)mask;
    int32_t bit = 0;
    uint32_t cur = 1;
    do {
        while (bit < 8) {
            if ((m & cur) != 0) {
                break;
            }
            ++bit;
            cur <<= 1;
        }
        if (bit >= 8) {
            return -1;
        }
        if (n == 0) {
            return bit;
        }
        --n;
        m &= ~cur;
    } while (m != 0);
    return -1;
}

int32_t MapChannelIndex_Mode1000(uint32_t totalCh, uint32_t mask, uint32_t idx);
int32_t MapChannelIndex_Mode2000(uint32_t totalCh, uint32_t mask, uint32_t idx);

// FUNCTION: KTSL2 0x140393620
int32_t MapChannelIndex(uint32_t totalCh, uint32_t mask, uint32_t idx, uint32_t orderMode) {
    switch (orderMode) {
    case 0x1000u:
        return MapChannelIndex_Mode1000(totalCh, mask, idx);
    case 0x2000u:
        return MapChannelIndex_Mode2000(totalCh, mask, idx);
    default:
        return FindNthSetBit8(mask, idx);
    }
}

// FUNCTION: KTSL2 0x140393690
int32_t MapChannelIndex_Mode1000(uint32_t totalCh, uint32_t mask, uint32_t idx) {
    if (totalCh == 6) {
        int32_t bit = FindNthSetBit8(mask, idx);
        switch (bit) {
        case 0: return 2;
        case 1: return 0;
        case 2: return 1;
        case 3: return 4;
        case 4: return 5;
        case 5: return 3;
        default: return -1;
        }
    }
    if (totalCh == 8) {
        int32_t bit = FindNthSetBit8(mask, idx);
        switch (bit) {
        case 0: return 2;
        case 1: return 0;
        case 2: return 1;
        case 3: return 4;
        case 4: return 5;
        case 5: return 6;
        case 6: return 7;
        case 7: return 3;
        default: return -1;
        }
    }
    return FindNthSetBit8(mask, idx);
}

// FUNCTION: KTSL2 0x140393820
int32_t MapChannelIndex_Mode2000(uint32_t totalCh, uint32_t mask, uint32_t idx) {
    if (totalCh == 6) {
        int32_t bit = FindNthSetBit8(mask, idx);
        switch (bit) {
        case 0: return 0;
        case 1: return 2;
        case 2: return 1;
        case 3: return 4;
        case 4: return 5;
        case 5: return 3;
        default: return -1;
        }
    }
    if (totalCh == 8) {
        int32_t bit = FindNthSetBit8(mask, idx);
        switch (bit) {
        case 0: return 0;
        case 1: return 2;
        case 2: return 1;
        case 3: return 4;
        case 4: return 5;
        case 5: return 6;
        case 6: return 7;
        case 7: return 3;
        default: return -1;
        }
    }
    return FindNthSetBit8(mask, idx);
}

// FUNCTION: KTSL2 0x1403939b0
void SoundPlayerImpl::GetSnapshot(void* out) const {
    if (out != NULL) {
        memcpy(out, &m_snapFlags, 0x58);
    }
}

// FUNCTION: KTSL2 0x140393a10
float ParamCurveData::Evaluate(float x) const {
    // mode: 1 = exponential (subType 0/1), 0 = linear. The original materialises
    // it with a cmov from the loop index register (i == 1), i.e. a copy of i.
    int32_t mode = 0;
    uint32_t i = 1;
    if (subType <= 1) {
        mode = (int32_t)i;
    }
    const ParamCurveTable* tbl = (const ParamCurveTable*)((const uint8_t*)this + tableOffset);
    if (tbl == NULL || tbl->count == 0) {
        return 0.0f;
    }
    uint32_t count = tbl->count;
    const ParamCurvePoint* pt = &tbl->points[0];
    float prevX = pt->x;
    if (x <= prevX) {
        return pt->y;
    }
    float prevY = pt->y;
    ++pt;
    for (; i < count; ++i, ++pt) {
        if (x < pt->x) {
            switch (mode) {
            case 1: {
                float ratio = (prevY > 0.0f) ? (pt->y / prevY) : 100000.0f;
                if (ratio < 1e-5f) {
                    ratio = 1e-5f;
                } else if (ratio > 100000.0f) {
                    ratio = 100000.0f;
                }
                return powf(ratio, (x - prevX) / (pt->x - prevX)) * prevY;
            }
            default:
                return ((pt->y - prevY) * (x - prevX)) / (pt->x - prevX) + prevY;
            }
        }
        prevX = pt->x;
        prevY = pt->y;
    }
    return prevY;
}

// FUNCTION: KTSL2 0x140393b80
bool RefCountedAsset::EvalOverride(void* rng, float* out) {
    const uint8_t* data = m_data;
    switch (*(const uint32_t*)data) {
    case 0xe63eb67bu:
        *out = *(const float*)(data + 0x14);
        return true;
    case 0xee648f16u:
        *out = EvalRandomRange(data + 0x14, rng);
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x140393be0
bool IsDeferredStopMode(uint32_t mode) {
    return (mode - 6u) <= 4u;
}

// FUNCTION: KTSL2 0x140393bf0
void AssetHolder58::Set100(float a) {
    m_dirty &= ~0x200u;
    m_dirty |= 0x100u;
    m_f50 = a;
}

// FUNCTION: KTSL2 0x140393c10
void AssetHolderA8::Set100(uint32_t a) {
    if (a == 0) {
        m_rampC8.m_start = 0.0f;
        m_rampC8.m_target = 0.0f;
        m_rampC8.m_cur = 0.0f;
        m_rampC8.m_elapsed = 0;
        m_rampC8.m_dur = 0;
    } else {
        // Bit copy (original moves m_cur through a GPR and re-reads it for the multiply).
        *(uint32_t*)&m_rampC8.m_start = *(const uint32_t*)&m_rampC8.m_cur;
        m_rampC8.m_target = 0.0f;
        m_rampC8.m_elapsed = 0;
        m_rampC8.m_dur = (uint32_t)((float)a * m_rampC8.m_cur);
    }
}

// FUNCTION: KTSL2 0x140393c80
void AssetHolder58::Set200(float a) {
    m_dirty &= ~0x100u;
    m_dirty |= 0x200u;
    m_f50 = a;
}

// FUNCTION: KTSL2 0x140393ca0
void AssetHolderA8::Set200(uint32_t a) {
    if (a == 0) {
        m_rampC8.m_target = 1.0f;
        m_rampC8.m_start = 1.0f;
        m_rampC8.m_elapsed = 0;
        m_rampC8.m_dur = 0;
        m_rampC8.m_cur = 1.0f;
    } else {
        *(uint32_t*)&m_rampC8.m_start = *(const uint32_t*)&m_rampC8.m_cur;
        m_rampC8.m_target = 1.0f;
        m_rampC8.m_elapsed = 0;
        m_rampC8.m_dur = (uint32_t)((1.0f - m_rampC8.m_cur) * (float)a);
    }
}

// FUNCTION: KTSL2 0x140393d30
void AssetHolder58::Set800(float a) {
    m_dirty |= 0x800u;
    m_f54 = a;
}

// FUNCTION: KTSL2 0x140393d40
void AssetHolderA8::Set800(float a) {
    m_dirty |= 2u;
    m_fF0 = a;
}

// FUNCTION: KTSL2 0x140393d50
int32_t SoundPlayerImpl::SetStopFlag2E8(uint32_t val) {
    if ((m_flags & 0x10000u) != 0) {
        return -64;
    }
    m_u2E8 = val;
    m_flags |= 0x10000u;
    return 0;
}

// FUNCTION: KTSL2 0x140393d80
SoundOwnerSub278* AssetHolder58::SetSub278(SoundOwnerSub278* a) {
    if (m_p38 == a) {
        return NULL;
    }
    SoundOwnerSub278* released = NULL;
    if (m_p38 != NULL) {
        if (_InterlockedExchangeAdd(&m_p38->m_refCount, -1) == 1) {
            released = m_p38;
        }
        m_p38 = NULL;
    }
    if (a != NULL) {
        _InterlockedIncrement(&a->m_refCount);
        m_p38 = a;
    }
    m_dirty |= 0x40u;
    return released;
}

// FUNCTION: KTSL2 0x140393de0
SoundOwnerSub278* AssetHolderA8::SetSub278(SoundOwnerSub278* a) {
    if (m_p278 == a) {
        return NULL;
    }
    SoundOwnerSub278* released = NULL;
    if (m_p278 != NULL) {
        if (_InterlockedExchangeAdd(&m_p278->m_refCount, -1) == 1) {
            released = m_p278;
        }
        m_p278 = NULL;
    }
    if (a != NULL) {
        _InterlockedIncrement(&a->m_refCount);
        m_p278 = a;
    }
    return released;
}

// FUNCTION: KTSL2 0x140393e40
void AssetHolder58::Set02(float a, float b) {
    if (m_f0c != a || m_f10 != b) {
        m_dirty |= 2u;
        m_f0c = a;
        m_f10 = b;
    }
}

// FUNCTION: KTSL2 0x140393e70
void BusGainParamBlock::SetBusGain(uint32_t idx, float a, float b) {
    if (idx >= 8) {
        return;
    }
    if (gainA[idx] != a || gainB[idx] != b) {
        gainA[idx] = a;
        gainB[idx] = b;
        dirtyMask |= (1 << idx);
    }
}

// FUNCTION: KTSL2 0x140393ec0
void AssetHolderA8::Set02(float a, uint32_t b) {
    m_ramp20.m_target = a;
    if (b == 0) {
        m_ramp20.m_start = a;
        m_ramp20.m_elapsed = 0;
        m_ramp20.m_dur = 0;
        m_ramp20.m_cur = a;
    } else {
        m_ramp20.m_start = m_ramp20.m_cur;
        m_ramp20.m_elapsed = 0;
        m_ramp20.m_dur = b;
    }
}

// FUNCTION: KTSL2 0x140393f00
void BusRampArray::SetRamp(uint32_t idx, float target, uint32_t dur) {
    if (idx >= 8) {
        return;
    }
    if (dur == 0) {
        OwnerRampLinear* r = &ramps[idx];
        r->m_target = target;
        r->m_start = target;
        r->m_cur = target;
        r->m_elapsed = 0;
        r->m_dur = 0;
        return;
    }
    OwnerRampLinear* r = &ramps[idx];
    r->m_start = r->m_cur;
    r->m_target = target;
    r->m_elapsed = 0;
    r->m_dur = dur;
}

// FUNCTION: KTSL2 0x140393f60
void AssetHolder58::Set10(float a, float b) {
    if (m_f24 != a || m_f28 != b) {
        m_dirty |= 0x10u;
        m_f24 = a;
        m_f28 = b;
    }
}

// FUNCTION: KTSL2 0x140393f90
void AssetHolderA8::Set10(float a, uint32_t b) {
    m_ramp80.m_target = a;
    if (b == 0) {
        m_ramp80.m_start = a;
        m_ramp80.m_elapsed = 0;
        m_ramp80.m_dur = 0;
        m_ramp80.m_cur = a;
    } else {
        m_ramp80.m_start = m_ramp80.m_cur;
        m_ramp80.m_elapsed = 0;
        m_ramp80.m_dur = b;
    }
}

// FUNCTION: KTSL2 0x140393ff0
void AssetHolder58::Set08(float a, float b) {
    if (m_f1c != a || m_f20 != b) {
        m_dirty |= 8u;
        m_f1c = a;
        m_f20 = b;
    }
}

// FUNCTION: KTSL2 0x140394020
void AssetHolderA8::Set08(float a, uint32_t b) {
    m_ramp60.m_target = a;
    if (b == 0) {
        m_ramp60.m_start = a;
        m_ramp60.m_elapsed = 0;
        m_ramp60.m_dur = 0;
        m_ramp60.m_cur = a;
    } else {
        m_ramp60.m_start = m_ramp60.m_cur;
        m_ramp60.m_elapsed = 0;
        m_ramp60.m_dur = b;
    }
}

// FUNCTION: KTSL2 0x140394060
RefCountedAsset* AssetHolder58::SetAsset(RefCountedAsset* a) {
    if (m_p30 == a) {
        return NULL;
    }
    RefCountedAsset* released = NULL;
    if (m_p30 != NULL) {
        if (_InterlockedExchangeAdd(&m_p30->m_refCount, -1) == 1) {
            released = m_p30;
        }
        m_p30 = NULL;
    }
    if (a != NULL) {
        _InterlockedIncrement(&a->m_refCount);
        m_p30 = a;
    }
    m_dirty |= 0x20u;
    return released;
}

// FUNCTION: KTSL2 0x1403940c0
RefCountedAsset* AssetHolderA8::SetAsset(RefCountedAsset* a) {
    if (m_asset == a) {
        return NULL;
    }
    RefCountedAsset* released = NULL;
    if (m_asset != NULL) {
        if (_InterlockedExchangeAdd(&m_asset->m_refCount, -1) == 1) {
            released = m_asset;
        }
        m_asset = NULL;
    }
    if (a != NULL) {
        _InterlockedIncrement(&a->m_refCount);
        m_asset = a;
    }
    return released;
}

// FUNCTION: KTSL2 0x140394120
void AssetHolder58::Set04(float a, float b) {
    if (m_f14 != a || m_f18 != b) {
        m_dirty |= 4u;
        m_f14 = a;
        m_f18 = b;
    }
}

// FUNCTION: KTSL2 0x140394150
void AssetHolderA8::Set04(float a, uint32_t b) {
    m_ramp40.m_target = a;
    if (b == 0) {
        m_ramp40.m_start = a;
        m_ramp40.m_elapsed = 0;
        m_ramp40.m_dur = 0;
        m_ramp40.m_cur = a;
    } else {
        m_ramp40.m_start = m_ramp40.m_cur;
        m_ramp40.m_elapsed = 0;
        m_ramp40.m_dur = b;
    }
}

// FUNCTION: KTSL2 0x140394190
bool AssetHolder58::Set400(float a, bool b) {
    if (!b && m_f40 >= 0.0f) {
        return false;
    }
    m_dirty |= 0x400u;
    m_f40 = a;
    return true;
}

// FUNCTION: KTSL2 0x1403941c0
void CommandPairBlock::SetPair(uint32_t a, uint32_t b) {
    if (valA != a || valB != b) {
        dirtyMask |= 1u;
        valA = a;
        valB = b;
    }
}

// FUNCTION: KTSL2 0x1403941e0
void AssetHolder58::Set80(void* a) {
    if (m_p48 != a) {
        m_dirty |= 0x80u;
        m_p48 = a;
    }
}

// FUNCTION: KTSL2 0x140394200
void AssetHolderA8::Set80(void* a) {
    m_pB8 = a;
}

// FUNCTION: KTSL2 0x140394210
void AssetHolder58::Set01(uint32_t a, float b) {
    if ((m_dirty & 1u) != 0) {
        switch ((int32_t)a) {
        case 0:
            return;
        case 1:
            m_u04 = 1;
            m_f08 = 0.0f;
            return;
        case 6:
            m_u04 = ToDeferredStopMode(m_u04);
            return;
        default: {
            uint32_t cur = m_u04;
            if (cur == 0) {
                m_u04 = a;
                m_f08 = b;
            } else if (cur == 6) {
                m_u04 = ToDeferredStopMode(a);
                m_f08 = b;
            } else if (cur != 1) {
                if (m_f08 > b) {
                    if (IsDeferredStopMode(cur) || IsDeferredStopMode(a)) {
                        m_u04 = ToDeferredStopMode(a);
                    } else {
                        m_u04 = a;
                    }
                    m_f08 = b;
                } else if (IsDeferredStopMode(a)) {
                    m_u04 = ToDeferredStopMode(cur);
                }
            }
            return;
        }
        }
    }
    m_dirty |= 1u;
    m_u04 = a;
    m_f08 = b;
}

// FUNCTION: KTSL2 0x1403943e0
void AssetHolderA8::Set01(uint32_t a, float b) {
    if ((m_dirty & 1u) != 0) {
        switch ((int32_t)a) {
        case 0:
            return;
        case 1:
            m_u04 = 1;
            m_f08 = 0.0f;
            return;
        case 6:
            m_u04 = ToDeferredStopMode(m_u04);
            return;
        default: {
            uint32_t cur = m_u04;
            if (cur == 0) {
                m_u04 = a;
                m_f08 = b;
            } else if (cur == 6) {
                m_u04 = ToDeferredStopMode(a);
                m_f08 = b;
            } else if (cur != 1) {
                if (m_f08 > b) {
                    if (IsDeferredStopMode(cur) || IsDeferredStopMode(a)) {
                        m_u04 = ToDeferredStopMode(a);
                    } else {
                        m_u04 = a;
                    }
                    m_f08 = b;
                } else if (IsDeferredStopMode(a)) {
                    m_u04 = ToDeferredStopMode(cur);
                }
            }
            return;
        }
        }
    }
    m_dirty |= 1u;
    m_u04 = a;
    m_f08 = b;
}

// FUNCTION: KTSL2 0x1403945b0
float OwnerRampLogFreq::Step(uint32_t deltaSamples) {
    if (m_dur == 0) {
        return m_cur;
    }
    m_elapsed += deltaSamples;
    if (m_elapsed >= m_dur) {
        m_start = m_target;
        m_cur = m_target;
        m_elapsed = 0;
        m_dur = 0;
        return m_target;
    }
    if (m_elapsed == 0 || m_start == m_target) {
        m_cur = m_start;
        return m_start;
    }
    float targetHz = (m_target == 0.0f) ? 23500.0f : m_target;
    float startHz = (m_start == 0.0f) ? 23500.0f : m_start;
    float res = LogFreqLerp(startHz, targetHz, (float)m_elapsed / (float)m_dur, 20.0f);
    m_cur = res;
    return res;
}

// FUNCTION: KTSL2 0x140394690
void SoundPlayerImpl::UpdateSnapshot() {
    m_snapFlags = 0;
    switch (m_state) {
    case 0:
    case 1:
        m_snapFlags = 3;
        break;
    case 2:
        m_snapFlags = 2;
        if ((m_flags & 2u) == 0) {
            m_snapFlags = 3;
        }
        break;
    case 3:
    case 4:
        m_snapFlags = (m_holder1d0.m_f10 < 0.0f) ? 4u : 0u;
        break;
    default:
        break;
    }

    if ((m_snapFlags & 3u) != 0) {
        if (m_holder1d0.m_fC0 <= 0.0f) {
            m_snapFlags |= 8u;
        }
        if ((m_snapFlags & 8u) != 0) {
            if ((m_holder120.m_dirty & 0x200u) != 0) {
                m_snapFlags = (m_snapFlags & ~8u) | 0x20u;
            } else if (m_holder1d0.m_rampC8.m_dur > 0) {
                if (m_holder1d0.m_rampC8.m_target > 0.0f) {
                    m_snapFlags = (m_snapFlags & ~8u) | 0x20u;
                }
            } else if (m_holder1d0.m_rampC8.m_cur > 0.0f) {
                m_snapFlags &= ~8u;
            }
        } else {
            if ((m_holder120.m_dirty & 0x100u) != 0) {
                m_snapFlags |= 0x10u;
            } else if (m_holder1d0.m_rampC8.m_dur > 0) {
                if (m_holder1d0.m_rampC8.m_target <= 0.0f) {
                    m_snapFlags |= 0x10u;
                } else {
                    m_snapFlags |= 0x20u;
                }
            }
        }
    }

    m_snapAssetId = ((m_flags & 4u) == 0 && m_asset != NULL) ? m_asset->m_id30 : 0u;
    m_snapParamIndex = m_paramDesc.index;
    m_snapSoundType = m_soundType;

    uint32_t trackMask = 0;
    for (uint32_t i = 0; i < m_trackCount; ++i) {
        trackMask |= (1u << m_trackBusMap[i]);
    }
    m_snapTrackMask = trackMask;
    m_snapU2A4 = *(uint32_t*)&m_holder1d0.m_f0c;
    float f10 = m_holder1d0.m_f10;
    if (!(f10 >= 0.0f)) {
        f10 = -f10;
    }
    m_snapF2A8 = f10;
    float f14 = m_holder1d0.m_f14;
    m_snapF2AC = (f14 > 0.0f) ? sqrtf(f14) : 0.0f;
    float f18 = m_holder1d0.m_f18;
    float s18 = (f18 > 0.0f) ? sqrtf(f18) : 0.0f;
    m_snapF2BC = m_holder1d0.m_ramp20.m_cur;
    m_snapF2C0 = m_holder120.m_f0c;
    m_snapF2C4 = m_holder1d0.m_ramp40.m_cur;
    m_snapF2C8 = m_holder120.m_f14;
    m_snapF2CC = m_holder120.m_f1c;
    m_snapF2D0 = m_holder120.m_f24;
    m_snapF2B0 = s18;
    m_snapU2B4 = 0;
    m_snapU2B8 = 0;
    m_snapAsset30Id = (m_holder120.m_p30 != NULL) ? m_holder120.m_p30->m_id30 : 0u;
    m_snapSub278Id = (m_holder120.m_p38 != NULL) ? m_holder120.m_p38->m_id28 : 0u;
    m_snapLink50Id = (m_link50 != NULL) ? m_link50->m_id28 : 0u;
    m_snapP48 = m_holder120.m_p48;
}

} // namespace ktsl2
