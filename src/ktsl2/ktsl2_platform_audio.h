#pragma once

#include <objbase.h>
#include <intrin.h>
#include "ktsl2_common.h"
#include "ktsl2_dsp.h"
#include "ktsl2_bank_playback.h"
#include "ktsl2_codec_buffers.h"
#include <DirectXMath.h>
#include <math.h>

namespace ktsl2 {

// External math helpers in ktsl2_dsp_mixer.cpp / ktsl2_engine_core.cpp
struct Mat4x4;
extern const Mat4x4* GetDefaultEmitterMatrix(); // 0x140345ae0 (ktsl2_engine_core)
static inline const DirectX::XMMATRIX* Matrix_GetIdentity() {
    return reinterpret_cast<const DirectX::XMMATRIX*>(GetDefaultEmitterMatrix());
}
extern DirectX::XMMATRIX* Matrix_ComposeTR(DirectX::XMMATRIX* out, const DirectX::XMVECTOR* pos, const DirectX::XMVECTOR* rot); // 0x1403ff490 (ktsl2_dsp_mixer)
extern DirectX::XMMATRIX* Matrix_ComposeTRS(DirectX::XMMATRIX* out, const DirectX::XMVECTOR* pos, const DirectX::XMVECTOR* rot, const DirectX::XMVECTOR* scale); // 0x1403ff660 (ktsl2_dsp_mixer)
extern DirectX::XMMATRIX* Matrix_ComposeRS(DirectX::XMMATRIX* out, const DirectX::XMVECTOR* rot, const DirectX::XMVECTOR* scale); // 0x1403ff290 (ktsl2_dsp_mixer)
extern DirectX::XMMATRIX* Matrix_ComposeR(DirectX::XMMATRIX* out, const DirectX::XMVECTOR* rot); // 0x1403ff0e0 (ktsl2_dsp_mixer)
extern DirectX::XMMATRIX* Matrix_Invert(DirectX::XMMATRIX* out, const DirectX::XMMATRIX* in); // 0x1403fed20 (ktsl2_dsp_mixer)

// ============================================================================
// Cluster A types (0x140410000..0x140411fb0)
// ============================================================================

struct AlignedVec4 {
    DirectX::XMVECTOR v;
};

struct AudioTransform3D {
    uint8_t pad_00[0x110];          // +0x00
    DirectX::XMVECTOR m_pos;        // +0x110
    DirectX::XMVECTOR m_rot;        // +0x120
    DirectX::XMVECTOR m_scale;      // +0x130
    uint8_t pad_140[0x20];          // +0x140
    bool m_dirty;                   // +0x160
    bool m_simple;                  // +0x161
    uint8_t pad_162[2];             // +0x162
    int32_t m_posState;             // +0x164
    int32_t m_rotState;             // +0x168
    int32_t m_scaleState;           // +0x16c
    DirectX::XMMATRIX m_world;      // +0x170
    DirectX::XMMATRIX m_invWorld;   // +0x1b0

    DirectX::XMVECTOR* TransformPoint(DirectX::XMVECTOR* out, const DirectX::XMVECTOR* in);
};
static_assert(offsetof(AudioTransform3D, m_world) == 0x170, "AudioTransform3D::m_world");
static_assert(offsetof(AudioTransform3D, m_invWorld) == 0x1b0, "AudioTransform3D::m_invWorld");

struct CompressorItemTarget {
    virtual void vfn_00() = 0;
    virtual void vfn_08() = 0;
    virtual void vfn_10() = 0;
    virtual void vfn_18() = 0;
    virtual uint32_t GetChannelOrVoiceCount() = 0; // +0x20
};

struct CompressorEntry {
    void* objA;                     // +0x00
    CompressorItemTarget* objB;     // +0x08
    float energy;                   // +0x10
    float score;                    // +0x14
};
static_assert(sizeof(CompressorEntry) == 0x18, "CompressorEntry size");

struct CompressorParams {
    float threshold;                // +0x00
    float cutoffRatio;              // +0x04
    float param08;                  // +0x08
    float releaseRate;              // +0x0c
    float attackRate;               // +0x10
    float maxGainFactor;            // +0x14
    float slope;                    // +0x18
    uint32_t maxActiveCount;        // +0x1c
};
static_assert(sizeof(CompressorParams) == 0x20, "CompressorParams size");

struct CompressorConfig {
    uint32_t mode;                  // +0x00
    CompressorParams params;        // +0x04
};
static_assert(sizeof(CompressorConfig) == 0x24, "CompressorConfig size");

struct DynamicRangeCompressor {
    float m_rms;                    // +0x00
    float m_gain;                   // +0x04
    CompressorEntry* m_entries;     // +0x08
    uint32_t m_maxEntries;          // +0x10
    uint32_t m_count;               // +0x14
    CompressorConfig m_cfg;         // +0x18
    CompressorParams m_paramsA;     // +0x3c
    CompressorParams m_paramsB;     // +0x5c
    CompressorParams m_paramsC;     // +0x7c
    uint8_t m_flag9c;               // +0x9c
    uint8_t m_flag9d;               // +0x9d
    uint8_t m_flags9e[3];           // +0x9e..+0xa0

    DynamicRangeCompressor(void* buf, const CompressorConfig* cfg, uint32_t maxEntries);
    bool AddEntry(void* a, CompressorItemTarget* b, float energy, float score);
    void Update(uint32_t samples, uint32_t sampleRate);
    uint32_t GetTotalVoiceCount() const;
    bool PopLast(void** outA, CompressorItemTarget** outB);
};
static_assert(offsetof(DynamicRangeCompressor, m_paramsC) == 0x7c, "m_paramsC");
static_assert(offsetof(DynamicRangeCompressor, m_flags9e) == 0x9e, "m_flags9e");

// Category / Playback chain node
struct ChainNodeItem {
    virtual void vfn_00() = 0;
    virtual int32_t GetState() = 0;         // +0x08
    virtual void Pause() = 0;               // +0x10
    virtual void Resume() = 0;              // +0x18
    virtual void vfn_20() = 0;
    virtual void PreMix() = 0;              // +0x28
    virtual void PostMix() = 0;             // +0x30
    virtual void Cleanup() = 0;             // +0x38
    virtual void Start() = 0;               // +0x40
    virtual int32_t Process(uint32_t samples, void* outInfo) = 0; // +0x48
    virtual int32_t UpdateState() = 0;      // +0x50
    virtual int32_t Stop(bool immediate) = 0; // +0x58

    uint8_t pad_08[0x08];                   // +0x08
    ChainNodeItem* m_next;                  // +0x10
    uint8_t pad_18[0x08];                   // +0x18
    uint32_t m_id;                          // +0x20
};
static_assert(offsetof(ChainNodeItem, m_next) == 0x10, "ChainNodeItem::m_next");
static_assert(offsetof(ChainNodeItem, m_id) == 0x20, "ChainNodeItem::m_id");

struct ChainProcessOut {
    void* ptr0;                             // +0x00
    uint64_t val8;                          // +0x08
};
static_assert(sizeof(ChainProcessOut) == 0x10, "ChainProcessOut size");

struct SoundChain {
    uint8_t pad_00[0x48];                   // +0x00
    void* m_userData;                       // +0x48
    uint32_t pad_50;                        // +0x50
    int32_t m_state;                        // +0x54
    bool m_paused;                          // +0x58
    uint8_t pad_59[0x0f];                   // +0x59
    ChainNodeItem* m_head;                  // +0x68

    int32_t StopAll(bool immediate);
    int32_t StopById(uint32_t id, bool immediate);
    int32_t StartAll();
    int32_t PostMixAll();
    int32_t PreMixAll();
    int32_t CleanupAll(void** outUserData);
    int32_t UpdateStateAll();
    void PauseAll();
    void ResumeAll();
    int32_t ProcessAll(uint32_t samples, ChainProcessOut* outArr, uint32_t maxOut, uint32_t* outCount);
    int32_t GetUserData(void** outUserData);
};
static_assert(offsetof(SoundChain, m_head) == 0x68, "SoundChain::m_head");

struct ChainRefEntry {
    uint8_t pad_00[0x10];                   // +0x00
    ChainRefEntry* m_next;                  // +0x10
    SoundChain* m_chain;                    // +0x18
};

struct SoundChainGroup {
    uint8_t pad_00[0x50];                   // +0x00
    bool m_paused;                          // +0x50
    uint8_t pad_51[0x0f];                   // +0x51
    ChainRefEntry* m_head;                  // +0x60

    void PauseAll();
    void ResumeAll();
};

// Voice limit / sound instance list structures
struct SoundInstanceBase;
struct VoiceLimitGroup;
struct SoundCategory;

struct LimitListLink {
    SoundInstanceBase* owner;               // +0x00
    void* listOwner;                        // +0x08
    LimitListLink* prev;                    // +0x10
    LimitListLink* next;                    // +0x18

    bool UnlinkFromLimit(VoiceLimitGroup* grp);     // 0x140411540
    bool UnlinkFromCategory(SoundCategory* cat);    // 0x1404118c0
};
static_assert(sizeof(LimitListLink) == 0x20, "LimitListLink size");

struct SoundInstanceBase {
    uint8_t pad_00[0x08];                   // +0x00
    int32_t m_type;                         // +0x08 (1, 2, 3, 4)
    uint8_t pad_0c[0x0c];                   // +0x0c
    int32_t m_playState;                    // +0x18 (2 = playing)
    uint32_t m_flags;                       // +0x1c (0x10000)
    uint8_t pad_20[0x14];                   // +0x20
    int32_t m_priority;                     // +0x34
    uint8_t pad_38[0x10];                   // +0x38
    LimitListLink m_limitLink;              // +0x48
    uint8_t pad_68[0x20];                   // +0x68
    LimitListLink m_catLink;                // +0x88
    uint8_t pad_a8[0x240];                  // +0xa8
    uint32_t m_startTime;                   // +0x2e8
    uint32_t m_stopReason;                  // +0x2ec
};
static_assert(offsetof(SoundInstanceBase, m_limitLink) == 0x48, "m_limitLink");
static_assert(offsetof(SoundInstanceBase, m_catLink) == 0x88, "m_catLink");
static_assert(offsetof(SoundInstanceBase, m_startTime) == 0x2e8, "m_startTime");

struct SoundInstancePrefix {
    uint8_t pad_00[0x48];                   // +0x00
};

struct SoundInstanceFull : public SoundInstancePrefix, public SoundInstanceBase {
};
static_assert(sizeof(SoundInstancePrefix) == 0x48, "prefix size");

struct CompressorBusInfo;
struct SeqOwner {
    int32_t GetStreamInfo(uint32_t* out0, bool* out1, uint32_t* out2) const; // 0x1403d5850 (ktsl2_dsp_effects)
    float CalcPriority(CompressorBusInfo** buses) const;                     // 0x1403d5970 (ktsl2_dsp_effects)
    int32_t StopAll(void* freeListSound, void* freeListEffect, bool immediate); // 0x1403d5a90 (ktsl2_dsp_effects)
};
struct EffectOwner {
    int32_t GetStreamInfo(uint32_t* out0, bool* out1, uint32_t* out2);       // 0x1403c5b50 (ktsl2_dsp_effects)
    float GetPriorityScore() const;                                          // 0x1403c5d00 (ktsl2_dsp_effects)
    int32_t StopAll(void* a1, bool immediate);                               // 0x1403c6150 (ktsl2_dsp_effects)
};
struct SoundOwner {
    int32_t GetInfo(uint32_t* outA, bool* outB, uint32_t* outC) const;       // 0x1403a6830 (ktsl2_dsp_filters)
    float CalcPriority(CompressorBusInfo** buses) const;                     // 0x1403a6870 (ktsl2_dsp_filters)
    int32_t StopAll(void* a1, bool immediate);                               // 0x1403a7140 (ktsl2_dsp_filters)
};

static inline void VoiceType4_GetPriority(SoundInstanceFull* inst, int32_t* outPrio, bool* outFlag, void* unused) {
    reinterpret_cast<const SeqOwner*>(inst)->GetStreamInfo(reinterpret_cast<uint32_t*>(outPrio), outFlag, reinterpret_cast<uint32_t*>(unused));
}
static inline float VoiceType4_GetWeight(SoundInstanceFull* inst, void* ctx) {
    return reinterpret_cast<const SeqOwner*>(inst)->CalcPriority(reinterpret_cast<CompressorBusInfo**>(ctx));
}
static inline void VoiceType4_Stop(SoundInstanceFull* inst, void* arg1, void* arg2, bool immediate) {
    reinterpret_cast<SeqOwner*>(inst)->StopAll(arg1, arg2, immediate);
}
static inline void VoiceType23_GetPriority(SoundInstanceFull* inst, int32_t* outPrio, bool* outFlag, void* unused) {
    reinterpret_cast<EffectOwner*>(inst)->GetStreamInfo(reinterpret_cast<uint32_t*>(outPrio), outFlag, reinterpret_cast<uint32_t*>(unused));
}
static inline float VoiceType23_GetWeight(SoundInstanceFull* inst) {
    return reinterpret_cast<const EffectOwner*>(inst)->GetPriorityScore();
}
static inline void VoiceType23_Stop(SoundInstanceFull* inst, void* arg2, bool immediate) {
    reinterpret_cast<EffectOwner*>(inst)->StopAll(arg2, immediate);
}
static inline void VoiceType1_GetPriority(SoundInstanceFull* inst, int32_t* outPrio, bool* outFlag, void* unused) {
    reinterpret_cast<const SoundOwner*>(inst)->GetInfo(reinterpret_cast<uint32_t*>(outPrio), outFlag, reinterpret_cast<uint32_t*>(unused));
}
static inline float VoiceType1_GetWeight(SoundInstanceFull* inst, void* ctx) {
    return reinterpret_cast<const SoundOwner*>(inst)->CalcPriority(reinterpret_cast<CompressorBusInfo**>(ctx));
}
static inline void VoiceType1_Stop(SoundInstanceFull* inst, void* arg1, bool immediate) {
    reinterpret_cast<SoundOwner*>(inst)->StopAll(arg1, immediate);
}

struct VoiceLimitGroup {
    uint8_t pad_00[0x34];                   // +0x00
    uint32_t m_maxVoices;                   // +0x34
    uint32_t m_count;                       // +0x38
    uint32_t pad_3c;                        // +0x3c
    LimitListLink* m_head;                  // +0x40
    LimitListLink* m_tail;                  // +0x48

    bool AddInstance(SoundInstanceBase* inst);
    void EnforceLimit(void* arg1, void* arg2, void* ctx);
    bool RemoveInstance(SoundInstanceBase* inst);
};

struct IdListNode {
    uint8_t pad_00[0x10];                   // +0x00
    IdListNode* m_next;                     // +0x10
    uint8_t pad_18[0x08];                   // +0x18
    uint32_t m_id;                          // +0x20
};

struct SoundCategory {
    uint8_t pad_00[0x25];                   // +0x00
    bool m_rejectEqual;                     // +0x25
    uint8_t pad_26[0x06];                   // +0x26
    uint32_t m_minInterval;                 // +0x2c
    uint32_t m_count;                       // +0x30
    uint32_t pad_34;                        // +0x34
    LimitListLink* m_head;                  // +0x38
    LimitListLink* m_tail;                  // +0x40

    bool AddInstance(SoundInstanceBase* inst);
    bool RemoveInstance(SoundInstanceBase* inst);
    bool CheckTriggerLimit(SoundInstanceBase* candidate, uint32_t nowTime, void* ctx, SoundInstanceBase** outSteal);
};

struct SoundRegistry {
    uint8_t pad_00[0x38];                   // +0x00
    IdListNode* m_listA;                    // +0x38
    uint8_t pad_40[0x18];                   // +0x40
    IdListNode* m_listB;                    // +0x58

    IdListNode* FindInListA(uint32_t id);
    IdListNode* FindInListB(uint32_t id);
};

struct SoundTreeNode {
    uint8_t pad_00[0x10];                   // +0x00
    SoundTreeNode* m_firstChild;            // +0x10
    SoundTreeNode* m_nextSibling;           // +0x18
};

extern void Engine_ClearCategoryTreeNode(uint8_t* eng, uint8_t* node); // 0x140353d80 (ktsl2_engine_core)

struct SoundTreeWalker {
    void VisitNode(SoundTreeNode* node) {
        Engine_ClearCategoryTreeNode(reinterpret_cast<uint8_t*>(this), reinterpret_cast<uint8_t*>(node));
    }
    void Traverse(SoundTreeNode* node);     // 0x1404119b0
};

// Fade controller (0x140411a00..0x140411ef0)
struct FadeFlags {
    uint32_t startTime : 1;
    uint32_t startRate : 1;
    uint32_t pause : 1;
    uint32_t resume : 1;
    uint32_t cancel : 1;
};

struct FadeInterpolator {
    virtual void vfn_00();
    virtual float Advance(uint32_t samples); // +0x08

    float m_curValue;                       // +0x08 (+0x58 in outer)
    float m_startValue;                     // +0x0c (+0x5c)
    float m_targetValue;                    // +0x10 (+0x60)
    uint32_t m_elapsed;                     // +0x14 (+0x64)
    uint32_t m_duration;                    // +0x18 (+0x68)

    void SetImmediate(float val) {
        m_targetValue = val;
        m_startValue = val;
        m_curValue = val;
        m_elapsed = 0;
        m_duration = 0;
    }
};

struct FadeOutput {
    uint32_t id;                            // +0x00
    float value;                            // +0x04
};

struct FadeParam {
    float target;                           // +0x00
    float timeOrRate;                       // +0x04
};

struct FadeController {
    uint8_t pad_00[0x48];                   // +0x00
    uint32_t m_id;                          // +0x48
    float m_baseScale;                      // +0x4c
    FadeInterpolator m_interp;              // +0x50..+0x6f
    float m_cachedValue;                    // +0x70
    union {
        uint32_t raw;
        FadeFlags bits;
    } m_pendingFlags;                       // +0x74
    uint32_t m_pendingToken;                // +0x78
    FadeParam m_pending;                    // +0x7c
    union {
        uint32_t raw;
        FadeFlags bits;
    } m_activeFlags;                        // +0x84
    uint32_t m_activeToken;                 // +0x88
    FadeParam m_active;                     // +0x8c
    bool m_doneNotified;                    // +0x94
    bool m_paused;                          // +0x95
    uint8_t pad_96[2];                      // +0x96
    float m_outputValue;                    // +0x98

    void ApplyCommand(uint32_t sampleRate);
    void CommitCommand();
    int32_t CancelFade(uint32_t token);
    int32_t PauseFade(uint32_t token);
    int32_t ResumeFade(uint32_t token);
    int32_t StartFadeTime(float target, float timeSec, uint32_t token);
    int32_t StartFadeRate(float target, float ratePerSec, uint32_t token);
    bool Step(FadeOutput* out, uint32_t samples);
};
static_assert(offsetof(FadeController, m_interp) == 0x50, "m_interp");
static_assert(offsetof(FadeController, m_cachedValue) == 0x70, "m_cachedValue");
static_assert(offsetof(FadeController, m_outputValue) == 0x98, "m_outputValue");

struct DuckerConfig {
    uint8_t pad_00[0x0c];                   // +0x00
    float m_maxDuck;                        // +0x0c
};

struct DuckerEnvelope {
    uint8_t pad_00[0x08];                   // +0x00
    DuckerConfig* m_cfg;                    // +0x08
    uint32_t m_triggerMask;                 // +0x10
    uint32_t m_attackSamples;               // +0x14
    uint32_t m_releaseSamples;              // +0x18
    float m_curDuck;                        // +0x1c

    bool Update(uint32_t activeMask, uint32_t samples);
};

// ============================================================================
// Cluster B types (0x140412060..0x1404171e0)
// ============================================================================

struct AudioEngineContext;
struct MixerExtension;

// External helpers called from Cluster B (canonical cross-TU bindings)
struct MultiNode3;
struct AliasNode;
template <typename T>
struct AvlMultiTreeBase {
    T* FindWithAlias(uint32_t k, IntrusiveList<AliasNode>* a); // 0x14032c050 (ktsl2_engine_core)
};
struct ShuffleState5a;
extern uint16_t ShuffleState_Next(ShuffleState5a* st, uint64_t* rng); // 0x140333620 (ktsl2_engine_core)
extern uint32_t Ktsr_ValidatePlatformId(const uint8_t* hdr);          // 0x140333ba0 (ktsl2_engine_core)
extern bool IsVersion256(uint32_t v);                                 // 0x14033d140 (ktsl2_engine_core)
struct SoundEngineGraph {
    void* AllocWithCb0(uint32_t size, uint32_t align, bool fromFront, int32_t* outErr); // 0x14036ec60 (ktsl2_engine_graph)
    int32_t FreeWithCb0(void* ptr);                                                     // 0x14036edc0 (ktsl2_engine_graph)
};
extern int32_t DestroyGlobalMixerPool(MixerPool* pool, void** outBuf); // 0x14037bb30 (ktsl2_bank_playback)
extern void* GetGlobalAudioInfo();                                     // 0x14037c290 (ktsl2_bank_playback)
extern int32_t AudioSync_ReturnZero(void* ctx);                        // 0x14037c2b0 (ktsl2_bank_playback)
struct SpeakerAngleTable {
    int32_t InitPreset(uint32_t preset);                               // 0x1403db260 (ktsl2_dsp_effects)
};

static inline void* Engine_FindBusRouting(void* subObj, uint32_t busId, void* routingInfo) {
    return reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(subObj)->FindWithAlias(busId, reinterpret_cast<IntrusiveList<AliasNode>*>(routingInfo));
}
static inline uint16_t Shuffle_PickNext(void* shuffleState, uint64_t* rngState) {
    return ShuffleState_Next(reinterpret_cast<ShuffleState5a*>(shuffleState), rngState);
}
static inline bool Ktsr_IsPlatformSupported(uint32_t platformId) {
    return IsVersion256(platformId);
}
static inline void* Engine_Alloc(AudioEngineContext* ctx, uint32_t size, uint32_t align, bool fromFront, int32_t* outErr) {
    return reinterpret_cast<SoundEngineGraph*>(ctx)->AllocWithCb0(size, align, fromFront, outErr);
}
static inline void Engine_Free(AudioEngineContext* ctx, void* ptr) {
    reinterpret_cast<SoundEngineGraph*>(ctx)->FreeWithCb0(ptr);
}
static inline int32_t Bank_DestroyVoiceInternal(void* voice, void* arg) {
    return DestroyGlobalMixerPool(reinterpret_cast<MixerPool*>(voice), reinterpret_cast<void**>(arg));
}
static inline const MixerConfig* Bank_GetDefaultMixerConfig() {
    return reinterpret_cast<const MixerConfig*>(GetGlobalAudioInfo());
}
static inline uint32_t Bank_GetStreamInfoBase(void* ctx) {
    return static_cast<uint32_t>(AudioSync_ReturnZero(ctx));
}
static inline void Dsp_SetSpeakerMode(void* dspObj, uint32_t mode) {
    reinterpret_cast<SpeakerAngleTable*>(dspObj)->InitPreset(mode);
}
extern int32_t XAudioEngine_IsDeviceValid(XAudioEngine* eng);                        // 0x140415190

// Minimal COM interface for IMMDeviceEnumerator (only RegisterEndpointNotificationCallback used in Cluster B)
struct Ktsl2MMDeviceEnumerator : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE EnumAudioEndpoints(uint32_t dataFlow, uint32_t stateMask, void** ppDevices) = 0; // +0x18
    virtual HRESULT STDMETHODCALLTYPE GetDefaultAudioEndpoint(uint32_t dataFlow, uint32_t role, void** ppEndpoint) = 0; // +0x20
    virtual HRESULT STDMETHODCALLTYPE GetDevice(const wchar_t* pwstrId, void** ppDevice) = 0; // +0x28
    virtual HRESULT STDMETHODCALLTYPE RegisterEndpointNotificationCallback(void* pClient) = 0; // +0x30
    virtual HRESULT STDMETHODCALLTYPE UnregisterEndpointNotificationCallback(void* pClient) = 0; // +0x38
};

// Embedded IMMNotificationClient in MixerExtension (vtable 0x1405c77a8, methods in ktsl2_engine_core)
struct Ktsl2ExtNotificationClient : public IUnknown {
    LONG m_refCount;       // +0x08 (+0x88 in MixerExtension)
    LONG m_deviceChanged;  // +0x0c (+0x8c in MixerExtension)

    Ktsl2ExtNotificationClient() : m_refCount(1), m_deviceChanged(0) {}
    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject);
    virtual ULONG STDMETHODCALLTYPE AddRef();
    virtual ULONG STDMETHODCALLTYPE Release();
    virtual HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(const wchar_t* pwstrDeviceId, DWORD dwNewState);
    virtual HRESULT STDMETHODCALLTYPE OnDeviceAdded(const wchar_t* pwstrDeviceId);
    virtual HRESULT STDMETHODCALLTYPE OnDeviceRemoved(const wchar_t* pwstrDeviceId);
    virtual HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(uint32_t flow, uint32_t role, const wchar_t* pwstrDefaultDeviceId);
    virtual HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(const wchar_t* pwstrDeviceId, const void* key);
};
static_assert(sizeof(Ktsl2ExtNotificationClient) == 0x10, "Ktsl2ExtNotificationClient size");

// Bus property structs queried via IBusNode vtable +0x30 (GetProperty)
struct BusPropertyHeader {
    uint32_t id;                    // +0x00
    uint32_t size;                  // +0x04
    BusPropertyHeader* next;        // +0x08
};

struct BusActivityProp : public BusPropertyHeader {
    uint32_t reserved10;            // +0x10
    bool active;                    // +0x14
};
static_assert(sizeof(BusActivityProp) == 0x18, "BusActivityProp size");

struct BusCaptureProp : public BusPropertyHeader {
    uint32_t capturedBytes;         // +0x10
    uint32_t capturedSamples;       // +0x14
    void* buffer;                   // +0x18
    uint32_t bufferSize;            // +0x20
    uint32_t pad24;                 // +0x24
};
static_assert(sizeof(BusCaptureProp) == 0x28, "BusCaptureProp size");

struct BusLoudnessProp : public BusPropertyHeader {
    float peak[8];                  // +0x10
    float maxVal;                   // +0x30
    uint32_t pad34;                 // +0x34
};
static_assert(sizeof(BusLoudnessProp) == 0x38, "BusLoudnessProp size");

struct BusMeterProp : public BusPropertyHeader {
    float peak[8];                  // +0x10
    float rms[8];                   // +0x30
};
static_assert(sizeof(BusMeterProp) == 0x50, "BusMeterProp size");

// Helper interface matching the exact 15-slot BusNode vtable for property queries (+0x30)
struct PlatformBusNodeView {
    virtual void vfn_00() = 0;
    virtual uint32_t GetChannelCount() = 0;     // +0x08
    virtual void vfn_10() = 0;
    virtual void vfn_18() = 0;
    virtual int32_t SetProperty(BusPropertyHeader* prop) = 0; // +0x20
    virtual void vfn_28() = 0;
    virtual int32_t GetProperty(BusPropertyHeader* prop) = 0; // +0x30
};

// Meter callback interface (passed to BusMonitor::Dispatch / Flush)
struct MeterCallback {
    virtual void vfn_00() = 0;
    virtual void OnLevel(uint32_t busId, uint32_t chCount, uint32_t samples, const float* peak, const float* rms) = 0; // +0x08
    virtual void OnLoudness(uint32_t busId, uint32_t chCount, uint32_t samples, const float* peak, float maxVal) = 0;  // +0x10
    virtual void vfn_18() = 0;
    virtual void vfn_20() = 0;
    virtual void OnCapture(uint32_t busId, uint32_t flags, uint32_t bytes, uint32_t samples, const void* buf) = 0;     // +0x28
};

struct MeterBusDesc {
    uint32_t busIdx;                // +0x00
    uint32_t busId;                 // +0x04
    uint32_t channelCount;          // +0x08
};
static_assert(sizeof(MeterBusDesc) == 0x0c, "MeterBusDesc size");

struct LevelMeterData {
    uint32_t samples;               // +0x00
    float peak[8];                  // +0x04

    void Reset() {
        samples = 0;
        for (int i = 0; i < 8; ++i) {
            peak[i] = 0.0f;
        }
    }
};
static_assert(sizeof(LevelMeterData) == 0x24, "LevelMeterData size");

struct RmsMeterData {
    uint32_t samples;               // +0x00
    float peak[8];                  // +0x04
    float rms[8];                   // +0x24

    void Reset() {
        samples = 0;
        for (int i = 0; i < 8; ++i) {
            rms[i] = 0.0f;
            peak[i] = 0.0f;
        }
    }
};
static_assert(sizeof(RmsMeterData) == 0x44, "RmsMeterData size");

struct LoudnessMeterData {
    uint32_t samples;               // +0x00
    float peak[8];                  // +0x04
    float maxVal;                   // +0x24

    void Reset() {
        samples = 0;
        for (int i = 0; i < 8; ++i) {
            peak[i] = 0.0f;
        }
        maxVal = 1.0f;
    }
};
static_assert(sizeof(LoudnessMeterData) == 0x28, "LoudnessMeterData size");

// Placement-delete helper base for classes that emit 46B `and edx, 5; cmp dl, 5; call delete` SDD

template <typename DataT>
class BusMonitorBase {
public:
    MeterBusDesc m_desc;            // +0x08
    DataT m_buf[2];                 // +0x14
    DataT* m_writePtr;              // +0x60 / +0xa0 / +0x68
    DataT* volatile m_readyPtr;     // +0x68 / +0xa8 / +0x70
    DataT* volatile m_freePtr;      // +0x70 / +0xb0 / +0x78

    explicit BusMonitorBase(const MeterBusDesc* desc);
    virtual ~BusMonitorBase() {}
    virtual bool Poll(AudioMixer* mixer, uint32_t samples) = 0;
    virtual void Dispatch(const DataT* data, MeterCallback* cb) = 0;
};
static_assert(sizeof(BusMonitorBase<LevelMeterData>) == 0x78, "BusMonitorBase<Level> size");
static_assert(sizeof(BusMonitorBase<RmsMeterData>) == 0xb8, "BusMonitorBase<Rms> size");
static_assert(sizeof(BusMonitorBase<LoudnessMeterData>) == 0x80, "BusMonitorBase<Loudness> size");

class LoudnessMonitor : public BusMonitorBase<LoudnessMeterData> {
public:
    explicit LoudnessMonitor(const MeterBusDesc* desc);
    virtual ~LoudnessMonitor() {}

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual bool Poll(AudioMixer* mixer, uint32_t samples);
    virtual void Dispatch(const LoudnessMeterData* data, MeterCallback* cb);
};
static_assert(sizeof(LoudnessMonitor) == 0x80, "LoudnessMonitor size");

class LevelMonitor : public BusMonitorBase<LevelMeterData> {
public:
    AudioEngineContext* m_ctx;      // +0x78
    volatile LONG m_freeCount;      // +0x80
    volatile int32_t m_readIdx;     // +0x84
    volatile int32_t m_writeIdx;    // +0x88
    uint32_t m_dropCount;           // +0x8c
    uint32_t m_slotBufSize;         // +0x90
    uint32_t pad_94;                // +0x94
    void* m_slotPtr[8];             // +0x98
    uint32_t m_slotBytes[8];        // +0xd8
    uint32_t m_slotSamples[8];      // +0xf8
    uint32_t m_slotDrop[8];         // +0x118

    LevelMonitor(const MeterBusDesc* desc, void* captureBuf, uint32_t slotSize, AudioEngineContext* ctx);
    virtual ~LevelMonitor() {}

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual bool Poll(AudioMixer* mixer, uint32_t samples);
    virtual void Dispatch(const LevelMeterData* data, MeterCallback* cb);
    void FlushCapture(MeterCallback* cb);
    void DrainBusCapture(AudioMixer* mixer);
};
static_assert(sizeof(LevelMonitor) == 0x138, "LevelMonitor size");

class RmsMonitor : public BusMonitorBase<RmsMeterData> {
public:
    AudioEngineContext* m_ctx;      // +0xb8
    volatile LONG m_freeCount;      // +0xc0
    volatile int32_t m_readIdx;     // +0xc4
    volatile int32_t m_writeIdx;    // +0xc8
    uint32_t m_dropCount;           // +0xcc
    uint32_t m_slotBufSize;         // +0xd0
    uint32_t pad_d4;                // +0xd4
    void* m_slotPtr[8];             // +0xd8
    uint32_t m_slotBytes[8];        // +0x118
    uint32_t m_slotSamples[8];      // +0x138
    uint32_t m_slotDrop[8];         // +0x158

    RmsMonitor(const MeterBusDesc* desc, void* captureBuf, uint32_t slotSize, AudioEngineContext* ctx);
    virtual ~RmsMonitor() {}

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual bool Poll(AudioMixer* mixer, uint32_t samples);
    virtual void Dispatch(const RmsMeterData* data, MeterCallback* cb);
    void FlushCapture(MeterCallback* cb);
    void DrainBusCapture(AudioMixer* mixer);
};
static_assert(sizeof(RmsMonitor) == 0x178, "RmsMonitor size");

// Bus effect controller hierarchy (0x1405cd7d8 .. 0x1405ce060)
struct BusEffectSpecHeader {
    uint8_t pad_00[0x10];           // +0x00
    uint32_t effectHash;            // +0x10
};

struct BusEffectOwnerData {
    uint8_t pad_00[0x38];           // +0x00
    BusEffectSpecHeader* spec;      // +0x38
    uint8_t pad_40[0x18];           // +0x40
    uint8_t busIndices[16];         // +0x58
};

struct BusEffectOwner {
    uint8_t pad_00[0x48];           // +0x00
    BusEffectOwnerData* data;       // +0x48
};

class EffectListNode {
public:
    EffectListNode* m_prev;         // +0x08
    EffectListNode* m_next;         // +0x10

    EffectListNode() : m_prev(NULL), m_next(NULL) {}
    virtual ~EffectListNode() {}
};
static_assert(sizeof(EffectListNode) == 0x18, "EffectListNode size");

class BusEffectControllerBase : public EffectListNode {
public:
    BusEffectOwner* m_owner;        // +0x18
    uint32_t m_busSlot;             // +0x20
    int32_t m_state;                // +0x24
    uint8_t m_activeFlags;          // +0x28
    uint8_t m_pendingFlags;         // +0x29
    uint8_t m_committedFlags;       // +0x2a
    uint8_t m_field2b;              // +0x2b
    uint8_t pad_2c[4];              // +0x2c

    BusEffectControllerBase(BusEffectOwner* owner, uint32_t busSlot)
        : m_owner(owner), m_busSlot(busSlot), m_state(0), m_activeFlags(0), m_pendingFlags(0), m_committedFlags(0), m_field2b(0) {}
    virtual ~BusEffectControllerBase() {}

    virtual int32_t GetState();                                 // +0x08 (0x140414430)
    virtual void Pause();                                       // +0x10 (0x140415c20)
    virtual void Resume();                                      // +0x18 (0x140415f50)
    virtual bool IsPaused();                                    // +0x20 (0x140414f40)
    virtual int32_t PreMix();                                   // +0x28 (0x140412f00)
    virtual int32_t PostMix();                                  // +0x30 (0x140412dc0)
    virtual int32_t Cleanup() = 0;                              // +0x38
    virtual int32_t Start() = 0;                                // +0x40
    virtual int32_t Process(uint32_t samples, ChainProcessOut* out) = 0; // +0x48
    virtual int32_t UpdateState() = 0;                          // +0x50
    virtual int32_t Stop(bool immediate) = 0;                   // +0x58
    virtual bool IsFadeDone() = 0;                              // +0x60
};
static_assert(sizeof(BusEffectControllerBase) == 0x30, "BusEffectControllerBase size");

template <typename ParamT>
class BusEffectControllerT : public BusEffectControllerBase {
public:
    volatile bool m_inFlight;       // +0x30
    volatile bool m_initialized;    // +0x31
    volatile bool m_error;          // +0x32
    bool m_stopping;                // +0x33
    uint32_t m_elapsedSamples;      // +0x34
    uint32_t m_totalSamples;        // +0x38
    ParamT m_startParam;            // +0x3c
    ParamT m_curParam;              // +0x3c + sizeof(ParamT)

    BusEffectControllerT(BusEffectOwner* owner, uint32_t busSlot, uint32_t totalSamples)
        : BusEffectControllerBase(owner, busSlot)
        , m_inFlight(false), m_initialized(false), m_error(false), m_stopping(false)
        , m_elapsedSamples(0), m_totalSamples(totalSamples) {}
    virtual ~BusEffectControllerT() {}

    virtual int32_t Cleanup();
    virtual int32_t Start();
    virtual int32_t Process(uint32_t samples, ChainProcessOut* out);
    virtual int32_t UpdateState();
    virtual int32_t Stop(bool immediate);
    virtual bool IsFadeDone();
    virtual bool NeedsInit();
    virtual void ComputeParam() = 0;                            // +0x70
    virtual int32_t ReadBusParam(IBusNode* bus, ParamT* out) = 0;   // +0x78
    virtual int32_t WriteBusParam(IBusNode* bus, const ParamT* in) = 0; // +0x80

    static void InitCallback(void* self, AudioMixer* mixer);
    static void ApplyCallback(void* self, AudioMixer* mixer);
};

struct EffectParam20A { uint32_t data[8]; };
struct EffectParam20B { uint32_t data[8]; };
struct EffectParam08  { uint32_t data[2]; };
struct EffectParam40A { uint32_t data[16]; };
struct EffectParam2C  { uint32_t data[11]; };
struct EffectParam40B { uint32_t data[16]; };

class EffectCtrl0 : public BusEffectControllerT<EffectParam20A> {
public:
    EffectCtrl0(BusEffectOwner* owner, uint32_t busSlot, uint32_t totalSamples)
        : BusEffectControllerT<EffectParam20A>(owner, busSlot, totalSamples) {}
    virtual ~EffectCtrl0() {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    virtual void ComputeParam() { reinterpret_cast<DspParamLerp8005*>(this)->DspParamLerp8005::Interpolate(); }
    virtual int32_t ReadBusParam(IBusNode* bus, EffectParam20A* out) {
        return reinterpret_cast<DspParamLerp8005*>(this)->DspParamLerp8005::GetFromEffect(reinterpret_cast<IDspEffect*>(bus), out);
    }
    virtual int32_t WriteBusParam(IBusNode* bus, const EffectParam20A* in) {
        return reinterpret_cast<DspParamLerp8005*>(this)->DspParamLerp8005::SetToEffect(reinterpret_cast<IDspEffect*>(bus), in);
    }
};
static_assert(sizeof(EffectCtrl0) == 0x80, "EffectCtrl0 size");

class EffectCtrl1 : public BusEffectControllerT<EffectParam20B> {
public:
    EffectCtrl1(BusEffectOwner* owner, uint32_t busSlot, uint32_t totalSamples)
        : BusEffectControllerT<EffectParam20B>(owner, busSlot, totalSamples) {}
    virtual ~EffectCtrl1() {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    virtual void ComputeParam() { reinterpret_cast<DspParamLerp8002*>(this)->DspParamLerp8002::Interpolate(); }
    virtual int32_t ReadBusParam(IBusNode* bus, EffectParam20B* out) {
        return reinterpret_cast<DspParamLerp8002*>(this)->DspParamLerp8002::GetFromEffect(reinterpret_cast<IDspEffect*>(bus), out);
    }
    virtual int32_t WriteBusParam(IBusNode* bus, const EffectParam20B* in) {
        return reinterpret_cast<DspParamLerp8002*>(this)->DspParamLerp8002::SetToEffect(reinterpret_cast<IDspEffect*>(bus), in);
    }
};
static_assert(sizeof(EffectCtrl1) == 0x80, "EffectCtrl1 size");

class EffectCtrl2 : public BusEffectControllerT<EffectParam08> {
public:
    EffectCtrl2(BusEffectOwner* owner, uint32_t busSlot, uint32_t totalSamples)
        : BusEffectControllerT<EffectParam08>(owner, busSlot, totalSamples) {}
    virtual ~EffectCtrl2() {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    virtual void ComputeParam() { reinterpret_cast<DspParamLerp8003*>(this)->DspParamLerp8003::Interpolate(); }
    virtual int32_t ReadBusParam(IBusNode* bus, EffectParam08* out) {
        return reinterpret_cast<DspParamLerp8003*>(this)->DspParamLerp8003::GetFromEffect(reinterpret_cast<IDspEffect*>(bus), out);
    }
    virtual int32_t WriteBusParam(IBusNode* bus, const EffectParam08* in) {
        return reinterpret_cast<DspParamLerp8003*>(this)->DspParamLerp8003::SetToEffect(reinterpret_cast<IDspEffect*>(bus), in);
    }
};
static_assert(sizeof(EffectCtrl2) == 0x50, "EffectCtrl2 size");

class EffectCtrl3 : public BusEffectControllerT<EffectParam40A> {
public:
    EffectCtrl3(BusEffectOwner* owner, uint32_t busSlot, uint32_t totalSamples)
        : BusEffectControllerT<EffectParam40A>(owner, busSlot, totalSamples) {}
    virtual ~EffectCtrl3() {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    virtual void ComputeParam() { reinterpret_cast<DspParamLerp4001*>(this)->DspParamLerp4001::Interpolate(); }
    virtual int32_t ReadBusParam(IBusNode* bus, EffectParam40A* out) {
        return reinterpret_cast<DspParamLerp4001*>(this)->DspParamLerp4001::GetFromEffect(reinterpret_cast<IDspEffect*>(bus), out);
    }
    virtual int32_t WriteBusParam(IBusNode* bus, const EffectParam40A* in) {
        return reinterpret_cast<DspParamLerp4001*>(this)->DspParamLerp4001::SetToEffect(reinterpret_cast<IDspEffect*>(bus), in);
    }
};
static_assert(sizeof(EffectCtrl3) == 0xc0, "EffectCtrl3 size");

class EffectCtrl4 : public BusEffectControllerT<EffectParam2C> {
public:
    EffectCtrl4(BusEffectOwner* owner, uint32_t busSlot, uint32_t totalSamples)
        : BusEffectControllerT<EffectParam2C>(owner, busSlot, totalSamples) {}
    virtual ~EffectCtrl4() {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    virtual void ComputeParam() { reinterpret_cast<DspParamLerp8001*>(this)->DspParamLerp8001::Interpolate(); }
    virtual int32_t ReadBusParam(IBusNode* bus, EffectParam2C* out) {
        return reinterpret_cast<DspParamLerp8001*>(this)->DspParamLerp8001::GetFromEffect(reinterpret_cast<IDspEffect*>(bus), out);
    }
    virtual int32_t WriteBusParam(IBusNode* bus, const EffectParam2C* in) {
        return reinterpret_cast<DspParamLerp8001*>(this)->DspParamLerp8001::SetToEffect(reinterpret_cast<IDspEffect*>(bus), in);
    }
};
static_assert(sizeof(EffectCtrl4) == 0x98, "EffectCtrl4 size");

class EffectCtrl5 : public BusEffectControllerT<EffectParam40B> {
public:
    EffectCtrl5(BusEffectOwner* owner, uint32_t busSlot, uint32_t totalSamples)
        : BusEffectControllerT<EffectParam40B>(owner, busSlot, totalSamples) {}
    virtual ~EffectCtrl5() {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    virtual bool NeedsInit();                                   // 0x1404152b0
    virtual void ComputeParam() { reinterpret_cast<DspParamLerp8000*>(this)->DspParamLerp8000::Interpolate(); }
    virtual int32_t ReadBusParam(IBusNode* bus, EffectParam40B* out) {
        return reinterpret_cast<DspParamLerp8000*>(this)->DspParamLerp8000::GetFromEffect(reinterpret_cast<IDspEffect*>(bus), out);
    }
    virtual int32_t WriteBusParam(IBusNode* bus, const EffectParam40B* in) {
        return reinterpret_cast<DspParamLerp8000*>(this)->DspParamLerp8000::SetToEffect(reinterpret_cast<IDspEffect*>(bus), in);
    }
};
static_assert(sizeof(EffectCtrl5) == 0xc0, "EffectCtrl5 size");

// MixerExtension (size 0x98)
struct MixerCallbackSlot {
    void (*func)(AudioEngineContext*, uint32_t, void*, void*, void*, void*); // +0x00
    void* userData;                                                           // +0x08

    MixerCallbackSlot() : func(NULL), userData(NULL) {}
    void Clear(); // 0x1404126d0
};
static_assert(sizeof(MixerCallbackSlot) == 0x10, "MixerCallbackSlot size");

struct MixerExtension {
    uint32_t m_field00;                     // +0x00
    uint32_t pad_04;                        // +0x04
    void* m_allocBuf;                       // +0x08
    Ktsl2Event m_syncEvent;                 // +0x10
    uint32_t m_rmsCount;                    // +0x18
    uint32_t pad_1c;                        // +0x1c
    RmsMonitor* m_rmsMonitors;              // +0x20
    uint32_t m_loudnessCount;               // +0x28
    uint32_t pad_2c;                        // +0x2c
    LoudnessMonitor* m_loudnessMonitors;    // +0x30
    uint32_t m_levelCount;                  // +0x38
    uint32_t pad_3c;                        // +0x3c
    LevelMonitor* m_levelMonitors;          // +0x40
    MixerCallbackSlot m_cbSlots[2];         // +0x48..+0x67
    MixerCallbackSlot* volatile m_activeCb; // +0x68
    MixerCallbackSlot* volatile m_freeCb;   // +0x70
    Ktsl2MMDeviceEnumerator* m_enumerator;  // +0x78
    Ktsl2ExtNotificationClient m_notify;    // +0x80..+0x8f
    bool m_flag90;                          // +0x90
    bool m_deviceLost;                      // +0x91
    uint8_t pad_92[6];                      // +0x92

    MixerExtension();                       // 0x140412230
    int32_t Term(AudioEngineContext* ctx);  // 0x140413bd0
    int32_t Init(AudioEngineContext* ctx, const void* ktsrData, uint32_t ktsrSize); // 0x140414750
    bool IsDeviceChanged(AudioEngineContext* ctx); // 0x140415070
    bool IsEngineReady(AudioEngineContext* ctx);   // 0x140415210
    int32_t ResetSync(AudioEngineContext* ctx);    // 0x1404156d0
    int32_t WaitSync(AudioEngineContext* ctx);     // 0x140415700
    int32_t PreMix(AudioMixer* mixer, uint32_t step); // 0x140415740
    int32_t SetMute(AudioEngineContext* ctx);      // 0x140415960
    int32_t PostMix(MeterCallback* cb);            // 0x140415a50
};
static_assert(sizeof(MixerExtension) == 0x98, "MixerExtension size");
static_assert(offsetof(MixerExtension, m_notify) == 0x80, "MixerExtension::m_notify");

struct EngineListenerNode {
    virtual void vfn_00() = 0;
    virtual void OnPreMix() = 0;            // +0x08
    virtual void OnPostMix() = 0;           // +0x10

    EngineListenerNode* m_next;             // +0x08
};

struct BusTableEntry {
    uint32_t id;                            // +0x00
    uint32_t pad[3];                        // +0x04..+0x0f
};
static_assert(sizeof(BusTableEntry) == 0x10, "BusTableEntry size");

struct BusRoutingInfo {
    uint8_t pad_00[0x38];                   // +0x00
    struct {
        uint8_t pad_00[0x0c];
        uint32_t sendCount;                 // +0x0c
    }* desc;                                // +0x38
    uint8_t pad_40[0x20];                   // +0x40
    const int8_t* busIndices;               // +0x60
    const uint8_t* busChannels;             // +0x68
};

struct KtsrHeader {
    char magic[4];                          // +0x00 ("KTSR")
    uint32_t typeId;                        // +0x04 (0x9ee638c6)
    uint16_t version;                       // +0x08 (1)
    uint8_t pad_0a[0x12];                   // +0x0a
    uint32_t fileSize;                      // +0x1c
    uint8_t pad_20[0x20];                   // +0x20
};
static_assert(sizeof(KtsrHeader) == 0x40, "KtsrHeader size");

struct KtsrChunkHeader {
    uint32_t tag;                           // +0x00
    uint32_t size;                          // +0x04
};

struct KtsrMixerChunk {
    uint32_t tag;                           // +0x00 (0xe0736214)
    uint32_t size;                          // +0x04
    uint32_t channelCount;                  // +0x08
    uint32_t busCount;                      // +0x0c
    uint32_t busTableOffset;                // +0x10
    uint32_t field14;                       // +0x14
    uint32_t field18;                       // +0x18
    uint32_t field1c;                       // +0x1c
    uint8_t pad_20[0x18];                   // +0x20
    uint32_t field38;                       // +0x38
};

struct KtsrBusEntry {
    uint32_t id;                            // +0x00
    BusConfig cfg;                          // +0x04..+0x43
};

struct KtsrStreamChunk {
    uint32_t tag;                           // +0x00 (0x1326cfa5)
    uint32_t size;                          // +0x04
    uint32_t field08;                       // +0x08
};

struct StreamConfigOutA {
    uint32_t f00;
    uint32_t f04;
    uint32_t f08;
    uint32_t f0c;
    uint32_t f10;
    uint32_t f14;
    uint32_t f18;
    uint32_t f1c;
    uint32_t f20;
    uint32_t f24;
};
static_assert(sizeof(StreamConfigOutA) == 0x28, "StreamConfigOutA size");

struct StreamConfigIn {
    uint8_t pad_00[0x48];                   // +0x00
    uint32_t f48;                           // +0x48
    uint32_t f4c;                           // +0x4c
    uint32_t f50;                           // +0x50
};

struct AudioEngineContext {
    uint8_t pad_00[0x20];                   // +0x00
    CriticalSectionLock m_lock;             // +0x20..+0x4f
    uint8_t pad_50[0x128];                  // +0x50..+0x177
    MixerExtension* m_ext;                  // +0x178
    MeterCallback* m_meterCb;               // +0x180
    uint8_t pad_188[0x08];                  // +0x188
    AudioMixer* m_mixer;                    // +0x190
    uint8_t pad_198[0x68];                  // +0x198..+0x1ff
    uint32_t m_flags;                       // +0x200
    uint32_t m_captureFrames;               // +0x204
    uint32_t m_sampleRate;                  // +0x208
    uint8_t pad_20c[0x19];                  // +0x20c..+0x224
    bool m_captureOverflow;                 // +0x225
    uint8_t pad_226[0x12a];                 // +0x226..+0x34f
    volatile bool m_muted;                  // +0x350
    uint8_t pad_351[0x63];                  // +0x351..+0x3b3
    uint8_t m_dspObj[0x1c];                 // +0x3b4..+0x3cf
    BusTableEntry* m_busTable;              // +0x3d0
    uint32_t m_busCount;                    // +0x3d8
    uint8_t pad_3dc[0x14c];                 // +0x3dc..+0x527
    uint8_t m_routingMgr[0xb0];             // +0x528..+0x5d7
    uint8_t m_routingInfo[0x520];           // +0x5d8..+0xaf7
    CriticalSectionLock m_listenerLock;     // +0xaf8..+0xb27
    EngineListenerNode* m_listeners;        // +0xb28

    int32_t QueryBusActivityMask(uint32_t queryMask, uint32_t* outMask);
    int32_t CreateBusEffectController(BusEffectOwner* owner, uint32_t busSlot, float fadeSec, void* buf, BusEffectControllerBase** outCtrl);
    int32_t ParseKtsrConfigA(const void* data, uint32_t size, StreamConfigOutA* out);
    int32_t CreateVoiceOnBus(void** outVoice, const void* wfx, uint32_t flags, float maxFreqRatio, void* callback, uint32_t busId);
    int32_t GetStreamBufferInfo(void* a2, void* a3, const StreamConfigIn* inCfg, void* a5, uint32_t* outInfo, uint32_t* outMemSize);
    int32_t ParseKtsrConfigB(const void* data, uint32_t size, const StreamConfigIn* inCfg, StreamConfigOutA* out);
    int32_t ParseKtsrMixerConfig(const void* data, uint32_t size, MixerConfig* outCfg);
    int32_t DestroyVoiceBridge(void* voice, void* arg);
    IUnknown* GetXAudio2Locked();
    IUnknown* GetXAudio2UnlockedA();
    IUnknown* GetXAudio2UnlockedB();
    uint32_t GetChannelMask();
    int32_t GetDeviceStatusLocked();
    int32_t GetDeviceStatusUnlockedA();
    int32_t GetDeviceStatusUnlockedB();
    bool CheckDeviceResetLocked();
    void NotifyListenersPost();
    void NotifyListenersPre();
    int32_t GetBusEffectMemorySize(const BusEffectOwnerData* data, uint32_t idx); // idx unused; original callers pass the loop index
    bool RegisterListener(EngineListenerNode* node);
    int32_t SetMixerCallback(void (*func)(AudioEngineContext*, uint32_t, void*, void*, void*, void*), void* userData);
    bool UnregisterListener(EngineListenerNode* node);
};
static_assert(offsetof(AudioEngineContext, m_ext) == 0x178, "m_ext");
static_assert(offsetof(AudioEngineContext, m_mixer) == 0x190, "m_mixer");
static_assert(offsetof(AudioEngineContext, m_flags) == 0x200, "m_flags");
static_assert(offsetof(AudioEngineContext, m_busCount) == 0x3d8, "m_busCount");
static_assert(offsetof(AudioEngineContext, m_listenerLock) == 0xaf8, "m_listenerLock");
static_assert(offsetof(AudioEngineContext, m_listeners) == 0xb28, "m_listeners");

struct RandomParamEvaluator {
    uint32_t m_mode;                        // +0x00
    uint32_t m_count;                       // +0x04
    union {
        float val;
        uint32_t offset;
    } m_base;                               // +0x08
    union {
        float val;
        uint32_t offset;
    } m_range;                              // +0x0c
    union {
        uint32_t val;
        uint32_t offset;
    } m_steps;                              // +0x10
    int32_t m_lastIndex;                    // +0x14
    uint32_t m_shuffleSeed;                 // +0x18

    float Evaluate(uint64_t* rngState);     // 0x1404171e0
};

// ============================================================================
// Cluster C types & API (0x140417870..0x14041ad80)
// ============================================================================

extern const uint8_t* Ktsr_FindLayerByKey(const uint8_t* entry, uint32_t key); // 0x140336e20 (ktsl2_engine_core)
static inline const uint8_t* Ktsr_FindSubLayer(const uint8_t* entry, uint32_t subId) {
    return Ktsr_FindLayerByKey(entry, subId);
}

struct KtsrSoundResHeader {
    uint32_t tag;               // +0x00
    uint32_t size;              // +0x04
    uint32_t id;                // +0x08
    uint32_t flags;             // +0x0c
    uint32_t count;             // +0x10
    uint32_t entryTableOff;     // +0x14
};

struct KtsrEffectFileHeader {
    uint32_t magic;             // +0x00 ('KTSR')
    uint32_t typeId;            // +0x04
    uint32_t versionFlags;      // +0x08 (0x01000001)
    uint32_t id;                // +0x0c
    uint64_t reserved10;        // +0x10
    uint32_t fileSize;          // +0x18
    uint32_t dataSize;          // +0x1c
    uint16_t pad20;             // +0x20
    uint8_t pad22[15];          // +0x22..+0x30
    uint8_t pad31[15];          // +0x31..+0x3f
};
static_assert(sizeof(KtsrEffectFileHeader) == 0x40, "KtsrEffectFileHeader size");

struct KtsrEffectChunkHeader {
    uint32_t tag;               // +0x00 (0x6d8c8f46 or 0xbfc43b5d)
    uint32_t chunkSize;         // +0x04
    uint32_t entryId;           // +0x08
    uint32_t firstBusId;        // +0x0c
    uint32_t effectHash;        // +0x10
    uint32_t payloadOffset;     // +0x14
    uint32_t payloadSize;       // +0x18
    uint32_t reserved1c;        // +0x1c
    uint32_t extraBusCount;     // +0x20
    uint32_t extraBusOffset;    // +0x24 (0x28)
};
static_assert(sizeof(KtsrEffectChunkHeader) == 0x28, "KtsrEffectChunkHeader size");

struct DelayPresetParams {
    float p0;                   // +0x00 (0..1)
    float p1;                   // +0x04 (0..1)
    float p2;                   // +0x08 (0..10)
    float p3;                   // +0x0c (0..10)
    float p4;                   // +0x10 (0..10)
    float p5;                   // +0x14 (0..2)
};

struct DelayPresetInput {
    uint32_t fileId;            // +0x00
    uint32_t entryId;           // +0x04
    DelayPresetParams params;   // +0x08..+0x1f
    uint32_t busCount;          // +0x20
    uint32_t busIds[16];        // +0x24
};

struct DelayModePresetParams {
    uint32_t mode;              // +0x00 (0..2)
    float p1;                   // +0x04 (0..1)
    float p2;                   // +0x08 (0..1)
    float p3;                   // +0x0c (0..10)
    float p4;                   // +0x10 (0..10)
    float p5;                   // +0x14 (0..10)
    float p6;                   // +0x18 (0..2)
};

struct DelayModePresetInput {
    uint32_t fileId;            // +0x00
    uint32_t entryId;           // +0x04
    DelayModePresetParams params; // +0x08..+0x23
    uint32_t busCount;          // +0x24
    uint32_t busIds[16];        // +0x28
};

struct SimpleEffectInput {
    uint32_t fileId;            // +0x00
    uint32_t entryId;           // +0x04
    float p0;                   // +0x08 (0..1)
    float p1;                   // +0x0c (0..10)
    uint32_t busCount;          // +0x10
    uint32_t busIds[16];        // +0x14
};

struct EqBandSpec {
    uint32_t type;              // +0x00 (0..13)
    float freq;                 // +0x04 (1..23990)
    float q;                    // +0x08 (0.05..20)
    float gain;                 // +0x0c (1e-5..16)
};

struct EqPresetInput {
    uint32_t fileId;            // +0x00
    uint32_t entryId;           // +0x04
    EqBandSpec bands[4];        // +0x08..+0x47
    uint32_t busCount;          // +0x48
    uint32_t busIds[16];        // +0x4c
};

struct ReverbPresetParams {
    int32_t p0;                 // +0x00 (-10000..0)
    int32_t p1;                 // +0x04 (-10000..0)
    float p2;                   // +0x08 (0.1..20)
    float p3;                   // +0x0c (0.1..2)
    int32_t p4;                 // +0x10 (-10000..1000)
    float p5;                   // +0x14 (0..0.3)
    int32_t p6;                 // +0x18 (-10000..2000)
    float p7;                   // +0x1c (0..0.1)
    float p8;                   // +0x20 (0..100)
    float p9;                   // +0x24 (0..100)
    float p10;                  // +0x28 (20..20000)
};

struct ReverbPresetInput {
    uint32_t fileId;            // +0x00
    uint32_t entryId;           // +0x04
    ReverbPresetParams params;  // +0x08..+0x33
    uint8_t altVariant;         // +0x34
    uint8_t pad35[3];           // +0x35
    uint32_t busCount;          // +0x38
    uint32_t busIds[16];        // +0x3c
};

struct FilteredDelayPresetParams {
    float p0;                   // +0x00 (0..1)
    float p1;                   // +0x04 (0..1)
    float p2;                   // +0x08 (0..10)
    float p3;                   // +0x0c (0..10)
    float p4;                   // +0x10 (0..10)
    float p5;                   // +0x14 (0..2)
    float lpfFreq;              // +0x18 (<=0 or 1..23990)
    float hpfFreq;              // +0x1c (<=0 or 1..23990)
};

struct FilteredDelayPresetInput {
    uint32_t fileId;            // +0x00
    uint32_t entryId;           // +0x04
    FilteredDelayPresetParams params; // +0x08..+0x27
    uint32_t busCount;          // +0x28
    uint32_t busIds[16];        // +0x2c
};

struct MatrixSendSpec {
    uint32_t flags;             // +0x00
    float gain;                 // +0x04
};

struct MatrixPresetInput {
    uint32_t fileId;            // +0x00
    uint32_t entryId;           // +0x04
    MatrixSendSpec sends[8];    // +0x08..+0x47
    uint32_t busCount;          // +0x48
    uint32_t busIds[16];        // +0x4c
};

struct DefaultSoundParams {
    uint32_t fileId;            // +0x00
    uint32_t soundId;           // +0x04
    uint32_t f08;               // +0x08
    uint32_t f0c;               // +0x0c
    uint32_t f10;               // +0x10
    uint32_t f14;               // +0x14
    uint32_t f18;               // +0x18
    uint32_t f1c;               // +0x1c
    uint32_t f20;               // +0x20
    uint32_t f24;               // +0x24
    uint32_t f28;               // +0x28
    uint32_t f2c;               // +0x2c
    uint32_t f30;               // +0x30
    uint32_t f34;               // +0x34
    uint32_t f38;               // +0x38
};

struct KtsrEntryInfo {
    uint32_t id;                // +0x00
    uint32_t type;              // +0x04
    uint32_t isLoop;            // +0x08
    uint32_t f0c;               // +0x0c
    uint32_t f10;               // +0x10
    uint32_t variantCount;      // +0x14
};
static_assert(sizeof(KtsrEntryInfo) == 0x18, "KtsrEntryInfo size");

int32_t ParseSoundResourceParams(const KtsrSoundResHeader* res, uint32_t out[5]);
uint32_t GetKtsrEntryType(const uint8_t* entry);
int32_t BuildDelayKtsr(const DelayPresetInput* in, void* outBuf, uint32_t outSize);
int32_t BuildDelayModeKtsr(const DelayModePresetInput* in, void* outBuf, uint32_t outSize);
int32_t BuildSimpleEffectKtsr(const SimpleEffectInput* in, void* outBuf, uint32_t outSize);
int32_t BuildEqKtsr(const EqPresetInput* in, void* outBuf, uint32_t outSize);
int32_t BuildReverbKtsr(const ReverbPresetInput* in, void* outBuf, uint32_t outSize);
int32_t BuildFilteredDelayKtsr(const FilteredDelayPresetInput* in, void* outBuf, uint32_t outSize);
int32_t BuildMatrixKtsr(const MatrixPresetInput* in, void* outBuf, uint32_t outSize);
int32_t BuildDefaultSoundKtsr(const DefaultSoundParams* params, void* dst, uint32_t dstSize);
float DbToLinearClamped(float db, float minDb);
int32_t Ktsr_EnumEntriesSimple(const void* data, uint32_t size, KtsrEntryInfo* outInfo, const void** cursor);
int32_t Ktsr_EnumEntries(const void* data, uint32_t size, KtsrEntryInfo* outInfo, char* nameBuf, uint32_t* nameLen, const void** cursor);
int32_t Ktsr_EnumEntriesRawName(const void* data, uint32_t size, KtsrEntryInfo* outInfo, const char** outName, const void** cursor);
int32_t Ktsr_GetCategoryIds(const void* data, uint32_t size, uint32_t* outIds, uint32_t maxCount);
uint32_t Ktsr_GetSoundVariantCount(const uint8_t* entry);
uint32_t Ktsr_GetSubChunkVariantCount(const uint8_t* sub);
uint32_t Ktsr_GetLayerVariantCount(const uint8_t* layer);
uint32_t Ktsr_FindEntryVariantCount(const void* data, uint32_t size, uint32_t id, uint32_t subId);
int32_t Ktsr_GetSubEntryCount(const void* data, uint32_t size, uint32_t id, uint32_t* outCount, const void* startCursor);
int32_t Ktsr_GetSubEntryInfoSimple(const void* data, uint32_t size, uint32_t id, uint32_t subIndex, KtsrEntryInfo* outInfo, const void* startCursor);
int32_t Ktsr_GetSubEntryInfo(const void* data, uint32_t size, uint32_t id, uint32_t subIndex, KtsrEntryInfo* outInfo, char* nameBuf, uint32_t* nameLen, const void* startCursor);
int32_t Ktsr_GetSubEntryInfoRawName(const void* data, uint32_t size, uint32_t id, uint32_t subIndex, KtsrEntryInfo* outInfo, const char** outName, const void* startCursor);
float LinearToDbClamped(float linear, float minDb);
int32_t GetDelayKtsrSize(const DelayPresetInput* in);
int32_t GetDelayModeKtsrSize(const DelayModePresetInput* in);
int32_t GetSimpleEffectKtsrSize(const SimpleEffectInput* in);
int32_t GetEqKtsrSize(const EqPresetInput* in);
int32_t GetReverbKtsrSize(const ReverbPresetInput* in);
int32_t GetFilteredDelayKtsrSize(const FilteredDelayPresetInput* in);
int32_t GetDefaultSoundKtsrSize();
int32_t GetMatrixKtsrSize(const MatrixPresetInput* in);

// ============================================================================
// Cluster D types & API (0x14041ae00..0x14041ca80)
// ============================================================================

#pragma pack(push, 1)
struct Ktsl2XAudio2VoiceDetails {
    UINT32 CreationFlags;
    UINT32 InputChannels;
    UINT32 InputSampleRate;
};

struct Ktsl2XAudio2SendDescriptor {
    UINT32 Flags;
    struct Ktsl2XAudio2Voice* pOutputVoice;
};

struct Ktsl2XAudio2VoiceSends {
    UINT32 SendCount;
    Ktsl2XAudio2SendDescriptor* pSends;
};

struct Ktsl2XAudio2EffectDescriptor {
    IUnknown* pEffect;
    BOOL InitialState;
    UINT32 OutputChannels;
};

struct Ktsl2XAudio2EffectChain {
    UINT32 EffectCount;
    Ktsl2XAudio2EffectDescriptor* pEffectDescriptors;
};

struct Ktsl2XAudio2WaveFormatExtensible {
    WAVEFORMATEX Format;        // +0x00..+0x11
    WORD wValidBitsPerSample;   // +0x12
    DWORD dwChannelMask;        // +0x14
    GUID SubFormat;             // +0x18..+0x27
};
static_assert(sizeof(Ktsl2XAudio2WaveFormatExtensible) == 0x28, "Ktsl2XAudio2WaveFormatExtensible size");

struct Ktsl2XAudio2DeviceDetails {
    WCHAR DeviceID[256];                        // +0x000..+0x1ff
    WCHAR DisplayName[256];                     // +0x200..+0x3ff
    UINT32 Role;                                // +0x400
    Ktsl2XAudio2WaveFormatExtensible OutputFormat; // +0x404..+0x42b
};
static_assert(sizeof(Ktsl2XAudio2DeviceDetails) == 0x42c, "Ktsl2XAudio2DeviceDetails size");
#pragma pack(pop)

struct Ktsl2XAudio2Voice {
    virtual void STDMETHODCALLTYPE GetVoiceDetails(Ktsl2XAudio2VoiceDetails* pVoiceDetails) = 0; // +0x00
    virtual HRESULT STDMETHODCALLTYPE SetOutputVoices(const Ktsl2XAudio2VoiceSends* pSendList) = 0; // +0x08
    virtual HRESULT STDMETHODCALLTYPE SetEffectChain(const Ktsl2XAudio2EffectChain* pEffectChain) = 0; // +0x10
    virtual HRESULT STDMETHODCALLTYPE EnableEffect(UINT32 EffectIndex, UINT32 OperationSet) = 0; // +0x18
    virtual HRESULT STDMETHODCALLTYPE DisableEffect(UINT32 EffectIndex, UINT32 OperationSet) = 0; // +0x20
    virtual void STDMETHODCALLTYPE GetEffectState(UINT32 EffectIndex, BOOL* pEnabled) = 0; // +0x28
    virtual HRESULT STDMETHODCALLTYPE SetEffectParameters(UINT32 EffectIndex, const void* pParameters, UINT32 ParametersByteSize, UINT32 OperationSet) = 0; // +0x30
    virtual HRESULT STDMETHODCALLTYPE GetEffectParameters(UINT32 EffectIndex, void* pParameters, UINT32 ParametersByteSize) = 0; // +0x38
    virtual HRESULT STDMETHODCALLTYPE SetFilterParameters(const void* pParameters, UINT32 OperationSet) = 0; // +0x40
    virtual void STDMETHODCALLTYPE GetFilterParameters(void* pParameters) = 0; // +0x48
    virtual HRESULT STDMETHODCALLTYPE SetOutputFilterParameters(Ktsl2XAudio2Voice* pDestinationVoice, const void* pParameters, UINT32 OperationSet) = 0; // +0x50
    virtual void STDMETHODCALLTYPE GetOutputFilterParameters(Ktsl2XAudio2Voice* pDestinationVoice, void* pParameters) = 0; // +0x58
    virtual HRESULT STDMETHODCALLTYPE SetVolume(float Volume, UINT32 OperationSet) = 0; // +0x60
    virtual void STDMETHODCALLTYPE GetVolume(float* pVolume) = 0; // +0x68
    virtual HRESULT STDMETHODCALLTYPE SetChannelVolumes(UINT32 Channels, const float* pVolumes, UINT32 OperationSet) = 0; // +0x70
    virtual void STDMETHODCALLTYPE GetChannelVolumes(UINT32 Channels, float* pVolumes) = 0; // +0x78
    virtual HRESULT STDMETHODCALLTYPE SetOutputMatrix(Ktsl2XAudio2Voice* pDestinationVoice, UINT32 SourceChannels, UINT32 DestinationChannels, const float* pLevelMatrix, UINT32 OperationSet) = 0; // +0x80
    virtual void STDMETHODCALLTYPE GetOutputMatrix(Ktsl2XAudio2Voice* pDestinationVoice, UINT32 SourceChannels, UINT32 DestinationChannels, float* pLevelMatrix) = 0; // +0x88
    virtual void STDMETHODCALLTYPE DestroyVoice() = 0; // +0x90
};

struct Ktsl2XAudio2MasteringVoice : public Ktsl2XAudio2Voice {
};

struct Ktsl2XAudio2SubmixVoice : public Ktsl2XAudio2Voice {
};

struct Ktsl2XAudio2EngineCallback {
    virtual void STDMETHODCALLTYPE OnProcessingPassStart() = 0; // +0x00
    virtual void STDMETHODCALLTYPE OnProcessingPassEnd() = 0;   // +0x08
    virtual void STDMETHODCALLTYPE OnCriticalError(HRESULT Error) = 0; // +0x10
};

struct Ktsl2IXAudio2 : public IUnknown {
    virtual HRESULT STDMETHODCALLTYPE GetDeviceCount(UINT32* pCount) = 0; // +0x18
    virtual HRESULT STDMETHODCALLTYPE GetDeviceDetails(UINT32 Index, Ktsl2XAudio2DeviceDetails* pDeviceDetails) = 0; // +0x20
    virtual HRESULT STDMETHODCALLTYPE Initialize(UINT32 Flags, UINT32 XAudio2Processor) = 0; // +0x28
    virtual HRESULT STDMETHODCALLTYPE RegisterForCallbacks(Ktsl2XAudio2EngineCallback* pCallback) = 0; // +0x30
    virtual void STDMETHODCALLTYPE UnregisterForCallbacks(Ktsl2XAudio2EngineCallback* pCallback) = 0; // +0x38
    virtual HRESULT STDMETHODCALLTYPE CreateSourceVoice(void** ppSourceVoice, const WAVEFORMATEX* pSourceFormat, UINT32 Flags, float MaxFrequencyRatio, void* pCallback, const Ktsl2XAudio2VoiceSends* pSendList, const Ktsl2XAudio2EffectChain* pEffectChain) = 0; // +0x40
    virtual HRESULT STDMETHODCALLTYPE CreateSubmixVoice(Ktsl2XAudio2SubmixVoice** ppSubmixVoice, UINT32 InputChannels, UINT32 InputSampleRate, UINT32 Flags, UINT32 ProcessingStage, const Ktsl2XAudio2VoiceSends* pSendList, const Ktsl2XAudio2EffectChain* pEffectChain) = 0; // +0x48
    virtual HRESULT STDMETHODCALLTYPE CreateMasteringVoice(Ktsl2XAudio2MasteringVoice** ppMasteringVoice, UINT32 InputChannels, UINT32 InputSampleRate, UINT32 Flags, UINT32 DeviceIndex, const Ktsl2XAudio2EffectChain* pEffectChain) = 0; // +0x50
    virtual HRESULT STDMETHODCALLTYPE StartEngine() = 0; // +0x58
    virtual void STDMETHODCALLTYPE StopEngine() = 0;     // +0x60
    virtual HRESULT STDMETHODCALLTYPE CommitChanges(UINT32 OperationSet) = 0; // +0x68
};

struct XAudioEngineInitParams {
    uint32_t flags;             // +0x00
    uint32_t processor;         // +0x04
    uint32_t sampleRate;        // +0x08
    uint32_t voiceFlags;        // +0x0c
    uint32_t deviceIndex;       // +0x10
    uint32_t speakerMode;       // +0x14
};
static_assert(sizeof(XAudioEngineInitParams) == 0x18, "XAudioEngineInitParams size");

struct XAudioEngineCallback : public Ktsl2XAudio2EngineCallback {
    EngineCallbacks m_cbs;              // +0x08..+0x27
    void (*m_errFn)(void*, HRESULT);    // +0x28
    void* m_errUser;                    // +0x30
    CRITICAL_SECTION m_cs;              // +0x38..+0x5f
    CONDITION_VARIABLE m_cv;            // +0x60..+0x67
    volatile LONG m_passCount;          // +0x68
    volatile int32_t m_enabled;         // +0x6c
    volatile int32_t m_criticalError;   // +0x70
    int32_t m_csInitialized;            // +0x74
    int32_t m_mfInitialized;            // +0x78
    volatile int32_t m_deviceActive;    // +0x7c

    ~XAudioEngineCallback() {
        if (m_csInitialized != 0) {
            DeleteCriticalSection(&m_cs);
            m_csInitialized = 0;
        }
    }

    virtual void STDMETHODCALLTYPE OnProcessingPassStart();             // 0x14041c6f0
    virtual void STDMETHODCALLTYPE OnProcessingPassEnd();               // 0x14041c6b0
    virtual void STDMETHODCALLTYPE OnCriticalError(HRESULT Error);      // 0x14041c550
};
static_assert(sizeof(XAudioEngineCallback) == 0x80, "XAudioEngineCallback size");

struct ScopedClassFactory {
    IClassFactory* ptr;
    ScopedClassFactory() : ptr(NULL) {}
    ~ScopedClassFactory() {
        if (ptr != NULL) {
            ptr->Release();
            ptr = NULL;
        }
    }
    void Release() {
        if (ptr != NULL) {
            ptr->Release();
            ptr = NULL;
        }
    }
};

struct XAudioEngineImpl {
    CriticalSectionLock m_lock0;            // +0x000..+0x02f
    CriticalSectionLock m_lock1;            // +0x030..+0x05f
    void* m_workBuf;                        // +0x060
    Ktsl2IXAudio2* m_xaudio2;               // +0x068
    Ktsl2XAudio2MasteringVoice* m_masterVoice; // +0x070
    XAudioEngineInitParams m_params;        // +0x078..+0x08f
    uint32_t m_processor;                   // +0x090
    float m_lfeGain;                        // +0x094
    volatile uint32_t m_commitOpSet;        // +0x098
    volatile LONG m_opSetCounter;           // +0x09c
    volatile uint32_t m_muteFlag;           // +0x0a0
    uint32_t pad_a4;                        // +0x0a4
    MuteXapo m_muteXapo;                    // +0x0a8..+0x0df
    ScopedClassFactory m_classFactory;      // +0x0e0
    Ktsl2XAudio2DeviceDetails m_deviceDetails; // +0x0e8..+0x513
    Ktsl2XAudio2VoiceDetails m_voiceDetails;   // +0x514..+0x51f
    int32_t m_speakerIndex[8];              // +0x520..+0x53f
    XAudioEngineCallback m_engineCallback;  // +0x540..+0x5bf

    XAudioEngineImpl(void* workBuf, const XAudioEngineInitParams* params, const EngineCallbacks* cbs); // 0x14041afc0
    ~XAudioEngineImpl();                                                // 0x14041b140

    int32_t CommitChangesOp(uint32_t opSet);                            // 0x14041b240
    int32_t SetVoiceOutputToMaster(Ktsl2XAudio2Voice* voice, uint32_t srcChannels); // 0x14041b300
    int32_t Init();                                                     // 0x14041bba0
    int32_t Term();                                                     // 0x14041c840
    uint32_t AllocOperationSetId();                                     // 0x14041c520

    static void OnDeviceChanged(void* self, LPCWSTR deviceId);          // 0x14041c360

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*);                          // 0x14041b220
};
static_assert(sizeof(XAudioEngineImpl) == 0x5c0, "XAudioEngineImpl size");
static_assert(offsetof(XAudioEngineImpl, m_deviceDetails) == 0x0e8, "m_deviceDetails");
static_assert(offsetof(XAudioEngineImpl, m_voiceDetails) == 0x514, "m_voiceDetails");
static_assert(offsetof(XAudioEngineImpl, m_speakerIndex) == 0x520, "m_speakerIndex");
static_assert(offsetof(XAudioEngineImpl, m_engineCallback) == 0x540, "m_engineCallback");

struct Ktsl2PropertyKey {
    GUID fmtid;
    DWORD pid;
};

struct DeviceNotificationClient {
    CriticalSectionLock m_lock;             // +0x08..+0x37
    Ktsl2MMDeviceEnumerator* m_enumerator;  // +0x38
    void (*m_callback)(void*, LPCWSTR);     // +0x40
    void* m_userData;                       // +0x48
    volatile LONG m_refCount;               // +0x50
    uint32_t pad_54;                        // +0x54

    DeviceNotificationClient()
        : m_enumerator(NULL), m_callback(NULL), m_userData(NULL), m_refCount(1) {}
    ~DeviceNotificationClient() {}

    virtual HRESULT STDMETHODCALLTYPE QueryInterface(REFIID riid, void** ppvObject); // 0x14041c780
    virtual ULONG STDMETHODCALLTYPE AddRef();                                        // 0x14041b230
    virtual ULONG STDMETHODCALLTYPE Release();                                       // 0x14041c810
    virtual HRESULT STDMETHODCALLTYPE OnDeviceStateChanged(LPCWSTR pwstrDeviceId, DWORD dwNewState); // 0x14041c610
    virtual HRESULT STDMETHODCALLTYPE OnDeviceAdded(LPCWSTR pwstrDeviceId);          // 0x14041c570
    virtual HRESULT STDMETHODCALLTYPE OnDeviceRemoved(LPCWSTR pwstrDeviceId);        // 0x14041c590
    virtual HRESULT STDMETHODCALLTYPE OnDefaultDeviceChanged(uint32_t flow, uint32_t role, LPCWSTR pwstrDefaultDeviceId); // 0x14041c580
    virtual HRESULT STDMETHODCALLTYPE OnPropertyValueChanged(LPCWSTR pwstrDeviceId, const Ktsl2PropertyKey key); // 0x14041c730

    HRESULT Initialize();                   // 0x14041c290
    void Notify(LPCWSTR deviceId);          // 0x14041c420
    static DeviceNotificationClient* GetInstance(); // 0x14041bac0
};
static_assert(sizeof(DeviceNotificationClient) == 0x58, "DeviceNotificationClient size");

bool CalcFilterParamsFromSpec(FilterParams* out, const EqBandSpec* spec, float sampleRate); // 0x14041b730
void FilterParams_ResetBypass(FilterParams* out);                                           // 0x14041c820
HRESULT CreateXAudio2Instance(Ktsl2IXAudio2** ppXAudio2, UINT32 Flags, UINT32 Processor);   // 0x14041c9c0
void AcquireXAudio2ClassFactory(IClassFactory** ppFactory, bool debug);                     // 0x14041c4a0

// ============================================================================
// Cluster E types & BusNode hierarchy (0x14041ca80..0x140424360)
// ============================================================================

#pragma pack(push, 1)
struct Ktsl2ReverbNativeParams {
    float WetDryMix;                // +0x00
    UINT32 ReflectionsDelay;        // +0x04
    BYTE ReverbDelay;               // +0x08
    BYTE RearDelay;                 // +0x09
    BYTE PositionLeft;              // +0x0a
    BYTE PositionRight;             // +0x0b
    BYTE PositionMatrixLeft;        // +0x0c
    BYTE PositionMatrixRight;       // +0x0d
    BYTE EarlyDiffusion;            // +0x0e
    BYTE LateDiffusion;             // +0x0f
    BYTE LowEQGain;                 // +0x10
    BYTE LowEQCutoff;               // +0x11
    BYTE HighEQGain;                // +0x12
    BYTE HighEQCutoff;              // +0x13
    float RoomFilterFreq;           // +0x14
    float RoomFilterMain;           // +0x18
    float RoomFilterHF;             // +0x1c
    float ReflectionsGain;          // +0x20
    float ReverbGain;               // +0x24
    float DecayTime;                // +0x28
    float Density;                  // +0x2c
    float RoomSize;                 // +0x30
};
static_assert(sizeof(Ktsl2ReverbNativeParams) == 0x34, "Ktsl2ReverbNativeParams size");

struct Ktsl2ReverbI3DL2Params {
    float WetDryMix;                // +0x00
    INT32 Room;                     // +0x04
    INT32 RoomHF;                   // +0x08
    float RoomRolloffFactor;        // +0x0c
    float DecayTime;                // +0x10
    float DecayHFRatio;             // +0x14
    INT32 Reflections;              // +0x18
    float ReflectionsDelay;         // +0x1c
    INT32 Reverb;                   // +0x20
    float ReverbDelay;              // +0x24
    float Diffusion;                // +0x28
    float Density;                  // +0x2c
    float HFReference;              // +0x30
};
static_assert(sizeof(Ktsl2ReverbI3DL2Params) == 0x34, "Ktsl2ReverbI3DL2Params size");

struct ScopedXapoDesc {
    IUnknown* pEffect;              // +0x00
    BOOL InitialState;              // +0x08
    UINT32 OutputChannels;          // +0x0c

    ScopedXapoDesc();               // 0x14041d490
    ~ScopedXapoDesc();              // 0x14041d6e0
};
static_assert(sizeof(ScopedXapoDesc) == 0x10, "ScopedXapoDesc size");
#pragma pack(pop)

struct BusDynProp : public BusPropertyHeader {
    uint32_t modeFlags;             // +0x10
    float p1;                       // +0x14
    float p2;                       // +0x18
    float p3;                       // +0x1c
    float p4;                       // +0x20
    float p5;                       // +0x24
    float p6;                       // +0x28
    uint32_t pad2c;                 // +0x2c
};
static_assert(sizeof(BusDynProp) == 0x30, "BusDynProp size");

struct BusDynMsProp : public BusDynProp {
    float lpfFreq;                  // +0x30
    float hpfFreq;                  // +0x34
};
static_assert(sizeof(BusDynMsProp) == 0x38, "BusDynMsProp size");

struct BusPeakProp : public BusPropertyHeader {
    float threshold;                // +0x10
    float holdSec;                  // +0x14
};
static_assert(sizeof(BusPeakProp) == 0x18, "BusPeakProp size");

struct BusPeakStateProp : public BusPropertyHeader {
    float absPeak;                  // +0x10
    bool active;                    // +0x14
    uint8_t pad15[3];               // +0x15
};
static_assert(sizeof(BusPeakStateProp) == 0x18, "BusPeakStateProp size");

struct BusEqProp : public BusPropertyHeader {
    EqBandSpec bands[4];            // +0x10..+0x4f
};
static_assert(sizeof(BusEqProp) == 0x50, "BusEqProp size");

struct BusReverbProp : public BusPropertyHeader {
    INT32 Room;                     // +0x10
    INT32 RoomHF;                   // +0x14
    float DecayTime;                // +0x18
    float DecayHFRatio;             // +0x1c
    INT32 Reflections;              // +0x20
    float ReflectionsDelay;         // +0x24
    INT32 Reverb;                   // +0x28
    float ReverbDelay;              // +0x2c
    float Diffusion;                // +0x30
    float Density;                  // +0x34
    float HFReference;              // +0x38
    float RoomRolloffFactor;        // +0x3c
};
static_assert(sizeof(BusReverbProp) == 0x40, "BusReverbProp size");

struct BusCallbackParamProp : public BusPropertyHeader {
    uint8_t data[0x40];             // +0x10..+0x4f
};
static_assert(sizeof(BusCallbackParamProp) == 0x50, "BusCallbackParamProp size");

struct BusVolumeProp : public BusPropertyHeader {
    float volume;                   // +0x10
    uint32_t pad14;                 // +0x14
};
static_assert(sizeof(BusVolumeProp) == 0x18, "BusVolumeProp size");

struct BusMuteProp : public BusPropertyHeader {
    uint32_t flag;                  // +0x10
    uint32_t pad14;                 // +0x14
};
static_assert(sizeof(BusMuteProp) == 0x18, "BusMuteProp size");

struct MeterXapoLevelData {
    float peak[8];                  // +0x00..+0x1f
    float rms[8];                   // +0x20..+0x3f
    uint32_t channelCount;          // +0x40
};
static_assert(sizeof(MeterXapoLevelData) == 0x44, "MeterXapoLevelData size");

struct RingCaptureSlotHeader {
    uint32_t seqNum;                // +0x00
    uint32_t validBytes;            // +0x04
    uint32_t channels;              // +0x08
    uint32_t frames;                // +0x0c
};
static_assert(sizeof(RingCaptureSlotHeader) == 0x10, "RingCaptureSlotHeader size");

class PlatformBusBase {
public:
    BusConfig m_config;                     // +0x08..+0x47
    void* m_workBuf;                        // +0x48
    AudioMixer* m_mixer;                    // +0x50
    XAudio2SubmixVoice m_submixVoice;       // +0x58..+0x6f
    uint32_t m_inChannels;                  // +0x70
    uint32_t m_outChannels;                 // +0x74
    PlatformBusBase* m_outputs[4];          // +0x78..+0x97
    float m_lfeGain;                        // +0x98
    float m_outputGains[4];                 // +0x9c..+0xab
    uint32_t pad_ac;                        // +0xac

    PlatformBusBase(const BusConfig* cfg, void* workBuf, AudioMixer* mixer); // 0x14041ca80

    virtual int32_t GetConfig(BusConfig* out);                               // [0] +0x00 (0x140420190)
    virtual uint32_t GetInputChannels();                                     // [1] +0x08 (0x140420db0)
    virtual int32_t GetOutputGain(uint32_t idx, float* outGain);             // [2] +0x10 (0x1404201c0)
    virtual int32_t SetOutputGain(uint32_t idx, float gain);                 // [3] +0x18 (0x1404232b0)
    virtual int32_t GetParams(BusPropertyHeader* prop);                      // [4] +0x20 (0x140420e70)
    virtual int32_t SetParams(BusPropertyHeader* prop);                      // [5] +0x28 (0x140423410)
    virtual int32_t GetRuntimeState(BusPropertyHeader* prop);                // [6] +0x30 (0x1404201f0)
    virtual ~PlatformBusBase();                                              // [7] +0x38 (0x14041d4a0 / SDD 0x14041d790)
    virtual int32_t Destroy(void** outWorkBuf);                              // [8] +0x40 (0x14041ffa0)
    virtual int32_t PreUpdate();                                             // [9] +0x48 (0x1404218a0)
    virtual int32_t PostUpdate();                                            // [10] +0x50 (0x140421940)
    __declspec(noinline) virtual int32_t ConnectOutputs(uint32_t count, PlatformBusBase** targets); // [11] +0x58 (0x140423e80)
    virtual int32_t DisconnectOutputs();                                     // [12] +0x60 (0x14041dbe0)
    virtual XAudio2SubmixVoice* GetInputVoice(PlatformBusBase* srcBus);      // [13] +0x68 (0x140420dc0)
    virtual int32_t ApplyOutputMatrix(uint32_t idx, float gain);             // [14] +0x70 (0x140423d40)

    XAudioEngine* GetEngine();                                               // 0x1404217a0
};
static_assert(sizeof(PlatformBusBase) == 0xb0, "PlatformBusBase size");

class PlatformBus0 : public PlatformBusBase {
public:
    CriticalSectionLock m_meterLock;        // +0xb0..+0xdf
    int32_t m_cbEffectIdx;                  // +0xe0
    int32_t m_meterEffectIdx;               // +0xe4
    int32_t m_captureEffectIdx;             // +0xe8
    uint32_t pad_ec;                        // +0xec
    float* m_peakBuf;                       // +0xf0
    float* m_rmsBuf;                        // +0xf8
    uint32_t m_busIdx;                      // +0x100
    uint32_t pad_104;                       // +0x104
    void* m_cbParamBuf;                     // +0x108
    void* m_cbFunc;                         // +0x110
    void* m_cbUserData;                     // +0x118
    RingCaptureBuffer* m_ringBuf;           // +0x120

    PlatformBus0(
        const BusConfig* cfg,
        void* workBuf,
        AudioMixer* mixer,
        float* peakBuf,
        float* rmsBuf,
        uint32_t busIdx,
        void* cbParamBuf,
        void* cbFunc,
        void* cbUserData);                  // 0x14041d110
    virtual ~PlatformBus0() = default;      // 0x14041d640 (compiler-generated) / SDD 0x14041da70
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual int32_t GetParams(BusPropertyHeader* prop);                      // 0x140421450
    virtual int32_t SetParams(BusPropertyHeader* prop);                      // 0x140423a00
    virtual int32_t GetRuntimeState(BusPropertyHeader* prop);                // 0x140420930
    virtual int32_t PostUpdate();                                            // 0x140421b80
    virtual int32_t ConnectOutputs(uint32_t count, PlatformBusBase** targets); // 0x140424130

    static void CallbackThunk(void* ctx, float* buf, uint32_t channels, uint32_t frames, const void* params); // 0x140424360
};
static_assert(sizeof(PlatformBus0) == 0x128, "PlatformBus0 size");

class PlatformBus1 : public PlatformBusBase {
public:
    Ktsl2ReverbNativeParams m_nativeParams; // +0xb0..+0xe3
    Ktsl2ReverbI3DL2Params m_i3dl2Params;   // +0xe4..+0x117

    PlatformBus1(const BusConfig* cfg, void* workBuf, AudioMixer* mixer) throw(); // 0x14041d3c0
    virtual ~PlatformBus1() {}              // SDD 0x14041db50
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual int32_t GetParams(BusPropertyHeader* prop);                      // 0x140421670
    virtual int32_t SetParams(BusPropertyHeader* prop);                      // 0x140423c70

    int32_t ApplyReverbParams(const BusReverbProp* prop);                    // 0x140422f30
};
static_assert(sizeof(PlatformBus1) == 0x118, "PlatformBus1 size");

class PlatformBus2 : public PlatformBusBase {
public:
    DynamicsParams m_dynParams;             // +0xb0..+0xff
    IUnknown* m_dynXapo;                    // +0x100
    XAudio2SubmixVoice m_sidechainVoice;    // +0x108..+0x11f
    float* m_sidechainBuf;                  // +0x120
    int32_t m_meterEffectIdx;               // +0x128
    int32_t m_dynEffectIdx;                 // +0x12c
    volatile float m_outGain;               // +0x130
    uint32_t m_modeFlags;                   // +0x134
    float m_p1;                             // +0x138
    float m_p2;                             // +0x13c
    float m_p3;                             // +0x140
    float m_p4;                             // +0x144
    float m_p5;                             // +0x148
    float m_p6;                             // +0x14c
    float m_lpfFreq;                        // +0x150
    float m_hpfFreq;                        // +0x154
    float m_sampleRate;                     // +0x158
    bool m_enableLookahead;                 // +0x15c
    bool m_enableMidSide;                   // +0x15d
    uint8_t pad_15e[2];                     // +0x15e

    PlatformBus2(const BusConfig* cfg, void* workBuf, AudioMixer* mixer, uint32_t sampleRate, bool enableLookahead, bool enableMidSide) throw(); // 0x14041cb40
    virtual ~PlatformBus2() = default;      // 0x14041d500 (compiler-generated) / SDD 0x14041d820
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual int32_t GetParams(BusPropertyHeader* prop);                      // 0x140420ed0
    virtual int32_t SetParams(BusPropertyHeader* prop);                      // 0x140423470
    virtual int32_t GetRuntimeState(BusPropertyHeader* prop);                // 0x140420250
    virtual int32_t Destroy(void** outWorkBuf);                              // 0x140420010
    virtual XAudio2SubmixVoice* GetInputVoice(PlatformBusBase* srcBus);      // 0x140420dd0

    int32_t ApplyDynParams(const BusDynProp* prop);                          // 0x140422300
    int32_t ApplyDynMsParams(const BusDynMsProp* prop);                      // 0x140422470
};
static_assert(sizeof(PlatformBus2) == 0x160, "PlatformBus2 size");

class PlatformBus3 : public PlatformBusBase {
public:
    FourBandEqParams m_eqParams;            // +0xb0..+0x10f
    EqBandSpec m_bandSpecs[4];              // +0x110..+0x14f
    float m_sampleRate;                     // +0x150
    uint32_t pad_154;                       // +0x154

    PlatformBus3(const BusConfig* cfg, void* workBuf, AudioMixer* mixer, uint32_t sampleRate) throw(); // 0x14041cf60
    virtual ~PlatformBus3() {}              // SDD 0x14041d950
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual int32_t GetParams(BusPropertyHeader* prop);                      // 0x1404212d0
    virtual int32_t SetParams(BusPropertyHeader* prop);                      // 0x140423780

    int32_t ApplyEqParams(const BusEqProp* prop);                            // 0x140422a70
};
static_assert(sizeof(PlatformBus3) == 0x158, "PlatformBus3 size");

class PlatformBus4 : public PlatformBusBase {
public:
    PeakHoldParams m_peakParams;            // +0xb0..+0xb7
    float m_peakOut;                        // +0xb8
    float m_threshold;                      // +0xbc
    float m_holdSec;                        // +0xc0
    float m_absPeak;                        // +0xc4
    bool m_isActive;                        // +0xc8
    uint8_t pad_c9[7];                      // +0xc9

    PlatformBus4(const BusConfig* cfg, void* workBuf, AudioMixer* mixer) throw(); // 0x14041ce70
    virtual ~PlatformBus4() {}              // SDD 0x14041d8c0
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual int32_t SetOutputGain(uint32_t idx, float gain);                 // 0x140423390
    virtual int32_t GetParams(BusPropertyHeader* prop);                      // 0x140421230
    virtual int32_t SetParams(BusPropertyHeader* prop);                      // 0x1404236b0
    virtual int32_t GetRuntimeState(BusPropertyHeader* prop);                // 0x140420570
    virtual int32_t PreUpdate();                                             // 0x1404218b0
    virtual int32_t ConnectOutputs(uint32_t count, PlatformBusBase** targets); // 0x140424040

    int32_t ApplyPeakParams(const BusPeakProp* prop);                        // 0x140422980
};
static_assert(sizeof(PlatformBus4) == 0xd0, "PlatformBus4 size");

class PlatformBus5 : public PlatformBusBase {
public:
    DynamicsParams m_dynParams;             // +0xb0..+0xff
    IUnknown* m_dynXapo;                    // +0x100
    XAudio2SubmixVoice m_sidechainVoice;    // +0x108..+0x11f
    float* m_sidechainBuf;                  // +0x120
    int32_t m_meterEffectIdx;               // +0x128
    int32_t m_dynEffectIdx;                 // +0x12c
    volatile float m_outGain;               // +0x130
    uint32_t m_modeFlags;                   // +0x134
    float m_p1;                             // +0x138
    float m_p2;                             // +0x13c
    float m_p3;                             // +0x140
    float m_p4;                             // +0x144
    float m_p5;                             // +0x148
    float m_p6;                             // +0x14c
    float m_lpfFreq;                        // +0x150
    float m_hpfFreq;                        // +0x154
    float m_sampleRate;                     // +0x158
    bool m_enableLookahead;                 // +0x15c
    bool m_enableMidSide;                   // +0x15d
    bool m_gateActive;                      // +0x15e
    bool m_sidechainTriggered;              // +0x15f

    PlatformBus5(const BusConfig* cfg, void* workBuf, AudioMixer* mixer, uint32_t sampleRate, bool enableLookahead, bool enableMidSide) throw(); // 0x14041ccd0
    virtual ~PlatformBus5() = default;      // 0x14041d5a0 (compiler-generated) / SDD 0x14041d870
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual int32_t GetParams(BusPropertyHeader* prop);                      // 0x140421080
    virtual int32_t SetParams(BusPropertyHeader* prop);                      // 0x140423590
    virtual int32_t GetRuntimeState(BusPropertyHeader* prop);                // 0x1404203e0
    virtual int32_t Destroy(void** outWorkBuf);                              // 0x1404200d0
    virtual int32_t PostUpdate();                                            // 0x140421950
    virtual XAudio2SubmixVoice* GetInputVoice(PlatformBusBase* srcBus);      // 0x140420e20

    int32_t ApplyDynParams(const BusDynProp* prop);                          // 0x140422630
    int32_t ApplyDynMsParams(const BusDynMsProp* prop);                      // 0x1404227b0
    int32_t SetTrigger(bool triggered);                                      // 0x140423e60
    HRESULT PushDynParams(const DynamicsParams* params);                     // 0x1404242c0
};
static_assert(sizeof(PlatformBus5) == 0x160, "PlatformBus5 size");

class PlatformBus6 : public PlatformBusBase {
public:
    FourBandEqParams m_eqParams;            // +0xb0..+0x10f
    DynamicsParams m_dynParams;             // +0x110..+0x15f
    int32_t m_eqEffectIdx;                  // +0x160
    int32_t m_meterEffectIdx;               // +0x164
    int32_t m_dynEffectIdx;                 // +0x168
    float m_sampleRate;                     // +0x16c
    bool m_enableLookahead;                 // +0x170
    uint8_t pad_171[3];                     // +0x171
    EqBandSpec m_bandSpecs[4];              // +0x174..+0x1b3
    volatile float m_outGain;               // +0x1b4
    uint32_t m_modeFlags;                   // +0x1b8
    float m_p1;                             // +0x1bc
    float m_p2;                             // +0x1c0
    float m_p3;                             // +0x1c4
    float m_p4;                             // +0x1c8
    float m_p5;                             // +0x1cc
    float m_p6;                             // +0x1d0
    uint32_t pad_1d4;                       // +0x1d4

    PlatformBus6(const BusConfig* cfg, void* workBuf, AudioMixer* mixer, uint32_t sampleRate, bool enableLookahead) throw(); // 0x14041d280
    virtual ~PlatformBus6() {}              // SDD 0x14041dac0
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual int32_t GetParams(BusPropertyHeader* prop);                      // 0x140421510
    virtual int32_t SetParams(BusPropertyHeader* prop);                      // 0x140423b60
    virtual int32_t GetRuntimeState(BusPropertyHeader* prop);                // 0x140420c20

    int32_t ApplyDynParams(const BusDynProp* prop);                          // 0x140422c10
    int32_t ApplyEqParams(const BusEqProp* prop);                            // 0x140422d80
};
static_assert(sizeof(PlatformBus6) == 0x1d8, "PlatformBus6 size");

class PlatformBus7 : public PlatformBusBase {
public:
    int32_t m_meterEffectIdx;               // +0xb0
    int32_t m_captureEffectIdx;             // +0xb4
    int32_t m_muteEffectIdx;                // +0xb8
    float m_masterVolume;                   // +0xbc
    RingCaptureBuffer* m_ringBuf;           // +0xc0

    PlatformBus7(const BusConfig* cfg, void* workBuf, AudioMixer* mixer) throw(); // 0x14041d040
    virtual ~PlatformBus7() {}              // SDD 0x14041d9e0
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    virtual int32_t GetParams(BusPropertyHeader* prop);                      // 0x140421390
    virtual int32_t SetParams(BusPropertyHeader* prop);                      // 0x140423850
    virtual int32_t GetRuntimeState(BusPropertyHeader* prop);                // 0x140420610
    virtual int32_t ConnectOutputs(uint32_t count, PlatformBusBase** targets); // 0x140424120
};
static_assert(sizeof(PlatformBus7) == 0xc8, "PlatformBus7 size");

void BuildChannelMixMatrix(int32_t srcCh, int32_t dstCh, float* matrix, float gain, float lfeGain); // 0x14041fdc0
void InitDefaultEqBands(EqBandSpec* bands, size_t count);                    // 0x1404217c0
void ConvertReverbParamsToNative(const Ktsl2ReverbI3DL2Params* in, Ktsl2ReverbNativeParams* out); // 0x1404220f0

} // namespace ktsl2
