#pragma once

#include "ktsl2_common.h"
#include "ktsl2_stream_thread.h"
#include <xaudio2.h>
#include <string.h>

namespace ktsl2 {

class MixerPool;
class AudioMixer;
class MemoryVoicePool;
class MemoryVoice;
class StreamVoicePool;
class StreamVoice;
struct BusNode;
struct XAudioEngine;
struct MixerConfig;
struct BusConfig;

template <>
bool IntrusiveList<MixerPool>::Remove(MixerPool* item);
template <>
bool IntrusiveList<MemoryVoicePool>::PushBack(MemoryVoicePool* item);
template <>
bool IntrusiveList<MemoryVoicePool>::Remove(MemoryVoicePool* item);
template <>
bool IntrusiveList<MemoryVoice>::Remove(MemoryVoice* item);
template <>
bool IntrusiveList<StreamVoicePool>::PushBack(StreamVoicePool* item);
template <>
bool IntrusiveList<StreamVoicePool>::Remove(StreamVoicePool* item);
template <>
bool IntrusiveList<StreamVoice>::Remove(StreamVoice* item);

// BusConfig (size 0x40)
struct BusConfig {
    uint8_t pad_00[0x20];       // +0x00
    uint32_t type;              // +0x20
    uint32_t subType;           // +0x24
    uint32_t pad_28;            // +0x28
    uint32_t inputCount;        // +0x2c
    int32_t inputs[4];          // +0x30
};
static_assert(sizeof(BusConfig) == 0x40, "BusConfig size");

struct MixerConfig {
    uint32_t structSize;        // +0x00 (0x48)
    uint32_t flags;             // +0x04
    uint32_t channelCount;      // +0x08 (1..8)
    uint32_t mixerCount;        // +0x0c (1)
    uint32_t busCount;          // +0x10 (0..16)
    uint32_t pad_14;            // +0x14
    BusConfig* buses;           // +0x18
    uint32_t sampleRate;        // +0x20 (48000)
    uint8_t pad_24[0x14];       // +0x24..+0x37
    void* field38;              // +0x38
    void* field40;              // +0x40
};
static_assert(sizeof(MixerConfig) == 0x48, "MixerConfig size");

struct EngineCallbacks {
    void (*cb0)(AudioMixer*);   // +0x00
    AudioMixer* cb0User;        // +0x08
    void (*cb1)(AudioMixer*);   // +0x10
    AudioMixer* cb1User;        // +0x18
};

struct BusMemDescSimple {
    uint32_t channelCount;      // +0x00
    uint32_t sampleRate;        // +0x04
    uint32_t reserved08;        // +0x08
    BusMemDescSimple() {}
    BusMemDescSimple(uint32_t ch, uint32_t sr)
        : channelCount(ch), sampleRate(sr), reserved08(0) {}
};

struct BusMemDesc0 {
    uint32_t channelCount;      // +0x00
    uint32_t sampleRate;        // +0x04
    uint32_t reserved08;        // +0x08
    bool flag0;                 // +0x0c
    bool flag1;                 // +0x0d
    bool flag2;                 // +0x0e
    bool flag3;                 // +0x0f
    BusMemDesc0() {}
    BusMemDesc0(uint32_t ch, uint32_t sr, bool f0, bool f1, bool f2, bool f3)
        : channelCount(ch), sampleRate(sr), reserved08(0), flag0(f0), flag1(f1), flag2(f2), flag3(f3) {}
};

struct BusMemDesc2 {
    uint32_t channelCount;      // +0x00
    uint32_t sampleRate;        // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t mode;              // +0x0c
    bool flagA;                 // +0x10
    bool flagB;                 // +0x11
    BusMemDesc2() {}
    BusMemDesc2(uint32_t ch, uint32_t sr, uint32_t m, bool fA, bool fB)
        : channelCount(ch), sampleRate(sr), reserved08(0), mode(m), flagA(fA), flagB(fB) {}
};

struct BusMemDesc6 {
    uint32_t channelCount;      // +0x00
    uint32_t sampleRate;        // +0x04
    uint32_t reserved08;        // +0x08
    uint32_t mode;              // +0x0c
    bool flagA;                 // +0x10
    BusMemDesc6() {}
    BusMemDesc6(uint32_t ch, uint32_t sr, uint32_t m, bool fA)
        : channelCount(ch), sampleRate(sr), reserved08(0), mode(m), flagA(fA) {}
};

struct BusMemDesc7 {
    uint32_t channelCount;      // +0x00
    uint32_t sampleRate;        // +0x04
    uint32_t reserved08;        // +0x08
    bool flagA;                 // +0x0c
    bool flagB;                 // +0x0d
    BusMemDesc7() {}
    BusMemDesc7(uint32_t ch, uint32_t sr, bool fA, bool fB)
        : channelCount(ch), sampleRate(sr), reserved08(0), flagA(fA), flagB(fB) {}
};

// BusNode virtual interface
class IBusNode {
public:
    virtual void vfn_00() = 0;
    virtual uint32_t GetChannelCount() = 0;     // +0x08
    virtual void vfn_10() = 0;
    virtual void vfn_18() = 0;
    virtual void vfn_20() = 0;
    virtual void vfn_28() = 0;
    virtual void vfn_30() = 0;
    virtual ~IBusNode() {}                      // +0x38
    virtual int32_t Destroy(void** outMem) = 0; // +0x40
    virtual void PreUpdate() = 0;                               // +0x48
    virtual void PostUpdate(uint32_t arg) = 0;                  // +0x50
    virtual void ConnectOutputs(uint32_t count, IBusNode** targets) = 0; // +0x58
    virtual void StopAndDisconnect() = 0;                       // +0x60

    uint8_t pad_08[0x60];                       // +0x08..+0x67
    void* m_xaudioVoice;                        // +0x68 (IXAudio2Voice*)
};
static_assert(offsetof(IBusNode, m_xaudioVoice) == 0x68, "IBusNode::m_xaudioVoice offset");

struct XAudioEngine {
    uint8_t pad_00[0x30];               // +0x00..+0x2f
    CriticalSectionLock m_lock;         // +0x30..+0x5f
    uint8_t pad_60[0x08];               // +0x60..+0x67
    void* m_xaudio2;                    // +0x68 (IXAudio2*)
    void* m_masterVoice;                // +0x70 (IXAudio2MasteringVoice*)
    uint8_t pad_78[0x08];               // +0x78
    uint32_t m_sampleRate;              // +0x80
    uint8_t pad_84[0x14];               // +0x84..+0x97
    volatile uint32_t m_operationSet;   // +0x98 (volatile: every use re-reads it, as in the original)
    uint8_t pad_9c[0x50c];              // +0x9c..+0x5a7
    uint32_t m_frameCount;              // +0x5a8
    uint32_t pad_5ac;                   // +0x5ac
    volatile uint32_t m_deviceInvalid;  // +0x5b0
    uint8_t pad_5b4[0x08];              // +0x5b4..+0x5bb
    volatile uint32_t m_restartFlag;    // +0x5bc

    int32_t StartEngine();
    void StopEngine();
};
static_assert(offsetof(XAudioEngine, m_lock) == 0x30, "XAudioEngine::m_lock");
static_assert(offsetof(XAudioEngine, m_xaudio2) == 0x68, "XAudioEngine::m_xaudio2");
static_assert(offsetof(XAudioEngine, m_sampleRate) == 0x80, "XAudioEngine::m_sampleRate");
static_assert(offsetof(XAudioEngine, m_operationSet) == 0x98, "XAudioEngine::m_operationSet");
static_assert(offsetof(XAudioEngine, m_frameCount) == 0x5a8, "XAudioEngine::m_frameCount");
static_assert(offsetof(XAudioEngine, m_deviceInvalid) == 0x5b0, "XAudioEngine::m_deviceInvalid");
static_assert(offsetof(XAudioEngine, m_restartFlag) == 0x5bc, "XAudioEngine::m_restartFlag");

// AudioMixer interface (primary base of AudioMixer, novtable)
class __declspec(novtable) IAudioMixer {
public:
    virtual int32_t GetCallback(MixerParamHeader* param) = 0;                   // +0x00 (0x14037c3e0)
    virtual int32_t SetCallback(MixerParamHeader* param) = 0;                   // +0x08 (0x1403821b0)
    virtual int32_t GetProperty(MixerParamHeader* param) = 0;                   // +0x10 (0x14037c2c0)
    virtual uint32_t GetBusCount() = 0;                                         // +0x18 (0x14037c1a0)
    virtual int32_t GetBus(uint32_t index, IBusNode** outBus) = 0;              // +0x20 (0x14037c110)
    virtual int32_t Start() = 0;                                                // +0x28 (0x140382320)
    virtual int32_t Stop() = 0;                                                 // +0x30 (0x140382410)
    virtual int32_t Update() = 0;                                               // +0x38 (0x14037b3f0)
    virtual ~IAudioMixer() {}                                                   // +0x40 (0x14037b3a0)
    virtual void SetMute(bool mute) = 0;                                        // +0x48 (0x140380600)
};

// AudioMixer (vtables 0x1405c8bf0 / 0x1405c8c50, size 0xd8)
class AudioMixer : public IAudioMixer, public IntrusiveNode<AudioMixer> {
public:
    void* m_workBuf;                                // +0x20
    CriticalSectionLock m_lock;                     // +0x28
    XAudioEngine* m_engine;                         // +0x58
    uint8_t m_flag60;                               // +0x60
    uint8_t pad_61[7];                              // +0x61
    IBusNode** m_buses;                             // +0x68
    uint32_t m_busCount;                            // +0x70
    uint32_t pad_74;                                // +0x74
    void* m_cb0Func;                                // +0x78
    void* m_cb0User;                                // +0x80
    void* m_cb1Func;                                // +0x88
    void* m_cb1User;                                // +0x90
    IntrusiveList<MemoryVoicePool> m_listA;         // +0x98 (count at +0xb0)
    IntrusiveList<StreamVoicePool> m_listB;         // +0xb8 (count at +0xd0)

    explicit AudioMixer(void* workBuf);
    virtual ~AudioMixer();

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int32_t GetCallback(MixerParamHeader* param);
    virtual int32_t SetCallback(MixerParamHeader* param);
    virtual int32_t GetProperty(MixerParamHeader* param);
    virtual uint32_t GetBusCount();
    virtual int32_t GetBus(uint32_t index, IBusNode** outBus);
    virtual int32_t Start();
    virtual int32_t Stop();
    virtual int32_t Update();
    virtual void SetMute(bool mute);

    int32_t Initialize(MixerConfig* cfg, void* workBuf);
    int32_t Finalize();
    int32_t CreateSourceVoice(
        void** outVoice,
        const void* waveFormat,
        uint32_t flags,
        float maxFreqRatio,
        void* callback,
        uint32_t sendCount,
        const int8_t* busIndices,
        const uint8_t* busChannels);
    __declspec(noinline) float GetSampleRateFloat() const;
    XAudioEngine* GetEngine() const;
    XAudioEngine* GetEngineSafe() const;
    static void Callback1Thunk(AudioMixer* mixer);
    static void Callback0Thunk(AudioMixer* mixer);
};
static_assert(sizeof(AudioMixer) == 0xd8, "AudioMixer size");
static_assert(offsetof(AudioMixer, m_listA) == 0x98, "AudioMixer::m_listA");
static_assert(offsetof(AudioMixer, m_listB) == 0xb8, "AudioMixer::m_listB");

// MixerPool interface (primary base of MixerPool, novtable)
class __declspec(novtable) IMixerPool {
public:
    virtual int32_t AcquireMixer(AudioMixer** outMixer) = 0;    // +0x00 (0x14037b750)
    virtual int32_t ReleaseMixer(AudioMixer* mixer) = 0;        // +0x08 (0x14037bc90)
    virtual ~IMixerPool() {}                                    // +0x10 (0x14037b350)
};

// MixerPool (vtables 0x1405c8b90 / 0x1405c8bb0, size 0xa8)
class MixerPool : public IMixerPool, public IntrusiveNode<MixerPool> {
public:
    void* m_workBuf;                            // +0x20
    CriticalSectionLock m_lock;                 // +0x28
    AudioMixer** m_mixers;                      // +0x58
    uint32_t m_mixerCount;                      // +0x60
    uint32_t pad_64;                            // +0x64
    IntrusiveList<AudioMixer> m_activeList;     // +0x68 (head +0x70, tail +0x78, count +0x80)
    IntrusiveList<AudioMixer> m_freeList;       // +0x88 (head +0x90, tail +0x98, count +0xa0)

    explicit MixerPool(void* workBuf);
    virtual ~MixerPool();

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int32_t AcquireMixer(AudioMixer** outMixer);
    virtual int32_t ReleaseMixer(AudioMixer* mixer);

    int32_t Initialize(MixerConfig* cfg, void* workBuf);
    int32_t Finalize();
};
static_assert(sizeof(MixerPool) == 0xa8, "MixerPool size");

int32_t CreateMixerPool(MixerConfig* cfg, void* workBuf, MixerPool** outPool);
int32_t CreateAudioMixer(MixerConfig* cfg, void* workBuf, AudioMixer** outMixer);
int32_t CreateGlobalMixerPool(MixerConfig* cfg, void* workBuf, uint32_t workBufSize, MixerPool** outPool);
int32_t DestroyMixerPoolDirect(MixerPool* pool, void** outBuf);
int32_t DestroyAudioMixerDirect(AudioMixer* mixer, void** outBuf);
int32_t DestroyGlobalMixerPool(MixerPool* pool, void** outBuf);
int32_t InitializeGlobalAudio();
int32_t FinalizeGlobalAudio();
int32_t GetMixerPoolMemorySizeInner(const MixerConfig* cfg);
void* GetGlobalAudioInfo();
int32_t AudioSync_ReturnZero(void* ctx);   // original callers pass one (ignored) argument

// External platform / bank functions
int32_t Bank_GetMixerPoolMemorySize(const MixerConfig* cfg);           // 0x140382090
int32_t Bank_GetAudioMixerMemorySize(const MixerConfig* cfg);          // 0x1403806a0
extern int32_t Platform_InitializeAudio();                             // 0x14041c330
extern int32_t Platform_EngineUpdate(XAudioEngine* eng);               // 0x14041b280
extern int32_t Platform_EngineDestroy(XAudioEngine* eng, void** outMem); // 0x14041ba10
extern int32_t Platform_FinalizeAudio();                               // 0x14041ba70
extern int32_t Platform_GetEngineMemorySize(const MixerConfig* cfg);   // 0x14041c770
extern int32_t Platform_CreateEngine(const MixerConfig* cfg, void* buf, uint32_t size, const EngineCallbacks* cbs, XAudioEngine** outEng); // 0x14041b910
extern int32_t Platform_ValidateMixerConfig(const MixerConfig* cfg);   // 0x14041ae00
extern int32_t Platform_GetBus0MemorySize(const BusMemDesc0* desc);    // 0x140421f80
extern int32_t Platform_GetBus1MemorySize(const BusMemDescSimple* desc); // 0x1404220b0
extern int32_t Platform_GetBus2MemorySize(const BusMemDesc2* desc);    // 0x140421cd0
extern int32_t Platform_GetBus3MemorySize(const BusMemDescSimple* desc); // 0x140421ea0
extern int32_t Platform_GetBus4MemorySize(const BusMemDescSimple* desc); // 0x140421e70
extern int32_t Platform_GetBus5MemorySize(const BusMemDesc2* desc);    // 0x140421da0
extern int32_t Platform_GetBus6MemorySize(const BusMemDesc6* desc);    // 0x140422030
extern int32_t Platform_GetBus7MemorySize(const BusMemDesc7* desc);    // 0x140421ee0
extern int32_t Platform_CreateBus0(const BusConfig* bcfg, void* buf, const BusMemDesc0* desc, AudioMixer* mixer, uint32_t busIdx, void* f38, void* f40, IBusNode** outBus); // 0x14041f140
extern int32_t Platform_CreateBus1(const BusConfig* bcfg, void* buf, const BusMemDescSimple* desc, AudioMixer* mixer, IBusNode** outBus); // 0x14041faf0
extern int32_t Platform_CreateBus2(const BusConfig* bcfg, void* buf, const BusMemDesc2* desc, AudioMixer* mixer, IBusNode** outBus); // 0x14041dd90
extern int32_t Platform_CreateBus3(const BusConfig* bcfg, void* buf, const BusMemDescSimple* desc, AudioMixer* mixer, IBusNode** outBus); // 0x14041ea50
extern int32_t Platform_CreateBus4(const BusConfig* bcfg, void* buf, const BusMemDescSimple* desc, AudioMixer* mixer, IBusNode** outBus); // 0x14041e7f0
extern int32_t Platform_CreateBus5(const BusConfig* bcfg, void* buf, const BusMemDesc2* desc, AudioMixer* mixer, IBusNode** outBus); // 0x14041e2c0
extern int32_t Platform_CreateBus6(const BusConfig* bcfg, void* buf, const BusMemDesc6* desc, AudioMixer* mixer, IBusNode** outBus); // 0x14041f660
extern int32_t Platform_CreateBus7(const BusConfig* bcfg, void* buf, const BusMemDesc7* desc, AudioMixer* mixer, IBusNode** outBus); // 0x14041ed30

// ThreadWrapper (0x140382510..0x1403825c5) is defined in ktsl2_dsp.h

// ============================================================================
// BlowfishContext (0x1403825d0..0x140382f64)
// ============================================================================

struct BlowfishContext {
    uint32_t P[18];             // +0x0000
    uint32_t S[1024];           // +0x0048

    int32_t SetKey(const uint8_t* key, uint32_t keyLen);
    __declspec(noinline) void EncryptBlock(uint8_t* in, uint8_t* out) const;
    __declspec(noinline) void DecryptBlock(uint8_t* in, uint8_t* out) const;
    void EncryptCBC(const uint8_t* in, uint8_t* out, uint32_t size, uint8_t* iv) const;
    void DecryptCBC(const uint8_t* in, uint8_t* out, uint32_t size, uint8_t* iv) const;
};
static_assert(sizeof(BlowfishContext) == 0x1048, "BlowfishContext size");

// ============================================================================
// MemorySoundBank / IBankReader / IBankStreamHandle / ISoundBank (0x140382fa0..0x1403835df)
// ============================================================================

struct KtsrHeaderInfo {
    uint32_t field00;           // +0x00 (from KTSR+0x04)
    uint16_t field04;           // +0x04 (from KTSR+0x08)
    uint16_t field06;           // +0x06 (from KTSR+0x0a)
    uint32_t field08;           // +0x08 (from KTSR+0x0c)
    uint32_t field0c;           // +0x0c (from KTSR+0x18)
    uint32_t field10;           // +0x10 (from KTSR+0x1c)
    uint32_t pad14;             // +0x14
    uint64_t field18;           // +0x18 (from KTSR+0x10)
};
static_assert(sizeof(KtsrHeaderInfo) == 0x20, "KtsrHeaderInfo size");

class __declspec(novtable) IBankReader {
public:
    virtual uint32_t GetSize() = 0;
    virtual int32_t Read(uint64_t offset, void* dst, uint64_t size, uint64_t* outRead) = 0;
    virtual int32_t Unsupported10() = 0;
    virtual int32_t GetType() = 0;
    virtual int32_t Unsupported20() = 0;
    virtual int32_t Unsupported28() = 0;
    virtual ~IBankReader() {}
};

class MemoryBankReader : public IBankReader {
public:
    void* m_buf;                // +0x08
    uint32_t m_size;            // +0x10

    virtual uint32_t GetSize();                                                                 // +0x00 (0x140383320)
    virtual int32_t Read(uint64_t offset, void* dst, uint64_t size, uint64_t* outRead);         // +0x08 (0x140383500)
    virtual int32_t Unsupported10();                                                            // +0x10 (0x140383580)
    virtual int32_t GetType();                                                                  // +0x18 (0x140383330)
    virtual int32_t Unsupported20();                                                            // +0x20 (0x1403832d0)
    virtual int32_t Unsupported28();                                                            // +0x28 (0x1403832e0)
};
static_assert(sizeof(MemoryBankReader) == 0x18, "MemoryBankReader size");

class IBankStreamHandle {
public:
    virtual MemoryBankReader* GetReader(int32_t* outErr) = 0;   // +0x00
    virtual LONG AddRef() = 0;                                  // +0x08
    virtual LONG Release() = 0;                                 // +0x10
    virtual ~IBankStreamHandle() {}                             // +0x18
};

class MemoryBankStreamHandle : public IBankStreamHandle {
public:
    MemoryBankReader m_reader;  // +0x08 .. +0x1f
    volatile LONG m_refCount;   // +0x20

    virtual MemoryBankReader* GetReader(int32_t* outErr);       // +0x00 (0x140383300)
    virtual LONG AddRef();                                      // +0x08 (0x1403832c0)
    virtual LONG Release();                                     // +0x10 (0x140383570)
    virtual ~MemoryBankStreamHandle() {}                        // +0x18 (0x1403831c0)
};
static_assert(sizeof(MemoryBankStreamHandle) == 0x28, "MemoryBankStreamHandle size");

class ISoundBank {
public:
    virtual int32_t GetHeaderInfo(KtsrHeaderInfo* outInfo) = 0; // +0x00
    virtual uint32_t GetDataSize() = 0;                         // +0x08
    virtual int32_t LockData(void** outPtr, uint32_t* outSize) = 0; // +0x10
    virtual int32_t UnlockData() = 0;                           // +0x18
    virtual ~ISoundBank() {}                                    // +0x20 (0x140383160 / 0x140383280)
};

class MemorySoundBank : public ISoundBank, public IntrusiveNode<MemorySoundBank> {
public:
    CriticalSectionLock m_lock;             // +0x20
    void* m_field50;                        // +0x50
    void* m_field58;                        // +0x58
    void* m_dataBuf;                        // +0x60
    uint32_t m_dataSize;                    // +0x68
    uint32_t pad_6c;                        // +0x6c
    uint64_t m_field70;                     // +0x70
    uint32_t m_field78;                     // +0x78
    uint32_t m_flags;                       // +0x7c
    uint32_t m_field80;                     // +0x80
    uint32_t pad_84;                        // +0x84
    void* m_field88;                        // +0x88
    MemoryBankStreamHandle m_streamHandle;  // +0x90 .. +0xb7
    BlowfishContext m_blowfish;             // +0xb8 .. +0x10ff

    MemorySoundBank(void* a2, void* a3, void* dataBuf, uint32_t dataSize);
    virtual ~MemorySoundBank();

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int32_t GetHeaderInfo(KtsrHeaderInfo* outInfo);
    virtual uint32_t GetDataSize();
    virtual int32_t LockData(void** outPtr, uint32_t* outSize);
    virtual int32_t UnlockData();
};
static_assert(sizeof(MemorySoundBank) == 0x1100, "MemorySoundBank size");

// ============================================================================
// MemoryVoicePool / MemoryVoice / XAudio2SourceVoice (0x140383600..0x14038831b)
// ============================================================================

struct BiquadFilterDesc {
    uint32_t type;              // +0x00
    float freq;                 // +0x04
    float q;                    // +0x08
    float gain;                 // +0x0c

    void Reset() {
        type = 0;
        freq = 1000.0f;
        q = 1.0f;
        gain = 1.0f;
    }
};
static_assert(sizeof(BiquadFilterDesc) == 0x10, "BiquadFilterDesc size");

struct EqBandSpec;
extern bool CalcFilterParamsFromSpec(FilterParams* out, const EqBandSpec* spec, float sampleRate); // 0x14041b730 (ktsl2_platform_audio)
extern void FilterParams_ResetBypass(FilterParams* out);                                            // 0x14041c820 (ktsl2_platform_audio)
static inline bool Platform_CalcBiquadFilterParams(FilterParams* outParams, const BiquadFilterDesc* desc, float sampleRate) {
    return CalcFilterParamsFromSpec(outParams, reinterpret_cast<const EqBandSpec*>(desc), sampleRate);
}
static inline void Platform_ResetFilterParams(FilterParams* outParams) {
    FilterParams_ResetBypass(outParams);
}

struct MemoryVoicePoolConfig {
    uint32_t structSize;        // +0x00 (0x28)
    uint32_t pad_04;            // +0x04
    AudioMixer* mixer;          // +0x08
    uint32_t voiceCount;        // +0x10 (1..1024)
    uint32_t maxChannels;       // +0x14 (1..8)
    uint32_t maxSends;          // +0x18 (1..8)
    uint32_t maxFilters;        // +0x1c (0..4)
    uint32_t preallocFormat;    // +0x20
    uint32_t pad_24;            // +0x24
};
static_assert(sizeof(MemoryVoicePoolConfig) == 0x28, "MemoryVoicePoolConfig size");

struct VoiceStateParam : public MixerParamHeader {
    uint32_t stateFlags;        // +0x10
    uint32_t currentSample;     // +0x14
    uint32_t totalSamples;      // +0x18
    float envelopeGain;         // +0x1c
};
static_assert(sizeof(VoiceStateParam) == 0x20, "VoiceStateParam size");

struct VoicePcmWaveParam : public MixerParamHeader {
    uint32_t format;            // +0x10
    uint32_t channels;          // +0x14
    uint32_t sampleRate;        // +0x18
    uint32_t pad_1c;            // +0x1c
    const void* data;           // +0x20
    uint32_t dataSize;          // +0x28
    uint32_t sampleCount;       // +0x2c
    uint32_t playBegin;         // +0x30
    uint32_t loopBegin;         // +0x34
};
static_assert(sizeof(VoicePcmWaveParam) == 0x38, "VoicePcmWaveParam size");

struct VoiceFadeParam : public MixerParamHeader {
    float fadeInSec;            // +0x10
    float fadeOutSec;           // +0x14
};
static_assert(sizeof(VoiceFadeParam) == 0x18, "VoiceFadeParam size");

struct VoiceFloatParam : public MixerParamHeader {
    float value;                // +0x10
    uint32_t pad_14;            // +0x14
};
static_assert(sizeof(VoiceFloatParam) == 0x18, "VoiceFloatParam size");

struct VoiceSendMatrixParam : public MixerParamHeader {
    uint32_t sendIndex;         // +0x10
    int32_t busId;              // +0x14
    uint32_t srcChannels;       // +0x18
    uint32_t dstChannels;       // +0x1c
    float sendLevel;            // +0x20
    float matrix[64];           // +0x24..+0x123
    uint32_t pad_124;           // +0x124
};
static_assert(sizeof(VoiceSendMatrixParam) == 0x128, "VoiceSendMatrixParam size");

struct VoiceFilterParam : public MixerParamHeader {
    uint32_t filterIndex;       // +0x10
    uint32_t enabled;           // +0x14
    BiquadFilterDesc desc;      // +0x18..+0x27
};
static_assert(sizeof(VoiceFilterParam) == 0x28, "VoiceFilterParam size");

struct VoiceAdpcmWaveParam : public MixerParamHeader {
    uint32_t channels;          // +0x10
    uint32_t sampleRate;        // +0x14
    const void* data;           // +0x18
    uint32_t dataSize;          // +0x20
    uint16_t samplesPerBlock;   // +0x24
    uint16_t blockAlign;        // +0x26
    uint32_t sampleCount;       // +0x28
    uint32_t playBegin;         // +0x2c
    uint32_t loopBegin;         // +0x30
    uint32_t pad_34;            // +0x34
};
static_assert(sizeof(VoiceAdpcmWaveParam) == 0x38, "VoiceAdpcmWaveParam size");

struct VoiceXwmaWaveParam : public MixerParamHeader {
    uint32_t channels;          // +0x10
    uint32_t sampleRate;        // +0x14
    const void* data;           // +0x18
    uint32_t dataSize;          // +0x20
    uint16_t formatTag;         // +0x24
    uint16_t blockAlign;        // +0x26
    uint32_t avgBytesPerSec;    // +0x28
    uint32_t sampleCount;       // +0x2c
    uint32_t playBegin;         // +0x30
    uint32_t pad_34;            // +0x34
};
static_assert(sizeof(VoiceXwmaWaveParam) == 0x38, "VoiceXwmaWaveParam size");

struct VoiceSendSlot {
    int32_t activeBusId;        // +0x00
    int32_t activeBusChannels;  // +0x04
    int32_t busId;              // +0x08
    int32_t busChannels;        // +0x0c
    float sendLevel;            // +0x10
    uint32_t pad_14;            // +0x14
    float* matrix;              // +0x18
};
static_assert(sizeof(VoiceSendSlot) == 0x20, "VoiceSendSlot size");

struct VoiceFilterSlot {
    BiquadFilterDesc desc;      // +0x00..+0x0f
    FilterParams xapoParams;    // +0x10..+0x27
    uint32_t enabled;           // +0x28
    uint8_t xapoStorage[0x1c0]; // +0x2c..+0x1eb
};
static_assert(sizeof(VoiceFilterSlot) == 0x1ec, "VoiceFilterSlot size");

struct VoiceWaveInfo {
    uint32_t format;            // +0x00 (MemoryVoice +0x90)
    uint32_t pad_04;            // +0x04
    const void* data;           // +0x08 (+0x98)
    uint32_t dataSize;          // +0x10 (+0xa0)
    uint32_t channels;          // +0x14 (+0xa4)
    uint32_t sampleRate;        // +0x18 (+0xa8)
    uint32_t sampleCount;       // +0x1c (+0xac)
    uint32_t playBegin;         // +0x20 (+0xb0)
    uint32_t loopBegin;         // +0x24 (+0xb4)
    uint16_t extraWord0;        // +0x28 (+0xb8)
    uint16_t extraWord1;        // +0x2a (+0xba)
    uint32_t avgBytesPerSec;    // +0x2c (+0xbc)
};
static_assert(sizeof(VoiceWaveInfo) == 0x30, "VoiceWaveInfo size");

class XAudio2VoiceBase {
public:
    XAudioEngine* m_engine;         // +0x08
    IXAudio2SourceVoice* m_voice;   // +0x10

    explicit XAudio2VoiceBase(XAudioEngine* engine)
        : m_engine(engine), m_voice(NULL) {}
    virtual ~XAudio2VoiceBase();

    void DestroyVoice() {
        if (m_voice != NULL) {
            m_voice->DestroyVoice();
            m_voice = NULL;
        }
    }

    HRESULT SetOutputVoices(const XAUDIO2_VOICE_SENDS* sendList) {
        return (m_voice != NULL) ? m_voice->SetOutputVoices(sendList) : S_OK;
    }
    HRESULT SetEffectChain(const XAUDIO2_EFFECT_CHAIN* chain) {
        return (m_voice != NULL) ? m_voice->SetEffectChain(chain) : S_OK;
    }
    HRESULT SetEffectParameters(UINT32 idx, const void* params, UINT32 bytes, UINT32 opSet) {
        return (m_voice != NULL) ? m_voice->SetEffectParameters(idx, params, bytes, opSet) : S_OK;
    }
    HRESULT GetEffectParameters(UINT32 idx, void* params, UINT32 bytes) {
        if (m_voice == NULL) {
            return S_FALSE;
        }
        return m_voice->GetEffectParameters(idx, params, bytes);
    }
    HRESULT SetVolume(float vol, UINT32 opSet) {
        return (m_voice != NULL) ? m_voice->SetVolume(vol, opSet) : S_OK;
    }
    HRESULT SetChannelVolumes(UINT32 channels, const float* volumes, UINT32 opSet) {
        return (m_voice != NULL) ? m_voice->SetChannelVolumes(channels, volumes, opSet) : S_OK;
    }
    HRESULT SetOutputMatrix(IXAudio2Voice* dst, UINT32 srcCh, UINT32 dstCh, const float* mat, UINT32 opSet) {
        return (m_voice != NULL) ? m_voice->SetOutputMatrix(dst, srcCh, dstCh, mat, opSet) : S_OK;
    }
    HRESULT Start(UINT32 flags, UINT32 opSet) {
        return (m_voice != NULL) ? m_voice->Start(flags, opSet) : S_OK;
    }
    HRESULT Stop(UINT32 flags, UINT32 opSet) {
        return (m_voice != NULL) ? m_voice->Stop(flags, opSet) : S_OK;
    }
    HRESULT SetFrequencyRatio(float ratio, UINT32 opSet) {
        return (m_voice != NULL) ? m_voice->SetFrequencyRatio(ratio, opSet) : S_OK;
    }

    int32_t CreateRawVoice(
        IXAudio2SourceVoice** outVoice,
        const WAVEFORMATEX* wfx,
        uint32_t flags,
        float maxFreqRatio,
        IXAudio2VoiceCallback* callback,
        const XAUDIO2_VOICE_SENDS* sendList,
        const XAUDIO2_EFFECT_CHAIN* effectChain);
};
static_assert(sizeof(XAudio2VoiceBase) == 0x18, "XAudio2VoiceBase size");

class XAudio2SourceVoiceBase : public XAudio2VoiceBase {
public:
    uint64_t m_samplesOffset;       // +0x18

    explicit XAudio2SourceVoiceBase(XAudioEngine* engine)
        : XAudio2VoiceBase(engine) {}
    virtual ~XAudio2SourceVoiceBase() {}
};
static_assert(sizeof(XAudio2SourceVoiceBase) == 0x20, "XAudio2SourceVoiceBase size");

class XAudio2SourceVoice : public XAudio2SourceVoiceBase {
public:
    IXAudio2SourceVoice* m_cachedVoice;         // +0x20 (MemoryVoice +0x48)
    IXAudio2SourceVoice* m_dynamicVoice;        // +0x28 (MemoryVoice +0x50)
    IXAudio2VoiceCallback* m_cachedCallback;    // +0x30 (MemoryVoice +0x58)
    float m_cachedMaxFreqRatio;                 // +0x38 (MemoryVoice +0x60)
    uint16_t m_cachedFormatTag;                 // +0x3c (MemoryVoice +0x64)
    uint8_t m_cachedChannels;                   // +0x3e (MemoryVoice +0x66)
    bool m_cachedSubmitted;                     // +0x3f (MemoryVoice +0x67)

    explicit XAudio2SourceVoice(XAudioEngine* engine)
        : XAudio2SourceVoiceBase(engine)
        , m_cachedVoice(NULL)
        , m_dynamicVoice(NULL) {}
    virtual ~XAudio2SourceVoice();

    void DestroyCachedVoice() {
        if (m_cachedVoice != NULL) {
            m_voice = m_cachedVoice;
            m_cachedVoice = NULL;
            DestroyVoice();
        }
    }

    HRESULT SubmitSourceBuffer(const XAUDIO2_BUFFER* buf, const XAUDIO2_BUFFER_WMA* wma) {
        if (m_voice == NULL) {
            return S_OK;
        }
        if (m_voice == m_cachedVoice) {
            m_cachedSubmitted = true;
        }
        return m_voice->SubmitSourceBuffer(buf, wma);
    }

    int32_t AcquireVoice(
        const WAVEFORMATEX* wfx,
        uint32_t flags,
        float maxFreqRatio,
        IXAudio2VoiceCallback* callback,
        const XAUDIO2_VOICE_SENDS* sendList,
        const XAUDIO2_EFFECT_CHAIN* effectChain);
    __declspec(noinline) void ReleaseVoice();
};
static_assert(sizeof(XAudio2SourceVoice) == 0x40, "XAudio2SourceVoice size");

class MemoryVoiceCallback : public IXAudio2VoiceCallback {
public:
    volatile uint32_t m_playing;        // +0x08 (MemoryVoice +0x70)
    uint32_t m_fadeEnded;               // +0x0c (MemoryVoice +0x74; set from the XAudio2 callback thread)

    MemoryVoiceCallback() : m_playing(0) {}
    ~MemoryVoiceCallback() {}

    STDMETHOD_(void, OnVoiceProcessingPassStart)(UINT32 BytesRequired);
    STDMETHOD_(void, OnVoiceProcessingPassEnd)();
    STDMETHOD_(void, OnStreamEnd)();
    STDMETHOD_(void, OnBufferStart)(void* pBufferContext);
    STDMETHOD_(void, OnBufferEnd)(void* pBufferContext);
    STDMETHOD_(void, OnLoopEnd)(void* pBufferContext);
    STDMETHOD_(void, OnVoiceError)(void* pBufferContext, HRESULT Error);
};
static_assert(sizeof(MemoryVoiceCallback) == 0x10, "MemoryVoiceCallback size");

class __declspec(novtable) IMemoryVoice {
public:
    virtual int32_t GetProperty(MixerParamHeader* param) = 0;   // +0x00
    virtual int32_t SetProperty(MixerParamHeader* param) = 0;   // +0x08
    virtual int32_t GetState(MixerParamHeader* param) = 0;      // +0x10
    virtual int32_t Play(bool autoFadeIn) = 0;                  // +0x18
    virtual int32_t Stop() = 0;                                 // +0x20
    virtual int32_t StopWithFade(float fadeSec) = 0;            // +0x28
    virtual int32_t Pause() = 0;                                // +0x30
    virtual int32_t Resume() = 0;                               // +0x38
    virtual ~IMemoryVoice() {}                                  // +0x40
};

class MemoryVoice : public IMemoryVoice, public IntrusiveNode<MemoryVoice> {
public:
    void* m_workBuf;                        // +0x20
    XAudio2SourceVoice m_sourceVoice;       // +0x28..+0x67
    MemoryVoiceCallback m_callback;         // +0x68..+0x77
    uint32_t m_cmdFlags;                    // +0x78
    uint32_t m_stateFlags;                  // +0x7c
    uint32_t m_totalSamples;                // +0x80
    uint32_t m_currentSample;               // +0x84
    uint32_t m_sampleOffsetAdjust;          // +0x88
    uint32_t m_maxChannels;                 // +0x8c
    VoiceWaveInfo m_wave;                   // +0x90..+0xbf
    float m_volume;                         // +0xc0
    float m_pitch;                          // +0xc4
    float m_fadeInSec;                      // +0xc8
    float m_fadeOutSec;                     // +0xcc
    float m_stopFadeOverride;               // +0xd0
    bool m_autoFadeIn;                      // +0xd4
    bool m_mutePending;                     // +0xd5
    uint8_t pad_d6[2];                      // +0xd6
    uint32_t m_muteFrame;                   // +0xd8
    uint32_t m_sendCount;                   // +0xdc
    VoiceSendSlot* m_sends;                 // +0xe0
    XAUDIO2_SEND_DESCRIPTOR* m_sendDescs;   // +0xe8
    uint32_t m_filterCount;                 // +0xf0
    uint32_t pad_f4;                        // +0xf4
    VoiceFilterSlot* m_filters;             // +0xf8
    EnvelopeParam m_fadeInParam;            // +0x100..+0x10f
    EnvelopePointIn m_fadeInPoint;          // +0x110..+0x117
    EnvelopeParam m_fadeOutParam;           // +0x118..+0x127
    EnvelopePointIn m_fadeOutPoint;         // +0x128..+0x12f
    uint8_t m_envelopeStorage[0x160];       // +0x130..+0x28f
    float m_envelopeGain;                   // +0x290
    int32_t m_filterEffectIdx[4];           // +0x294..+0x2a3
    int32_t m_envelopeEffectIdx;            // +0x2a4..+0x2a7

    MemoryVoice(void* workBuf, XAudioEngine* engine, uint32_t maxChannels);
    virtual ~MemoryVoice() {
        m_prev = NULL;
        m_next = NULL;
    }

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int32_t GetProperty(MixerParamHeader* param);
    virtual int32_t SetProperty(MixerParamHeader* param);
    virtual int32_t GetState(MixerParamHeader* param);
    virtual int32_t Play(bool autoFadeIn);
    virtual int32_t Stop();
    virtual int32_t StopWithFade(float fadeSec);
    virtual int32_t Pause();
    virtual int32_t Resume();

    int32_t Initialize(const MemoryVoicePoolConfig* cfg, void* workBuf);
    int32_t Finalize();
    int32_t Apply(AudioMixer* mixer);
    int32_t UpdateState(AudioMixer* mixer);
    static void EnvelopeStateCallback(void* ctx, uint32_t state);
};
static_assert(sizeof(MemoryVoice) == 0x2a8, "MemoryVoice size");
static_assert(offsetof(MemoryVoice, m_sourceVoice) == 0x28, "MemoryVoice::m_sourceVoice");
static_assert(offsetof(MemoryVoice, m_callback) == 0x68, "MemoryVoice::m_callback");
static_assert(offsetof(MemoryVoice, m_wave) == 0x90, "MemoryVoice::m_wave");
static_assert(offsetof(MemoryVoice, m_envelopeStorage) == 0x130, "MemoryVoice::m_envelopeStorage");
static_assert(offsetof(MemoryVoice, m_envelopeGain) == 0x290, "MemoryVoice::m_envelopeGain");

class __declspec(novtable) IMemoryVoicePool {
public:
    virtual int32_t AcquireVoice(MemoryVoice** outVoice) = 0;   // +0x00
    virtual int32_t ReleaseVoice(MemoryVoice* voice) = 0;       // +0x08
    virtual int32_t UpdateStates() = 0;                         // +0x10
    virtual int32_t ApplyCommands() = 0;                        // +0x18
    virtual ~IMemoryVoicePool() {}                              // +0x20
};

class MemoryVoicePool : public IMemoryVoicePool, public IntrusiveNode<MemoryVoicePool> {
public:
    void* m_workBuf;                            // +0x20
    CriticalSectionLock m_lock;                 // +0x28..+0x57
    AudioMixer* m_mixer;                        // +0x58
    MemoryVoice** m_voices;                     // +0x60
    uint32_t m_voiceCount;                      // +0x68
    uint32_t pad_6c;                            // +0x6c
    IntrusiveList<MemoryVoice> m_activeList;    // +0x70..+0x8f
    IntrusiveList<MemoryVoice> m_freeList;      // +0x90..+0xaf

    MemoryVoicePool(void* workBuf, AudioMixer* mixer);
    virtual ~MemoryVoicePool();

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int32_t AcquireVoice(MemoryVoice** outVoice);
    virtual int32_t ReleaseVoice(MemoryVoice* voice);
    virtual int32_t UpdateStates();
    virtual int32_t ApplyCommands();

    int32_t Initialize(const MemoryVoicePoolConfig* cfg, void* workBuf);
    int32_t Finalize();
};
static_assert(sizeof(MemoryVoicePool) == 0xb0, "MemoryVoicePool size");

int32_t CreateMemoryVoicePool(const MemoryVoicePoolConfig* cfg, void* workBuf, MemoryVoicePool** outPool);
__declspec(noinline) int32_t CreateMemoryVoice(const MemoryVoicePoolConfig* cfg, void* workBuf, MemoryVoice** outVoice);
int32_t CreateGlobalMemoryVoicePool(const MemoryVoicePoolConfig* cfg, void* workBuf, uint32_t workBufSize, MemoryVoicePool** outPool);
int32_t DestroyMemoryVoicePoolDirect(MemoryVoicePool* pool, void** outBuf);
int32_t DestroyMemoryVoiceDirect(MemoryVoice* voice, void** outBuf);
int32_t DestroyGlobalMemoryVoicePool(MemoryVoicePool* pool, void** outBuf);
int32_t GetMemoryVoicePoolMemorySizeInner(const MemoryVoicePoolConfig* cfg);
__declspec(noinline) int32_t GetMemoryVoiceMemorySize(const MemoryVoicePoolConfig* cfg);
int32_t Bank_GetMemoryVoicePoolMemorySize(const MemoryVoicePoolConfig* cfg);

// =========================================================================
// OBJ 3-4 boundary helpers (0x1403883d0..0x140388575)
// =========================================================================

struct VoiceCmdPacket {
    uint32_t flags;             // +0x00
    uint8_t pad_04[0x4c];       // +0x04..+0x4f
    float fadeSec;              // +0x50
};

struct VoiceCmdState {
    uint8_t pad_00[0x30];       // +0x00..+0x2f
    bool m_active;              // +0x30
    bool m_paused;              // +0x31
    bool m_stopping;            // +0x32
    bool m_fadingOut;           // +0x33

    void RequestFadeOut(VoiceCmdPacket* pkt, float fadeSec);
    void RequestPause(VoiceCmdPacket* pkt);
    void RequestResume(VoiceCmdPacket* pkt);
    void RequestStop(VoiceCmdPacket* pkt);
};

struct StreamFadePoint {
    float time;
    float gain;
    StreamFadePoint() : time(0.0f), gain(0.0f) {}
};
static_assert(sizeof(StreamFadePoint) == 8, "StreamFadePoint size");

struct StreamFadeHeader : public MixerParamHeader {
    StreamFadeHeader(uint32_t i, uint32_t s) {
        id = i;
        size = s;
        next = NULL;
    }
};

struct StreamFadeParam {
    StreamFadeHeader header;            // +0x00 (id=0x1001, size=0x98)
    StreamFadePoint fadeInPoints[8];    // +0x10..+0x4f
    StreamFadePoint fadeOutPoints[8];   // +0x50..+0x8f
    uint32_t fadeInCount;               // +0x90
    uint32_t fadeOutCount;              // +0x94

    StreamFadeParam(
        const EnvelopePointIn* fadeIn,
        uint32_t fadeInCnt,
        const EnvelopePointIn* fadeOut,
        uint32_t fadeOutCnt);
};
static_assert(sizeof(StreamFadeParam) == 0x98, "StreamFadeParam size");

void ClearOutPtr(void** outPtr);

// =========================================================================
// OBJ 4: StreamVoicePool / StreamVoice / XAudio2SubmixVoice (0x140388580..0x14038e5fa)
// =========================================================================

struct StreamVoicePoolConfig {
    uint32_t structSize;        // +0x00 (must be 0x28)
    uint32_t meterFlags;        // +0x04 (bit 0 = peak, bit 1 = rms)
    AudioMixer* mixer;          // +0x08
    uint32_t voiceCount;        // +0x10 (1..16)
    uint32_t maxChannels;       // +0x14 (1..8)
    uint32_t maxStreams;        // +0x18 (1..8)
    uint32_t sendCount;         // +0x1c (1..8)
    uint32_t filterCount;       // +0x20 (0..4)
    uint32_t bufferCount;       // +0x24 (2..16)
};
static_assert(sizeof(StreamVoicePoolConfig) == 0x28, "StreamVoicePoolConfig size");

struct StreamBufferEntry {
    const void* data;           // +0x00
    uint32_t audioBytes;        // +0x08
    uint32_t state;             // +0x0c (0=free, 1=queued, 2=submitted, 3=started, 4=ended)
    uint32_t playBegin;         // +0x10
    uint32_t playLength;        // +0x14
    uint32_t xwmaDecodedBytes;  // +0x18
    uint32_t pad_1c;            // +0x1c
};
static_assert(sizeof(StreamBufferEntry) == 0x20, "StreamBufferEntry size");

struct StreamPcmBufferParam {
    MixerParamHeader header;    // +0x00 (id=0x1000, size>=0x20)
    const void* data;           // +0x10
    uint32_t audioBytes;        // +0x18
    uint32_t pad_1c;            // +0x1c
};

struct StreamXwmaBufferParam {
    MixerParamHeader header;    // +0x00 (id=0x2000, size>=0x38)
    const void* data;           // +0x10
    uint32_t audioBytes;        // +0x18
    uint32_t playBegin;         // +0x1c
    uint32_t playLength;        // +0x20
    uint32_t pad_24;            // +0x24
    uint32_t decodedBytes;      // +0x28
    uint32_t pad_2c[3];         // +0x2c..+0x37
};

struct StreamStateParam {
    MixerParamHeader header;    // +0x00 (id=0x1000, size>=0x28)
    uint32_t stateFlags;        // +0x10
    uint32_t activeBuffers;     // +0x14
    uint64_t samplesPlayed;     // +0x18
    float envelopeGain;         // +0x20
    uint32_t pad_24;            // +0x24
};
static_assert(sizeof(StreamStateParam) == 0x28, "StreamStateParam size");

struct StreamMeterParam {
    MixerParamHeader header;    // +0x00 (id=0x1001, size>=0x50)
    float peakLevels[8];        // +0x10..+0x2f
    float rmsLevels[8];         // +0x30..+0x4f
};
static_assert(sizeof(StreamMeterParam) == 0x50, "StreamMeterParam size");

struct StreamPcmFormatParam {
    MixerParamHeader header;    // +0x00 (id=0x1000, size>=0x20)
    uint32_t format;            // +0x10
    uint32_t channels;          // +0x14
    uint32_t sampleRate;        // +0x18
    uint32_t streamCount;       // +0x1c
};
static_assert(sizeof(StreamPcmFormatParam) == 0x20, "StreamPcmFormatParam size");

struct StreamChannelVolumeParam {
    MixerParamHeader header;    // +0x00 (id=0x1006, size>=0x18)
    uint32_t streamIndex;       // +0x10
    float volume;               // +0x14
};
static_assert(sizeof(StreamChannelVolumeParam) == 0x18, "StreamChannelVolumeParam size");

struct StreamExtPcmFormatParam {
    MixerParamHeader header;    // +0x00 (id=0x2000, size>=0x30)
    uint32_t subType;           // +0x10 (0x1000)
    uint32_t channels;          // +0x14
    uint32_t sampleRate;        // +0x18
    uint32_t streamCount;       // +0x1c
    uint32_t format;            // +0x20
    uint32_t validBits;         // +0x24
    uint32_t field_28;          // +0x28
    uint32_t channelOrder;      // +0x2c
};
static_assert(sizeof(StreamExtPcmFormatParam) == 0x30, "StreamExtPcmFormatParam size");

struct StreamCustomFormatBlock {
    uint16_t formatTag;         // +0x00 (StreamVoice +0xd8)
    uint16_t blockAlign;        // +0x02 (+0xda)
    uint16_t bitsPerSample;     // +0x04 (+0xdc)
    uint16_t validBits;         // +0x06 (+0xde)
    uint32_t avgBytesPerSec;    // +0x08 (+0xe0)
    uint32_t channelMask;       // +0x0c (+0xe4)
    GUID subFormat;             // +0x10 (+0xe8..+0xf7)
};
static_assert(sizeof(StreamCustomFormatBlock) == 0x20, "StreamCustomFormatBlock size");

struct StreamCustomWaveFormatParam {
    MixerParamHeader header;            // +0x00 (id=0x2002, size>=0x40)
    uint32_t channels;                  // +0x10
    uint32_t sampleRate;                // +0x14
    uint32_t streamCount;               // +0x18
    StreamCustomFormatBlock fmtBlock;   // +0x1c..+0x3b
    uint32_t pad_3c;                    // +0x3c
};
static_assert(sizeof(StreamCustomWaveFormatParam) == 0x40, "StreamCustomWaveFormatParam size");

struct StreamWaveInfo {
    uint32_t format;            // +0x00 (StreamVoice +0xc0)
    uint32_t channels;          // +0x04 (+0xc4)
    uint32_t sampleRate;        // +0x08 (+0xc8)
    uint32_t streamCount;       // +0x0c (+0xcc)
    uint32_t field_10;          // +0x10 (+0xd0)
    uint32_t channelOrder;      // +0x14 (+0xd4)
    StreamCustomFormatBlock ext;// +0x18..+0x37 (+0xd8..+0xf7)
};
static_assert(sizeof(StreamWaveInfo) == 0x38, "StreamWaveInfo size");

class XAudio2StreamSourceVoice : public XAudio2VoiceBase {
public:
    uint64_t m_samplesOffset;       // +0x18

    explicit XAudio2StreamSourceVoice(XAudioEngine* engine)
        : XAudio2VoiceBase(engine) {}
    virtual ~XAudio2StreamSourceVoice();

    HRESULT SubmitSourceBuffer(const XAUDIO2_BUFFER* buf, const XAUDIO2_BUFFER_WMA* wma) {
        return (m_voice != NULL) ? m_voice->SubmitSourceBuffer(buf, wma) : S_OK;
    }
    HRESULT FlushSourceBuffers() {
        return (m_voice != NULL) ? m_voice->FlushSourceBuffers() : S_OK;
    }
    void GetState(XAUDIO2_VOICE_STATE* state) {
        if (m_voice != NULL) {
            m_voice->GetState(state);
            if (state->SamplesPlayed != 0) {
                state->SamplesPlayed -= m_samplesOffset;
            }
        }
    }
};
static_assert(sizeof(XAudio2StreamSourceVoice) == 0x20, "XAudio2StreamSourceVoice size");

class XAudio2SubmixVoiceBase {
public:
    XAudioEngine* m_engine;         // +0x08
    IXAudio2SubmixVoice* m_voice;   // +0x10

    explicit XAudio2SubmixVoiceBase(XAudioEngine* engine)
        : m_engine(engine), m_voice(NULL) {}
    virtual ~XAudio2SubmixVoiceBase() { DestroyVoice(); }

    void DestroyVoice() {
        if (m_voice != NULL) {
            m_voice->DestroyVoice();
            m_voice = NULL;
        }
    }
    HRESULT SetOutputVoices(const XAUDIO2_VOICE_SENDS* sendList) {
        return (m_voice != NULL) ? m_voice->SetOutputVoices(sendList) : S_OK;
    }
    HRESULT SetEffectChain(const XAUDIO2_EFFECT_CHAIN* chain) {
        return (m_voice != NULL) ? m_voice->SetEffectChain(chain) : S_OK;
    }
    HRESULT SetEffectParameters(UINT32 idx, const void* params, UINT32 bytes, UINT32 opSet) {
        return (m_voice != NULL) ? m_voice->SetEffectParameters(idx, params, bytes, opSet) : S_OK;
    }
    HRESULT GetEffectParameters(UINT32 idx, void* params, UINT32 bytes) {
        if (m_voice == NULL) {
            return S_FALSE;
        }
        return m_voice->GetEffectParameters(idx, params, bytes);
    }
    HRESULT SetOutputMatrix(IXAudio2Voice* dst, UINT32 srcCh, UINT32 dstCh, const float* mat, UINT32 opSet) {
        return (m_voice != NULL) ? m_voice->SetOutputMatrix(dst, srcCh, dstCh, mat, opSet) : S_OK;
    }
};
static_assert(sizeof(XAudio2SubmixVoiceBase) == 0x18, "XAudio2SubmixVoiceBase size");

class XAudio2SubmixVoice : public XAudio2SubmixVoiceBase {
public:
    explicit XAudio2SubmixVoice(XAudioEngine* engine)
        : XAudio2SubmixVoiceBase(engine) {}

    HRESULT CreateSubmixVoice(
        uint32_t inputChannels,
        uint32_t inputSampleRate,
        uint32_t flags,
        uint32_t processingStage,
        const XAUDIO2_EFFECT_CHAIN* effectChain);
};
static_assert(sizeof(XAudio2SubmixVoice) == 0x18, "XAudio2SubmixVoice size");

class StreamVoiceCallback : public IXAudio2VoiceCallback {
public:
    volatile bool m_isPlaying;          // +0x08 (StreamVoice +0x30)
    bool m_envelopeStopped;             // +0x09 (StreamVoice +0x31; set from the XAudio2 callback thread)
    uint8_t pad_0a[6];                  // +0x0a..+0x0f

    StreamVoiceCallback() : m_isPlaying(false) {}
    ~StreamVoiceCallback() {}  // not virtual: the vtable ends after OnVoiceError

    STDMETHOD_(void, OnVoiceProcessingPassStart)(UINT32 BytesRequired);
    STDMETHOD_(void, OnVoiceProcessingPassEnd)();
    STDMETHOD_(void, OnStreamEnd)();
    STDMETHOD_(void, OnBufferStart)(void* pBufferContext);
    STDMETHOD_(void, OnBufferEnd)(void* pBufferContext);
    STDMETHOD_(void, OnLoopEnd)(void* pBufferContext);
    STDMETHOD_(void, OnVoiceError)(void* pBufferContext, HRESULT Error);
};
static_assert(sizeof(StreamVoiceCallback) == 0x10, "StreamVoiceCallback size");

class __declspec(novtable) IStreamVoice {
public:
    virtual int32_t GetProperty(MixerParamHeader* param) = 0;                       // +0x00
    virtual int32_t SetProperty(MixerParamHeader* param) = 0;                       // +0x08
    virtual int32_t GetState(MixerParamHeader* param) = 0;                          // +0x10
    virtual int32_t Play(bool autoFadeIn) = 0;                                      // +0x18
    virtual int32_t Stop() = 0;                                                     // +0x20
    virtual int32_t StopWithFade(float fadeSec) = 0;                                // +0x28
    virtual int32_t Pause() = 0;                                                    // +0x30
    virtual int32_t Resume() = 0;                                                   // +0x38
    virtual int32_t SubmitBuffers(MixerParamHeader* param, bool isEndOfStream) = 0; // +0x40
    virtual ~IStreamVoice() {}                                                      // +0x48
};

class StreamVoice : public IStreamVoice, public IntrusiveNode<StreamVoice> {
public:
    void* m_workBuf;                            // +0x20
    StreamVoiceCallback m_callback;             // +0x28..+0x37
    XAudio2StreamSourceVoice m_sourceVoice;     // +0x38..+0x57
    XAudio2SubmixVoice m_submixVoice;           // +0x58..+0x6f
    uint32_t m_cmdFlags;                        // +0x70
    uint32_t m_streamVolDirtyMask;              // +0x74
    uint32_t m_stateFlags;                      // +0x78
    uint32_t m_maxChannels;                     // +0x7c
    uint32_t m_maxStreams;                      // +0x80
    uint32_t pad_84;                            // +0x84
    StreamBufferEntry* m_buffers;               // +0x88
    uint32_t m_bufferCount;                     // +0x90
    uint32_t m_writeIdx;                        // +0x94
    uint32_t m_submittedCount;                  // +0x98
    uint32_t m_queuedCount;                     // +0x9c
    bool m_eos;                                 // +0xa0
    bool m_bufferRetired;                       // +0xa1
    uint16_t m_stallCount;                      // +0xa2
    uint32_t pad_a4;                            // +0xa4
    uint64_t m_samplesPlayed;                   // +0xa8
    uint64_t m_totalSubmittedSamples;           // +0xb0
    uint64_t m_prevSamplesPlayed;               // +0xb8
    StreamWaveInfo m_wave;                      // +0xc0..+0xf7
    float m_volume;                             // +0xf8
    float m_streamVolumes[8];                   // +0xfc..+0x11b
    float m_pitch;                              // +0x11c
    StreamFadePoint m_fadeInPoints[8];          // +0x120..+0x15f
    StreamFadePoint m_fadeOutPoints[8];         // +0x160..+0x19f
    uint32_t m_fadeInCount;                     // +0x1a0
    uint32_t m_fadeOutCount;                    // +0x1a4
    float m_stopFadeOverride;                   // +0x1a8
    bool m_autoFadeIn;                          // +0x1ac
    bool m_waitFirstBuffer;                     // +0x1ad
    bool m_mutePending;                         // +0x1ae
    uint8_t pad_1af;                            // +0x1af
    uint32_t m_muteFrame;                       // +0x1b0
    uint32_t m_sendCount;                       // +0x1b4
    VoiceSendSlot* m_sends;                     // +0x1b8
    XAUDIO2_SEND_DESCRIPTOR* m_sendDescs;       // +0x1c0
    void* m_meterStorage;                       // +0x1c8
    uint32_t m_filterCount;                     // +0x1d0
    uint32_t pad_1d4;                           // +0x1d4
    VoiceFilterSlot* m_filters;                 // +0x1d8
    EnvelopeParam m_fadeInParam;                // +0x1e0..+0x1ef
    EnvelopePointIn m_fadeInEnvPoints[8];       // +0x1f0..+0x22f
    EnvelopeParam m_fadeOutParam;               // +0x230..+0x23f
    EnvelopePointIn m_fadeOutEnvPoints[8];      // +0x240..+0x27f
    uint8_t m_envelopeStorage[0x160];           // +0x280..+0x3df
    float m_envelopeGain;                       // +0x3e0
    int32_t m_meterEffectIdx;                   // +0x3e4
    int32_t m_filterEffectIdx[4];               // +0x3e8..+0x3f7
    int32_t m_envelopeEffectIdx;                // +0x3f8
    bool m_peakMeterEnabled;                    // +0x3fc
    bool m_rmsMeterEnabled;                     // +0x3fd
    uint8_t pad_3fe[2];                         // +0x3fe..+0x3ff

    StreamVoice(void* workBuf, XAudioEngine* engine, uint32_t maxStreams, uint32_t maxChannels);
    virtual ~StreamVoice();

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int32_t GetProperty(MixerParamHeader* param);
    virtual int32_t SetProperty(MixerParamHeader* param);
    virtual int32_t GetState(MixerParamHeader* param);
    virtual int32_t Play(bool autoFadeIn);
    virtual int32_t Stop();
    virtual int32_t StopWithFade(float fadeSec);
    virtual int32_t Pause();
    virtual int32_t Resume();
    virtual int32_t SubmitBuffers(MixerParamHeader* param, bool isEndOfStream);

    int32_t Initialize(const StreamVoicePoolConfig* cfg, void* workBuf);
    int32_t Finalize();
    int32_t Apply(AudioMixer* mixer);
    int32_t UpdateState(AudioMixer* mixer);
    __declspec(noinline) int32_t ValidatePcmFormat(uint32_t fmt, const StreamPcmFormatParam* param);
    __declspec(noinline) void SetTargetEffectParameters(uint32_t effectIdx, const void* params, uint32_t size);
    __declspec(noinline) void UpdateChannelVolumes();
    static void EnvelopeStateCallback(void* ctx, uint32_t state);
};
static_assert(sizeof(StreamVoice) == 0x400, "StreamVoice size");
static_assert(offsetof(StreamVoice, m_callback) == 0x28, "StreamVoice::m_callback");
static_assert(offsetof(StreamVoice, m_sourceVoice) == 0x38, "StreamVoice::m_sourceVoice");
static_assert(offsetof(StreamVoice, m_submixVoice) == 0x58, "StreamVoice::m_submixVoice");
static_assert(offsetof(StreamVoice, m_buffers) == 0x88, "StreamVoice::m_buffers");
static_assert(offsetof(StreamVoice, m_wave) == 0xc0, "StreamVoice::m_wave");
static_assert(offsetof(StreamVoice, m_volume) == 0xf8, "StreamVoice::m_volume");
static_assert(offsetof(StreamVoice, m_pitch) == 0x11c, "StreamVoice::m_pitch");
static_assert(offsetof(StreamVoice, m_fadeInPoints) == 0x120, "StreamVoice::m_fadeInPoints");
static_assert(offsetof(StreamVoice, m_sends) == 0x1b8, "StreamVoice::m_sends");
static_assert(offsetof(StreamVoice, m_meterStorage) == 0x1c8, "StreamVoice::m_meterStorage");
static_assert(offsetof(StreamVoice, m_envelopeStorage) == 0x280, "StreamVoice::m_envelopeStorage");
static_assert(offsetof(StreamVoice, m_envelopeGain) == 0x3e0, "StreamVoice::m_envelopeGain");
static_assert(offsetof(StreamVoice, m_peakMeterEnabled) == 0x3fc, "StreamVoice::m_peakMeterEnabled");

class __declspec(novtable) IStreamVoicePool {
public:
    virtual int32_t AcquireVoice(StreamVoice** outVoice) = 0;   // +0x00
    virtual int32_t ReleaseVoice(StreamVoice* voice) = 0;       // +0x08
    virtual int32_t UpdateVoiceState(StreamVoice* voice) = 0;   // +0x10
    virtual int32_t UpdateStates() = 0;                         // +0x18
    virtual int32_t ApplyVoice(StreamVoice* voice) = 0;         // +0x20
    virtual int32_t ApplyCommands() = 0;                        // +0x28
    virtual ~IStreamVoicePool() {}                              // +0x30
};

class StreamVoicePool : public IStreamVoicePool, public IntrusiveNode<StreamVoicePool> {
public:
    void* m_workBuf;                            // +0x20
    CriticalSectionLock m_lock;                 // +0x28..+0x57
    AudioMixer* m_mixer;                        // +0x58
    StreamVoice** m_voices;                     // +0x60
    uint32_t m_voiceCount;                      // +0x68
    uint32_t pad_6c;                            // +0x6c
    IntrusiveList<StreamVoice> m_activeList;    // +0x70..+0x8f
    IntrusiveList<StreamVoice> m_freeList;      // +0x90..+0xaf

    StreamVoicePool(void* workBuf, AudioMixer* mixer);
    virtual ~StreamVoicePool();

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int32_t AcquireVoice(StreamVoice** outVoice);
    virtual int32_t ReleaseVoice(StreamVoice* voice);
    virtual int32_t UpdateVoiceState(StreamVoice* voice);
    virtual int32_t UpdateStates();
    virtual int32_t ApplyVoice(StreamVoice* voice);
    virtual int32_t ApplyCommands();

    int32_t Initialize(const StreamVoicePoolConfig* cfg, void* workBuf);
    int32_t Finalize();
};
static_assert(sizeof(StreamVoicePool) == 0xb0, "StreamVoicePool size");

int32_t CreateStreamVoicePool(const StreamVoicePoolConfig* cfg, void* workBuf, StreamVoicePool** outPool);
__declspec(noinline) int32_t CreateStreamVoice(const StreamVoicePoolConfig* cfg, void* workBuf, StreamVoice** outVoice);
int32_t CreateGlobalStreamVoicePool(const StreamVoicePoolConfig* cfg, void* workBuf, uint32_t workBufSize, StreamVoicePool** outPool);
int32_t DestroyStreamVoicePoolDirect(StreamVoicePool* pool, void** outBuf);
int32_t DestroyStreamVoiceDirect(StreamVoice* voice, void** outBuf);
int32_t DestroyGlobalStreamVoicePool(StreamVoicePool* pool, void** outBuf);
int32_t GetStreamVoicePoolMemorySizeInner(const StreamVoicePoolConfig* cfg);
__declspec(noinline) int32_t GetStreamVoiceMemorySize(const StreamVoicePoolConfig* cfg);
int32_t Bank_GetStreamVoicePoolMemorySize(const StreamVoicePoolConfig* cfg);

// StreamFileStream / BlowfishFileStream (VT 0x1405c59b8, size 0x38, embedded at +0x80 in StreamDecodeObj/StreamDecoderSlot)
struct __declspec(novtable) StreamFileStream {
    virtual uint64_t GetSize() = 0;                                                         // +0x00
    virtual int32_t Read(uint64_t offset, void* dst, uint64_t size, uint64_t* outRead) = 0; // +0x08
    virtual void vfn_10() = 0;                                                              // +0x10
    virtual void vfn_18() = 0;                                                              // +0x18
    virtual void BeginRead() = 0;                                                           // +0x20
    virtual void EndRead() = 0;                                                             // +0x28
    virtual ~StreamFileStream() {}                                                          // +0x30
};

struct BlowfishFileStream : public StreamFileStream {
    StreamFileStream* m_stream;     // +0x08
    uint64_t m_baseOffset;          // +0x10
    uint64_t m_size;                // +0x18
    BlowfishContext* m_bf;          // +0x20
    uint64_t m_cachedBlockOffset;   // +0x28
    union {
        uint8_t m_blockBuf[8];      // +0x30
        uint64_t m_blockU64;        // +0x30
    };

    BlowfishFileStream()
        : m_stream(NULL)
        , m_baseOffset(0)
        , m_size(0)
        , m_bf(NULL)
        , m_cachedBlockOffset(~0ULL) {}

    virtual uint64_t GetSize() { return m_size; }                                           // [0] +0x00 (0x140332be0)
    virtual int32_t Read(uint64_t offset, void* dst, uint64_t size, uint64_t* outRead);     // [1] +0x08 (0x140390ed0)
    virtual void vfn_10() { m_stream->vfn_10(); }                                           // [2] +0x10 (0x140360490)
    virtual void vfn_18() { m_stream->vfn_18(); }                                           // [3] +0x18 (0x140333e30)
    virtual void BeginRead() { m_stream->BeginRead(); }                                     // [4] +0x20 (0x140313d70)
    virtual void EndRead() { m_stream->EndRead(); }                                         // [5] +0x28 (0x1403278d0)
    virtual ~BlowfishFileStream() {}                                                        // [6] +0x30 (0x14030bed0)

    int32_t Attach(StreamFileStream* stream, uint64_t baseOffset, uint64_t size, uint64_t encryptedSize, BlowfishContext* bf); // 0x140390910
    StreamFileStream* Detach(); // 0x140390a50
};
static_assert(sizeof(BlowfishFileStream) == 0x38, "BlowfishFileStream size");

} // namespace ktsl2
