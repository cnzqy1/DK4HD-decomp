#include "ktsl2_platform_audio.h"

namespace ktsl2 {

using namespace DirectX;

// ============================================================================
// Cluster D (0x14041ae00..0x14041c9c0, 33 funcs)
// ============================================================================

extern "C" HRESULT __stdcall MFStartup(ULONG Version, DWORD dwFlags);
extern "C" HRESULT __stdcall MFShutdown(void);

static const GUID kClsidXAudio2 = {
    0x5a508685, 0xa254, 0x4fba, { 0x9b, 0x82, 0x9a, 0x24, 0xb0, 0x03, 0x06, 0xaf }
};
static const GUID kClsidXAudio2Debug = {
    0xdb05ea35, 0x0329, 0x4d4b, { 0xa5, 0x3a, 0x6d, 0xea, 0xd0, 0x3d, 0x38, 0x52 }
};
static const GUID kIidIXAudio2 = {
    0x8bcf1f58, 0x9fe7, 0x4583, { 0x8a, 0xc6, 0xe2, 0xad, 0xc4, 0x65, 0xc8, 0xbb }
};
static const GUID kIidIClassFactory = {
    0x00000001, 0x0000, 0x0000, { 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 }
};
static const GUID kClsidMMDeviceEnumeratorD = {
    0xbcde0395, 0xe52f, 0x467c, { 0x8e, 0x3d, 0xc4, 0x57, 0x92, 0x91, 0x69, 0x2e }
};
static const GUID kIidIMMDeviceEnumeratorD = {
    0xa95664d2, 0x9614, 0x4f35, { 0xa7, 0x46, 0xde, 0x8d, 0xb6, 0x36, 0x17, 0xe6 }
};
static const GUID kPkeyAudioEngineDeviceFormat = {
    0xf19f064d, 0x082c, 0x4e27, { 0xbc, 0x73, 0x68, 0x82, 0xa1, 0xbb, 0x8e, 0x4c }
};
static const GUID kIidIMMNotificationClientD = {
    0x7991eec9, 0x7e89, 0x4d85, { 0x83, 0x90, 0x6c, 0x70, 0x3c, 0xec, 0x60, 0xc0 }
};
static const GUID kIidIUnknownD = {
    0x00000000, 0x0000, 0x0000, { 0xc0, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x46 }
};

// FUNCTION: KTSL2 0x14041ae00
int32_t Platform_ValidateMixerConfig(const MixerConfig* cfg) {
    uint32_t busCount = cfg->busCount;
    for (uint32_t i = 0; i < busCount; ++i) {
        const BusConfig* bus = &cfg->buses[i];
        switch (bus->type) {
        case 4:
            for (uint32_t j = 0; j < bus->inputCount; ++j) {
                int32_t inIdx = bus->inputs[j];
                if (inIdx >= 0) {
                    if (static_cast<uint32_t>(inIdx) >= busCount || cfg->buses[inIdx].type != 5) {
                        return -15;
                    }
                }
            }
            break;
        case 7:
            if (bus->inputCount > 0) {
                return -15;
            }
            break;
        default:
            break;
        }
    }

    for (uint32_t i = 0; i < busCount; ++i) {
        uint32_t visited = 0;
        uint32_t frontier = 1u << i;
        for (;;) {
            uint32_t nextMask = 0;
            for (uint32_t b = 0; b < cfg->busCount; ++b) {
                if ((frontier & (1u << b)) != 0) {
                    uint32_t curInputs = 0;
                    const BusConfig* bus = &cfg->buses[b];
                    for (uint32_t j = 0; j < bus->inputCount; ++j) {
                        int32_t inIdx = bus->inputs[j];
                        if (inIdx >= 0) {
                            if ((curInputs & (1u << inIdx)) != 0) {
                                return -15;
                            }
                            curInputs |= (1u << inIdx);
                        }
                    }
                    nextMask |= curInputs;
                }
            }
            if (nextMask == 0) {
                break;
            }
            if ((nextMask & (1u << i)) != 0) {

                return -15;
            }
            visited |= frontier;
            frontier = nextMask & ~visited;
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x14041afc0
XAudioEngineImpl::XAudioEngineImpl(void* workBuf, const XAudioEngineInitParams* params, const EngineCallbacks* cbs)
    : m_workBuf(workBuf)
    , m_xaudio2(NULL)
    , m_masterVoice(NULL)
    , m_params(*params)
    , m_lfeGain(0.0f)
    , m_commitOpSet(0x80000000u)
    , m_opSetCounter(0)
    , m_muteFlag(0)
    , m_muteXapo(&m_muteFlag)
{
    m_engineCallback.m_cbs = *cbs;
    m_engineCallback.m_errFn = NULL;
    m_engineCallback.m_errUser = NULL;
    m_engineCallback.m_passCount = 0;
    m_engineCallback.m_enabled = 1;
    m_engineCallback.m_criticalError = 0;
    m_engineCallback.m_csInitialized = 0;
    m_engineCallback.m_mfInitialized = 0;
    m_engineCallback.m_deviceActive = 0;
}

// FUNCTION: KTSL2 0x14041b140
XAudioEngineImpl::~XAudioEngineImpl() {
}

// FUNCTION: KTSL2 0x14041b220
void XAudioEngineImpl::operator delete(void*, void*) {
}

// FUNCTION: KTSL2 0x14041b230
ULONG STDMETHODCALLTYPE DeviceNotificationClient::AddRef() {
    return static_cast<ULONG>(_InterlockedIncrement(&m_refCount));
}

// FUNCTION: KTSL2 0x14041b240
int32_t XAudioEngineImpl::CommitChangesOp(uint32_t opSet) {
    if (m_xaudio2 == NULL) {
        return -27;
    }
    return SUCCEEDED(m_xaudio2->CommitChanges(opSet)) ? 0 : -5;
}

// FUNCTION: KTSL2 0x14041b280
int32_t Platform_EngineUpdate(XAudioEngine* engBase) {
    XAudioEngineImpl* eng = reinterpret_cast<XAudioEngineImpl*>(engBase);
    uint32_t opSet = eng->m_commitOpSet;
    do {
        eng->m_commitOpSet = (eng->m_commitOpSet + 1u) | 0x80000000u;
    } while (eng->m_commitOpSet == 0u || eng->m_commitOpSet == 0xffffffffu);
    if (eng->m_xaudio2 == NULL) {
        return -27;
    }
    return SUCCEEDED(eng->m_xaudio2->CommitChanges(opSet)) ? 0 : -5;
}

// FUNCTION: KTSL2 0x14041b300
int32_t XAudioEngineImpl::SetVoiceOutputToMaster(Ktsl2XAudio2Voice* voice, uint32_t srcChannels) {
    if (voice == NULL) {
        return -1;
    }
    if (m_masterVoice == NULL) {
        return -27;
    }
    Ktsl2XAudio2SendDescriptor sendDesc;
    sendDesc.Flags = 0;
    sendDesc.pOutputVoice = m_masterVoice;
    Ktsl2XAudio2VoiceSends sendList;
    sendList.SendCount = 1;
    sendList.pSends = &sendDesc;
    if (FAILED(voice->SetOutputVoices(&sendList))) {
        return -5;
    }

    int32_t spkR = m_speakerIndex[1];
    if (m_voiceDetails.InputChannels < 2 ||
        m_speakerIndex[0] < 0 || spkR < 0 ||
        srcChannels < 2 || srcChannels > 8)
    {
        return 0;
    }

    float matrix[88];
    memset(matrix, 0, sizeof(matrix));

    uint32_t baseL = srcChannels * m_speakerIndex[0];
    uint32_t baseR = srcChannels * spkR;

    matrix[baseL + 0] = 1.0f;
    matrix[baseR + 1] = 1.0f;

    int32_t sl = m_speakerIndex[4];
    int32_t sr = m_speakerIndex[5];
    int32_t bl = m_speakerIndex[6];
    int32_t br = m_speakerIndex[7];

    switch (srcChannels) {
    case 6:
        if (bl >= 0) {
            matrix[srcChannels * bl + 4] = 1.0f;
        } else if (sl >= 0) {
            matrix[srcChannels * sl + 4] = 1.0f;
        } else {
            matrix[baseL + 4] = 0.7071f;
        }
        if (br >= 0) {
            matrix[srcChannels * br + 5] = 1.0f;
        } else if (sr >= 0) {
            matrix[srcChannels * sr + 5] = 1.0f;
        } else {
            matrix[baseR + 5] = 0.7071f;
        }
        break;
    case 8:
        if (sl >= 0) {
            matrix[srcChannels * sl + 4] = 1.0f;
        } else if (bl >= 0) {
            matrix[srcChannels * bl + 4] = 1.0f;
        } else {
            matrix[baseL + 4] = 0.7071f;
        }
        if (sr >= 0) {
            matrix[srcChannels * sr + 5] = 1.0f;
        } else if (br >= 0) {
            matrix[srcChannels * br + 5] = 1.0f;
        } else {
            matrix[baseR + 5] = 0.7071f;
        }
        if (bl >= 0) {
            matrix[srcChannels * bl + 6] = 1.0f;
        } else if (sl >= 0) {
            matrix[srcChannels * sl + 6] = 1.0f;
        } else {
            matrix[baseL + 6] = 0.7071f;
        }
        if (br >= 0) {
            matrix[srcChannels * br + 7] = 1.0f;
        } else if (sr >= 0) {
            matrix[srcChannels * sr + 7] = 1.0f;
        } else {
            matrix[baseR + 7] = 0.7071f;
        }
        break;
    default:
        voice->SetOutputMatrix(m_masterVoice, srcChannels, m_voiceDetails.InputChannels, matrix, 0);
        return 0;
    }

    if (m_speakerIndex[2] >= 0) {
        matrix[srcChannels * m_speakerIndex[2] + 2] = 1.0f;
    } else {
        matrix[baseL + 2] = 0.7071f;
        matrix[baseR + 2] = 0.7071f;
    }

    if (m_speakerIndex[3] >= 0) {
        matrix[srcChannels * m_speakerIndex[3] + 3] = 1.0f;
    } else {
        float lfeMix = m_lfeGain * 0.7071f;
        matrix[baseL + 3] = lfeMix;
        matrix[baseR + 3] = lfeMix;
    }

    voice->SetOutputMatrix(m_masterVoice, srcChannels, m_voiceDetails.InputChannels, matrix, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14041b730
bool CalcFilterParamsFromSpec(FilterParams* out, const EqBandSpec* spec, float sampleRate) {
    switch (spec->type) {
    case 0:
        out->coeff[0] = 1.0f;
        out->coeff[1] = 0.0f;
        out->enabled = 0;
        out->coeff[2] = 0.0f;
        out->coeff[3] = 0.0f;
        out->coeff[4] = 0.0f;
        return true;
    case 1:
        return CalcLowPassFilter2(out, spec->freq / sampleRate, spec->q);
    case 2:
        return CalcHighPassFilter2(out, spec->freq / sampleRate, spec->q);
    case 3:
        return CalcBandPassFilterGain(out, spec->freq / sampleRate, spec->gain);
    case 4:
        return CalcBandPassFilterZero(out, spec->freq / sampleRate, spec->q);
    case 5:
        return CalcNotchFilter(out, spec->freq / sampleRate, spec->q);
    case 6:
        return CalcLowShelfFilter(out, spec->freq / sampleRate, spec->q, spec->gain);
    case 7:
        return CalcHighShelfFilter(out, spec->freq / sampleRate, spec->q, spec->gain);
    case 8:
        return CalcPeakingEqFilter(out, spec->freq / sampleRate, spec->q, spec->gain);
    case 9:
        return CalcLowPassFilter1(out, spec->freq / sampleRate);
    case 10:
        return CalcHighPassFilter1(out, spec->freq / sampleRate);
    case 11:
        return CalcAllPassFilter(out, spec->freq / sampleRate, spec->q);
    case 12:
        return CalcLowPassFilter2Norm(out, spec->freq / sampleRate, spec->q);
    case 13:
        out->enabled = 1;
        out->coeff[0] = -1.0f;
        out->coeff[1] = 0.0f;
        out->coeff[2] = 0.0f;
        out->coeff[3] = -0.0f;
        out->coeff[4] = -0.0f;
        return true;
    default:
        return false;
    }
}

// FUNCTION: KTSL2 0x14041b910
int32_t Platform_CreateEngine(
    const MixerConfig* cfg,
    void* buf,
    uint32_t size,
    const EngineCallbacks* cbs,
    XAudioEngine** outEng)
{
    if (buf == NULL || size == 0 || outEng == NULL) {
        return -1;
    }
    const uint8_t* cfgBytes = reinterpret_cast<const uint8_t*>(cfg);
    XAudioEngineInitParams params;
    params.processor = *reinterpret_cast<const uint32_t*>(cfgBytes + 0x24);
    params.sampleRate = cfg->sampleRate;
    params.flags = (*reinterpret_cast<const uint16_t*>(cfgBytes + 6)) & 1u;
    params.voiceFlags = 0;
    params.deviceIndex = *reinterpret_cast<const uint32_t*>(cfgBytes + 0x28);
    params.speakerMode = *reinterpret_cast<const uint32_t*>(cfgBytes + 0x2c);

    void* aligned = reinterpret_cast<void*>((reinterpret_cast<uintptr_t>(buf) + 7) & ~static_cast<uintptr_t>(7));
    XAudioEngineImpl* eng = new (aligned) XAudioEngineImpl(buf, &params, cbs);
    eng->m_lfeGain = *reinterpret_cast<const float*>(cfgBytes + 0x30);
    int32_t err = eng->Init();
    if (err >= 0) {
        *outEng = reinterpret_cast<XAudioEngine*>(eng);
    } else {
        eng->Term();
        eng->~XAudioEngineImpl();
    }
    return err;
}

// FUNCTION: KTSL2 0x14041ba10
int32_t Platform_EngineDestroy(XAudioEngine* engBase, void** outMem) {
    XAudioEngineImpl* eng = reinterpret_cast<XAudioEngineImpl*>(engBase);
    int32_t err = eng->Term();
    if (outMem != NULL) {
        *outMem = eng->m_workBuf;
    }
    eng->~XAudioEngineImpl();
    return err;
}

// FUNCTION: KTSL2 0x14041ba70
int32_t Platform_FinalizeAudio() {
    DeviceNotificationClient* inst = DeviceNotificationClient::GetInstance();
    if (inst->m_enumerator != NULL) {
        inst->m_enumerator->UnregisterEndpointNotificationCallback(inst);
        inst->m_enumerator->Release();
        inst->m_enumerator = NULL;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14041bac0
DeviceNotificationClient* DeviceNotificationClient::GetInstance() {
    static DeviceNotificationClient s_instance;
    return &s_instance;
}

// FUNCTION: KTSL2 0x14041bb90
uint32_t GetMaxBlockFrames(uint32_t sampleRate) {
    return sampleRate / 100u;
}

static inline int32_t FindChannelIndexByBit(uint32_t mask, uint32_t bit) {
    if ((mask & (1u << bit)) == 0) {
        return -1;
    }
    int32_t idx = 0;
    for (uint32_t i = 0; i < bit; ++i) {
        if ((mask & (1u << i)) != 0) {
            ++idx;
        }
    }
    return idx;
}

// FUNCTION: KTSL2 0x14041bba0
int32_t XAudioEngineImpl::Init() {
    if (m_xaudio2 != NULL) {
        return -16;
    }
    if (FAILED(MFStartup(0x20070u, 0))) {
        return -5;
    }
    m_engineCallback.m_mfInitialized = 1;

    DeviceNotificationClient* client = DeviceNotificationClient::GetInstance();
    {
        ScopedLock lock(client->m_lock);
        client->m_callback = &XAudioEngineImpl::OnDeviceChanged;
        client->m_userData = this;
    }

    InitializeCriticalSection(&m_engineCallback.m_cs);
    InitializeConditionVariable(&m_engineCallback.m_cv);
    m_engineCallback.m_csInitialized = 1;

    uint32_t proc = (m_params.processor != 0) ? m_params.processor : 0xffffffffu;
    if (FAILED(CreateXAudio2Instance(&m_xaudio2, m_params.flags, proc))) {
        return -5;
    }
    m_xaudio2->StopEngine();
    m_processor = proc;
    AcquireXAudio2ClassFactory(&m_classFactory.ptr, (m_params.flags & 1u) != 0);

    if (FAILED(m_xaudio2->RegisterForCallbacks(&m_engineCallback))) {
        return -5;
    }
    const uint32_t devIdx = m_params.deviceIndex;
    if (FAILED(m_xaudio2->GetDeviceDetails(devIdx, &m_deviceDetails))) {
        return -5;
    }

    uint32_t chMask = m_deviceDetails.OutputFormat.dwChannelMask;
    uint32_t channels = m_deviceDetails.OutputFormat.Format.nChannels;
    if (channels > 11u) {
        channels = 11u;
    }
    if (chMask == 0) {
        switch (channels) {
        case 2: chMask = 0x3u; break;
        case 3: chMask = 0xbu; break;
        case 4: chMask = 0x33u; break;
        case 5: chMask = 0x607u; break;
        case 6: chMask = 0x60fu; break;
        case 7: chMask = 0x70fu; break;
        case 8: chMask = 0x63fu; break;
        default: break;
        }
    }

    int32_t fl = FindChannelIndexByBit(chMask, 0);
    int32_t fr = FindChannelIndexByBit(chMask, 1);
    int32_t fc = FindChannelIndexByBit(chMask, 2);
    int32_t lfe = FindChannelIndexByBit(chMask, 3);
    int32_t bl = FindChannelIndexByBit(chMask, 4);
    int32_t br = FindChannelIndexByBit(chMask, 5);
    int32_t sl = FindChannelIndexByBit(chMask, 9);
    int32_t sr = FindChannelIndexByBit(chMask, 10);

    if (fl < 0 || fr < 0) {
        for (int i = 0; i < 8; ++i) {
            m_speakerIndex[i] = -1;
        }
    } else {
        if (sl < 0 || sr < 0) {
            sl = -1;
            sr = -1;
        }
        if (bl < 0 || br < 0) {
            bl = -1;
            br = -1;
        }
        if (sl >= 0 && bl < 0) {
            bl = sl;
            br = sr;
            sl = -1;
            sr = -1;
        }
        switch (m_params.speakerMode) {
        case 2:
            lfe = -1;
            bl = -1;
            br = -1;
            fc = -1;
            sl = -1;
            sr = -1;
            break;
        case 3:
            bl = -1;
            br = -1;
            fc = -1;
            sl = -1;
            sr = -1;
            break;
        case 4:
            lfe = -1;
            fc = -1;
            sl = -1;
            sr = -1;
            break;
        case 5:
            lfe = -1;
            sl = -1;
            sr = -1;
            break;
        case 6:
        case 7:
            sl = -1;
            sr = -1;
            break;
        case 8:
            break;
        default:
            lfe = -1;
            bl = -1;
            br = -1;
            fc = -1;
            sl = -1;
            sr = -1;
            break;
        }
        m_speakerIndex[0] = fl;
        m_speakerIndex[1] = fr;
        m_speakerIndex[2] = fc;
        m_speakerIndex[3] = lfe;
        m_speakerIndex[4] = sl;
        m_speakerIndex[5] = sr;
        m_speakerIndex[6] = bl;
        m_speakerIndex[7] = br;
    }

    m_muteFlag = 0;
    Ktsl2XAudio2EffectDescriptor fxDesc;
    fxDesc.pEffect = static_cast<IXAPO*>(&m_muteXapo);
    fxDesc.InitialState = TRUE;
    fxDesc.OutputChannels = channels;
    Ktsl2XAudio2EffectChain fxChain;
    fxChain.EffectCount = 1;
    fxChain.pEffectDescriptors = &fxDesc;

    if (FAILED(m_xaudio2->CreateMasteringVoice(&m_masterVoice, channels, m_params.sampleRate, m_params.voiceFlags, devIdx, &fxChain))) {
        return -5;
    }
    m_engineCallback.m_deviceActive = 1;
    m_masterVoice->GetVoiceDetails(&m_voiceDetails);
    return 0;
}

// FUNCTION: KTSL2 0x14041c290
HRESULT DeviceNotificationClient::Initialize() {
    HRESULT hr = S_FALSE;
    if (m_enumerator == NULL) {
        hr = CoCreateInstance(kClsidMMDeviceEnumeratorD, NULL, CLSCTX_INPROC_SERVER, kIidIMMDeviceEnumeratorD, reinterpret_cast<void**>(&m_enumerator));
        if (SUCCEEDED(hr)) {
            hr = m_enumerator->RegisterEndpointNotificationCallback(this);
            if (FAILED(hr)) {
                m_enumerator->Release();
                m_enumerator = NULL;
            }
        }
    }
    return hr;
}

// FUNCTION: KTSL2 0x14041c330
int32_t Platform_InitializeAudio() {
    DeviceNotificationClient* inst = DeviceNotificationClient::GetInstance();
    return FAILED(inst->Initialize()) ? -6 : 0;
}

// FUNCTION: KTSL2 0x14041c360
void XAudioEngineImpl::OnDeviceChanged(void* self, LPCWSTR deviceId) {
    XAudioEngineImpl* eng = reinterpret_cast<XAudioEngineImpl*>(self);
    if (eng == NULL || deviceId == NULL) {
        return;
    }
    eng->m_lock1.Lock();
    if (eng->m_engineCallback.m_deviceActive != 0) {
        if (wcscmp(eng->m_deviceDetails.DeviceID, deviceId) == 0) {
            eng->m_muteFlag = 1;
            eng->m_xaudio2->StopEngine();
            eng->m_engineCallback.m_deviceActive = 0;
        }
    }
    eng->m_lock1.Unlock();
}

// FUNCTION: KTSL2 0x14041c420
void DeviceNotificationClient::Notify(LPCWSTR deviceId) {
    ScopedLock lock(m_lock);
    if (m_callback != NULL) {
        m_callback(m_userData, deviceId);
    }
}

// FUNCTION: KTSL2 0x14041c4a0
void AcquireXAudio2ClassFactory(IClassFactory** ppFactory, bool debug) {
    if (*ppFactory != NULL) {
        return;
    }
    IClassFactory* factory = NULL;
    const GUID& clsid = debug ? kClsidXAudio2Debug : kClsidXAudio2;
    if (SUCCEEDED(CoGetClassObject(clsid, CLSCTX_INPROC_SERVER, NULL, kIidIClassFactory, reinterpret_cast<void**>(&factory)))) {
        *ppFactory = factory;
    }
}

// FUNCTION: KTSL2 0x14041c520
uint32_t XAudioEngineImpl::AllocOperationSetId() {
    uint32_t id;
    do {
        id = static_cast<uint32_t>(_InterlockedIncrement(&m_opSetCounter)) & 0x7fffffffu;
    } while (id == 0);
    return id;
}

// FUNCTION: KTSL2 0x14041c550
void STDMETHODCALLTYPE XAudioEngineCallback::OnCriticalError(HRESULT Error) {
    m_criticalError = 1;
    if (m_errFn != NULL) {
        m_errFn(m_errUser, Error);
    }
}

// FUNCTION: KTSL2 0x14041c580
HRESULT STDMETHODCALLTYPE DeviceNotificationClient::OnDeviceAdded(LPCWSTR) {
    return S_OK;
}

// FUNCTION: KTSL2 0x14041c570
HRESULT STDMETHODCALLTYPE DeviceNotificationClient::OnDefaultDeviceChanged(uint32_t, uint32_t, LPCWSTR) {
    return S_OK;
}

// FUNCTION: KTSL2 0x14041c590
HRESULT STDMETHODCALLTYPE DeviceNotificationClient::OnDeviceRemoved(LPCWSTR pwstrDeviceId) {
    ScopedLock lock(m_lock);
    if (m_callback != NULL) {
        m_callback(m_userData, pwstrDeviceId);
    }
    return S_OK;
}

// FUNCTION: KTSL2 0x14041c610
HRESULT STDMETHODCALLTYPE DeviceNotificationClient::OnDeviceStateChanged(LPCWSTR pwstrDeviceId, DWORD dwNewState) {
    if (dwNewState == 2u || dwNewState == 4u || dwNewState == 8u) {
        ScopedLock lock(m_lock);
        if (m_callback != NULL) {
            m_callback(m_userData, pwstrDeviceId);
        }
    }
    return S_OK;
}

// FUNCTION: KTSL2 0x14041c6b0
void STDMETHODCALLTYPE XAudioEngineCallback::OnProcessingPassEnd() {
    if (m_enabled != 0 && m_cbs.cb1 != NULL) {
        m_cbs.cb1(m_cbs.cb1User);
    }
    WakeAllConditionVariable(&m_cv);
}

// FUNCTION: KTSL2 0x14041c6f0
void STDMETHODCALLTYPE XAudioEngineCallback::OnProcessingPassStart() {
    _mm_setcsr(_mm_getcsr() | 0x8000u);
    _InterlockedIncrement(&m_passCount);
    if (m_enabled != 0 && m_cbs.cb0 != NULL) {
        m_cbs.cb0(m_cbs.cb0User);
    }
}

// FUNCTION: KTSL2 0x14041c730
HRESULT STDMETHODCALLTYPE DeviceNotificationClient::OnPropertyValueChanged(LPCWSTR pwstrDeviceId, const Ktsl2PropertyKey key) {
    if (key.pid == 0 &&
        memcmp(&key.fmtid, &kPkeyAudioEngineDeviceFormat, sizeof(GUID)) == 0)
    {
        Notify(pwstrDeviceId);
    }
    return S_OK;
}

// FUNCTION: KTSL2 0x14041c770
int32_t Platform_GetEngineMemorySize(const MixerConfig*) {
    return static_cast<int32_t>(sizeof(XAudioEngineImpl) + 8);
}

// FUNCTION: KTSL2 0x14041c780
HRESULT STDMETHODCALLTYPE DeviceNotificationClient::QueryInterface(REFIID riid, void** ppvObject) {
    if (IsEqualGUID(kIidIUnknownD, riid) || IsEqualGUID(kIidIMMNotificationClientD, riid)) {
        AddRef();
        *ppvObject = this;
        return S_OK;
    }
    *ppvObject = NULL;
    return E_NOINTERFACE;
}

// FUNCTION: KTSL2 0x14041c810
ULONG STDMETHODCALLTYPE DeviceNotificationClient::Release() {
    return static_cast<ULONG>(_InterlockedDecrement(&m_refCount));
}

// FUNCTION: KTSL2 0x14041c820
void FilterParams_ResetBypass(FilterParams* out) {
    out->coeff[0] = 1.0f;
    out->coeff[1] = 0.0f;
    out->enabled = 0;
    out->coeff[2] = 0.0f;
    out->coeff[3] = 0.0f;
    out->coeff[4] = 0.0f;
}

// FUNCTION: KTSL2 0x14041c840
int32_t XAudioEngineImpl::Term() {
    m_lock1.Lock();
    if (m_xaudio2 != NULL) {
        m_xaudio2->StopEngine();
    }
    m_engineCallback.m_deviceActive = 0;
    m_lock1.Unlock();

    DeviceNotificationClient* client = DeviceNotificationClient::GetInstance();
    {
        ScopedLock lock(client->m_lock);
        client->m_callback = NULL;
        client->m_userData = NULL;
    }

    if (m_masterVoice != NULL) {
        m_masterVoice->DestroyVoice();
        m_masterVoice = NULL;
    }
    if (m_xaudio2 != NULL) {
        m_xaudio2->UnregisterForCallbacks(&m_engineCallback);
        m_lock1.Lock();
        m_xaudio2->Release();
        m_xaudio2 = NULL;
        m_lock1.Unlock();
    }
    m_classFactory.Release();
    if (m_engineCallback.m_csInitialized != 0) {
        DeleteCriticalSection(&m_engineCallback.m_cs);
        m_engineCallback.m_csInitialized = 0;
    }
    if (m_engineCallback.m_mfInitialized != 0) {
        MFShutdown();
        m_engineCallback.m_mfInitialized = 0;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14041c9c0
HRESULT CreateXAudio2Instance(Ktsl2IXAudio2** ppXAudio2, UINT32 Flags, UINT32 Processor) {
    Ktsl2IXAudio2* xa;
    const GUID& clsid = ((Flags & 1u) != 0) ? kClsidXAudio2Debug : kClsidXAudio2;
    HRESULT hr = CoCreateInstance(clsid, NULL, CLSCTX_INPROC_SERVER, kIidIXAudio2, reinterpret_cast<void**>(&xa));
    if (SUCCEEDED(hr)) {
        hr = xa->Initialize(Flags, Processor);
        if (SUCCEEDED(hr)) {
            *ppXAudio2 = xa;
        } else {
            xa->Release();
        }
    }
    return hr;
}

} // namespace ktsl2
