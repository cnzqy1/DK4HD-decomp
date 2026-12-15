#pragma once

#include "ktsl2_dsp_filters.h"
#include <DirectXMath.h>
#include <new>

namespace ktsl2 {

struct EffectOwner;
class EffectNodeBase;
struct StreamFileStream;
struct BlowfishContext;
struct StreamAssetHeader;

struct StreamFileCacher {
    virtual void vfn_00();
    virtual void vfn_08();
    virtual void vfn_10();
    virtual void vfn_18();
    virtual void vfn_20();
    virtual void vfn_28();
    virtual void vfn_30();
    virtual void vfn_38();
    virtual void vfn_40();
    virtual void vfn_48();
    virtual void vfn_50();
    virtual void vfn_58();
    virtual void vfn_60();
    virtual void vfn_68();
    virtual void vfn_70();
    virtual int32_t CheckReady(); // +0x78
};

class IDecoder {
public:
    virtual void vfn_00();
    virtual void vfn_08();
    virtual void vfn_10();
    virtual void vfn_18();
    virtual uint32_t GetCodec();        // +0x20
    virtual uint32_t GetChannels();     // +0x28
    virtual uint32_t GetSampleRate();   // +0x30
    virtual uint32_t GetSubChCount();   // +0x38
    virtual void vfn_40();
    virtual void vfn_48();
    virtual uint32_t GetTotalSamples(); // +0x50
    virtual void GetLoopInfo(uint32_t* outStart, uint32_t* outLen); // +0x58
    virtual void vfn_60();
    virtual void vfn_68();
    virtual void vfn_70();
    virtual uint32_t GetCurSample();    // +0x78
    virtual void vfn_80();
    virtual void vfn_88();
    virtual void vfn_90();
    virtual void vfn_98();
    virtual void GetExtraInfo(void* outBuf, uint32_t size); // +0xa0
};

struct IStreamReader {
    virtual StreamFileStream* GetFileStream(uint32_t* outBaseOffset) = 0; // +0x00
};

struct StreamMixBusOut {
    int32_t busIdx;         // +0x00
    uint32_t chCount;       // +0x04
    float f08;              // +0x08
    float gains[64];        // +0x0c..+0x10b
};
static_assert(sizeof(StreamMixBusOut) == 0x10c, "StreamMixBusOut size");

struct StreamCmdPacket {
    uint32_t flags;         // +0x00
    uint32_t codec;         // +0x04
    uint32_t channels;      // +0x08
    uint32_t sampleRate;    // +0x0c
    uint32_t totalSamples;  // +0x10
    uint32_t loopStart;     // +0x14
    uint32_t curSample;     // +0x18
    uint32_t subChCount;    // +0x1c
    uint32_t u20;           // +0x20
    uint32_t delaySamples;  // +0x24
    uint8_t extra[0x20];    // +0x28..+0x47
    float fadeOutSec;       // +0x48
    float pitchRatio;       // +0x4c
    uint32_t trackGainMask; // +0x50
    float trackGains[8];    // +0x54..+0x73
    uint32_t pad74;         // +0x74
    uint32_t mixInChCount;  // +0x78
    uint32_t busCount;      // +0x7c
    StreamMixBusOut* buses; // +0x80
    uint32_t maxBuses;      // +0x88
    uint32_t pad8c;         // +0x8c
    float lpf;              // +0x90
    float hpf;              // +0x94
};
static_assert(sizeof(StreamCmdPacket) == 0x98, "StreamCmdPacket size");

struct StreamDecoderSlot {
    void* m_vtable;             // +0x00
    StreamDecoderSlot* m_prev;  // +0x08
    StreamDecoderSlot* m_next;  // +0x10
    uint32_t m_u18;             // +0x18
    uint32_t m_u1c;             // +0x1c
    uint32_t m_slotIdx;         // +0x20
    uint32_t m_u24;             // +0x24
    void* m_voice;              // +0x28
    uint64_t m_u30;             // +0x30
    const void* m_p38;          // +0x38
    bool m_b40;                 // +0x40
    bool m_b41;                 // +0x41
    bool m_b42;                 // +0x42
    bool m_b43;                 // +0x43
    bool m_b44;                 // +0x44
    bool m_b45;                 // +0x45
    bool m_b46;                 // +0x46
    uint8_t pad_47;             // +0x47
    float m_f48;                // +0x48
    uint32_t m_u4c;             // +0x4c
    union {
        uint32_t m_u50;         // +0x50
        float m_f50;            // +0x50
    };
    uint32_t pad_54;            // +0x54
    StreamFileCacher* m_cacher; // +0x58
    void* m_decoderMem;         // +0x60
    uint32_t m_decoderMemSize;  // +0x68
    uint32_t pad_6c;            // +0x6c
    IDecoder* m_p70;            // +0x70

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
static_assert(offsetof(StreamDecoderSlot, m_slotIdx) == 0x20, "StreamDecoderSlot::m_slotIdx");
static_assert(offsetof(StreamDecoderSlot, m_p38) == 0x38, "StreamDecoderSlot::m_p38");
static_assert(offsetof(StreamDecoderSlot, m_b40) == 0x40, "StreamDecoderSlot::m_b40");
static_assert(offsetof(StreamDecoderSlot, m_f48) == 0x48, "StreamDecoderSlot::m_f48");
static_assert(offsetof(StreamDecoderSlot, m_cacher) == 0x58, "StreamDecoderSlot::m_cacher");
static_assert(offsetof(StreamDecoderSlot, m_p70) == 0x70, "StreamDecoderSlot::m_p70");

// Placement-allocated track slot for EffectNodeWave / EffectNodeWaveParam (size 0x28)
struct VoiceTrackSlotEffA {
    float f00;          // +0x00
    float f04;          // +0x04
    float f08;          // +0x08
    float f0c;          // +0x0c
    TrackSub4C* subs;   // +0x10
    uint8_t b18;        // +0x18 (max subCount)
    uint8_t b19;        // +0x19 (active subCount)
    uint8_t b1a;        // +0x1a
    uint8_t b1b;        // +0x1b
    uint32_t u1c;       // +0x1c (chMask)
    float f20;          // +0x20
    float f24;          // +0x24

    VoiceTrackSlotEffA(void* subBuf, uint32_t subCount); // 0x1403b2ff0
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(VoiceTrackSlotEffA) == 0x28, "VoiceTrackSlotEffA size");

struct VoiceTrackSlotEffB {
    float f00;          // +0x00
    float f04;          // +0x04
    float f08;          // +0x08
    float f0c;          // +0x0c
    TrackSub4C* subs;   // +0x10
    uint8_t b18;        // +0x18
    uint8_t b19;        // +0x19
    uint8_t b1a;        // +0x1a
    uint8_t b1b;        // +0x1b
    uint32_t u1c;       // +0x1c
    float f20;          // +0x20
    float f24;          // +0x24

    VoiceTrackSlotEffB(void* subBuf, uint32_t subCount); // 0x1403b30c0
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(VoiceTrackSlotEffB) == 0x28, "VoiceTrackSlotEffB size");

// Sub-entry for EffectNodeStream tracks (size 0x2c)
struct TrackSub2C {
    uint8_t busIdx;     // +0x00
    uint8_t chCount;    // +0x01
    uint16_t pad02;     // +0x02
    uint32_t f04;       // +0x04
    float gain08;       // +0x08
    float weights[8];   // +0x0c..+0x2b

    TrackSub2C() : busIdx(0xff), chCount(0), pad02(0), f04(0), gain08(0.0f) {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(TrackSub2C) == 0x2c, "TrackSub2C size");

struct VoiceTrackSlotEffC {
    float f00;          // +0x00
    float f04;          // +0x04
    float f08;          // +0x08
    float f0c;          // +0x0c
    TrackSub2C* subs;   // +0x10
    uint8_t b18;        // +0x18
    uint8_t b19;        // +0x19
    uint16_t pad1a;     // +0x1a
    uint32_t u1c;       // +0x1c

    VoiceTrackSlotEffC(void* subBuf, uint32_t subCount)
        : f00(0.0f), f04(1.0f), f08(1.0f), f0c(1.0f)
        , subs((TrackSub2C*)(((uintptr_t)subBuf + 7) & ~(uintptr_t)7))
        , b18((uint8_t)subCount), b19(0), pad1a(0), u1c(0) {
        for (uint32_t i = 0; i < subCount; ++i) {
            new (&subs[i]) TrackSub2C();
        }
    }
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(VoiceTrackSlotEffC) == 0x20, "VoiceTrackSlotEffC size");

// Descriptor passed to EffectNodeStream / StreamVoiceObj
struct StreamVoiceInitDesc {
    uint32_t format;        // +0x00
    uint32_t channels;      // +0x04
    uint32_t sampleRate;    // +0x08
    uint32_t u0c;           // +0x0c
    uint32_t blockSize;     // +0x10
    uint32_t blockCount;    // +0x14
    uint8_t* ringMem;       // +0x18
    uint32_t streamId;      // +0x20
    uint32_t pad24;         // +0x24
    uint32_t u28;           // +0x28
    uint8_t b2c;            // +0x2c
    uint8_t pad2d[7];       // +0x2d
    uint32_t u34;           // +0x34
    uint32_t pad38;         // +0x38
    uint32_t u3c;           // +0x3c
};

struct StreamRingBlock {
    uint8_t* ptr;       // +0x00
    uint32_t validSize; // +0x08
    uint32_t pad0c;     // +0x0c

    StreamRingBlock(uint8_t* p) : ptr(p), validSize(0) {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(StreamRingBlock) == 0x10, "StreamRingBlock size");

struct StreamReadReq {
    uint32_t type;      // +0x00 (must be 0x1000)
    uint32_t structSize;// +0x04 (>= 0x20)
    uint64_t pad08;     // +0x08
    uint8_t* dst;       // +0x10
    uint32_t size;      // +0x18
    uint32_t pad1c;     // +0x1c
};

// StreamVoiceObj (vtable 0x1405cc798, 21 slots, size 0x80)
class StreamVoiceObj {
public:
    CriticalSectionLock m_lock; // +0x08..+0x37
    Ktsl2Event m_event;         // +0x38..+0x3f
    uint32_t m_format;          // +0x40
    uint32_t m_channels;        // +0x44
    uint32_t m_sampleRate;      // +0x48
    uint32_t m_u4c;             // +0x4c
    uint32_t m_blockSize;       // +0x50
    uint32_t m_blockCount;      // +0x54
    uint8_t* m_ringMem;         // +0x58
    StreamRingBlock* m_blocks;  // +0x60
    bool m_bEof;                // +0x68
    uint8_t m_pad69[3];         // +0x69
    uint32_t m_state;           // +0x6c
    uint32_t m_playedSamples;   // +0x70
    uint32_t m_queuedBlocks;    // +0x74
    uint32_t m_readIdx;         // +0x78
    uint32_t m_pad7c;           // +0x7c

    StreamVoiceObj(const StreamVoiceInitDesc* desc, void* blockBuf); // 0x1403b3190

    virtual int32_t vfn_00() { return -4; }                             // [ 0] +0x00 (0x1403b8710)
    virtual int32_t vfn_01() { m_state = 0; return 0; }                 // [ 1] +0x08 (0x1403c4f70)
    virtual int32_t vfn_02() { return (int32_t)m_state; }               // [ 2] +0x10 (0x1403c60d0)
    virtual int32_t vfn_03();                                           // [ 3] +0x18 (0x1403d18e0)
    virtual uint32_t vfn_04();                                          // [ 4] +0x20 (0x1403c5830)
    virtual uint32_t vfn_05();                                          // [ 5] +0x28 (0x1403c5200)
    virtual uint32_t vfn_06();                                          // [ 6] +0x30 (0x1403c6090)
    virtual uint32_t vfn_07();                                          // [ 7] +0x38 (0x1403c60f0)
    virtual uint32_t vfn_08();                                          // [ 8] +0x40 (0x1403c6080)
    virtual uint32_t vfn_09();                                          // [ 9] +0x48 (0x1403c5150)
    virtual uint32_t vfn_10();                                          // [10] +0x50 (0x1403c60e0)
    virtual int32_t vfn_11(uint32_t* out0, uint32_t* out1);             // [11] +0x58 (0x1403c5860)
    virtual int32_t vfn_12(bool flag);                                  // [12] +0x60 (0x1403c4f80)
    virtual float vfn_13();                                             // [13] +0x68 (0x1403c5180)
    virtual bool vfn_14();                                              // [14] +0x70 (0x1403c6b00)
    virtual uint32_t vfn_15();                                          // [15] +0x78 (0x1403c5210)
    virtual int32_t vfn_16();                                           // [16] +0x80 (0x1403c9990)
    virtual uint32_t vfn_17(bool* outEof);                              // [17] +0x88 (0x1403c5c10)
    virtual int32_t vfn_18(StreamReadReq* req, bool* outDone);          // [18] +0x90 (0x1403c8770)
    virtual ~StreamVoiceObj();                                          // [19] +0x98 (SDD 0x1403b4570)
    virtual int32_t vfn_20();                                           // [20] +0xa0 (0x1403c5820)

    int32_t PushBlock(uint32_t size, bool isEof);                       // 0x1403c6f10
    int32_t AcquireWriteBlock(uint8_t** outPtr, bool noDrop);           // 0x1403c59f0
};
static_assert(sizeof(StreamVoiceObj) == 0x80, "StreamVoiceObj size");

// EffectNodeBase (vtable 0x1405c62c8, 39 slots, size 0x38)
class EffectNodeBase : public IntrusiveTreeNode<EffectNodeBase> {
public:
    EffectOwner* m_owner;       // +0x28
    int32_t m_state;            // +0x30
    float m_field34;            // +0x34

    EffectNodeBase(EffectOwner* owner)
        : m_owner(owner), m_state(0), m_field34(0.0f) {}

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual ~EffectNodeBase() {}                                                                        // [ 0] +0x00
    virtual const void* GetData() const { return NULL; }                                                // [ 1] +0x08 (0x140336e10)
    // FUNCTION: KTSL2 0x140333610
    virtual uint32_t vfn_02(uint32_t* outId) { (void)outId; return 0; }                                 // [ 2] +0x10 (0x140333610)
    // FUNCTION: KTSL2 0x140312da0
    virtual bool vfn_03(IntrusiveList<StreamDecoderSlot>* list, uint32_t a2, uint32_t a3) { (void)list; (void)a2; (void)a3; return false; } // [ 3] +0x18 (0x140312da0)
    // FUNCTION: KTSL2 0x1403311e0
    virtual uint32_t vfn_04(uint32_t* outId) const { (void)outId; return 0; }                           // [ 4] +0x20 (0x1403311e0)
    // FUNCTION: KTSL2 0x140334730
    virtual uint32_t vfn_05() const { return 0; }                                                       // [ 5] +0x28 (0x140334730)
    // FUNCTION: KTSL2 0x140332230
    virtual uint32_t vfn_06() const { return 0; }                                                       // [ 6] +0x30 (0x140332230)
    virtual float vfn_07();                                                                             // [ 7] +0x38 (0x1403c5fc0)
    virtual int32_t vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5);                        // [ 8] +0x40 (0x1403b7e70)
    virtual int32_t vfn_09(void* a1);                                                                   // [ 9] +0x48 (0x1403c64d0)
    virtual int32_t vfn_10(void* a1, uint32_t a2, uint32_t a3);                                         // [10] +0x50 (0x1403d0d20)
    virtual int32_t vfn_11(void* a1, uint32_t a2, float a3, uint32_t a4);                               // [11] +0x58 (0x1403d05f0)
    // FUNCTION: KTSL2 0x140336ab0
    virtual int32_t GetState() const { return m_state; }                                                // [12] +0x60
    // FUNCTION: KTSL2 0x140332bd0
    virtual float GetField34() const { return m_field34; }                                              // [13] +0x68
    virtual int32_t vfn_14(float a1, float a2);                                                         // [14] +0x70 (0x1403cfd30)
    virtual int32_t vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag) { (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; if (outFlag != NULL) *outFlag = false; return m_state; } // [15] +0x78 (0x1403798b0)
    virtual int32_t vfn_16(uint32_t a1, float a2, void* a3, float a4);                                  // [16] +0x80 (0x1403c9660)
    virtual int32_t vfn_17();                                                                           // [17] +0x88 (0x1403c89b0)
    virtual int32_t vfn_18(void* a1, float a2);                                                         // [18] +0x90 (0x1403c4230)
    virtual __declspec(noinline) int32_t vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // [19] +0x98 (0x1403b9d10)
    virtual __declspec(noinline) int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // [20] +0xa0 (0x1403bb370)
    virtual int32_t vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // [21] +0xa8 (0x1403be070)
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // [22] +0xb0 (0x1403c17f0)
    virtual int32_t vfn_23(float a1);                                                                   // [23] +0xb8 (0x1403c29a0)
    virtual int32_t vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6);               // [24] +0xc0 (0x1403c3370)
    virtual int32_t vfn_25(float a1, float a2);                                                         // [25] +0xc8 (0x1403d1810)
    virtual int32_t vfn_26(float a1, float a2, bool a3);                                                // [26] +0xd0 (0x1403d1370)
    // FUNCTION: KTSL2 0x14030ecc0
    virtual void vfn_27(void* a1, void* a2, uint32_t a3, bool a4) { (void)a1; (void)a2; (void)a3; (void)a4; } // [27] +0xd8 (0x14030ecc0)
    virtual void vfn_28(float a1);                                                                      // [28] +0xe0 (0x1403c7060)
    // FUNCTION: KTSL2 0x14036c830
    virtual int32_t vfn_29(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6) { (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; return -28; } // [29] +0xe8 (0x14036c830)
    // FUNCTION: KTSL2 0x1403798e0
    virtual int32_t vfn_30(uint32_t a1, void* a2, void* a3, bool a4) { (void)a1; (void)a2; (void)a3; (void)a4; return -28; } // [30] +0xf0 (0x1403798e0)
    // FUNCTION: KTSL2 0x14033cdb0
    virtual bool vfn_31(uintptr_t start, uintptr_t end) { (void)start; (void)end; return true; }        // [31] +0xf8 (0x14033cdb0)
    virtual int32_t vfn_32();                                                                           // [32] +0x100 (0x1403c6780)
    // FUNCTION: KTSL2 0x14033ca50
    virtual RefCountedAsset* vfn_33() { return NULL; }                                                  // [33] +0x108 (0x14033ca50)
    virtual void vfn_34(uint32_t a1, float a2);                                                         // [34] +0x110 (0x1403cd580)
    virtual int32_t vfn_35(uint32_t a1);                                                                // [35] +0x118 (0x1403cd960)
    virtual bool vfn_36(float* out1, uint32_t* out2);                                                   // [36] +0x120 (0x1403c55b0)
    virtual bool vfn_37(uint32_t* out1);                                                                // [37] +0x128 (0x1403c5380)
    virtual void vfn_38(bool a1);                                                                       // [38] +0x130 (0x1403c4e40)
};
static_assert(sizeof(EffectNodeBase) == 0x38, "EffectNodeBase size");

// EffectNodeRoot (vtable 0x1405c6440, size 0x50)
class EffectNodeRoot : public EffectNodeBase {
public:
    const RootNodeData* m_data;     // +0x38
    uint32_t m_condCount;           // +0x40
    uint32_t m_pad44;               // +0x44
    RootCondEntry* m_conds;         // +0x48

    EffectNodeRoot(EffectOwner* owner, const RootNodeData* data, void* extraMem);                      // 0x140307cc0

    virtual const void* GetData() const { return m_data; }                                              // [ 1] (0x140336e00)
    virtual int32_t vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5);                        // 0x1403b6270
    virtual int32_t vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag);   // 0x1403d2000
    virtual int32_t vfn_16(uint32_t a1, float a2, void* a3, float a4);                                  // 0x1403c8d80
    virtual void vfn_34(uint32_t a1, float a2);                                                         // 0x1403cd450
};
static_assert(sizeof(EffectNodeRoot) == 0x50, "EffectNodeRoot size");

// EffectNodeLayer (vtable 0x1405cc1b8, size 0xe0)
class EffectNodeLayer : public EffectNodeBase {
public:
    const Node1Data* m_data;        // +0x38
    RefCountedAsset* m_ref;         // +0x40
    uint32_t m_paramCount;          // +0x48
    uint32_t m_pad4c;               // +0x4c
    ParamEntry* m_params;           // +0x50
    uint32_t m_u58;                 // +0x58
    float m_f5c;                    // +0x5c
    float m_f60;                    // +0x60
    float m_f64;                    // +0x64
    float m_f68;                    // +0x68
    float m_f6c;                    // +0x6c
    float m_f70;                    // +0x70
    float m_f74;                    // +0x74
    float m_f78;                    // +0x78
    uint32_t m_u7c;                 // +0x7c
    uint32_t m_u80;                 // +0x80
    uint32_t m_u84;                 // +0x84
    uint32_t m_u88;                 // +0x88
    uint32_t m_u8c;                 // +0x8c
    float m_f90;                    // +0x90
    float m_f94;                    // +0x94
    float m_f98;                    // +0x98
    uint32_t m_pad9c;               // +0x9c
    IEnvelope* m_envelope;          // +0xa0
    float m_fA8;                    // +0xa8
    float m_fAC;                    // +0xac
    uint32_t m_delayTotal;          // +0xb0
    uint32_t m_delayStart;          // +0xb4
    uint32_t m_delayCur;            // +0xb8
    uint32_t m_uBC;                 // +0xbc
    float m_fC0;                    // +0xc0
    float m_fC4;                    // +0xc4
    float m_fC8;                    // +0xc8
    float m_fCC;                    // +0xcc
    uint32_t m_rampDur;             // +0xd0
    float m_rampType;               // +0xd4
    uint32_t m_uD8;                 // +0xd8
    bool m_bDC;                     // +0xdc
    bool m_bDD;                     // +0xdd
    uint8_t m_uDE;                  // +0xde
    uint8_t m_padDF;                // +0xdf

    EffectNodeLayer(EffectOwner* owner, const Node1Data* data, RefCountedAsset* ref, void* workBuf, float fParam, uint32_t uParam); // 0x1403b32c0
    virtual ~EffectNodeLayer(); // 0x1403b4350 (SDD 0x1403b4620)
    virtual const void* GetData() const; // 0x1403c6100
    virtual int32_t vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5); // 0x1403b4880
    virtual int32_t vfn_11(void* a1, uint32_t a2, float a3, uint32_t a4); // 0x1403cff50
    virtual int32_t vfn_14(float a1, float a2); // 0x1403cf250
    virtual int32_t vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag); // 0x1403d1970
    virtual int32_t vfn_16(uint32_t a1, float a2, void* a3, float a4); // 0x1403c8b30
    virtual int32_t vfn_18(void* a1, float a2); // 0x1403c3830
    virtual int32_t vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // 0x1403b8bd0
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // 0x1403ba190
    virtual int32_t vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // 0x1403bb870
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // 0x1403be950
    virtual int32_t vfn_23(float a1); // 0x1403c25c0
    virtual int32_t vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6); // 0x1403c2ab0
    virtual int32_t vfn_25(float a1, float a2); // 0x1403d14f0
    virtual int32_t vfn_26(float a1, float a2, bool a3); // 0x1403d0f00
    virtual RefCountedAsset* vfn_33(); // 0x1403c6810
    virtual void vfn_34(uint32_t a1, float a2); // 0x1403cd350
    virtual int32_t vfn_35(uint32_t a1); // 0x1403cd5f0
    virtual void vfn_38(bool a1); // 0x1403c45c0
    static uint32_t GetWorkBufSize(const Node1Data* data); // 0x1403c8610
    static uint32_t GetEnvMode(const Node1Data* data);     // 0x1403c6e90
};
static_assert(sizeof(EffectNodeLayer) == 0xe0, "EffectNodeLayer size");

// EffectNodeGroup (vtable 0x1405cc4a8, size 0xa8)
class EffectNodeGroup : public EffectNodeBase {
public:
    const Node3Data* m_data;        // +0x38
    RefCountedAsset* m_ref;         // +0x40
    uint32_t m_paramCount;          // +0x48
    uint32_t m_pad4c;               // +0x4c
    ParamEntry* m_params;           // +0x50
    uint32_t m_u58;                 // +0x58
    float m_f5c;                    // +0x5c
    uint32_t m_u60;                 // +0x60
    float m_f64;                    // +0x64
    uint32_t m_u68;                 // +0x68
    float m_f6c;                    // +0x6c
    float m_f70;                    // +0x70
    float m_f74;                    // +0x74
    float m_f78;                    // +0x78
    float m_f7c;                    // +0x7c
    float m_f80;                    // +0x80
    float m_f84;                    // +0x84
    float m_f88;                    // +0x88
    float m_f8c;                    // +0x8c
    uint32_t m_u90;                 // +0x90
    uint32_t m_u94;                 // +0x94
    uint32_t m_u98;                 // +0x98
    uint32_t m_u9c;                 // +0x9c
    uint32_t m_uA0;                 // +0xa0
    bool m_bA4;                     // +0xa4
    uint8_t m_bA5;                  // +0xa5
    uint16_t m_padA6;               // +0xa6

    EffectNodeGroup(EffectOwner* owner, const Node3Data* data, RefCountedAsset* ref, void* workBuf, float fParam); // 0x1403b3900
    virtual ~EffectNodeGroup() {} // SDD 0x1403b4740
    virtual const void* GetData() const; // 0x1403c6120
    virtual int32_t vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5); // 0x1403b6790
    virtual int32_t vfn_14(float a1, float a2); // 0x1403cf780
    virtual int32_t vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag); // 0x1403d2730
    virtual int32_t vfn_16(uint32_t a1, float a2, void* a3, float a4); // 0x1403c9150
    virtual int32_t vfn_18(void* a1, float a2); // 0x1403c3d10
    virtual int32_t vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // 0x1403b9500
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // 0x1403baaf0
    virtual int32_t vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // 0x1403bcb70
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // 0x1403c0200
    virtual int32_t vfn_23(float a1); // 0x1403c2790
    virtual int32_t vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6); // 0x1403c2f10
    virtual int32_t vfn_25(float a1, float a2); // 0x1403d1650
    virtual int32_t vfn_26(float a1, float a2, bool a3); // 0x1403d1100
    virtual RefCountedAsset* vfn_33(); // 0x1403c6870
    virtual void vfn_34(uint32_t a1, float a2); // 0x1403cd4c0
    virtual int32_t vfn_35(uint32_t a1); // 0x1403cd7e0
    virtual void vfn_38(bool a1); // 0x1403c4bb0
    static uint32_t GetWorkBufSize(const Node3Data* data); // 0x1403c8690
};
static_assert(sizeof(EffectNodeGroup) == 0xa8, "EffectNodeGroup size");

// EffectNodeWave (vtable 0x1405cc620, size 0x150)
class EffectNodeWave : public EffectNodeBase {
public:
    void* m_f38;                            // +0x38
    const Node4Data* m_data;                // +0x40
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
    void* m_streamReader;                   // +0x78
    uint32_t m_streamId;                    // +0x80
    uint32_t m_pad84;                       // +0x84
    IntrusiveList<StreamDecoderSlot> m_voiceList;// +0x88..+0xa7
    float m_fA8;                            // +0xa8
    float m_fAC;                            // +0xac
    uint32_t m_uB0;                         // +0xb0
    uint32_t m_uB4;                         // +0xb4
    uint32_t m_uB8;                         // +0xb8
    uint32_t m_uBC;                         // +0xbc
    uint32_t m_uC0;                         // +0xc0
    uint32_t m_uC4;                         // +0xc4
    uint32_t m_uC8;                         // +0xc8
    uint32_t m_uCC;                         // +0xcc
    uint32_t m_uD0;                         // +0xd0
    uint32_t m_uD4;                         // +0xd4
    float m_fD8;                            // +0xd8
    uint32_t m_uDC;                         // +0xdc
    uint32_t m_uE0;                         // +0xe0
    uint32_t m_uE4;                         // +0xe4
    uint32_t m_uE8;                         // +0xe8
    uint32_t m_trackCount;                  // +0xec
    uint32_t m_subCount;                    // +0xf0
    uint32_t m_padF4;                       // +0xf4
    TrackDelayState* m_trackStates;         // +0xf8
    VoiceTrackSlotEffA* m_tracks;           // +0x100
    float m_f108;                           // +0x108
    float m_f10c;                           // +0x10c
    float m_f110;                           // +0x110
    float m_f114;                           // +0x114
    float m_f118;                           // +0x118
    float m_f11c;                           // +0x11c
    float m_trackGains[8];                  // +0x120..+0x13f
    float m_f140;                           // +0x140
    uint32_t m_u144;                        // +0x144
    uint32_t m_u148;                        // +0x148
    bool m_b14c;                            // +0x14c
    bool m_b14d;                            // +0x14d
    uint8_t m_b14e;                         // +0x14e
    uint8_t m_pad14f;                       // +0x14f

    EffectNodeWave(EffectOwner* owner, void* f38, const Node4Data* data, RefCountedAsset* refA, RefCountedAsset* refB, void* streamReader, uint32_t streamId, void* workBuf, uint32_t trackCount, uint32_t subCount); // 0x1403b3580
    virtual ~EffectNodeWave(); // 0x1403b43a0 (SDD 0x1403b4690)
    virtual const void* GetData() const; // 0x1403c6110
    virtual uint32_t vfn_02(uint32_t* outId); // 0x1403c5880
    virtual bool vfn_03(IntrusiveList<StreamDecoderSlot>* list, uint32_t a2, uint32_t a3); // 0x1403b8720
    virtual uint32_t vfn_04(uint32_t* outId) const; // 0x1403c50f0
    virtual uint32_t vfn_05() const; // 0x1403c60a0
    virtual uint32_t vfn_06() const; // 0x1403c5670
    virtual float vfn_07(); // 0x1403c5d70
    virtual int32_t vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5); // 0x1403b6380
    virtual int32_t vfn_09(void* a1); // 0x1403c6390
    virtual int32_t vfn_10(void* a1, uint32_t a2, uint32_t a3); // 0x1403d09a0
    virtual int32_t vfn_11(void* a1, uint32_t a2, float a3, uint32_t a4); // 0x1403d0370
    virtual int32_t vfn_14(float a1, float a2); // 0x1403cf530
    virtual int32_t vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag); // 0x1403d21f0
    virtual int32_t vfn_16(uint32_t a1, float a2, void* a3, float a4); // 0x1403c8e80
    virtual int32_t vfn_17(); // 0x1403c8990
    virtual int32_t vfn_18(void* a1, float a2); // 0x1403c39f0
    virtual int32_t vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // 0x1403b8f30
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // 0x1403ba4b0
    virtual int32_t vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // 0x1403bba80
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // 0x1403bec20
    virtual int32_t vfn_23(float a1); // 0x1403c2720
    virtual int32_t vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6); // 0x1403c2cf0
    virtual int32_t vfn_25(float a1, float a2); // 0x1403d15f0
    virtual int32_t vfn_26(float a1, float a2, bool a3); // 0x1403d1060
    virtual void vfn_27(void* a1, void* a2, uint32_t a3, bool a4); // 0x1403b7fe0
    virtual void vfn_28(float a1); // 0x1403c7020
    virtual int32_t vfn_29(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6); // 0x1403cdae0
    virtual int32_t vfn_30(uint32_t a1, void* a2, void* a3, bool a4); // 0x1403d3400
    virtual bool vfn_31(uintptr_t start, uintptr_t end); // 0x1403c6cd0
    virtual int32_t vfn_32(); // 0x1403c66c0
    virtual RefCountedAsset* vfn_33(); // 0x1403c6840
    virtual int32_t vfn_35(uint32_t a1); // 0x1403cd7a0
    virtual bool vfn_36(float* out1, uint32_t* out2); // 0x1403c54f0
    virtual bool vfn_37(uint32_t* out1); // 0x1403c5320
    virtual void vfn_38(bool a1); // 0x1403c4b50
    int32_t BuildMixMatrix(uint32_t trackCount, StreamCmdPacket* cmd, uint32_t inChCount, float gain, bool flag, float scale1, float scale2); // 0x1403c99a0
    static uint32_t GetWorkBufSize(const Node4Data* data, uint32_t trackCount, uint32_t subCount, bool hasTrackDelay); // 0x1403c8640
};
static_assert(sizeof(EffectNodeWave) == 0x150, "EffectNodeWave size");

// EffectNodeWaveParam (vtable 0x1405cc330, size 0x178)
class EffectNodeWaveParam : public EffectNodeBase {
public:
    const Node2Data* m_data;                // +0x38
    RefCountedAsset* m_refA;                // +0x40
    float m_f48;                            // +0x48
    uint32_t m_pad4c;                       // +0x4c
    RefCountedAsset* m_refB;                // +0x50
    bool m_releasedRefA;                    // +0x58
    bool m_b59;                             // +0x59
    bool m_b5a;                             // +0x5a
    bool m_b5b;                             // +0x5b
    uint32_t m_u5c;                         // +0x5c
    uint32_t m_u60;                         // +0x60
    uint32_t m_u64;                         // +0x64
    uint32_t m_u68;                         // +0x68
    uint32_t m_u6c;                         // +0x6c
    void* m_streamReader;                   // +0x70
    uint32_t m_streamId;                    // +0x78
    uint32_t m_pad7c;                       // +0x7c
    IntrusiveList<StreamDecoderSlot> m_voiceList;// +0x80..+0x9f
    uint32_t m_paramCount;                  // +0xa0
    uint32_t m_padA4;                       // +0xa4
    ParamEntry* m_params;                   // +0xa8
    uint32_t m_uB0;                         // +0xb0
    float m_fB4;                            // +0xb4
    uint32_t m_uB8;                         // +0xb8
    float m_fBC;                            // +0xbc
    uint32_t m_uC0;                         // +0xc0
    uint32_t m_uC4;                         // +0xc4
    uint32_t m_uC8;                         // +0xc8
    float m_fCC;                            // +0xcc
    uint32_t m_uD0;                         // +0xd0
    uint32_t m_uD4;                         // +0xd4
    uint32_t m_uD8;                         // +0xd8
    uint32_t m_uDC;                         // +0xdc
    uint32_t m_uE0;                         // +0xe0
    uint32_t m_uE4;                         // +0xe4
    uint32_t m_uE8;                         // +0xe8
    uint32_t m_uEC;                         // +0xec
    uint32_t m_uF0;                         // +0xf0
    uint32_t m_uF4;                         // +0xf4
    uint32_t m_uF8;                         // +0xf8
    uint32_t m_uFC;                         // +0xfc
    uint32_t m_u100;                        // +0x100
    float m_f104;                           // +0x104
    uint32_t m_u108;                        // +0x108
    uint32_t m_u10c;                        // +0x10c
    uint32_t m_u110;                        // +0x110
    uint32_t m_u114;                        // +0x114
    uint32_t m_trackCount;                  // +0x118
    uint32_t m_subCount;                    // +0x11c
    TrackDelayState* m_trackStates;         // +0x120
    VoiceTrackSlotEffB* m_tracks;           // +0x128
    float m_f130;                           // +0x130
    float m_f134;                           // +0x134
    float m_f138;                           // +0x138
    float m_f13c;                           // +0x13c
    float m_f140;                           // +0x140
    float m_f144;                           // +0x144
    float m_trackGains[8];                  // +0x148..+0x167
    float m_f168;                           // +0x168
    uint32_t m_u16c;                        // +0x16c
    uint32_t m_u170;                        // +0x170
    bool m_b174;                            // +0x174
    bool m_b175;                            // +0x175
    uint8_t m_b176;                         // +0x176
    uint8_t m_pad177;                       // +0x177

    EffectNodeWaveParam(EffectOwner* owner, const Node2Data* data, RefCountedAsset* refA, RefCountedAsset* refB, void* streamReader, uint32_t streamId, void* workBuf, uint32_t trackCount, uint32_t subCount, float fParam); // 0x1403b3aa0
    virtual ~EffectNodeWaveParam(); // 0x1403b4430 (SDD 0x1403b4780)
    virtual const void* GetData() const; // 0x1403c6130
    virtual uint32_t vfn_02(uint32_t* outId); // 0x1403c5920
    virtual bool vfn_03(IntrusiveList<StreamDecoderSlot>* list, uint32_t a2, uint32_t a3); // 0x1403b88b0
    virtual uint32_t vfn_04(uint32_t* outId) const; // 0x1403c5110
    virtual uint32_t vfn_05() const; // 0x1403c60b0
    virtual uint32_t vfn_06() const; // 0x1403c5680
    virtual float vfn_07(); // 0x1403c5e90
    virtual int32_t vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5); // 0x1403b7250
    virtual int32_t vfn_09(void* a1); // 0x1403c6430
    virtual int32_t vfn_10(void* a1, uint32_t a2, uint32_t a3); // 0x1403d0b60
    virtual int32_t vfn_11(void* a1, uint32_t a2, float a3, uint32_t a4); // 0x1403d04b0
    virtual int32_t vfn_14(float a1, float a2); // 0x1403cfa20
    virtual int32_t vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag); // 0x1403d2b60
    virtual int32_t vfn_16(uint32_t a1, float a2, void* a3, float a4); // 0x1403c9360
    virtual int32_t vfn_17(); // 0x1403c89a0
    virtual int32_t vfn_18(void* a1, float a2); // 0x1403c3ed0
    virtual int32_t vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // 0x1403b9670
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // 0x1403bac60
    virtual int32_t vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // 0x1403bcde0
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // 0x1403c0220
    virtual int32_t vfn_23(float a1); // 0x1403c28f0
    virtual int32_t vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6); // 0x1403c3110
    virtual int32_t vfn_25(float a1, float a2); // 0x1403d1750
    virtual int32_t vfn_26(float a1, float a2, bool a3); // 0x1403d1250
    virtual void vfn_27(void* a1, void* a2, uint32_t a3, bool a4); // 0x1403b80a0
    virtual void vfn_28(float a1); // 0x1403c7040
    virtual int32_t vfn_29(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6); // 0x1403ce3d0
    virtual int32_t vfn_30(uint32_t a1, void* a2, void* a3, bool a4); // 0x1403d3830
    virtual bool vfn_31(uintptr_t start, uintptr_t end); // 0x1403c6d30
    virtual int32_t vfn_32(); // 0x1403c6720
    virtual RefCountedAsset* vfn_33(); // 0x1403c68a0
    virtual void vfn_34(uint32_t a1, float a2); // 0x1403cd510
    virtual int32_t vfn_35(uint32_t a1); // 0x1403cd920
    virtual bool vfn_36(float* out1, uint32_t* out2); // 0x1403c5550
    virtual bool vfn_37(uint32_t* out1); // 0x1403c5350
    virtual void vfn_38(bool a1); // 0x1403c4cd0
    int32_t BuildMixMatrix(uint32_t trackCount, StreamCmdPacket* cmd, uint32_t inChCount, float gain, bool flag, float scale1, float scale2); // 0x1403cb1a0
    static uint32_t GetWorkBufSize(const Node2Data* data, uint32_t trackCount, uint32_t subCount, bool hasTrackDelay); // 0x1403c86b0
    static uint32_t GetEnvMode(const Node2Data* data); // 0x1403c6ed0
};
static_assert(sizeof(EffectNodeWaveParam) == 0x178, "EffectNodeWaveParam size");

// EffectNodeStream (vtable 0x1405cc868, size 0x150)
class EffectNodeStream : public EffectNodeBase {
public:
    bool m_b38;                             // +0x38
    bool m_b39;                             // +0x39
    uint8_t m_pad3a[6];                     // +0x3a
    StreamVoiceObj m_streamVoice;           // +0x40..+0xbf
    uint32_t m_streamId;                    // +0xc0
    uint32_t m_uC4;                         // +0xc4
    uint32_t m_uC8;                         // +0xc8
    uint8_t m_bCC;                          // +0xcc
    uint8_t m_padCD[3];                     // +0xcd
    IntrusiveList<StreamDecoderSlot> m_voiceList;// +0xd0..+0xef
    uint32_t m_uF0;                         // +0xf0
    uint32_t m_uF4;                         // +0xf4
    uint32_t m_uF8;                         // +0xf8
    uint32_t m_uFC;                         // +0xfc
    uint32_t m_u100;                        // +0x100
    uint32_t m_u104;                        // +0x104
    uint32_t m_u108;                        // +0x108
    uint32_t m_u10c;                        // +0x10c
    uint32_t m_u110;                        // +0x110
    uint32_t m_trackCount;                  // +0x114
    uint32_t m_subCount;                    // +0x118
    uint32_t m_pad11c;                      // +0x11c
    TrackDelayState* m_trackStates;         // +0x120
    VoiceTrackSlotEffC* m_tracks;           // +0x128
    float m_f130;                           // +0x130
    float m_f134;                           // +0x134
    float m_f138;                           // +0x138
    float m_f13c;                           // +0x13c
    uint32_t m_u140;                        // +0x140
    uint32_t m_u144;                        // +0x144
    bool m_b148;                            // +0x148
    bool m_b149;                            // +0x149
    uint8_t m_b14a;                         // +0x14a
    uint8_t m_pad14b[5];                    // +0x14b

    EffectNodeStream(EffectOwner* owner, const StreamVoiceInitDesc* desc, uint32_t uC4, void* workBuf, uint32_t trackCount, uint32_t subCount); // 0x1403b3f80
    virtual ~EffectNodeStream(); // 0x1403b44b0 (SDD 0x1403b4830)
    virtual const void* GetData() const; // 0x1403c6140
    virtual uint32_t vfn_02(uint32_t* outId); // 0x1403c59b0
    virtual bool vfn_03(IntrusiveList<StreamDecoderSlot>* list, uint32_t a2, uint32_t a3); // 0x1403b8a40
    virtual uint32_t vfn_04(uint32_t* outId) const; // 0x1403c5130
    virtual uint32_t vfn_05() const; // 0x1403c60c0
    virtual uint32_t vfn_06() const; // 0x1403c5690
    virtual float vfn_07(); // 0x1403c6070
    virtual int32_t vfn_08(uint32_t a1, void* a2, void* a3, float a4, void* a5); // 0x1403b7f90
    virtual int32_t vfn_09(void* a1); // 0x1403c6590
    virtual int32_t vfn_10(void* a1, uint32_t a2, uint32_t a3); // 0x1403d0dd0
    virtual int32_t vfn_11(void* a1, uint32_t a2, float a3, uint32_t a4); // 0x1403d0730
    virtual int32_t vfn_14(float a1, float a2); // 0x1403cfe70
    virtual int32_t vfn_15(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag); // 0x1403d3210
    virtual int32_t vfn_16(uint32_t a1, float a2, void* a3, float a4); // 0x1403c9760
    virtual int32_t vfn_17(); // 0x1403c8a30
    virtual int32_t vfn_18(void* a1, float a2); // 0x1403c4380
    virtual int32_t vfn_19(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // 0x1403b9fa0
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, void* a5, void* a6, float* out1, float* out2); // 0x1403bb600
    virtual int32_t vfn_21(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8); // 0x1403be200
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // 0x1403c19e0
    virtual int32_t vfn_23(float a1); // 0x1403c2a40
    virtual int32_t vfn_24(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6); // 0x1403c34b0
    virtual int32_t vfn_25(float a1, float a2); // 0x1403d18d0
    virtual int32_t vfn_26(float a1, float a2, bool a3); // 0x1403d1450
    virtual void vfn_27(void* a1, void* a2, uint32_t a3, bool a4); // 0x1403b8160
    virtual void vfn_28(float a1); // 0x1403c70c0
    virtual int32_t vfn_29(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6); // 0x1403cecc0
    virtual int32_t vfn_30(uint32_t a1, void* a2, void* a3, bool a4); // 0x1403d3c60
    virtual int32_t vfn_32(); // 0x1403c6800
    virtual int32_t vfn_35(uint32_t a1); // 0x1403cd9e0
    virtual bool vfn_36(float* out1, uint32_t* out2); // 0x1403c5630
    virtual bool vfn_37(uint32_t* out1); // 0x1403c53f0
    virtual void vfn_38(bool a1); // 0x1403c4ea0
    int32_t BuildMixMatrix(uint32_t trackCount, StreamCmdPacket* cmd, uint32_t inChCount, float gain, bool flag, float scale1, float scale2); // 0x1403cc9a0
    static uint32_t GetWorkBufSize(const StreamVoiceInitDesc* desc, uint32_t trackCount, uint32_t subCount, bool hasTrackDelay); // 0x1403c8720
};
static_assert(sizeof(EffectNodeStream) == 0x150, "EffectNodeStream size");

// EffectPlayerImpl (base subobject at EffectOwner+0x48, vtable 0x1405c6618, 7 slots)
struct EffectPlayerImpl {
    void* m_f08;                // +0x08 (owner+0x50)
    void* m_f10;                // +0x10 (owner+0x58)
    uint32_t m_state;           // +0x18 (owner+0x60)
    uint32_t m_flags;           // +0x1c (owner+0x64)
    uint8_t m_pad20[0x468];     // +0x20..+0x487
    EffectNodeBase* m_treeRoot; // +0x488 (owner+0x4d0)

    virtual ~EffectPlayerImpl();                                                // [0] +0x00
    virtual void vfn_01();                                                      // [1] +0x08
    virtual void SetParam(uint32_t paramId, float value) = 0;                   // [2] +0x10
    virtual int32_t DispatchVfn38(uint32_t delaySamples) = 0;                   // [3] +0x18 (sets the delay)
    virtual void vfn_04();                                                      // [4] +0x20
    virtual int32_t GetPlaybackPos(float* outProgress, uint32_t* outSamples) = 0; // [5] +0x28 (playback progress)
    virtual int32_t GetPlaybackSample(uint32_t* outSamples) = 0;                // [6] +0x30
};

// EffectOwner is ktsl2_engine_core's MemorySoundInstance; its player-slot overrides are defined in this TU through
// the view below (`this` is the EffectPlayerImpl subobject, as MSVC passes it to an override of a secondary base)
struct __declspec(novtable) MemorySoundInstance : EffectPlayerImpl {
    virtual void SetParam(uint32_t id, float val);                  // [2] 0x1403cd3f0
    virtual int32_t DispatchVfn38(uint32_t a1);                     // [3] 0x1403cd730
    virtual int32_t GetPlaybackPos(float* out1, uint32_t* out2);    // [5] 0x1403c5420
    virtual int32_t GetPlaybackSample(uint32_t* out1);              // [6] 0x1403c5250
};

struct BusGainParamBlock {
    uint32_t dirtyMask;     // +0x00
    float gainA[8];         // +0x04..+0x23
    float gainB[8];         // +0x24..+0x43

    void SetBusGain(uint32_t idx, float a, float b); // 0x140393e70
};
static_assert(sizeof(BusGainParamBlock) == 0x44, "BusGainParamBlock size");

struct BusRampArray {
    OwnerRamp20 ramps[8];

    void SetRamp(uint32_t idx, float target, uint32_t dur); // 0x140393f00
};
static_assert(sizeof(BusRampArray) == 0x100, "BusRampArray size");

struct EffAssetBankMap {
    void* m_vtable;             // +0x00
    RefCountedAsset* m_root;    // +0x08

    void RemoveNode(RefCountedAsset* parent, RefCountedAsset* node, RefCountedAsset* dup) {
        reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(this)->RemoveNode(
            reinterpret_cast<MultiNode3*>(parent),
            reinterpret_cast<MultiNode3*>(node),
            reinterpret_cast<MultiNode3*>(dup));
    }
    void RemoveByPtr(RefCountedAsset* node) {
        reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(this)->RemoveByPtr(
            reinterpret_cast<MultiNode3*>(node));
    }
};

struct EffAssetFreeList {
    void FreeAsset(RefCountedAsset* asset, bool flag) {
        reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(this)->Insert(
            reinterpret_cast<MultiNode3*>(asset), flag);
    }
};

struct EffectOwner {
    uint8_t m_pad00[0x50];              // +0x00..+0x4f
    uint32_t m_type50;                  // +0x50
    uint8_t m_pad54[0x0c];              // +0x54..+0x5f
    int32_t m_state;                    // +0x60
    uint32_t m_flags;                   // +0x64
    uint8_t m_pad68[0x08];              // +0x68..+0x6f
    RefCountedAsset* m_bankAsset;       // +0x70
    union {
        uint16_t m_flags78_16;          // +0x78
        uint8_t m_b78;                  // +0x78
    };
    uint8_t m_pad7a[2];                 // +0x7a..+0x7b
    uint32_t m_u7c;                     // +0x7c
    uint32_t m_u80;                     // +0x80
    uint8_t m_pad84[0x6c];              // +0x84..+0xef
    uint32_t m_trackCount;              // +0xf0
    uint32_t m_padF4;                   // +0xf4
    const uint8_t* m_trackBusMap;       // +0xf8
    float m_f100;                       // +0x100
    uint32_t m_u104;                    // +0x104
    float m_f108[4];                    // +0x108..+0x117
    float m_f118;                       // +0x118
    uint32_t m_pad11c;                  // +0x11c
    AssetHolder58 m_holder120;          // +0x120..+0x177
    AssetHolder58 m_holder178;          // +0x178..+0x1cf
    AssetHolderA8 m_holder1d0;          // +0x1d0..+0x277
    SoundOwnerSub278* m_sub278;         // +0x278
    uint8_t m_pad280[0x10];             // +0x280..+0x28f
    float m_f290;                       // +0x290
    uint32_t m_pad294;                  // +0x294
    OwnerRamp20 m_ramp298;              // +0x298..+0x2b7
    int32_t m_i2b8;                     // +0x2b8
    int32_t m_i2bc;                     // +0x2bc
    float m_f2c0;                       // +0x2c0
    uint32_t m_pad2c4;                  // +0x2c4
    uint32_t m_frameCounter;            // +0x2c8
    uint32_t m_u2cc;                    // +0x2cc
    uint32_t m_u2d0;                    // +0x2d0
    uint8_t m_pad2d4[0x64];             // +0x2d4..+0x337
    bool m_b338;                        // +0x338
    bool m_b339;                        // +0x339
    uint8_t m_pad33a[2];                // +0x33a..+0x33b
    BusGainParamBlock m_busPending;     // +0x33c..+0x37f
    BusGainParamBlock m_busStage;       // +0x380..+0x3c3
    uint32_t m_pad3c4;                  // +0x3c4..+0x3c7
    BusRampArray m_busRamps;            // +0x3c8..+0x4c7
    IntrusiveTree<EffectNodeBase> m_tree; // +0x4c8..+0x4d7

    int32_t StartPlay(uint32_t sampleRate, void* rng, RefCountedAsset** outP270, SoundOwnerSub278** outP278, AssetBankMap* overrideBank); // 0x1403b5a50
    int32_t CommitAudioParams(uint32_t sampleRate, RefCountedAsset** outP270, SoundOwnerSub278** outP278, uint32_t busMask, bool flag1, bool flag2); // 0x1403b8230
    int32_t CheckFadeOutDone(void* a1);                                 // 0x1403c3710
    int32_t FlushPendingParams(RefCountedAsset** out1, SoundOwnerSub278** out2); // 0x1403c4840
    bool DestroySubtree(EffectNodeBase* node);                          // 0x1403c4f00
    int32_t Cleanup(RefCountedAsset** outAsset, RefCountedAsset** outP270, SoundOwnerSub278** outP278); // 0x1403c4f90
    EffectNodeBase* FindActiveVoiceNode(uint32_t* outId);               // 0x1403c56a0
    const EffectNodeBase* FindActiveVoiceNode(uint32_t* outId) const;   // 0x1403c5760
    uint32_t GetAssetId();                                              // 0x1403c5af0
    int32_t GetStreamInfo(uint32_t* out0, bool* out1, uint32_t* out2);  // 0x1403c5b50
    float GetPriorityScore() const;                                     // 0x1403c5d00
    int32_t StopAll(void* a1, bool immediate);                          // 0x1403c6150
    int32_t StopNode(EffectNodeBase* node, void* a1, bool immediate);   // 0x1403c6270
    __declspec(noinline) int32_t ReleaseAssets();                       // 0x1403c6630
    int32_t ReleaseUnusedBanks(EffAssetBankMap* bankMap, EffAssetFreeList* freeList); // 0x1403c68d0
    bool CheckMemorySafe(uintptr_t start, uintptr_t end) const;         // 0x1403c6b60
    void ApplySpatialAndFilters(const ListenerData* listeners, void* timer, void* a3, void* panner, uint32_t deltaSamples, uint32_t a6, uint32_t outChCount); // 0x1403c70e0
    int32_t Update(uint32_t sampleRate, const ListenerData* listeners, EnvBudget* budget, void* envObj, uint32_t curSample, uint32_t deltaSamples, float envTime, void* freeList); // 0x1403c77a0
    int32_t ProcessVoices(void* mixerCfg, void* cmdPackets, void* freeList, uint32_t a4, bool a5); // 0x1403c9770
    void SetTrackGain(uint32_t trackIdx, float val, float time);        // 0x1403cda20
    void SetTrackGains(uint32_t count, const uint32_t* ids, const float* vals, const float* times); // 0x1403cda30
    int32_t DispatchVfn10All(void* a1, uint32_t a2, uint32_t a3);       // 0x1403d0870
    int32_t DispatchVfn10Node(EffectNodeBase* node, void* a1, uint32_t a2, uint32_t a3); // 0x1403d0920
};
static_assert(offsetof(EffectOwner, m_type50) == 0x50, "EffectOwner::m_type50");
static_assert(offsetof(EffectOwner, m_state) == 0x60, "EffectOwner::m_state");
static_assert(offsetof(EffectOwner, m_flags) == 0x64, "EffectOwner::m_flags");
static_assert(offsetof(EffectOwner, m_bankAsset) == 0x70, "EffectOwner::m_bankAsset");
static_assert(offsetof(EffectOwner, m_b78) == 0x78, "EffectOwner::m_b78");
static_assert(offsetof(EffectOwner, m_trackCount) == 0xf0, "EffectOwner::m_trackCount");
static_assert(offsetof(EffectOwner, m_f100) == 0x100, "EffectOwner::m_f100");
static_assert(offsetof(EffectOwner, m_holder120) == 0x120, "EffectOwner::m_holder120");
static_assert(offsetof(EffectOwner, m_holder178) == 0x178, "EffectOwner::m_holder178");
static_assert(offsetof(EffectOwner, m_holder1d0) == 0x1d0, "EffectOwner::m_holder1d0");
static_assert(offsetof(EffectOwner, m_sub278) == 0x278, "EffectOwner::m_sub278");
static_assert(offsetof(EffectOwner, m_f290) == 0x290, "EffectOwner::m_f290");
static_assert(offsetof(EffectOwner, m_ramp298) == 0x298, "EffectOwner::m_ramp298");
static_assert(offsetof(EffectOwner, m_i2b8) == 0x2b8, "EffectOwner::m_i2b8");
static_assert(offsetof(EffectOwner, m_frameCounter) == 0x2c8, "EffectOwner::m_frameCounter");
static_assert(offsetof(EffectOwner, m_b338) == 0x338, "EffectOwner::m_b338");
static_assert(offsetof(EffectOwner, m_busPending) == 0x33c, "EffectOwner::m_busPending");
static_assert(offsetof(EffectOwner, m_busStage) == 0x380, "EffectOwner::m_busStage");
static_assert(offsetof(EffectOwner, m_busRamps) == 0x3c8, "EffectOwner::m_busRamps");
static_assert(offsetof(EffectOwner, m_tree) == 0x4c8, "EffectOwner::m_tree");

// 3D Spatial Listener state & data (0x1403da670..0x1403db2d5)
struct __declspec(align(16)) AudioListenerState {
    DirectX::XMVECTOR m_v00;    // +0x00 (pos)
    DirectX::XMVECTOR m_v10;    // +0x10 (vel pos)
    DirectX::XMVECTOR m_v20;    // +0x20 (transformed vel)
    DirectX::XMVECTOR m_v30;    // +0x30 (vel)
    DirectX::XMMATRIX m_mat40;  // +0x40..+0x7f
    float m_f80;                // +0x80 (unit scale)
    float m_f84;                // +0x84
    float m_f88;                // +0x88
    float m_f8c;                // +0x8c
    float m_f90;                // +0x90
    float m_f94;                // +0x94 (speed of sound = 343.5f)
    uint32_t m_u98;             // +0x98
    float m_f9c;                // +0x9c

    AudioListenerState(); // 0x1403da670
};
static_assert(sizeof(AudioListenerState) == 0xa0, "AudioListenerState size");

struct __declspec(align(16)) AudioListenerData {
    DirectX::XMVECTOR m_inPos;      // +0x00
    DirectX::XMVECTOR m_inFwd;      // +0x10
    DirectX::XMVECTOR m_inUp;       // +0x20
    DirectX::XMVECTOR m_inVel;      // +0x30
    DirectX::XMVECTOR m_inExtra;    // +0x40
    float m_inScale;                // +0x50
    float m_inDoppler;              // +0x54
    float m_inAirAbs;               // +0x58
    float m_inF5c;                  // +0x5c
    uint32_t m_inU60;               // +0x60
    float m_inF64;                  // +0x64
    uint32_t m_pad68[2];            // +0x68
    DirectX::XMVECTOR m_curPos;     // +0x70
    DirectX::XMVECTOR m_curFwd;     // +0x80
    DirectX::XMVECTOR m_curUp;      // +0x90
    DirectX::XMVECTOR m_curVel;     // +0xa0
    DirectX::XMVECTOR m_curExtra;   // +0xb0
    float m_curScale;               // +0xc0
    float m_curScale2;              // +0xc4
    float m_curDoppler;             // +0xc8
    float m_curAirAbs;              // +0xcc
    float m_curFd0;                 // +0xd0
    uint32_t m_curUd4;              // +0xd4
    float m_curFd8;                 // +0xd8
    bool m_dirtyMat;                // +0xdc
    bool m_dirtyVel;                // +0xdd
    uint16_t m_padDE;               // +0xde
    AudioListenerState m_state;     // +0xe0..+0x17f

    AudioListenerData(); // 0x1403da750
    bool UpdateState();  // 0x1403da8a0
    void CommitInputs(float scale, float doppler, float airAbs, float scale2); // 0x1403dabd0
};
static_assert(sizeof(AudioListenerData) == 0x180, "AudioListenerData size");

struct SpeakerAngleTable {
    float frontAngle;   // +0x00
    float sideAngle;    // +0x04
    float rearAngle;    // +0x08

    void CalcPanCoords(float angle, float radius, float* outX, float* outY, bool use51) const; // 0x1403dafd0
    int32_t InitPreset(uint32_t preset); // 0x1403db260
};

// ============================================================================
// Interactive Sequence Player (0x1403d3f40..0x1403d9be2)
// ============================================================================

struct CommandPairBlock {
    uint32_t dirtyMask;     // +0x00
    uint32_t valA;          // +0x04
    uint32_t valB;          // +0x08

    void SetPair(uint32_t a, uint32_t b); // 0x1403941c0
};
static_assert(sizeof(CommandPairBlock) == 0x0c, "CommandPairBlock size");

struct SeqParamItem {
    void* m_vtable;         // +0x00
    SeqParamItem* m_prev;   // +0x08
    SeqParamItem* m_next;   // +0x10
    uint32_t m_paramId;     // +0x18
    float m_value;          // +0x1c
};
static_assert(sizeof(SeqParamItem) == 0x20, "SeqParamItem size");

struct SeqParamList {
    void* m_vtable;         // +0x00
    SeqParamItem* m_head;   // +0x08
    SeqParamItem* m_tail;   // +0x10
    uint32_t m_count;       // +0x18
    uint32_t m_pad1c;       // +0x1c

    // Same inline semantics as IntrusiveList<T>::PopFront / PushBack (ktsl2_common.h)
    SeqParamItem* PopFront() {
        SeqParamItem* item = m_head;
        if (!item) return NULL;
        --m_count;
        m_head = item->m_next;
        if (m_head != NULL) {
            m_head->m_prev = NULL;
        } else {
            m_tail = NULL;
        }
        item->m_prev = NULL;
        item->m_next = NULL;
        return item;
    }
    bool PushBack(SeqParamItem* item) {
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
};
static_assert(sizeof(SeqParamList) == 0x20, "SeqParamList size");

struct SeqSlot {
    void* m_vtable;                 // +0x00
    SeqSlot* m_prev;                // +0x08
    SeqSlot* m_next;                // +0x10
    uint32_t m_slotId;              // +0x18
    uint32_t m_flags;               // +0x1c
    SoundPlayerImpl* m_children[2]; // +0x20..+0x2f
    uint32_t m_targetId;            // +0x30
    uint32_t m_nodeId;              // +0x34
    uint32_t m_nodeIdx;             // +0x38
    uint32_t m_pad3c;               // +0x3c
    uint8_t m_snapshot[0x58];       // +0x40..+0x97
    bool m_b98;                     // +0x98
    bool m_b99;                     // +0x99
    uint8_t m_pad9a[6];             // +0x9a..+0x9f
    float m_fA0;                    // +0xa0
    float m_fA4;                    // +0xa4
    uint32_t m_uA8;                 // +0xa8
    uint32_t m_uAC;                 // +0xac
    float m_fB0;                    // +0xb0
    uint32_t m_uB4;                 // +0xb4
    ParamRamp m_ramp;               // +0xb8..+0xd3
    float m_fD4;                    // +0xd4
    float m_fD8;                    // +0xd8
    float m_fDC;                    // +0xdc
    float m_fE0;                    // +0xe0
    uint32_t m_padE4;               // +0xe4

    bool ShiftChild(uint32_t idx);  // 0x1403d6430
};
static_assert(offsetof(SeqSlot, m_children) == 0x20, "SeqSlot::m_children");
static_assert(offsetof(SeqSlot, m_snapshot) == 0x40, "SeqSlot::m_snapshot");
static_assert(offsetof(SeqSlot, m_b98) == 0x98, "SeqSlot::m_b98");
static_assert(offsetof(SeqSlot, m_fA0) == 0xa0, "SeqSlot::m_fA0");
static_assert(offsetof(SeqSlot, m_ramp) == 0xb8, "SeqSlot::m_ramp");
static_assert(offsetof(SeqSlot, m_fE0) == 0xe0, "SeqSlot::m_fE0");

struct SeqSlotList {
    void* m_vtable;         // +0x00
    SeqSlot* m_head;        // +0x08
    SeqSlot* m_tail;        // +0x10
    uint32_t m_count;       // +0x18
    uint32_t m_pad1c;       // +0x1c

    bool Remove(SeqSlot* node); // 0x1403d6930
};
static_assert(sizeof(SeqSlotList) == 0x20, "SeqSlotList size");

struct SeqPlayerImpl {
    virtual ~SeqPlayerImpl() {}                                     // [0] +0x00
    virtual void UpdateSnapshot();                                  // [1] +0x08 (0x1403d7020)
    virtual void SetParam(uint32_t paramId, float value);           // [2] +0x10 (0x1403d6d30)
    virtual int32_t SetDelay(uint32_t delay);                       // [3] +0x18 (0x1403d6f50)
    virtual bool OnChildRemoved(SoundPlayerImpl* child);            // [4] +0x20 (0x1403d69d0)
    virtual int32_t GetPlaybackPos(float* out1, uint32_t* out2);    // [5] +0x28 (0x1403d5790)
    virtual int32_t GetPlaybackSample(uint32_t* outSamples);        // [6] +0x30 (0x1403d5720)

    uint32_t m_type50;              // +0x08 (SeqOwner +0x50)
    uint32_t m_pad54;               // +0x0c (SeqOwner +0x54)
    void* m_parent58;               // +0x10 (SeqOwner +0x58)
    int32_t m_state;                // +0x18 (SeqOwner +0x60)
    uint32_t m_flags;               // +0x1c (SeqOwner +0x64)
    uint32_t m_u68;                 // +0x20 (SeqOwner +0x68)
    uint32_t m_pad6c;               // +0x24 (SeqOwner +0x6c)
    RefCountedAsset* m_bankAsset;   // +0x28 (SeqOwner +0x70)
    uint8_t m_b78;                  // +0x30 (SeqOwner +0x78)
    uint8_t m_pad79[3];             // +0x31..+0x33
    uint32_t m_u7c;                 // +0x34 (SeqOwner +0x7c)
    uint32_t m_u80;                 // +0x38 (SeqOwner +0x80)
    uint32_t m_u84;                 // +0x3c (SeqOwner +0x84)
    uint8_t m_pad88[0x68];          // +0x40..+0xa7 (SeqOwner +0x88..+0xef)
    uint32_t m_trackCount;          // +0xa8 (SeqOwner +0xf0)
    uint32_t m_padf4;               // +0xac (SeqOwner +0xf4)
    const uint8_t* m_trackBusMap;   // +0xb0 (SeqOwner +0xf8)
    float m_f100;                   // +0xb8 (SeqOwner +0x100)
    uint32_t m_u104;                // +0xbc (SeqOwner +0x104)
    uint8_t m_pad108[0x18];         // +0xc0..+0xd7 (SeqOwner +0x108..+0x11f)
    AssetHolder58 m_holder120;      // +0xd8..+0x12f (SeqOwner +0x120..+0x177)
    AssetHolder58 m_holder178;      // +0x130..+0x187 (SeqOwner +0x178..+0x1cf)
    AssetHolderA8 m_holder1d0;      // +0x188..+0x22f (SeqOwner +0x1d0..+0x277)
    SoundOwnerSub278* m_sub278;     // +0x230 (SeqOwner +0x278)
    int32_t m_i280;                 // +0x238 (SeqOwner +0x280)
    uint32_t m_pad284;              // +0x23c (SeqOwner +0x284)
    uint64_t m_u288;                // +0x240 (SeqOwner +0x288)
    uint64_t m_pad290;              // +0x248 (SeqOwner +0x290)
    OwnerRamp20 m_ramp298;          // +0x250..+0x26f (SeqOwner +0x298..+0x2b7)
    int32_t m_i2b8;                 // +0x270 (SeqOwner +0x2b8)
    int32_t m_i2bc;                 // +0x274 (SeqOwner +0x2bc)
    uint8_t m_pad2c0[0x18];         // +0x278..+0x28f (SeqOwner +0x2c0..+0x2d7)
    uint8_t m_snapshot[0x58];       // +0x290..+0x2e7 (SeqOwner +0x2d8..+0x32f)
    uint64_t m_pad330;              // +0x2e8 (SeqOwner +0x330)
    uint64_t m_rngSeed;             // +0x2f0 (SeqOwner +0x338)
    uint32_t m_slotCap;             // +0x2f8 (SeqOwner +0x340)
    uint8_t m_pad344[0x0c];         // +0x2fc..+0x307 (SeqOwner +0x344..+0x34f)
    SeqSlotList m_freeSlots;        // +0x308..+0x327 (SeqOwner +0x350..+0x36f)
    SeqSlotList m_activeSlots;      // +0x328..+0x347 (SeqOwner +0x370..+0x38f)
    uint32_t m_nodeCount;           // +0x348 (SeqOwner +0x390)
    uint32_t m_pad394;              // +0x34c (SeqOwner +0x394)
    float* m_nodeProgress;          // +0x350 (SeqOwner +0x398)
    uint32_t* m_nodeElapsed;        // +0x358 (SeqOwner +0x3a0)
    uint8_t m_pad3a8[0x10];         // +0x360..+0x36f (SeqOwner +0x3a8..+0x3b7)
    SeqParamList m_freeParams;      // +0x370..+0x38f (SeqOwner +0x3b8..+0x3d7)
    SeqParamList m_activeParams;    // +0x390..+0x3af (SeqOwner +0x3d8..+0x3f7)
    BusGainParamBlock m_busPending; // +0x3b0..+0x3f3 (SeqOwner +0x3f8..+0x43b)
    BusGainParamBlock m_busStage;   // +0x3f4..+0x437 (SeqOwner +0x43c..+0x47f)
    BusRampArray m_busRamps;        // +0x438..+0x537 (SeqOwner +0x480..+0x57f)
    CommandPairBlock m_cmdPending;  // +0x538..+0x543 (SeqOwner +0x580..+0x58b)
    CommandPairBlock m_cmdStage;    // +0x544..+0x54f (SeqOwner +0x58c..+0x597)
    uint32_t m_curTargetId;         // +0x550 (SeqOwner +0x598)
    uint32_t m_nextTargetId;        // +0x554 (SeqOwner +0x59c)
    uint32_t m_seqFlags;            // +0x558 (SeqOwner +0x5a0)
    float m_f5a4;                   // +0x55c (SeqOwner +0x5a4)
    uint32_t m_dirtyFlags;          // +0x560 (SeqOwner +0x5a8)
    ParamRamp m_fadeRamp;           // +0x564..+0x57f (SeqOwner +0x5ac..+0x5c7)
};

struct SeqOwner : public SoundOwnerBase0, public SeqPlayerImpl {
    int32_t StartPlay(void* engineCtx, uint32_t sampleRate, uint64_t* rngState,
                      RefCountedAsset** outP270, SoundOwnerSub278** outP278,
                      void* unusedParam, uint32_t* outHandle); // 0x1403d3f40
    int32_t CommitAudioParams(uint32_t sampleRate, RefCountedAsset** outP270,
                              SoundOwnerSub278** outP278); // 0x1403d4a00
    int32_t CheckDone(); // 0x1403d4ff0
    int32_t FlushPendingParams(RefCountedAsset** outP270, SoundOwnerSub278** outP278); // 0x1403d50c0
    int32_t Cleanup(RefCountedAsset** outBankAsset, RefCountedAsset** outP270,
                    SoundOwnerSub278** outP278); // 0x1403d54a0
    uint32_t GetAssetId() const; // 0x1403d5830
    int32_t GetStreamInfo(uint32_t* out0, bool* out1, uint32_t* out2) const; // 0x1403d5850
    int32_t GetSlotSnapshot(uint32_t slotId, uint32_t* outStateId, void* outSnap) const; // 0x1403d5890
    float CalcPriority(CompressorBusInfo** buses) const; // 0x1403d5970
    int32_t StopAll(void* freeListSound, void* freeListEffect, bool immediate); // 0x1403d5a90
    int32_t CheckFadeOutDone(); // 0x1403d5e50
    int32_t ReleaseAssets(); // 0x1403d6080
    int32_t ReleaseUnusedBanks(EffAssetBankMap* bankMap, EffAssetFreeList* freeList); // 0x1403d6170
    int32_t SpawnChildPlayer(void* engineCtx, uint32_t soundId, uint32_t subKey,
                             bool flag1, bool flag2, float startPos, float fadeInTime,
                             uint32_t curveType, float volScale,
                             SoundPlayerImpl** outPlayer, uint32_t* outHandle); // 0x1403d6510
    void ResetAllNodeProgress(); // 0x1403d6c30
    void ResetNodeProgressById(uint32_t nodeId); // 0x1403d6c80
    void SetSeqPair(uint32_t a, uint32_t b); // 0x1403d6f40
    void SetTrackGain(uint32_t idx, float a, float b); // 0x1403d6f60
    void SetTrackGains(uint32_t count, const uint32_t* ids, const float* vals, const float* times); // 0x1403d6f70
    int32_t Update(void* engineCtx, uint32_t sampleRate, uint32_t deltaSamples, uint32_t lookaheadSamples); // 0x1403d71c0
};
static_assert(offsetof(SeqOwner, m_state) == 0x60, "SeqOwner::m_state");
static_assert(offsetof(SeqOwner, m_flags) == 0x64, "SeqOwner::m_flags");
static_assert(offsetof(SeqOwner, m_bankAsset) == 0x70, "SeqOwner::m_bankAsset");
static_assert(offsetof(SeqOwner, m_trackCount) == 0xf0, "SeqOwner::m_trackCount");
static_assert(offsetof(SeqOwner, m_holder120) == 0x120, "SeqOwner::m_holder120");
static_assert(offsetof(SeqOwner, m_holder178) == 0x178, "SeqOwner::m_holder178");
static_assert(offsetof(SeqOwner, m_holder1d0) == 0x1d0, "SeqOwner::m_holder1d0");
static_assert(offsetof(SeqOwner, m_sub278) == 0x278, "SeqOwner::m_sub278");
static_assert(offsetof(SeqOwner, m_ramp298) == 0x298, "SeqOwner::m_ramp298");
static_assert(offsetof(SeqOwner, m_snapshot) == 0x2d8, "SeqOwner::m_snapshot");
static_assert(offsetof(SeqOwner, m_rngSeed) == 0x338, "SeqOwner::m_rngSeed");
static_assert(offsetof(SeqOwner, m_slotCap) == 0x340, "SeqOwner::m_slotCap");
static_assert(offsetof(SeqOwner, m_freeSlots) == 0x350, "SeqOwner::m_freeSlots");
static_assert(offsetof(SeqOwner, m_activeSlots) == 0x370, "SeqOwner::m_activeSlots");
static_assert(offsetof(SeqOwner, m_nodeCount) == 0x390, "SeqOwner::m_nodeCount");
static_assert(offsetof(SeqOwner, m_freeParams) == 0x3b8, "SeqOwner::m_freeParams");
static_assert(offsetof(SeqOwner, m_activeParams) == 0x3d8, "SeqOwner::m_activeParams");
static_assert(offsetof(SeqOwner, m_busPending) == 0x3f8, "SeqOwner::m_busPending");
static_assert(offsetof(SeqOwner, m_busStage) == 0x43c, "SeqOwner::m_busStage");
static_assert(offsetof(SeqOwner, m_busRamps) == 0x480, "SeqOwner::m_busRamps");
static_assert(offsetof(SeqOwner, m_cmdPending) == 0x580, "SeqOwner::m_cmdPending");
static_assert(offsetof(SeqOwner, m_cmdStage) == 0x58c, "SeqOwner::m_cmdStage");
static_assert(offsetof(SeqOwner, m_curTargetId) == 0x598, "SeqOwner::m_curTargetId");
static_assert(offsetof(SeqOwner, m_seqFlags) == 0x5a0, "SeqOwner::m_seqFlags");
static_assert(offsetof(SeqOwner, m_dirtyFlags) == 0x5a8, "SeqOwner::m_dirtyFlags");
static_assert(offsetof(SeqOwner, m_fadeRamp) == 0x5ac, "SeqOwner::m_fadeRamp");

const uint8_t* FindTransitionEdge(const uint8_t* seqData, const uint8_t* curNode,
                                  uint32_t targetId, uint32_t* outDepth); // 0x1403d5550

// ============================================================================
// Spatial Emitters (0x1403db300 EmitterBox ctor, 0x1403db5a0 SpatialEmitterBase ctor)
// Layout & mangling match ktsl2_dsp_mixer.h exactly.
// ============================================================================

struct EmitterListenerInfo;
struct ChannelRampState;

struct Mat4x4;
extern const Mat4x4* GetDefaultEmitterMatrix() throw(); // 0x140345ae0 (ktsl2_engine_core)
static __forceinline const DirectX::XMMATRIX* GetIdentityMatrix() throw() {
    return reinterpret_cast<const DirectX::XMMATRIX*>(GetDefaultEmitterMatrix());
}

struct __declspec(align(16)) EmitterVec {
    DirectX::XMVECTOR v;                // +0x00

    __forceinline explicit EmitterVec(DirectX::FXMVECTOR src) {
        _mm_store_si128(reinterpret_cast<__m128i*>(&v), _mm_castps_si128(src));
    }
};
static_assert(sizeof(EmitterVec) == 0x10, "EmitterVec size");

struct __declspec(align(16)) EmitterPose {
    DirectX::XMVECTOR m_pos;            // +0x00
    DirectX::XMVECTOR m_rot;            // +0x10
    DirectX::XMVECTOR m_scale;          // +0x20
    DirectX::XMVECTOR m_extra;          // +0x30
    float m_f40;                        // +0x40
    uint8_t pad44[12];                  // +0x44..+0x4f

    __forceinline EmitterPose() {
        _mm_store_si128(reinterpret_cast<__m128i*>(&m_pos), _mm_castps_si128(DirectX::g_XMIdentityR3));
        _mm_store_si128(reinterpret_cast<__m128i*>(&m_rot), _mm_castps_si128(DirectX::g_XMZero));
        m_scale = _mm_set1_ps(1.0f);
        _mm_store_si128(reinterpret_cast<__m128i*>(&m_extra), _mm_castps_si128(DirectX::g_XMZero));
        m_f40 = -1.0f;
    }
};
static_assert(sizeof(EmitterPose) == 0x50, "EmitterPose size");

struct __declspec(align(16)) EmitterTransform {
    EmitterPose m_pose;                 // +0x00..+0x4f
    bool m_dirty;                       // +0x50
    bool m_isIdentity;                  // +0x51
    uint8_t pad52[2];                   // +0x52..+0x53
    uint32_t m_hasPos;                  // +0x54
    uint32_t m_hasRot;                  // +0x58
    uint32_t m_hasScale;                // +0x5c
    DirectX::XMMATRIX m_mat;            // +0x60..+0x9f
    DirectX::XMMATRIX m_invMat;         // +0xa0..+0xdf

    __forceinline EmitterTransform()
        : m_pose()
        , m_dirty(false)
        , m_isIdentity(true)
        , m_hasPos(0)
        , m_hasRot(0)
        , m_hasScale(0) {
        const DirectX::XMMATRIX* id = GetIdentityMatrix();
        m_mat.r[0] = id->r[0];
        m_mat.r[1] = id->r[1];
        m_mat.r[2] = id->r[2];
        m_mat.r[3] = id->r[3];
        id = GetIdentityMatrix();
        m_invMat.r[0] = id->r[0];
        m_invMat.r[1] = id->r[1];
        m_invMat.r[2] = id->r[2];
        m_invMat.r[3] = id->r[3];
    }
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
        _mm_store_si128(reinterpret_cast<__m128i*>(&m_vec0), _mm_castps_si128(DirectX::g_XMIdentityR3));
        _mm_store_si128(reinterpret_cast<__m128i*>(&m_vec1), _mm_castps_si128(DirectX::g_XMIdentityR3));
        m_dist = 0.0f;
        m_az = 0.0f;
        m_el = 0.0f;
    }
};
static_assert(sizeof(SinglePointCache) == 0x30, "SinglePointCache size");

class EmitterBaseRoot {
public:
    uint64_t m_a08;                     // +0x08
    uint64_t m_a10;                     // +0x10
    uint64_t m_a18;                     // +0x18
    uint32_t m_a20;                     // +0x20
    uint32_t pad24;                     // +0x24

    EmitterBaseRoot() : m_a08(0), m_a10(0), m_a18(0), m_a20(0) {}
    virtual ~EmitterBaseRoot() {}
};
static_assert(sizeof(EmitterBaseRoot) == 0x28, "EmitterBaseRoot size");

class EmitterBaseA : public EmitterBaseRoot {
public:
    uint32_t m_id;                      // +0x28
    uint32_t pad2c;                     // +0x2c

    EmitterBaseA() {}
    explicit EmitterBaseA(uint32_t id) : m_id(id) {}
    virtual ~EmitterBaseA() {}
};
static_assert(sizeof(EmitterBaseA) == 0x30, "EmitterBaseA size");

class EmitterBaseB {
public:
    uint64_t m_b08;                     // +0x08 (object +0x38)
    uint64_t m_b10;                     // +0x10 (object +0x40)

    EmitterBaseB() : m_b08(0), m_b10(0) {}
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
    EmitterPose m_basePose;             // +0x60..+0xaf
    uint32_t m_activeListenerMask;      // +0xb0
    uint32_t m_cachedListenerMask;      // +0xb4
    float m_cachedParam;                // +0xb8
    float m_minDist;                    // +0xbc
    float* m_distCache;                 // +0xc0
    EmitterListenerInfo* m_listenerInfo;// +0xc8
    ChannelRampState* m_rampState;      // +0xd0
    bool m_enabled;                     // +0xd8
    uint8_t padD9[7];                   // +0xd9..+0xdf

    SpatialEmitterBase(uint32_t id, uint32_t shapeType, uint32_t maxListeners,
                       EmitterListenerInfo* listenerInfo, ChannelRampState* rampState, float* distCache); // 0x1403db5a0
    int32_t CalcMonoMixScaled(uint32_t idx, const void* panCfg, float* outMono, float unused5, float gain); // 0x1403f8780

    virtual ~SpatialEmitterBase() {}                                                  // [0]  +0x00
    virtual void CommitDirtyParams() = 0;                                             // [1]  +0x08
    virtual bool SyncCommittedParams(uint32_t invalidateMask) = 0;                    // [2]  +0x10
    virtual int32_t GetBoundingSphere(float* outCenter3, float* outRadius) = 0;       // [3]  +0x18
    virtual const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx) = 0;         // [4]  +0x20
    virtual bool IsListenerActive(uint32_t idx);                                      // [5]  +0x28
    virtual bool IsListenerCached(uint32_t idx, float param);                         // [6]  +0x30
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
    virtual bool IsListenerInfoBitSet(uint32_t idx);                                  // [20] +0xa0
    virtual float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                           const DirectX::XMVECTOR* listenerVel,
                                           float dist, float maxDist) = 0;            // [21] +0xa8
    virtual float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist) = 0; // [22] +0xb0
    virtual bool IsRampActiveBitSet(uint32_t idx);                                    // [23] +0xb8
    virtual void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                                   uint32_t deltaSamples, uint32_t rampSamples) = 0;  // [24] +0xc0
    virtual int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff,
                                         bool useCurrent) = 0;                        // [25] +0xc8
    virtual void UpdateRamps(uint32_t deltaSamples, uint32_t rampSamples);            // [26] +0xd0
    virtual float GetTransformExtra40() = 0;                                          // [27] +0xd8
    virtual void Enable();                                                            // [28] +0xe0
    virtual void Disable();                                                           // [29] +0xe8
    virtual bool IsEnabled();                                                         // [30] +0xf0

    static void operator delete(void*) {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(SpatialEmitterBase) == 0xe0, "SpatialEmitterBase size");

class __declspec(align(16)) EmitterBox : public SpatialEmitterBase {
public:
    EmitterVec m_halfExtents;           // +0xe0
    EmitterPose m_prevPose;             // +0xf0..+0x13f
    EmitterTransform m_transform;       // +0x140..+0x21f
    SinglePointCache* m_caches;         // +0x220
    float m_diagDivPi;                  // +0x228
    uint32_t pad22c;                    // +0x22c

    EmitterBox(uint32_t id, uint32_t maxListeners, EmitterListenerInfo* listenerInfo,
               ChannelRampState* rampState, void* workBuf, const DirectX::XMVECTOR* halfExtents); // 0x1403db300

    void CommitDirtyParams();
    bool SyncCommittedParams(uint32_t invalidateMask);
    int32_t GetBoundingSphere(float* outCenter3, float* outRadius);
    const DirectX::XMVECTOR* GetListenerClosestDir(uint32_t idx);
    float UpdateListenerDistance(uint32_t idx, const DirectX::XMVECTOR* listenerPos);
    float GetListenerMinDist(uint32_t idx);
    void CopyListenerDistances();
    int32_t GetSpreadRadius(float* out);
    void UpdateListenerPan(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                           const DirectX::XMMATRIX* listenerInvMat, float param);
    void UpdateListenerPanWithOffset(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                     const DirectX::XMVECTOR* closestListenerPos,
                                     const DirectX::XMVECTOR* offsetPos,
                                     const DirectX::XMMATRIX* listenerInvMat, float param);
    int32_t CalcMonoMix(uint32_t idx, const void* panCfg, float* outMono, float unused5, bool useRamp);
    int32_t CalcStereoMixScaled(uint32_t idx, const void* panCfg, float* out2, float spread, float gain, bool flatEl);
    int32_t CalcStereoMix(uint32_t idx, const void* panCfg, float* out2, float spread, bool useRamp, bool flatEl);
    int32_t Calc51MixScaled(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, float gain, bool flatEl);
    int32_t Calc51Mix(uint32_t idx, const void* panCfg, float spread, float* out6, float lfe, bool useRamp, bool flatEl);
    int32_t Calc71MixScaled(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, float gain, bool use71, bool flatEl);
    int32_t Calc71Mix(uint32_t idx, const void* panCfg, float spread, float* out8, float lfe, bool useRamp, bool use71, bool flatEl);
    float UpdateAndCalcAttenuation(uint32_t idx, const DirectX::XMVECTOR* listenerPos,
                                   const DirectX::XMVECTOR* listenerVel,
                                   float dist, float maxDist);
    float CalcListenerAttenuation(uint32_t idx, float dist, float maxDist);
    void UpdateRampTargets(uint32_t idx, const void* listenerPos, const void* obstCtx,
                           uint32_t deltaSamples, uint32_t rampSamples);
    int32_t GetRampGainAndCutoff(uint32_t idx, float* outGain, float* outCutoff, bool useCurrent);
    float GetTransformExtra40();
};
static_assert(sizeof(EmitterBox) == 0x230, "EmitterBox size");

// External helpers called by ktsl2_dsp_effects.cpp
extern void SetTrackGainEntry(void* ctrl, uint32_t trackIdx, float val, float time); // 0x140393e70
extern void SetTrackGainRamp(void* ctrl, uint32_t trackIdx, float val, uint32_t dur); // 0x140393f00
extern void SetSeqStateEntry(void* ctrl, uint32_t a1, uint32_t a2); // 0x1403941c0
extern void* ValidateStreamHeader(void* hdr); // 0x1403c36d0
extern uint32_t GetStreamHeaderExtra(const uint8_t* hdr); // 0x1403c5220
extern int32_t MapChannelIndex(uint32_t totalCh, uint32_t mask, uint32_t idx, uint32_t orderMode); // 0x140393650
struct PlayParam6b;
extern int32_t Engine_CreateSoundInstance(uint8_t* engineCtx, const PlayParam6b* param, void* owner,
                                          uint8_t* bankOverride, void* busRoute, void* emitter,
                                          void* voiceLimitGrp, void* catReg, uint32_t curveType,
                                          void** outPlayer, uint32_t* outHandle); // 0x14033f410 (ktsl2_engine_core)
static __forceinline int32_t SeqEngineCreateSoundInstance(void* engineCtx, const void* param, void* owner,
                                                          void* bankOverride, void* busRoute, void* emitter,
                                                          void* voiceLimitGrp, void* catReg, uint32_t curveType,
                                                          SoundPlayerImpl** outPlayer, uint32_t* outHandle) {
    return Engine_CreateSoundInstance(
        reinterpret_cast<uint8_t*>(engineCtx),
        reinterpret_cast<const PlayParam6b*>(param),
        owner,
        reinterpret_cast<uint8_t*>(bankOverride),
        busRoute, emitter, voiceLimitGrp, catReg, curveType,
        reinterpret_cast<void**>(outPlayer), outHandle);
}

} // namespace ktsl2
