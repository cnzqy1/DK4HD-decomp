#pragma once

#include "ktsl2_common.h"
#include "ktsl2_dsp.h"
#include <DirectXMath.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <math.h>
#include <string.h>

namespace ktsl2 {

// Forward declarations
class SoundNodeBase;
class SoundNodeRoot;
class SoundNodeLayer;
class SoundNodeWave;
class SoundNodeGroup;
class SoundNodeWaveParam;
struct SoundOwner;
struct SoundOwnerSub278;
struct VoiceSubItem;
class IEnvelope;

// External helpers in ktsl2_bank_playback.cpp / ktsl2_codec_buffers.cpp / ktsl2_platform_audio.cpp
struct ParamCurveData {
    uint16_t type;      // +0x00
    uint16_t subType;   // +0x02
    uint32_t paramId;   // +0x04
    float defaultVal;   // +0x08

    float Evaluate(float x) const; // 0x140393a10
};

struct ParamEntry {
    const ParamCurveData* data; // +0x00
    float value08;              // +0x08
    float value0c;              // +0x0c
    float value10;              // +0x10
    uint32_t pad14;             // +0x14

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    ParamEntry(const ParamCurveData* d)
        : data(d), value08(d->defaultVal), value0c(d->Evaluate(d->defaultVal)), value10(d->defaultVal) {}
};
static_assert(sizeof(ParamEntry) == 0x18, "ParamEntry size");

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
static_assert(offsetof(RefCountedAsset, m_left) == 0x10, "RefCountedAsset::m_left");
static_assert(offsetof(RefCountedAsset, m_dupNext) == 0x28, "RefCountedAsset::m_dupNext");
static_assert(offsetof(RefCountedAsset, m_id30) == 0x30, "RefCountedAsset::m_id30");
static_assert(offsetof(RefCountedAsset, m_data) == 0x38, "RefCountedAsset::m_data");
static_assert(offsetof(RefCountedAsset, m_refCount) == 0x40, "RefCountedAsset::m_refCount");

// Canonical cross-TU declarations for DSP filter helpers
struct RandomParamEvaluator {
    float Evaluate(uint64_t* rngState); // 0x1404171e0 (ktsl2_platform_audio)
};
struct KtsrSoundResHeader;
struct ObstructionContext;
extern int32_t ParseSoundResourceParams(const KtsrSoundResHeader* res, uint32_t* const out); // 0x140417870 (ktsl2_platform_audio)
extern void ObstructionEvaluatePoint(const ObstructionContext* ctx, uint32_t mask, const DirectX::XMVECTOR* pt, float* outGain, float* outCutoff); // 0x140405000 (ktsl2_dsp_mixer)
extern int32_t FindNthSetBit8(uint32_t mask, uint32_t n); // 0x1403935d0 (ktsl2_bank_playback)
extern void CalcPan2Ch(float* out, float x);                                               // 0x140440000 (ktsl2_codec_buffers)
extern void CalcPan2ChSpread(float* out, float x, float spread);                           // 0x1404400a0 (ktsl2_codec_buffers)
extern void CalcPan51(float* out, float x, float y, float centerLevel);                    // 0x140440660 (ktsl2_codec_buffers)
extern void CalcPan51Spread(float* out, float x, float y, float centerLevel, float spread);// 0x140440e40 (ktsl2_codec_buffers)
extern void CalcPan71(float* out, float x, float y, float centerLevel);                    // 0x1404416f0 (ktsl2_codec_buffers)
extern void CalcPan71Spread(float* out, float x, float y, float centerLevel, float spread);// 0x1404426c0 (ktsl2_codec_buffers)
extern void CalcPan71From51ZeroSide(float* out, float x, float y, float centerLevel);      // 0x140443920 (ktsl2_codec_buffers)
extern void CalcPan71From51ZeroSideSpread(float* out, float x, float y, float centerLevel, float spread); // 0x140443940 (ktsl2_codec_buffers)
extern void SpatialCalc1Ch(void* calc, uint32_t bus, void* a3, float* out, float lfe, float trackDelay); // 0x1403f8780 (compat decl for ktsl2_dsp_effects)

static inline float EvalRandomRange(const void* rangeData, void* rng) {
    return reinterpret_cast<RandomParamEvaluator*>(const_cast<void*>(rangeData))->Evaluate(reinterpret_cast<uint64_t*>(rng));
}
static inline int32_t ParseWaveInfo(const void* assetData, uint32_t* outInfo) {
    return ParseSoundResourceParams(reinterpret_cast<const KtsrSoundResHeader*>(assetData), outInfo);
}
static inline void CalcEnvRay(void* envObj, uint32_t id, const void* listenerE0, float* outGain, float* outCutoff) {
    ObstructionEvaluatePoint(reinterpret_cast<const ObstructionContext*>(envObj), id, reinterpret_cast<const DirectX::XMVECTOR*>(listenerE0), outGain, outCutoff);
}
static inline int32_t GetChannelIndex(uint32_t chMask, uint32_t voiceIdx) {
    return FindNthSetBit8(chMask, voiceIdx);
}
static inline void Pan2ChSpread(float* out, float x) {
    CalcPan2Ch(out, x);
}
static inline void Pan2Ch(float* out, float x, float lfe) {
    CalcPan2ChSpread(out, x, lfe);
}
static inline void Pan6ChSpread(float* out, float x, float y, float spread) {
    CalcPan51(out, x, y, spread);
}
static inline void Pan6Ch(float* out, float x, float y, float spread, float lfe) {
    CalcPan51Spread(out, x, y, spread, lfe);
}
static inline void Pan8ChSpread(float* out, float x, float y, float spread) {
    CalcPan71(out, x, y, spread);
}
static inline void Pan8Ch(float* out, float x, float y, float spread, float lfe) {
    CalcPan71Spread(out, x, y, spread, lfe);
}
static inline void Pan8ChAltSpread(float* out, float x, float y, float spread) {
    CalcPan71From51ZeroSide(out, x, y, spread);
}
static inline void Pan8ChAlt(float* out, float x, float y, float spread, float lfe) {
    CalcPan71From51ZeroSideSpread(out, x, y, spread, lfe);
}

struct EnvBudget {
    uint32_t curCount;    // +0x00
    uint32_t pad04;       // +0x04
    uint32_t windowStart; // +0x08
    uint32_t pad0c;       // +0x0c
    uint32_t hits;        // +0x10
    uint32_t pad14;       // +0x14
    uint32_t maxSeen;     // +0x18
    uint32_t pad1c;       // +0x1c
    uint32_t windowLen;   // +0x20
};

struct OwnerRamp20 {
    virtual ~OwnerRamp20() {}
    virtual void Step(uint32_t deltaSamples); // +0x08

    float m_cur;          // +0x08
    uint32_t pad_0c;      // +0x0c
    uint32_t pad_10;      // +0x10
    uint32_t pad_14;      // +0x14
    uint32_t m_dur;       // +0x18
    uint32_t pad_1c;      // +0x1c
};
static_assert(sizeof(OwnerRamp20) == 0x20, "OwnerRamp20 size");

struct MultiNode3;
template <typename T>
struct AvlMultiTreeBase {
    void Insert(T* n, bool rf);            // 0x14033b8c0 (ktsl2_engine_core)
    bool RemoveByPtr(T* n);                // 0x14034d4c0 (ktsl2_engine_core)
    void RemoveNode(T* p, T* b, T* t);     // 0x14034e7f0 (ktsl2_engine_core)
};

struct AssetBankMap {
    void* m_vtable;             // +0x00
    RefCountedAsset* m_root;    // +0x08

    void RemoveNode(RefCountedAsset* parent, RefCountedAsset* node, RefCountedAsset* target) {
        reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(this)->RemoveNode(
            reinterpret_cast<MultiNode3*>(parent),
            reinterpret_cast<MultiNode3*>(node),
            reinterpret_cast<MultiNode3*>(target));
    }
    void RemoveByPtr(RefCountedAsset* node) {
        reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(this)->RemoveByPtr(reinterpret_cast<MultiNode3*>(node));
    }
};

struct AssetFreeList {
    void FreeAsset(RefCountedAsset* asset, bool flag) {
        reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(this)->Insert(reinterpret_cast<MultiNode3*>(asset), flag);
    }
};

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
    uint32_t m_dirty;           // +0x00 (SoundOwner +0x1d0)
    uint32_t m_u04;             // +0x04 (SoundOwner +0x1d4)
    float m_f08;                // +0x08 (SoundOwner +0x1d8)
    float m_f0c;                // +0x0c (SoundOwner +0x1dc)
    float m_f10;                // +0x10 (SoundOwner +0x1e0)
    float m_f14;                // +0x14 (SoundOwner +0x1e4)
    float m_f18;                // +0x18 (SoundOwner +0x1e8)
    uint32_t pad_1c;            // +0x1c (SoundOwner +0x1ec)
    OwnerRamp20 m_ramp20;       // +0x20..+0x3f (SoundOwner +0x1f0..+0x20f)
    OwnerRamp20 m_ramp40;       // +0x40..+0x5f (SoundOwner +0x210..+0x22f)
    uint8_t pad_60[0x08];       // +0x60..+0x67
    float m_f68;                // +0x68 (SoundOwner +0x238)
    uint8_t pad_6c[0x1c];       // +0x6c..+0x87
    float m_f88;                // +0x88 (SoundOwner +0x258)
    uint8_t pad_8c[0x14];       // +0x8c..+0x9f
    RefCountedAsset* m_asset;   // +0xa0 (SoundOwner +0x270)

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
static_assert(sizeof(AssetHolderA8) == 0xa8, "AssetHolderA8 size");

struct SoundOwnerSub278 {
    virtual void vfn_00() = 0; // +0x00
    virtual void vfn_08() = 0; // +0x08
    virtual void vfn_10() = 0; // +0x10
    virtual void vfn_18() = 0; // +0x18
    virtual void vfn_20() = 0; // +0x20
    virtual bool vfn_28(uint32_t bus) = 0; // +0x28
    virtual void vfn_30() = 0; // +0x30
    virtual float vfn_38(uint32_t bus, const void* listenerE0) = 0; // +0x38
    virtual float vfn_40(uint32_t bus) = 0; // +0x40
    virtual void vfn_48() = 0; // +0x48
    virtual uint32_t vfn_50(float* outF) = 0; // +0x50
    virtual void vfn_58() = 0; // +0x58
    virtual void vfn_60() = 0; // +0x60
    virtual void vfn_68() = 0; // +0x68
    virtual void vfn_70() = 0; // +0x70
    virtual void vfn_78() = 0; // +0x78
    virtual void vfn_80() = 0; // +0x80
    virtual void vfn_88() = 0; // +0x88
    virtual void vfn_90() = 0; // +0x90
    virtual void vfn_98() = 0; // +0x98
    virtual void vfn_a0() = 0; // +0xa0
    virtual void vfn_a8() = 0; // +0xa8
    virtual void vfn_b0() = 0; // +0xb0
    virtual void vfn_b8() = 0; // +0xb8
    virtual void vfn_c0() = 0; // +0xc0
    virtual void vfn_c8() = 0; // +0xc8
    virtual void vfn_d0() = 0; // +0xd0
    virtual float vfn_d8() = 0; // +0xd8

    uint8_t pad_08[0x40];
    int32_t m_mode48;           // +0x48
    uint32_t pad_4c;            // +0x4c
    volatile long m_refCount;   // +0x50
};
static_assert(offsetof(SoundOwnerSub278, m_mode48) == 0x48, "SoundOwnerSub278::m_mode48");
static_assert(offsetof(SoundOwnerSub278, m_refCount) == 0x50, "SoundOwnerSub278::m_refCount");

struct ListenerData {
    uint8_t pad_00[0x30];
    __m128 m_v30;               // +0x30
    uint8_t pad_40[0xa0];       // +0x40..+0xdf
    __m128 m_vE0;               // +0xe0
    __m128 m_vF0;               // +0xf0
    __m128 m_v100;              // +0x100
    __m128 m_v110;              // +0x110
    __m128 m_v120;              // +0x120
    uint8_t pad_130[0x30];      // +0x130..+0x15f
    float m_f160;               // +0x160
    float m_f164;               // +0x164
    float m_f168;               // +0x168
    float m_f16c;               // +0x16c
    float m_f170;               // +0x170
    float m_f174;               // +0x174
    uint32_t pad_178;           // +0x178
    float m_f17c;               // +0x17c
};
static_assert(sizeof(ListenerData) == 0x180, "ListenerData size");
static_assert(offsetof(ListenerData, m_v30) == 0x30, "ListenerData::m_v30");
static_assert(offsetof(ListenerData, m_vE0) == 0xe0, "ListenerData::m_vE0");
static_assert(offsetof(ListenerData, m_f160) == 0x160, "ListenerData::m_f160");
static_assert(offsetof(ListenerData, m_f170) == 0x170, "ListenerData::m_f170");

struct ISpatialCalc {
    virtual void vfn_00() = 0;  // +0x00
    virtual void vfn_08() = 0;  // +0x08
    virtual void vfn_10() = 0;  // +0x10
    virtual void vfn_18() = 0;  // +0x18
    virtual void vfn_20() = 0;  // +0x20
    virtual void vfn_28() = 0;  // +0x28
    virtual bool vfn_30(uint32_t a1, float a2) = 0; // +0x30
    virtual void vfn_38() = 0;  // +0x38
    virtual float vfn_40(uint32_t bus) = 0; // +0x40
    virtual void vfn_48() = 0;  // +0x48
    virtual void vfn_50() = 0;  // +0x50
    virtual void vfn_58(uint32_t a1, const __m128* a2, const __m128* a3, float a4) = 0; // +0x58
    virtual void vfn_60(uint32_t a1, const __m128* a2, const __m128* a3, const __m128* a4, const __m128* a5, float a6) = 0; // +0x60
    virtual void vfn_68(uint32_t bus, void* a2, float* out, float lfe, bool flag) = 0; // +0x68
    virtual void vfn_70(uint32_t bus, void* a2, float* out, float lfe, float trackDelay, bool isSpread) = 0; // +0x70
    virtual void vfn_78(uint32_t bus, void* a2, float* out, float lfe, bool flag, bool isSpread) = 0; // +0x78
    virtual void vfn_80(uint32_t bus, void* a2, float spread, float* out, float lfe, float trackDelay, bool isSpread) = 0; // +0x80
    virtual void vfn_88(uint32_t bus, void* a2, float spread, float* out, float lfe, bool flag, bool isSpread) = 0; // +0x88
    virtual void vfn_90(uint32_t bus, void* a2, float spread, float* out, float lfe, float trackDelay, bool is71, bool isSpread) = 0; // +0x90
    virtual void vfn_98(uint32_t bus, void* a2, float spread, float* out, float lfe, bool flag, bool is71, bool isSpread) = 0; // +0x98
    virtual bool vfn_a0(uint32_t a1) = 0; // +0xa0
    virtual float vfn_a8(uint32_t a1, const __m128* a2, const __m128* a3, float a4, float a5) = 0; // +0xa8
    virtual float vfn_b0(uint32_t a1, float a2, float a3) = 0; // +0xb0
    virtual bool vfn_b8(uint32_t bus) = 0; // +0xb8
    virtual void vfn_c0(uint32_t bus, const __m128* pos, void* a3, uint32_t deltaSamples, uint32_t a5) = 0; // +0xc0
    virtual void vfn_c8(uint32_t bus, float* outDelay, float* outCutoff, bool flag) = 0; // +0xc8

    uint8_t pad_08[0x40];
    int32_t m_mode48;           // +0x48
};
static_assert(offsetof(ISpatialCalc, m_mode48) == 0x48, "ISpatialCalc::m_mode48");

struct CompressorBusInfo {
    float f00;                  // +0x00
    float f04;                  // +0x04
    uint8_t pad_08[0x78];       // +0x08..+0x7f
    float f80;                  // +0x80
    float f84;                  // +0x84
};
static_assert(offsetof(CompressorBusInfo, f84) == 0x84, "CompressorBusInfo::f84");

struct VoiceCmdPacket;
struct VoiceCmdState {
    void RequestFadeOut(VoiceCmdPacket* pkt, float fadeSec); // 0x1403883d0 (ktsl2_bank_playback)
    void RequestPause(VoiceCmdPacket* pkt);                  // 0x140388400 (ktsl2_bank_playback)
    void RequestResume(VoiceCmdPacket* pkt);                 // 0x140388420 (ktsl2_bank_playback)
    void RequestStop(VoiceCmdPacket* pkt);                   // 0x140388440 (ktsl2_bank_playback)
};

struct VoiceSubItem {
    void* m_vtable;             // +0x00
    VoiceSubItem* m_prev;       // +0x08
    VoiceSubItem* m_next;       // +0x10
    uint32_t m_trackIdx;        // +0x18
    uint32_t m_pad1c;           // +0x1c
    uint8_t pad_20[0x08];       // +0x20
    uintptr_t m_addr28;         // +0x28
    union {
        uint32_t m_flags30;     // +0x30
        struct {
            bool m_active30;    // +0x30
            bool m_paused31;    // +0x31
            bool m_stopped32;   // +0x32
            uint8_t m_pad33;    // +0x33
        };
    };
    float m_progress34;         // +0x34
    uint32_t m_u38;             // +0x38
    union {
        uint32_t m_u3c;         // +0x3c
        float m_f3c;            // +0x3c
    };

    void SetStopFlag(void* slot) {
        reinterpret_cast<VoiceCmdState*>(this)->RequestStop(reinterpret_cast<VoiceCmdPacket*>(slot));
    }
    void SetFadeStop(void* slot, float fade) {
        reinterpret_cast<VoiceCmdState*>(this)->RequestFadeOut(reinterpret_cast<VoiceCmdPacket*>(slot), fade);
    }
    void SetPause(void* slot) {
        reinterpret_cast<VoiceCmdState*>(this)->RequestPause(reinterpret_cast<VoiceCmdPacket*>(slot));
    }
    void SetResume(void* slot) {
        reinterpret_cast<VoiceCmdState*>(this)->RequestResume(reinterpret_cast<VoiceCmdPacket*>(slot));
    }
};
static_assert(offsetof(VoiceSubItem, m_prev) == 0x08, "VoiceSubItem::m_prev");
static_assert(offsetof(VoiceSubItem, m_next) == 0x10, "VoiceSubItem::m_next");
static_assert(offsetof(VoiceSubItem, m_trackIdx) == 0x18, "VoiceSubItem::m_trackIdx");
static_assert(offsetof(VoiceSubItem, m_addr28) == 0x28, "VoiceSubItem::m_addr28");
static_assert(offsetof(VoiceSubItem, m_active30) == 0x30, "VoiceSubItem::m_active30");
static_assert(offsetof(VoiceSubItem, m_progress34) == 0x34, "VoiceSubItem::m_progress34");

struct MixBusOut {
    int32_t busIdx;             // +0x00
    uint32_t chCount;           // +0x04
    float f08;                  // +0x08
    float gains[8];             // +0x0c..+0x2b
};
static_assert(sizeof(MixBusOut) == 0x2c, "MixBusOut size");

struct VoiceCmdSlot {
    uint32_t flags;             // +0x00
    uint32_t pad_04;            // +0x04
    uint32_t codec;             // +0x08
    uint32_t u0c;               // +0x0c
    uint32_t sampleRate;        // +0x10
    uint32_t pad_14;            // +0x14
    const void* dataPtr;        // +0x18
    uint32_t dataSize;          // +0x20
    uint32_t totalSamples;      // +0x24
    uint32_t startOffset;       // +0x28
    uint32_t curPos;            // +0x2c
    uint32_t loopStart;         // +0x30
    uint32_t u34;               // +0x34
    uint64_t u38;               // +0x38
    uint32_t delaySamples;      // +0x40
    uint16_t extra44;           // +0x44
    uint16_t extra46;           // +0x46
    uint16_t extra48;           // +0x48
    uint16_t extra4a;           // +0x4a
    uint32_t extra4c;           // +0x4c
    uint32_t u50;               // +0x50
    float pitchRatio;           // +0x54
    uint32_t busCount;          // +0x58
    uint32_t pad_5c;            // +0x5c
    MixBusOut* buses;           // +0x60
    uint32_t maxBuses;          // +0x68
    uint32_t pad_6c;            // +0x6c
    float lpf;                  // +0x70
    float hpf;                  // +0x74
};
static_assert(sizeof(VoiceCmdSlot) == 0x78, "VoiceCmdSlot size");

struct MixerGainCfg {
    uint8_t pad_00[0xa84];
    float m_fA84;               // +0xa84
    float m_fA88;               // +0xa88
};

struct LayerEnvCtx {
    IEnvelope* env;             // +0x00
    float f08;                  // +0x08
    float f0c;                  // +0x0c
    float f10;                  // +0x10
    uint32_t u14;               // +0x14
    float f18;                  // +0x18
    float f1c;                  // +0x1c
    float f20;                  // +0x20
};
static_assert(sizeof(LayerEnvCtx) == 0x28, "LayerEnvCtx size");

// External compressor add-entry helper (0x140410520 in ktsl2_platform_audio)
struct CompressorItemTarget;
struct DynamicRangeCompressor {
    bool AddEntry(void* a, CompressorItemTarget* b, float energy, float score); // 0x140410520
};
struct DynamicRangeCompressorFwd {
    bool AddEntry(SoundOwner* owner, SoundNodeBase* node, float score, float energy) {
        return reinterpret_cast<DynamicRangeCompressor*>(this)->AddEntry(
            owner, reinterpret_cast<CompressorItemTarget*>(node), score, energy);
    }
};

struct TrackSub4C {
    union {
        uint32_t f00;
        struct {
            uint8_t busIdx;     // +0x00
            uint8_t chCount;    // +0x01
            uint16_t pad02;     // +0x02
        };
    };
    uint32_t f04;               // +0x04
    union {
        uint32_t f08;           // +0x08
        float gain08;           // +0x08
    };
    union {
        uint32_t f0c[16];       // +0x0c
        float weights[16];      // +0x0c
    };

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    TrackSub4C() : busIdx(0xff), chCount(0), pad02(0), f04(0), f08(0) {
        for (uint32_t i = 0; i < 16; ++i) {
            f0c[i] = 0;
        }
    }
};
static_assert(sizeof(TrackSub4C) == 0x4c, "TrackSub4C size");

struct VoiceTrackSlotA {
    float f00;              // +0x00
    float f04;              // +0x04
    float f08;              // +0x08
    float f0c;              // +0x0c
    float f10;              // +0x10
    uint32_t pad14;         // +0x14
    TrackSub4C* subs;       // +0x18
    uint8_t subCount;       // +0x20
    uint8_t b21;            // +0x21
    uint8_t b22;            // +0x22
    uint8_t b23;            // +0x23
    uint32_t u24;           // +0x24
    union { uint32_t u28; float f28; }; // +0x28
    union { uint32_t u2c; float f2c; }; // +0x2c

    VoiceTrackSlotA(void* buf, uint32_t count); // 0x1403949a0
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(VoiceTrackSlotA) == 0x30, "VoiceTrackSlotA size");

struct VoiceTrackSlotB {
    float f00;              // +0x00
    float f04;              // +0x04
    float f08;              // +0x08
    float f0c;              // +0x0c
    float f10;              // +0x10
    uint32_t pad14;         // +0x14
    TrackSub4C* subs;       // +0x18
    uint8_t subCount;       // +0x20
    uint8_t b21;            // +0x21
    uint8_t b22;            // +0x22
    uint8_t b23;            // +0x23
    uint32_t u24;           // +0x24
    union { uint32_t u28; float f28; }; // +0x28
    union { uint32_t u2c; float f2c; }; // +0x2c

    VoiceTrackSlotB(void* buf, uint32_t count); // 0x140394a70
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(VoiceTrackSlotB) == 0x30, "VoiceTrackSlotB size");

struct TrackDelayState {
    float value;        // +0x00
    float f04;          // +0x04
};
static_assert(sizeof(TrackDelayState) == 0x08, "TrackDelayState size");

struct SubEntry12 {
    float f00;          // +0x00
    float f04;          // +0x04
    float f08;          // +0x08

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}

    SubEntry12() : f00(0.0f), f04(0.0f), f08(0.0f) {}
};
static_assert(sizeof(SubEntry12) == 0x0c, "SubEntry12 size");

// Envelope hierarchy (vtables 0x1405cb6e8, 0x1405cb708, 0x1405cb728)
class IEnvelope {
public:
    virtual ~IEnvelope() {}
    virtual float CalcVolume(float dist, float rolloff, int32_t mode, float maxDist, float minDist) = 0;
    virtual void CalcAirAbsorption(float dist, float rolloff, int32_t mode, float maxDist, float minDist, float airParam, float* out0, float* out1) = 0;

    float Eval(float dist, float f0c, uint32_t u14, float f18, float f1c) {
        return CalcVolume(dist, f0c, static_cast<int32_t>(u14), f18, f1c);
    }
    void GetEnd(float dist, float f10, uint32_t u14, float f18, float f1c, float f20, float* out0, float* out1) {
        CalcAirAbsorption(dist, f10, static_cast<int32_t>(u14), f18, f1c, f20, out0, out1);
    }
};
static_assert(sizeof(IEnvelope) == 0x08, "IEnvelope size");

class InverseAttenuation : public IEnvelope {
public:
    float m_f08;        // +0x08
    float m_f0c;        // +0x0c
    float m_f10;        // +0x10
    float m_f14;        // +0x14
    union { uint32_t m_u18; float m_f18; }; // +0x18
    uint32_t m_pad1c;   // +0x1c

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*, size_t) {}

    InverseAttenuation() : m_f08(1.0f), m_f0c(1.0f), m_f10(1.0f), m_f14(0.0f), m_u18(0) {}
    virtual ~InverseAttenuation() {}
    virtual float CalcVolume(float dist, float rolloff, int32_t mode, float maxDist, float minDist); // 0x14043fb50 (ktsl2_codec_buffers)
    virtual void CalcAirAbsorption(float dist, float rolloff, int32_t mode, float maxDist, float minDist, float airParam, float* out0, float* out1); // 0x14043fcc0 (ktsl2_codec_buffers)
};
static_assert(sizeof(InverseAttenuation) == 0x20, "InverseAttenuation size");
typedef InverseAttenuation EnvelopeA;

class CurveAttenuation : public IEnvelope {
public:
    const void* m_data; // +0x08

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*, size_t) {}

    explicit CurveAttenuation(const void* data) : m_data(data) {}
    virtual ~CurveAttenuation() {}
    virtual float CalcVolume(float dist, float rolloff, int32_t mode, float maxDist, float minDist); // 0x14043faa0 (ktsl2_codec_buffers)
    virtual void CalcAirAbsorption(float dist, float rolloff, int32_t mode, float maxDist, float minDist, float airParam, float* out0, float* out1); // 0x14043fca0 (ktsl2_codec_buffers)
};
static_assert(sizeof(CurveAttenuation) == 0x10, "CurveAttenuation size");
typedef CurveAttenuation EnvelopeB;

// Parameter ramp interpolator (0x1403b02d0)
struct ParamRamp {
    int32_t m_curveType;    // +0x00
    float m_current;        // +0x04
    float m_start;          // +0x08
    float m_target;         // +0x0c
    uint32_t m_elapsed;     // +0x10
    uint32_t m_duration;    // +0x14
    float m_curvePower;     // +0x18

    float Step(uint32_t deltaSamples);
};
static_assert(sizeof(ParamRamp) == 0x1c, "ParamRamp size");

// Circular sample counter range check (0x1403a47e0)
struct SampleRangeTimer {
    uint32_t pad_00;        // +0x00
    uint32_t m_curCount;    // +0x04
    uint32_t pad_08;        // +0x08
    uint32_t m_start;       // +0x0c
    uint32_t pad_10;        // +0x10
    uint32_t m_hits;        // +0x14
    uint32_t pad_18;        // +0x18
    uint32_t m_maxSeen;     // +0x1c
    uint32_t pad_20;        // +0x20
    uint32_t m_length;      // +0x24

    int32_t CheckRange(uint32_t curSample) const;
};

// Intrusive tree node (vtable 0x1405c5ec0, size 0x28)
template <typename T>
class IntrusiveTreeNode {
public:
    T* m_parent;        // +0x08
    T* m_firstChild;    // +0x10
    T* m_prevSibling;   // +0x18
    T* m_nextSibling;   // +0x20

    IntrusiveTreeNode()
        : m_parent(NULL), m_firstChild(NULL), m_prevSibling(NULL), m_nextSibling(NULL) {}
    virtual ~IntrusiveTreeNode() {}

    bool HasDescendant(const T* target) const;
};

template <typename T>
class IntrusiveTree {
public:
    virtual ~IntrusiveTree() {}
    T* m_root;          // +0x08

    bool Contains(const T* target) const;
    bool Remove(T* node);
};

// Secondary base subobject of SoundOwner at +0x48 (vtable 0x1405c6270)
struct SoundPlayerImpl {
    virtual ~SoundPlayerImpl() {}                                   // [0] +0x00
    virtual void vfn_01() {}                                        // [1] +0x08
    virtual void SetParam(uint32_t id, float val) = 0;              // [2] +0x10 (the instances override the four slots)
    virtual int32_t DispatchVfn38(uint32_t a1) = 0;                 // [3] +0x18
    virtual void vfn_04() {}                                        // [4] +0x20
    virtual int32_t GetPlaybackPos(float* out1, uint32_t* out2) = 0;// [5] +0x28
    virtual int32_t GetPlaybackSample(uint32_t* out1) = 0;          // [6] +0x30

    uint8_t pad_08[0x10];           // +0x08..+0x17 (SoundOwner +0x50..+0x5f)
    int32_t m_state;                // +0x18 (SoundOwner +0x60)
    union {
        uint32_t m_flags;           // +0x1c (SoundOwner +0x64)
        struct {
            uint32_t m_flagsLo : 9;
            uint32_t m_hasTrackDelay : 1;
            uint32_t m_flagBit10 : 1;
            uint32_t m_flagsHi : 21;
        };
    };
    uint8_t pad_20[0x08];           // +0x20..+0x27 (SoundOwner +0x68..+0x6f)
    RefCountedAsset* m_asset;       // +0x28 (SoundOwner +0x70)
    union {
        uint16_t m_flags78_16;      // +0x30 (SoundOwner +0x78)
        uint8_t m_flags78;          // +0x30 (SoundOwner +0x78)
    };
    uint8_t m_pad7a[2];             // +0x32..+0x33
    uint32_t m_u7c;                 // +0x34 (SoundOwner +0x7c)
    uint32_t m_u80;                 // +0x38 (SoundOwner +0x80)
    uint8_t pad_3c[0x6c];           // +0x3c..+0xa7 (SoundOwner +0x84..+0xef)
    uint32_t m_trackCount;          // +0xa8 (SoundOwner +0xf0)
    uint32_t pad_ac;                // +0xac (SoundOwner +0xf4)
    const uint8_t* m_trackBusMap;   // +0xb0 (SoundOwner +0xf8)
    float m_f100;                   // +0xb8 (SoundOwner +0x100)
    uint32_t m_u104;                // +0xbc (SoundOwner +0x104)
    float m_f108[4];                // +0xc0..+0xcf (SoundOwner +0x108..+0x117)
    float m_f118;                   // +0xd0 (SoundOwner +0x118)
    uint32_t pad_d4;                // +0xd4 (SoundOwner +0x11c)
    AssetHolder58 m_holder120;      // +0xd8..+0x12f (SoundOwner +0x120..+0x177)
    AssetHolder58 m_holder178;      // +0x130..+0x187 (SoundOwner +0x178..+0x1cf)
    AssetHolderA8 m_holder1d0;      // +0x188..+0x22f (SoundOwner +0x1d0..+0x277)
    SoundOwnerSub278* m_p278;       // +0x230 (SoundOwner +0x278)
    uint8_t pad_238[0x10];          // +0x238..+0x247
    float m_f290;                   // +0x248 (SoundOwner +0x290)
    uint32_t pad_24c;               // +0x24c (SoundOwner +0x294)
    OwnerRamp20 m_ramp298;          // +0x250..+0x26f (SoundOwner +0x298..+0x2b7)
    int32_t m_i2b8;                 // +0x270 (SoundOwner +0x2b8)
    int32_t m_i2bc;                 // +0x274 (SoundOwner +0x2bc)
    float m_f2c0;                   // +0x278 (SoundOwner +0x2c0)
    uint32_t pad_27c;               // +0x27c (SoundOwner +0x2c4)
    uint32_t m_frameCounter;        // +0x280 (SoundOwner +0x2c8)
    uint32_t m_u2cc;                // +0x284 (SoundOwner +0x2cc)
    uint32_t m_u2d0;                // +0x288 (SoundOwner +0x2d0)
    uint8_t pad_28c[0x64];          // +0x28c..+0x2ef
    bool m_b338;                    // +0x2f0 (SoundOwner +0x338)
    bool m_b339;                    // +0x2f1 (SoundOwner +0x339)
    uint8_t pad_2f2[6];             // +0x2f2..+0x2f7
    IntrusiveTree<SoundNodeBase> m_tree; // +0x2f8 (SoundOwner +0x340, m_root at +0x300 / +0x348)

    void GetSnapshot(void* out) const;   // 0x1403939b0 (ktsl2_bank_playback)
    void UpdateSnapshot();               // 0x140394690 (ktsl2_bank_playback)
};
static_assert(offsetof(SoundPlayerImpl, m_state) == 0x18, "SoundPlayerImpl::m_state");
static_assert(offsetof(SoundPlayerImpl, m_tree) == 0x2f8, "SoundPlayerImpl::m_tree");

struct SoundOwnerBase0 {
    virtual ~SoundOwnerBase0() {}
    uint8_t pad_08[0x40];
};
static_assert(sizeof(SoundOwnerBase0) == 0x48, "SoundOwnerBase0 size");

// SoundOwner is ktsl2_engine_core's SfxSoundInstance. Its player-slot overrides are defined in this TU, which sees
// only the instance's SoundPlayerImpl subobject (SoundOwner +0x48): MSVC passes `this` as that subobject to an
// override of a secondary base's virtual, so the view below compiles them with the instance's names and code.
struct __declspec(novtable) SfxSoundInstance : SoundPlayerImpl {
    virtual void SetParam(uint32_t id, float val);                  // [2] 0x1403ad4c0
    virtual int32_t DispatchVfn38(uint32_t a1);                     // [3] 0x1403ad850
    virtual int32_t GetPlaybackPos(float* out1, uint32_t* out2);    // [5] 0x1403a6360
    virtual int32_t GetPlaybackSample(uint32_t* out1);              // [6] 0x1403a61c0
};

struct SoundOwner : public SoundOwnerBase0, public SoundPlayerImpl {
    int32_t StartPlay(uint32_t sampleRate, void* rng, RefCountedAsset** outP270, SoundOwnerSub278** outP278, AssetBankMap* overrideBank); // 0x140396fe0
    void ApplyCompressor(void** compressors);                       // 0x140399d40
    int32_t CommitAudioParams(uint32_t sampleRate, RefCountedAsset** outP270, SoundOwnerSub278** outP278, uint32_t busMask, bool flag1, bool flag2); // 0x140399e00
    int32_t CheckFadeOutDone(void* a1);                             // 0x1403a4830
    int32_t FlushPendingParams(RefCountedAsset** out1, SoundOwnerSub278** out2); // 0x1403a59f0
    bool DestroyNodeSubtree(SoundNodeBase* node);                   // 0x1403a5fd0
    int32_t Cleanup(RefCountedAsset** outAsset, RefCountedAsset** outP270, SoundOwnerSub278** outP278); // 0x1403a6040
    SoundNodeBase* FindActiveVoiceNode();                           // 0x1403a6590
    const SoundNodeBase* FindActiveVoiceNode() const;               // 0x1403a6630
    uint32_t GetAssetId() const;                                    // 0x1403a6810
    int32_t GetInfo(uint32_t* outA, bool* outB, uint32_t* outC) const; // 0x1403a6830
    float CalcPriority(CompressorBusInfo** buses) const;            // 0x1403a6870
    float CalcNodePriority(CompressorBusInfo** buses, SoundNodeBase* node) const; // 0x1403a69d0
    int32_t StopAll(void* a1, bool immediate);                      // 0x1403a7140
    int32_t StopNode(SoundNodeBase* node, void* a1, bool immediate);// 0x1403a7260
    int32_t ReleaseAssets();                                        // 0x1403a7590
    int32_t ReleaseUnusedBanks(AssetBankMap* bankMap, AssetFreeList* freeList); // 0x1403a77c0
    bool CheckMemorySafe(uintptr_t start, uintptr_t end) const;     // 0x1403a79f0
    void ApplySpatialAndFilters(const ListenerData* listeners, CompressorBusInfo** buses, void* a4, void* a5, void* a6, uint32_t deltaSamples, uint32_t a8, uint32_t a9); // 0x1403a7e00
    int32_t Update(uint32_t sampleRate, const ListenerData* listeners, EnvBudget* budget, void* envObj, uint32_t curSample, uint32_t deltaSamples, float a7, float a8, void* a9, AssetBankMap* overrideBank); // 0x1403a8500
    int32_t ProcessVoices(void* a1, void* a2, void* a3, uint32_t a4, bool a5); // 0x1403aa2d0
    int32_t DispatchVfn11All(void* a1, uint32_t a2, uint32_t a3);   // 0x1403afd70
    int32_t DispatchVfn11Node(SoundNodeBase* node, void* a1, uint32_t a2, uint32_t a3); // 0x1403afe20
};
static_assert(offsetof(SoundOwner, m_state) == 0x60, "SoundOwner::m_state");
static_assert(offsetof(SoundOwner, m_flags) == 0x64, "SoundOwner::m_flags");
static_assert(offsetof(SoundOwner, m_asset) == 0x70, "SoundOwner::m_asset");
static_assert(offsetof(SoundOwner, m_trackCount) == 0xf0, "SoundOwner::m_trackCount");
static_assert(offsetof(SoundOwner, m_p278) == 0x278, "SoundOwner::m_p278");
static_assert(offsetof(SoundOwner, m_f290) == 0x290, "SoundOwner::m_f290");
static_assert(offsetof(SoundOwner, m_frameCounter) == 0x2c8, "SoundOwner::m_frameCounter");
static_assert(offsetof(SoundOwner, m_b338) == 0x338, "SoundOwner::m_b338");
static_assert(offsetof(SoundOwner, m_tree) == 0x340, "SoundOwner::m_tree");

struct PlayRestartParam {
    int32_t loopCount;  // +0x00
    float playTime;     // +0x04
};

// Base sound node (vtable 0x1405c5ed0, size 0x40)
class SoundNodeBase : public IntrusiveTreeNode<SoundNodeBase> {
public:
    SoundOwner* m_owner;    // +0x28
    int32_t m_state;        // +0x30
    float m_field34;        // +0x34
    int32_t m_field38;      // +0x38
    uint32_t m_pad3c;       // +0x3c

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*, size_t) {}

    explicit SoundNodeBase(SoundOwner* owner)
        : m_owner(owner), m_state(0), m_field34(0.0f), m_field38(0) {}

    virtual ~SoundNodeBase() {}                                                         // [0]  +0x00
    virtual const void* GetData() const { return NULL; }                                // [1]  +0x08
    // FUNCTION: KTSL2 0x140333600
    virtual uint32_t vfn_02() const { return 0; }                                       // [2]  +0x10
    // FUNCTION: KTSL2 0x140312d90
    virtual bool vfn_03(IntrusiveList<VoiceSubItem>* list, uint32_t a2, uint32_t a3) { return false; } // [3]  +0x18
    // FUNCTION: KTSL2 0x1403311d0
    virtual uint32_t vfn_04() const { return 0; }                                       // [4]  +0x20
    // FUNCTION: KTSL2 0x140334720
    virtual uint32_t vfn_05() const { return 0; }                                       // [5]  +0x28
    // FUNCTION: KTSL2 0x140332220
    virtual uint32_t vfn_06() const { return 0; }                                       // [6]  +0x30
    virtual float vfn_07(void* a1);                                                     // [7]  +0x38 (0x1403a6fb0)
    virtual bool vfn_08();                                                              // [8]  +0x40 (0x1403a70f0)
    virtual int32_t vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6); // [9] +0x48 (0x140399a60)
    virtual int32_t vfn_10(void* a1);                                                   // [10] +0x50 (0x1403a74d0)
    virtual int32_t vfn_11(void* a1, uint32_t a2, uint32_t a3);                         // [11] +0x58 (0x1403b0220)
    virtual int32_t vfn_12(void* a1, uint32_t a2, float a3, uint32_t a4);               // [12] +0x60 (0x1403afc30)
    // FUNCTION: KTSL2 0x140336aa0
    virtual int32_t GetState() const { return m_state; }                                // [13] +0x68
    // FUNCTION: KTSL2 0x140332bc0
    virtual float GetField34() const { return m_field34; }                              // [14] +0x70
    virtual int32_t vfn_15(float a1, float a2);                                         // [15] +0x78 (0x1403af440)
    virtual int32_t vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7) = 0; // [16] +0x80
    virtual int32_t vfn_17(uint32_t a1, float a2, void* a3, float a4);                  // [17] +0x88 (0x1403aa1d0)
    virtual int32_t vfn_18();                                                           // [18] +0x90 (0x1403a9530)
    virtual int32_t vfn_19(void* a1, float a2);                                         // [19] +0x98 (0x1403a5520)
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2); // [20] +0xa0 (0x14039c020)
    virtual int32_t vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2); // [21] +0xa8 (0x14039dc00)
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // [22] +0xb0 (0x1403a0740)
    virtual int32_t vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // [23] +0xb8 (0x1403a3760)
    virtual int32_t vfn_24(float a1);                                                   // [24] +0xc0 (0x1403a3d40)
    virtual int32_t vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6); // [25] +0xc8 (0x1403a46a0)
    virtual int32_t vfn_26(float a1, float a2);                                         // [26] +0xd0 (0x1403b0cb0)
    virtual int32_t vfn_27(float a1, float a2, bool a3);                                // [27] +0xd8 (0x1403b08b0)
    virtual void vfn_28(uint32_t a1, void* a2);                                         // [28] +0xe0 (0x140399ce0)
    virtual void vfn_29(uint32_t a1, float a2, float a3, float a4);                     // [29] +0xe8 (0x14039a410)
    virtual void vfn_30(float a1);                                                      // [30] +0xf0 (0x1403a7da0)
    // FUNCTION: KTSL2 0x140314600
    virtual int32_t vfn_31(void* a1) { return -39; }                                    // [31] +0xf8
    // FUNCTION: KTSL2 0x14036c820
    virtual int32_t vfn_32(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6) { return -28; } // [32] +0x100
    // FUNCTION: KTSL2 0x1403798d0
    virtual int32_t vfn_33(uint32_t a1, void* a2, void* a3, bool a4) { return -28; }    // [33] +0x108
    // FUNCTION: KTSL2 0x14033cda0
    virtual bool vfn_34(uintptr_t start, uintptr_t end) { return true; }                // [34] +0x110
    virtual int32_t vfn_35();                                                           // [35] +0x118 (0x1403a7680)
    virtual RefCountedAsset* vfn_36() { return NULL; }                                  // [36] +0x120
    virtual void vfn_37(uint32_t a1, float a2);                                         // [37] +0x128 (0x1403ad6a0)
    virtual int32_t vfn_38(uint32_t a1);                                                // [38] +0x130 (0x1403adaa0)
    virtual bool vfn_39(float* out1, uint32_t* out2);                                   // [39] +0x138 (0x1403a64f0)
    virtual bool vfn_40(uint32_t* out1);                                                // [40] +0x140 (0x1403a62f0)
    virtual void vfn_41(bool a1);                                                       // [41] +0x148 (0x1403a5f70)
};
static_assert(sizeof(SoundNodeBase) == 0x40, "SoundNodeBase size");

struct RootCondData {
    uint8_t flag0 : 1;  // +0x00 bit 0
    uint8_t invert : 1; // +0x00 bit 1
    uint8_t pad01[3];
    uint32_t paramId;   // +0x04
    float minVal;       // +0x08
    float maxVal;       // +0x0c
};

struct RootCondEntry {
    const RootCondData* data; // +0x00
    bool active;              // +0x08
    uint8_t pad09[7];
};
static_assert(sizeof(RootCondEntry) == 0x10, "RootCondEntry size");

struct RootNodeData {
    uint8_t pad_00[0x0c];
    uint32_t flags;     // +0x0c
    uint8_t pad_10[0x08];
    float loopStart;    // +0x18
    float loopEnd;      // +0x1c (also uint32_t at +0x1c in vfn_09)
};

// Root sound node (vtable 0x1405c6078)
class SoundNodeRoot : public SoundNodeBase {
public:
    const RootNodeData* m_data; // +0x40
    uint64_t m_rngState;        // +0x48
    int32_t m_loopCount;        // +0x50
    bool m_loopActive;          // +0x54
    uint8_t m_pad55[3];
    uint32_t m_condCount;       // +0x58
    uint32_t m_pad5c;
    RootCondEntry* m_conds;     // +0x60

    virtual int32_t vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6); // 0x140397750
    virtual int32_t vfn_10(void* a1);                                                   // 0x1403a7380
    virtual int32_t vfn_12(void* a1, uint32_t a2, float a3, uint32_t a4);               // 0x1403af9a0
    virtual int32_t vfn_15(float a1, float a2);                                         // 0x1403aea80
    virtual int32_t vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7); // 0x1403b1420
    virtual int32_t vfn_17(uint32_t a1, float a2, void* a3, float a4);                  // 0x1403a98f0
    virtual int32_t vfn_18();                                                           // 0x1403a94f0
    virtual int32_t vfn_19(void* a1, float a2);                                         // 0x1403a4b10
    virtual void vfn_37(uint32_t a1, float a2);                                         // 0x1403ad520
};

struct Node1Data {
    uint8_t pad_00[0x0c];
    uint32_t flags;             // +0x0c
    uint8_t pad_10[0x38];
    uint32_t envOffset;         // +0x48
    uint32_t pad_4c;            // +0x4c
    uint32_t paramCount;        // +0x50
    uint32_t paramTableOffset;  // +0x54
};

// Concrete Node 1 (vtable 0x1405cb748, size 0xe8)
class SoundNodeLayer : public SoundNodeBase {
public:
    const Node1Data* m_data;    // +0x40
    RefCountedAsset* m_asset;   // +0x48
    uint32_t m_paramCount;      // +0x50
    uint32_t m_pad54;           // +0x54
    ParamEntry* m_params;       // +0x58
    union {
        uint64_t m_f60;         // +0x60
        struct {
            uint32_t m_u60;     // +0x60
            float m_f64;        // +0x64
        };
    };
    float m_f68;                // +0x68
    float m_f6c;                // +0x6c
    float m_f70;                // +0x70
    union { uint32_t m_f74; float m_f74_f; }; // +0x74
    union { uint32_t m_f78; float m_f78_f; }; // +0x78
    union { uint32_t m_f7c; float m_f7c_f; }; // +0x7c
    union { uint32_t m_f80; float m_f80_f; }; // +0x80
    float m_f84;                // +0x84
    uint32_t m_u88;             // +0x88
    uint32_t m_f8c;             // +0x8c
    uint32_t m_f90;             // +0x90
    uint32_t m_f94;             // +0x94
    uint32_t m_f98;             // +0x98
    union { uint32_t m_f9c; float m_f9c_f; }; // +0x9c
    union { uint32_t m_fa0; float m_fa0_f; }; // +0xa0
    float m_fa4;                // +0xa4
    IEnvelope* m_env;           // +0xa8
    float m_fb0;                // +0xb0
    float m_fb4;                // +0xb4
    union {
        uint64_t m_fb8;         // +0xb8
        struct {
            uint32_t m_delayTotal; // +0xb8
            uint32_t m_uBC;        // +0xbc
        };
    };
    union {
        uint64_t m_fc0;         // +0xc0
        struct {
            uint32_t m_delayCur;   // +0xc0
            int32_t m_rampType;    // +0xc4
        };
    };
    float m_fc8;                // +0xc8 (ramp.m_current)
    float m_fcc;                // +0xcc (ramp.m_start)
    float m_fd0;                // +0xd0 (ramp.m_target)
    float m_fd4;                // +0xd4 (ramp.m_elapsed as u32)
    union {
        uint64_t m_fd8;         // +0xd8
        struct {
            uint32_t m_rampDur;    // +0xd8
            float m_rampPow;       // +0xdc
        };
    };
    uint32_t m_fe0;             // +0xe0
    bool m_fe4;                 // +0xe4
    bool m_fe5;                 // +0xe5
    uint8_t m_fe6;              // +0xe6
    uint8_t m_padE7;            // +0xe7

    SoundNodeLayer(SoundOwner* owner, const Node1Data* data, RefCountedAsset* asset, void* workBuf, float fParam, uint32_t uParam);
    static uint32_t GetEnvMode(const Node1Data* data);          // 0x1403a7ce0
    static uint32_t GetWorkBufSize(const Node1Data* data);      // 0x1403a93b0
    virtual ~SoundNodeLayer();
    virtual const void* GetData() const;                        // 0x1403a7070
    virtual int32_t vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6); // 0x140395c60
    virtual int32_t vfn_12(void* a1, uint32_t a2, float a3, uint32_t a4); // 0x1403af580
    virtual int32_t vfn_15(float a1, float a2);                 // 0x1403ae7a0
    virtual int32_t vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7); // 0x1403b0d70
    virtual int32_t vfn_17(uint32_t a1, float a2, void* a3, float a4); // 0x1403a96a0
    virtual int32_t vfn_19(void* a1, float a2);                 // 0x1403a4950
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2); // 0x14039a790
    virtual int32_t vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2); // 0x14039c310
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // 0x14039def0
    virtual int32_t vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // 0x1403a08d0
    virtual int32_t vfn_24(float a1);                           // 0x1403a3950
    virtual int32_t vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6); // 0x1403a3de0
    virtual int32_t vfn_26(float a1, float a2);                 // 0x1403b0990
    virtual int32_t vfn_27(float a1, float a2, bool a3);        // 0x1403b0440
    virtual RefCountedAsset* vfn_36();                          // 0x1403a7700
    virtual void vfn_37(uint32_t a1, float a2);                 // 0x1403ad420
    virtual int32_t vfn_38(uint32_t a1);                        // 0x1403ad710
    virtual void vfn_41(bool a1);                               // 0x1403a5770
};
static_assert(sizeof(SoundNodeLayer) == 0xe8, "SoundNodeLayer size");

struct Node3Data {
    uint32_t magic;             // +0x00
    uint8_t pad_04[0x08];
    uint32_t flags;             // +0x0c
    uint8_t pad_10[0x34];
    uint32_t paramCount;        // +0x44
    uint32_t paramTableOffset;  // +0x48
};

// Concrete Node 3 (vtable 0x1405cba78, size 0xc0)
class SoundNodeGroup : public SoundNodeBase {
public:
    const Node3Data* m_data;    // +0x40
    RefCountedAsset* m_asset;   // +0x48
    uint32_t m_paramCount;      // +0x50
    uint32_t m_pad54;           // +0x54
    ParamEntry* m_params;       // +0x58
    union {
        uint64_t m_f60;         // +0x60
        struct {
            uint32_t m_u60;     // +0x60
            float m_f64;        // +0x64
        };
    };
    union {
        uint64_t m_f68;         // +0x68
        struct {
            float m_f68_f;      // +0x68
            uint32_t m_u6c;     // +0x6c
        };
    };
    union {
        uint64_t m_f70;         // +0x70
        struct {
            uint32_t m_u70;     // +0x70
            float m_f74_f;      // +0x74
        };
    };
    union {
        uint64_t m_f78;         // +0x78
        struct {
            float m_f78_f;      // +0x78
            uint32_t m_u7c;     // +0x7c
        };
    };
    float m_f80;                // +0x80
    float m_f84;                // +0x84
    union {
        uint64_t m_f88;         // +0x88
        struct {
            float m_f88_f;      // +0x88
            float m_f8c_f;      // +0x8c
        };
    };
    float m_f90;                // +0x90
    union { uint32_t m_f94; float m_f94_f; }; // +0x94
    uint32_t m_f98;             // +0x98
    uint32_t m_f9c;             // +0x9c
    union { uint32_t m_fa0; float m_fa0_f; }; // +0xa0
    union { uint32_t m_fa4; float m_fa4_f; }; // +0xa4
    uint32_t m_fa8;             // +0xa8
    uint32_t m_fac;             // +0xac
    uint32_t m_fb0;             // +0xb0
    uint32_t m_fb4;             // +0xb4
    bool m_fb8;                 // +0xb8
    uint8_t m_fb9;              // +0xb9
    uint8_t m_padBA[6];         // +0xba

    SoundNodeGroup(SoundOwner* owner, const Node3Data* data, RefCountedAsset* asset, void* workBuf, float fParam);
    static uint32_t GetWorkBufSize(const Node3Data* data);      // 0x1403a9440
    virtual ~SoundNodeGroup() {}
    virtual const void* GetData() const;                        // 0x1403a7090
    virtual bool vfn_08();                                      // 0x1403a70b0
    virtual int32_t vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6); // 0x140397ec0
    virtual int32_t vfn_15(float a1, float a2);                 // 0x1403aedd0
    virtual int32_t vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7); // 0x1403b1d80
    virtual int32_t vfn_17(uint32_t a1, float a2, void* a3, float a4); // 0x1403a9cc0
    virtual int32_t vfn_19(void* a1, float a2);                 // 0x1403a5000
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2); // 0x14039b4e0
    virtual int32_t vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2); // 0x14039d060
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // 0x14039f200
    virtual int32_t vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // 0x1403a21b0
    virtual int32_t vfn_24(float a1);                           // 0x1403a3b20
    virtual int32_t vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6); // 0x1403a4240
    virtual int32_t vfn_26(float a1, float a2);                 // 0x1403b0af0
    virtual int32_t vfn_27(float a1, float a2, bool a3);        // 0x1403b0640
    virtual RefCountedAsset* vfn_36();                          // 0x1403a7760
    virtual void vfn_37(uint32_t a1, float a2);                 // 0x1403ad590
    virtual int32_t vfn_38(uint32_t a1);                        // 0x1403ad920
    virtual void vfn_41(bool a1);                               // 0x1403a5ce0
};
static_assert(sizeof(SoundNodeGroup) == 0xc0, "SoundNodeGroup size");

struct Node4Data {
    uint8_t pad_00[0x0c];
    uint32_t flags;             // +0x0c
};

// Concrete Node 4 (vtable 0x1405cbc10, size 0x130)
class SoundNodeWave : public SoundNodeBase {
public:
    void* m_f40;                            // +0x40
    const Node4Data* m_data;                // +0x48
    RefCountedAsset* m_refA;                // +0x50
    float m_f58;                            // +0x58
    uint32_t m_pad5c;                       // +0x5c
    RefCountedAsset* m_refB;                // +0x60
    bool m_releasedRefA;                    // +0x68
    bool m_b69;                             // +0x69
    bool m_b6a;                             // +0x6a
    bool m_b6b;                             // +0x6b
    uint32_t m_u6c;                         // +0x6c
    uint32_t m_u70;                         // +0x70
    uint32_t m_u74;                         // +0x74
    uint32_t m_u78;                         // +0x78
    uint32_t m_u7c;                         // +0x7c
    IntrusiveList<VoiceSubItem> m_voiceList;// +0x80..+0x9f
    uint32_t m_uA0;                         // +0xa0
    float m_fA4;                            // +0xa4
    union { uint32_t m_uA8; float m_fA8; }; // +0xa8
    union { uint32_t m_uAC; float m_fAC; }; // +0xac
    union { uint32_t m_uB0; float m_fB0; }; // +0xb0
    union { uint32_t m_uB4; float m_fB4; }; // +0xb4
    uint32_t m_uB8;                         // +0xb8
    uint32_t m_uBC;                         // +0xbc
    uint32_t m_uC0;                         // +0xc0
    union { uint32_t m_uC4; float m_fC4; }; // +0xc4
    uint32_t m_uC8;                         // +0xc8
    union { uint32_t m_uCC; float m_fCC; }; // +0xcc
    uint32_t m_uD0;                         // +0xd0
    float m_fD4;                            // +0xd4
    uint32_t m_uD8;                         // +0xd8
    uint32_t m_uDC;                         // +0xdc
    uint32_t m_uE0;                         // +0xe0
    uint32_t m_uE4;                         // +0xe4
    uint32_t m_trackCount;                  // +0xe8
    uint32_t m_subCount;                    // +0xec
    TrackDelayState* m_trackStates;         // +0xf0
    VoiceTrackSlotA* m_tracks;              // +0xf8
    union { uint32_t m_u100; float m_f100; }; // +0x100
    float m_f104;                           // +0x104
    union {
        uint64_t m_u108;                    // +0x108
        struct {
            float m_f108;                   // +0x108
            float m_f10c;                   // +0x10c
        };
    };
    float m_f110;                           // +0x110
    float m_f114;                           // +0x114
    SubEntry12* m_sub12;                    // +0x118
    float m_f120;                           // +0x120
    uint32_t m_u124;                        // +0x124
    bool m_b128;                            // +0x128
    bool m_b129;                            // +0x129
    uint8_t m_b12a;                         // +0x12a
    uint8_t m_pad12b[5];                    // +0x12b

    SoundNodeWave(SoundOwner* owner, void* f40, const Node4Data* data, RefCountedAsset* refA, RefCountedAsset* refB, void* workBuf, uint32_t trackCount, uint32_t subCount);
    static uint32_t GetWorkBufSize(const Node4Data* data, uint32_t trackCount, uint32_t subCount, bool hasTrackDelay); // 0x1403a93e0
    virtual ~SoundNodeWave();
    virtual const void* GetData() const;    // 0x1403a7080
    virtual uint32_t vfn_02() const;        // 0x1403a66d0
    virtual bool vfn_03(IntrusiveList<VoiceSubItem>* list, uint32_t a2, uint32_t a3); // 0x14039a4b0
    virtual uint32_t vfn_04() const;        // 0x1403a61a0
    virtual uint32_t vfn_05() const;        // 0x1403a7050
    virtual uint32_t vfn_06() const;        // 0x1403a6570
    virtual float vfn_07(void* a1);         // 0x1403a6b30
    virtual int32_t vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6); // 0x1403978f0
    virtual int32_t vfn_10(void* a1);       // 0x1403a7390
    virtual int32_t vfn_11(void* a1, uint32_t a2, uint32_t a3); // 0x1403afea0
    virtual int32_t vfn_12(void* a1, uint32_t a2, float a3, uint32_t a4); // 0x1403af9b0
    virtual int32_t vfn_15(float a1, float a2); // 0x1403aeb80
    virtual int32_t vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7); // 0x1403b1840
    virtual int32_t vfn_17(uint32_t a1, float a2, void* a3, float a4); // 0x1403a99f0
    virtual int32_t vfn_18();               // 0x1403a9510
    virtual int32_t vfn_19(void* a1, float a2); // 0x1403a4ce0
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2); // 0x14039ab10
    virtual int32_t vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2); // 0x14039c650
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // 0x14039e100
    virtual int32_t vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // 0x1403a0ba0
    virtual int32_t vfn_24(float a1);       // 0x1403a3ab0
    virtual int32_t vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6); // 0x1403a4020
    virtual int32_t vfn_26(float a1, float a2); // 0x1403b0a90
    virtual int32_t vfn_27(float a1, float a2, bool a3); // 0x1403b05a0
    virtual void vfn_28(uint32_t a1, void* a2); // 0x140399be0
    virtual void vfn_29(uint32_t a1, float a2, float a3, float a4); // 0x14039a240
    virtual void vfn_30(float a1);          // 0x1403a7d60
    virtual int32_t vfn_31(void* a1);       // 0x1403a5670
    virtual int32_t vfn_32(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6); // 0x1403adb20
    virtual int32_t vfn_33(uint32_t a1, void* a2, void* a3, bool a4); // 0x1403b2990
    virtual bool vfn_34(uintptr_t start, uintptr_t end); // 0x1403a7b60
    virtual int32_t vfn_35();               // 0x1403a7620
    virtual RefCountedAsset* vfn_36();      // 0x1403a7730
    virtual int32_t vfn_38(uint32_t a1);    // 0x1403ad8e0
    virtual bool vfn_39(float* out1, uint32_t* out2); // 0x1403a6430
    virtual bool vfn_40(uint32_t* out1);    // 0x1403a6290
    virtual void vfn_41(bool a1);           // 0x1403a5c80

    int32_t BuildMixMatrix(uint32_t trackCount, VoiceCmdSlot* cmd, uint32_t voiceIdx, float gain, bool flag, float scale1, float scale2); // 0x1403aa500
};
static_assert(sizeof(SoundNodeWave) == 0x130, "SoundNodeWave size");
static_assert(offsetof(SoundNodeWave, m_voiceList) == 0x80, "SoundNodeWave::m_voiceList");
static_assert(offsetof(SoundNodeWave, m_uE0) == 0xe0, "SoundNodeWave::m_uE0");
static_assert(offsetof(SoundNodeWave, m_tracks) == 0xf8, "SoundNodeWave::m_tracks");
static_assert(offsetof(SoundNodeWave, m_sub12) == 0x118, "SoundNodeWave::m_sub12");

struct Node2Data {
    uint8_t pad_00[0x0c];
    uint32_t flags;             // +0x0c
    uint8_t pad_10[0x2c];
    uint32_t paramCount;        // +0x3c
    uint32_t paramTableOffset;  // +0x40
};

// Concrete Node 2 (vtable 0x1405cb8e0, size 0x160)
class SoundNodeWaveParam : public SoundNodeBase {
public:
    const Node2Data* m_data;                // +0x40
    RefCountedAsset* m_refA;                // +0x48
    float m_f50;                            // +0x50
    uint32_t m_pad54;                       // +0x54
    RefCountedAsset* m_refB;                // +0x58
    bool m_releasedRefA;                    // +0x60
    bool m_b61;                             // +0x61
    bool m_b62;                             // +0x62
    bool m_b63;                             // +0x63
    uint32_t m_u64;                         // +0x64
    uint32_t m_u68;                         // +0x68
    uint32_t m_u6c;                         // +0x6c
    uint32_t m_u70;                         // +0x70
    uint32_t m_u74;                         // +0x74
    IntrusiveList<VoiceSubItem> m_voiceList;// +0x78..+0x97
    uint32_t m_paramCount;                  // +0x98
    uint32_t m_pad9c;                       // +0x9c
    ParamEntry* m_params;                   // +0xa0
    union {
        uint64_t m_uA8;                     // +0xa8
        struct {
            uint32_t m_uA8_lo;              // +0xa8
            float m_fAC;                    // +0xac
        };
    };
    union {
        uint64_t m_uB0;                     // +0xb0
        struct {
            uint32_t m_uB0_lo;              // +0xb0
            float m_fB4;                    // +0xb4
        };
    };
    uint32_t m_uB8;                         // +0xb8
    float m_fBC;                            // +0xbc
    uint32_t m_uC0;                         // +0xc0
    union { uint32_t m_uC4; float m_fC4; }; // +0xc4
    union { uint32_t m_uC8; float m_fC8; }; // +0xc8
    float m_fCC;                            // +0xcc
    union { uint32_t m_uD0; float m_fD0; }; // +0xd0
    union { uint32_t m_uD4; float m_fD4; }; // +0xd4
    uint32_t m_uD8;                         // +0xd8
    uint32_t m_uDC;                         // +0xdc
    uint32_t m_uE0;                         // +0xe0
    uint32_t m_uE4;                         // +0xe4
    uint32_t m_uE8;                         // +0xe8
    uint32_t m_uEC;                         // +0xec
    uint32_t m_uF0;                         // +0xf0
    uint32_t m_uF4;                         // +0xf4
    uint32_t m_uF8;                         // +0xf8
    union { uint32_t m_uFC; float m_fFC; }; // +0xfc
    uint32_t m_u100;                        // +0x100
    float m_f104;                           // +0x104
    uint32_t m_u108;                        // +0x108
    uint32_t m_u10c;                        // +0x10c
    uint32_t m_u110;                        // +0x110
    uint32_t m_u114;                        // +0x114
    uint32_t m_trackCount;                  // +0x118
    uint32_t m_subCount;                    // +0x11c
    TrackDelayState* m_trackStates;         // +0x120
    VoiceTrackSlotB* m_tracks;              // +0x128
    union { uint32_t m_u130; float m_f130; }; // +0x130
    float m_f134;                           // +0x134
    union { uint32_t m_u138; float m_f138; }; // +0x138
    union { uint32_t m_u13c; float m_f13c; }; // +0x13c
    float m_f140;                           // +0x140
    float m_f144;                           // +0x144
    SubEntry12* m_sub12;                    // +0x148
    float m_f150;                           // +0x150
    uint32_t m_u154;                        // +0x154
    bool m_b158;                            // +0x158
    bool m_b159;                            // +0x159
    uint8_t m_b15a;                         // +0x15a
    uint8_t m_pad15b[5];                    // +0x15b

    SoundNodeWaveParam(SoundOwner* owner, const Node2Data* data, RefCountedAsset* refA, RefCountedAsset* refB, void* workBuf, uint32_t trackCount, uint32_t subCount, float fParam);
    static uint32_t GetEnvMode(const Node2Data* data);          // 0x1403a7d20
    static uint32_t GetWorkBufSize(const Node2Data* data, uint32_t trackCount, uint32_t subCount, bool hasTrackDelay); // 0x1403a9460
    virtual ~SoundNodeWaveParam();
    virtual const void* GetData() const;    // 0x1403a70a0
    virtual uint32_t vfn_02() const;        // 0x1403a6770
    virtual bool vfn_03(IntrusiveList<VoiceSubItem>* list, uint32_t a2, uint32_t a3); // 0x14039a620
    virtual uint32_t vfn_04() const;        // 0x1403a61b0
    virtual uint32_t vfn_05() const;        // 0x1403a7060
    virtual uint32_t vfn_06() const;        // 0x1403a6580
    virtual float vfn_07(void* a1);         // 0x1403a6d70
    virtual bool vfn_08();                  // 0x1403a70d0
    virtual int32_t vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const PlayRestartParam* a6); // 0x140398c50
    virtual int32_t vfn_10(void* a1);       // 0x1403a7430
    virtual int32_t vfn_11(void* a1, uint32_t a2, uint32_t a3); // 0x1403b0060
    virtual int32_t vfn_12(void* a1, uint32_t a2, float a3, uint32_t a4); // 0x1403afaf0
    virtual int32_t vfn_15(float a1, float a2); // 0x1403af0d0
    virtual int32_t vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7); // 0x1403b2270
    virtual int32_t vfn_17(uint32_t a1, float a2, void* a3, float a4); // 0x1403a9ed0
    virtual int32_t vfn_18();               // 0x1403a9520
    virtual int32_t vfn_19(void* a1, float a2); // 0x1403a51c0
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2); // 0x14039b660
    virtual int32_t vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2); // 0x14039d1d0
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // 0x14039f460
    virtual int32_t vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // 0x1403a21d0
    virtual int32_t vfn_24(float a1);       // 0x1403a3c90
    virtual int32_t vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6); // 0x1403a4440
    virtual int32_t vfn_26(float a1, float a2); // 0x1403b0bf0
    virtual int32_t vfn_27(float a1, float a2, bool a3); // 0x1403b0790
    virtual void vfn_28(uint32_t a1, void* a2); // 0x140399c60
    virtual void vfn_29(uint32_t a1, float a2, float a3, float a4); // 0x14039a330
    virtual void vfn_30(float a1);          // 0x1403a7d80
    virtual int32_t vfn_31(void* a1);       // 0x1403a56f0
    virtual int32_t vfn_32(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6); // 0x1403ae160
    virtual int32_t vfn_33(uint32_t a1, void* a2, void* a3, bool a4); // 0x1403b2cc0
    virtual bool vfn_34(uintptr_t start, uintptr_t end); // 0x1403a7ba0
    virtual int32_t vfn_35();               // 0x1403a7650
    virtual RefCountedAsset* vfn_36();      // 0x1403a7790
    virtual void vfn_37(uint32_t a1, float a2); // 0x1403ad630
    virtual int32_t vfn_38(uint32_t a1);    // 0x1403ada60
    virtual bool vfn_39(float* out1, uint32_t* out2); // 0x1403a6490
    virtual bool vfn_40(uint32_t* out1);    // 0x1403a62c0
    virtual void vfn_41(bool a1);           // 0x1403a5e00

    int32_t BuildMixMatrix(uint32_t trackCount, VoiceCmdSlot* cmd, uint32_t voiceIdx, float gain, bool flag, float scale1, float scale2); // 0x1403abc90
};
static_assert(sizeof(SoundNodeWaveParam) == 0x160, "SoundNodeWaveParam size");
static_assert(offsetof(SoundNodeWaveParam, m_voiceList) == 0x78, "SoundNodeWaveParam::m_voiceList");
static_assert(offsetof(SoundNodeWaveParam, m_paramCount) == 0x98, "SoundNodeWaveParam::m_paramCount");
static_assert(offsetof(SoundNodeWaveParam, m_u110) == 0x110, "SoundNodeWaveParam::m_u110");
static_assert(offsetof(SoundNodeWaveParam, m_tracks) == 0x128, "SoundNodeWaveParam::m_tracks");
static_assert(offsetof(SoundNodeWaveParam, m_sub12) == 0x148, "SoundNodeWaveParam::m_sub12");

} // namespace ktsl2
