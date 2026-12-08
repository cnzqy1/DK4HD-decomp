#pragma once

#include "ktsl2_dsp.h"
#include <objbase.h>
#include <mfapi.h>
#include <mfidl.h>
#include <mftransform.h>
#include <mferror.h>
#include <wmcodecdsp.h>
#include <mmreg.h>
#include <ks.h>
#include <ksmedia.h>

namespace ktsl2 {

extern const uint64_t kCacherInvalidPos;

// Stream cacher interface used by decoders (matches Ktsl2FileCacher / Ktsl2MemCacher vtable)
class __declspec(novtable) IStreamCacher {
public:
    virtual int32_t SetRange(uint64_t startPos, uint64_t endPos, uint64_t loopPos) = 0; // +0x00
    virtual int32_t GetRange(uint64_t* outStart, uint64_t* outEnd, uint64_t* outLoopPos) = 0; // +0x08
    virtual void vfunc_10() = 0;                                        // +0x10
    virtual bool IsAllCached() = 0;                                     // +0x18
    virtual void vfunc_20() = 0;                                        // +0x20
    virtual uint64_t GetFileSize() = 0;                                 // +0x28
    virtual int32_t Seek(uint64_t pos) = 0;                             // +0x30
    virtual int32_t Advance(uint32_t bytes) = 0;                        // +0x38
    virtual uint64_t GetCurrentPos() = 0;                               // +0x40
    virtual uint64_t GetCacheCapacity() = 0;                            // +0x48
    virtual uint64_t GetCachedBytes() = 0;                              // +0x50
    virtual const void* GetReadPtr(uint32_t* outAvailBytes) = 0;        // +0x58
    virtual int32_t RequestRead(uint32_t maxBytes, uint32_t minBytes) = 0; // +0x60
    virtual void CancelRead() = 0;                                      // +0x68
    virtual int32_t WaitRead(uint32_t timeoutMs) = 0;                   // +0x70
    virtual int32_t GetStatus() = 0;                                    // +0x78
    virtual void vfunc_80() = 0;                                        // +0x80
    virtual ~IStreamCacher() {}                                         // +0x88
    virtual int32_t LoadExtraData(uint64_t offset, uint32_t size) = 0;  // +0x90
    virtual void* GetExtraData() = 0;                                   // +0x98
};

struct DecoderPacketHeader {
    uint32_t type;              // +0x00
    uint32_t structSize;        // +0x04
};

struct PcmReadPacket {
    uint32_t type;              // +0x00 (0x1000)
    uint32_t structSize;        // +0x04 (>= 0x20)
    uint64_t reserved08;        // +0x08
    void* buffer;               // +0x10
    uint32_t byteSize;          // +0x18
    uint32_t pad1c;             // +0x1c
};
static_assert(sizeof(PcmReadPacket) == 0x20, "PcmReadPacket size");

struct XwmaReadPacket {
    uint32_t type;              // +0x00 (0x2000)
    uint32_t structSize;        // +0x04 (>= 0x38)
    uint64_t reserved08;        // +0x08
    void* buffer;               // +0x10
    uint32_t byteSize;          // +0x18
    uint32_t playBegin;         // +0x1c
    uint32_t playLength;        // +0x20
    uint32_t packetCount;       // +0x24
    uint32_t decodedByteSize;   // +0x28
    uint32_t reserved2c[3];     // +0x2c .. +0x37
};
static_assert(sizeof(XwmaReadPacket) == 0x38, "XwmaReadPacket size");

struct PcmFormatInfoOut {
    uint32_t sampleFormat;      // +0x00
    uint32_t validBitsPerSample;// +0x04
    uint32_t channelMask;       // +0x08
    uint32_t isBigEndian;       // +0x0c
};
static_assert(sizeof(PcmFormatInfoOut) == 0x10, "PcmFormatInfoOut size");

struct XwmaFormatInfoOut {
    uint16_t formatTag;         // +0x00
    uint16_t blockAlign;        // +0x02
    uint16_t bitsPerSample;     // +0x04
    uint16_t validBitsPerSample;// +0x06
    uint32_t avgBytesPerSec;    // +0x08
    uint32_t channelMask;       // +0x0c
    GUID subFormat;             // +0x10 .. +0x1f
};
static_assert(sizeof(XwmaFormatInfoOut) == 0x20, "XwmaFormatInfoOut size");

// Stream decoder interface (22 slots, novtable)
class __declspec(novtable) IDecoder {
public:
    virtual int32_t Attach(IStreamCacher* cacher) = 0;                  // +0x00
    virtual IStreamCacher* Detach() = 0;                                // +0x08
    virtual uint32_t GetState() = 0;                                    // +0x10
    virtual uint32_t Update() = 0;                                      // +0x18
    virtual uint32_t GetOutputFormat() = 0;                             // +0x20
    virtual uint32_t GetChannelCount() = 0;                             // +0x28
    virtual uint32_t GetSampleRate() = 0;                               // +0x30
    virtual uint32_t GetSubFormat() = 0;                                // +0x38
    virtual uint32_t GetSamplesPerBlock() = 0;                          // +0x40
    virtual uint32_t GetBlockSize() = 0;                                // +0x48
    virtual uint32_t GetTotalSamples() = 0;                             // +0x50
    virtual int32_t GetLoopInfo(uint32_t* outStart, uint32_t* outLength) = 0; // +0x58
    virtual int32_t SetLoop(bool enable) = 0;                           // +0x60
    virtual float GetCacheRatio() = 0;                                  // +0x68
    virtual bool IsCached() = 0;                                        // +0x70
    virtual uint32_t GetCurrentSample() = 0;                            // +0x78
    virtual int32_t Seek(uint32_t sample) = 0;                          // +0x80
    virtual uint32_t GetReadableSamples(bool* outEof) = 0;              // +0x88
    virtual int32_t Read(DecoderPacketHeader* pkt, bool* outEof) = 0;   // +0x90
    virtual ~IDecoder() {}                                              // +0x98
    virtual int32_t GetFormatInfo(void* outInfo, size_t infoSize) = 0;  // +0xa0
    virtual int32_t Finalize(void** outMem) = 0;                        // +0xa8
};

// Event wrapper with RAII destructor (Event_Destroy at 0x14037ab60)
struct DecoderEvent {
    HANDLE m_handle; // +0x00

    ~DecoderEvent() {
        Event_Destroy(&m_handle);
    }
    int32_t Signal() { return Event_Set(&m_handle); }
    int32_t Wait(uint32_t timeoutMs) { return Event_Wait(&m_handle, timeoutMs); }
};
static_assert(sizeof(DecoderEvent) == 0x08, "DecoderEvent size");

// ThreadWrapper (0x140382510..0x1403825c5) is defined in ktsl2_dsp.h

// ============================================================================
// KvsDecoder (size 0x88, vtable 0x1405d1000)
// ============================================================================

struct KvsHeaderInfo {
    uint32_t subFormat;         // +0x00 (this + 0x4c)
    uint32_t channels;          // +0x04 (this + 0x50)
    uint32_t sampleRate;        // +0x08 (this + 0x54)
    uint32_t samplesPerBlock;   // +0x0c (this + 0x58)
    uint32_t blockSize;         // +0x10 (this + 0x5c)
    uint32_t totalSamples;      // +0x14 (this + 0x60)
    uint32_t loopStart;         // +0x18 (this + 0x64)
    uint32_t loopLength;        // +0x1c (this + 0x68)
    uint32_t dataOffset;        // +0x20 (this + 0x6c)
    uint8_t isBigEndian;        // +0x24 (this + 0x70)
    uint8_t pad25[3];           // +0x25 .. +0x27
};
static_assert(sizeof(KvsHeaderInfo) == 0x28, "KvsHeaderInfo size");

class KvsDecoder : public IDecoder {
public:
    void* m_mem;                    // +0x08
    CriticalSectionLock m_lock;     // +0x10 .. +0x3f
    IStreamCacher* m_cacher;        // +0x40
    uint32_t m_state;               // +0x48
    KvsHeaderInfo m_info;           // +0x4c .. +0x73
    uint32_t m_pad74;               // +0x74
    uint64_t m_decodedSamples;      // +0x78
    uint32_t m_field80;             // +0x80
    bool m_loopEnabled;             // +0x84
    uint8_t m_pad85[3];             // +0x85 .. +0x87

    explicit KvsDecoder(void* mem); // 0x14042fd10 (in ktsl2_ogg_decoder.cpp)
    virtual ~KvsDecoder();          // 0x14042ff20 (SDD 0x140430120)

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int32_t Attach(IStreamCacher* cacher);
    virtual IStreamCacher* Detach();
    virtual uint32_t GetState();
    virtual uint32_t Update();
    virtual uint32_t GetOutputFormat();
    virtual uint32_t GetChannelCount();
    virtual uint32_t GetSampleRate();
    virtual uint32_t GetSubFormat();
    virtual uint32_t GetSamplesPerBlock();
    virtual uint32_t GetBlockSize();
    virtual uint32_t GetTotalSamples();
    virtual int32_t GetLoopInfo(uint32_t* outStart, uint32_t* outLength);
    virtual int32_t SetLoop(bool enable);
    virtual float GetCacheRatio();
    virtual bool IsCached();
    virtual uint32_t GetCurrentSample();
    virtual int32_t Seek(uint32_t sample);
    virtual uint32_t GetReadableSamples(bool* outEof);
    virtual int32_t Read(DecoderPacketHeader* pkt, bool* outEof);
    virtual int32_t GetFormatInfo(void* outInfo, size_t infoSize);
    virtual int32_t Finalize(void** outMem);
};
static_assert(sizeof(KvsDecoder) == 0x88, "KvsDecoder size");
static_assert(offsetof(KvsDecoder, m_info) == 0x4c, "KvsDecoder::m_info");
static_assert(offsetof(KvsDecoder, m_decodedSamples) == 0x78, "KvsDecoder::m_decodedSamples");
static_assert(offsetof(KvsDecoder, m_loopEnabled) == 0x84, "KvsDecoder::m_loopEnabled");

// ============================================================================
// WavDecoder (size 0x88, vtable 0x1405d0e50)
// ============================================================================

struct WavHeaderInfo {
    uint32_t sampleFormat;          // +0x00 (this + 0x4c)
    uint32_t channels;              // +0x04 (this + 0x50)
    uint32_t sampleRate;            // +0x08 (this + 0x54)
    uint32_t samplesPerBlock;       // +0x0c (this + 0x58)
    uint32_t blockSize;             // +0x10 (this + 0x5c)
    uint32_t totalSamples;          // +0x14 (this + 0x60)
    uint32_t loopStart;             // +0x18 (this + 0x64)
    uint32_t loopLength;            // +0x1c (this + 0x68)
    uint32_t validBitsPerSample;    // +0x20 (this + 0x6c)
    uint32_t channelMask;           // +0x24 (this + 0x70)
    uint32_t dataOffset;            // +0x28 (this + 0x74)
};
static_assert(sizeof(WavHeaderInfo) == 0x2c, "WavHeaderInfo size");

class WavDecoder : public IDecoder {
public:
    void* m_mem;                    // +0x08
    CriticalSectionLock m_lock;     // +0x10 .. +0x3f
    IStreamCacher* m_cacher;        // +0x40
    uint32_t m_state;               // +0x48
    WavHeaderInfo m_info;           // +0x4c .. +0x77
    uint64_t m_decodedSamples;      // +0x78
    uint32_t m_field80;             // +0x80
    bool m_loopEnabled;             // +0x84
    uint8_t m_pad85[3];             // +0x85 .. +0x87

    explicit WavDecoder(void* mem); // 0x14042fd90
    virtual ~WavDecoder();          // 0x14042ff80 (SDD 0x1404301a0)

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int32_t Attach(IStreamCacher* cacher);
    virtual IStreamCacher* Detach();
    virtual uint32_t GetState();
    virtual uint32_t Update();
    virtual uint32_t GetOutputFormat();
    virtual uint32_t GetChannelCount();
    virtual uint32_t GetSampleRate();
    virtual uint32_t GetSubFormat();
    virtual uint32_t GetSamplesPerBlock();
    virtual uint32_t GetBlockSize();
    virtual uint32_t GetTotalSamples();
    virtual int32_t GetLoopInfo(uint32_t* outStart, uint32_t* outLength);
    virtual int32_t SetLoop(bool enable);
    virtual float GetCacheRatio();
    virtual bool IsCached();
    virtual uint32_t GetCurrentSample();
    virtual int32_t Seek(uint32_t sample);
    virtual uint32_t GetReadableSamples(bool* outEof);
    virtual int32_t Read(DecoderPacketHeader* pkt, bool* outEof);
    virtual int32_t GetFormatInfo(void* outInfo, size_t infoSize);
    virtual int32_t Finalize(void** outMem);
};
static_assert(sizeof(WavDecoder) == 0x88, "WavDecoder size");
static_assert(offsetof(WavDecoder, m_info) == 0x4c, "WavDecoder::m_info");
static_assert(offsetof(WavDecoder, m_decodedSamples) == 0x78, "WavDecoder::m_decodedSamples");

// ============================================================================
// XwmaDecoder (size 0xc0, vtable 0x1405d0f28)
// ============================================================================

#pragma pack(push, 1)
struct XwmaHeaderInfo {
    uint32_t field00;               // +0x00 (this + 0x54)
    uint32_t riffSize;              // +0x04 (this + 0x58)
    WAVEFORMATEXTENSIBLE wfext;     // +0x08 (this + 0x5c .. +0x83)
    uint32_t totalSamples;          // +0x30 (this + 0x84)
    uint32_t loopStart;             // +0x34 (this + 0x88)
    uint32_t loopLength;            // +0x38 (this + 0x8c)
    uint32_t packetCount;           // +0x3c (this + 0x90)
    uint32_t dataOffset;            // +0x40 (this + 0x94)
    uint32_t dataSize;              // +0x44 (this + 0x98)
    uint32_t dpdsOffset;            // +0x48 (this + 0x9c)
    uint32_t dpdsSize;              // +0x4c (this + 0xa0)
};
#pragma pack(pop)
static_assert(sizeof(XwmaHeaderInfo) == 0x50, "XwmaHeaderInfo size");

class XwmaDecoder : public IDecoder {
public:
    void* m_mem;                    // +0x08
    uint32_t* m_dpdsTable;          // +0x10
    CriticalSectionLock m_lock;     // +0x18 .. +0x47
    IStreamCacher* m_cacher;        // +0x48
    uint32_t m_state;               // +0x50
    XwmaHeaderInfo m_info;          // +0x54 .. +0xa3
    uint32_t m_padA4;               // +0xa4
    uint64_t m_decodedSamples;      // +0xa8
    uint32_t m_seekOffsetSamples;   // +0xb0
    uint32_t m_fieldB4;             // +0xb4
    bool m_loopEnabled;             // +0xb8
    uint8_t m_loadPhase;            // +0xb9
    uint8_t m_padBA[6];             // +0xba .. +0xbf

    explicit XwmaDecoder(void* mem);// 0x14042fe10
    virtual ~XwmaDecoder();         // 0x14042ffe0 (SDD 0x140430220)

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    int32_t ParseHeader();          // 0x1404347b0

    virtual int32_t Attach(IStreamCacher* cacher);
    virtual IStreamCacher* Detach();
    virtual uint32_t GetState();
    virtual uint32_t Update();
    virtual uint32_t GetOutputFormat();
    virtual uint32_t GetChannelCount();
    virtual uint32_t GetSampleRate();
    virtual uint32_t GetSubFormat();
    virtual uint32_t GetSamplesPerBlock();
    virtual uint32_t GetBlockSize();
    virtual uint32_t GetTotalSamples();
    virtual int32_t GetLoopInfo(uint32_t* outStart, uint32_t* outLength);
    virtual int32_t SetLoop(bool enable);
    virtual float GetCacheRatio();
    virtual bool IsCached();
    virtual uint32_t GetCurrentSample();
    virtual int32_t Seek(uint32_t sample);
    virtual uint32_t GetReadableSamples(bool* outEof);
    virtual int32_t Read(DecoderPacketHeader* pkt, bool* outEof);
    virtual int32_t GetFormatInfo(void* outInfo, size_t infoSize);
    virtual int32_t Finalize(void** outMem);
};
static_assert(sizeof(XwmaDecoder) == 0xc0, "XwmaDecoder size");
static_assert(offsetof(XwmaDecoder, m_lock) == 0x18, "XwmaDecoder::m_lock");
static_assert(offsetof(XwmaDecoder, m_info) == 0x54, "XwmaDecoder::m_info");
static_assert(offsetof(XwmaDecoder, m_decodedSamples) == 0xa8, "XwmaDecoder::m_decodedSamples");
static_assert(offsetof(XwmaDecoder, m_loopEnabled) == 0xb8, "XwmaDecoder::m_loopEnabled");
static_assert(offsetof(XwmaDecoder, m_loadPhase) == 0xb9, "XwmaDecoder::m_loadPhase");

// ============================================================================
// AacDecoder (size 0x158, vtable 0x1405d10d8)
// ============================================================================

struct AacDecoderConfig {
    uint32_t maxChannels;           // +0x00
    int32_t threadPriority;         // +0x04
    uint32_t threadAffinity;        // +0x08
    uint32_t stackSize;             // +0x0c
};
static_assert(sizeof(AacDecoderConfig) == 0x10, "AacDecoderConfig size");

struct KtacHeaderInfo {
    uint32_t channels;              // +0x00 (this + 0xe4)
    uint32_t coreSampleRate;        // +0x04 (this + 0xe8)
    uint32_t sbrFactor;             // +0x08 (this + 0xec)
    uint32_t samplesPerBlock;       // +0x0c (this + 0xf0)
    uint32_t blockSize;             // +0x10 (this + 0xf4)
    uint32_t totalCoreSamples;      // +0x14 (this + 0xf8)
    uint32_t loopStartCore;         // +0x18 (this + 0xfc)
    uint32_t loopLengthCore;        // +0x1c (this + 0x100)
    uint32_t encoderDelay;          // +0x20 (this + 0x104)
    uint32_t endPadding;            // +0x24 (this + 0x108)
    uint32_t loopStartSkip;         // +0x28 (this + 0x10c)
    uint32_t loopEndPad;            // +0x2c (this + 0x110)
    uint32_t loopStartFrame;        // +0x30 (this + 0x114)
    uint32_t loopEndFrame;          // +0x34 (this + 0x118)
    uint32_t dataOffset;            // +0x38 (this + 0x11c)
    uint32_t dataSize;              // +0x3c (this + 0x120)
    uint32_t frameTableOffset;      // +0x40 (this + 0x124)
    uint32_t frameCount;            // +0x44 (this + 0x128)
};
static_assert(sizeof(KtacHeaderInfo) == 0x48, "KtacHeaderInfo size");

class AacDecoder : public IDecoder {
public:
    void* m_mem;                    // +0x08
    CriticalSectionLock m_lock;     // +0x10 .. +0x3f
    ThreadWrapper m_thread;         // +0x40 .. +0x8f
    int32_t m_threadPriority;       // +0x90
    uint32_t m_threadAffinity;      // +0x94
    DecoderEvent m_reqEvent;        // +0x98
    uint32_t m_maxChannels;         // +0xa0
    uint32_t m_padA4;               // +0xa4
    void* m_ringBuf[3];             // +0xa8 .. +0xbf
    uint32_t m_ringSamples[3];      // +0xc0 .. +0xcb
    uint32_t m_ringCount;           // +0xcc
    uint32_t m_ringReadIdx;         // +0xd0
    uint32_t m_skipSamples;         // +0xd4
    IStreamCacher* m_cacher;        // +0xd8
    uint32_t m_state;               // +0xe0
    KtacHeaderInfo m_info;          // +0xe4 .. +0x12b
    uint32_t m_pad12c;              // +0x12c
    uint32_t* m_frameSizes;         // +0x130
    uint32_t m_loopStartByteOffset; // +0x138
    uint32_t m_currentSample;       // +0x13c
    uint32_t m_pendingSeekSample;   // +0x140
    uint32_t m_currentFrame;        // +0x144
    uint64_t m_decodedSamples;      // +0x148
    uint32_t m_field150;            // +0x150
    bool m_loopEnabled;             // +0x154
    bool m_eofReached;              // +0x155
    uint8_t m_pad156[2];            // +0x156 .. +0x157

    AacDecoder(void* mem, const AacDecoderConfig* cfg); // 0x14042fb80 (in ktsl2_ogg_decoder.cpp)
    virtual ~AacDecoder();                              // 0x14042feb0 (SDD 0x140430080)

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    int32_t Initialize();                               // 0x1404344d0
    uint32_t CalcFrameOffset(uint32_t frameIdx);        // 0x1404318b0
    static unsigned int ThreadEntry(void* param);       // 0x140436110
    uint32_t DecodeThreadMain();                        // 0x140436160

    virtual int32_t Attach(IStreamCacher* cacher);
    virtual IStreamCacher* Detach();
    virtual uint32_t GetState();
    virtual uint32_t Update();
    virtual uint32_t GetOutputFormat();
    virtual uint32_t GetChannelCount();
    virtual uint32_t GetSampleRate();
    virtual uint32_t GetSubFormat();
    virtual uint32_t GetSamplesPerBlock();
    virtual uint32_t GetBlockSize();
    virtual uint32_t GetTotalSamples();
    virtual int32_t GetLoopInfo(uint32_t* outStart, uint32_t* outLength);
    virtual int32_t SetLoop(bool enable);
    virtual float GetCacheRatio();
    virtual bool IsCached();
    virtual uint32_t GetCurrentSample();
    virtual int32_t Seek(uint32_t sample);
    virtual uint32_t GetReadableSamples(bool* outEof);
    virtual int32_t Read(DecoderPacketHeader* pkt, bool* outEof);
    virtual int32_t GetFormatInfo(void* outInfo, size_t infoSize);
    virtual int32_t Finalize(void** outMem);
};
static_assert(sizeof(AacDecoder) == 0x158, "AacDecoder size");
static_assert(offsetof(AacDecoder, m_thread) == 0x40, "AacDecoder::m_thread");
static_assert(offsetof(AacDecoder, m_reqEvent) == 0x98, "AacDecoder::m_reqEvent");
static_assert(offsetof(AacDecoder, m_ringBuf) == 0xa8, "AacDecoder::m_ringBuf");
static_assert(offsetof(AacDecoder, m_cacher) == 0xd8, "AacDecoder::m_cacher");
static_assert(offsetof(AacDecoder, m_info) == 0xe4, "AacDecoder::m_info");
static_assert(offsetof(AacDecoder, m_frameSizes) == 0x130, "AacDecoder::m_frameSizes");
static_assert(offsetof(AacDecoder, m_decodedSamples) == 0x148, "AacDecoder::m_decodedSamples");

// Factory / Size / Destroy functions
uint32_t GetAacDecoderMemorySize(uint32_t maxChannels);  // 0x140434bf0
uint32_t GetKvsDecoderMemorySize();                      // 0x140434c10
uint32_t GetWavDecoderMemorySize();                      // 0x140434c20
uint32_t GetXwmaDecoderMemorySize();                     // 0x140434c30

int32_t CreateAacDecoder(void* mem, uint32_t memSize, const AacDecoderConfig* cfg, IDecoder** outDecoder); // 0x140430da0
int32_t CreateKvsDecoder(void* mem, uint32_t memSize, IDecoder** outDecoder);                               // 0x140430e30
int32_t CreateWavDecoder(void* mem, uint32_t memSize, IDecoder** outDecoder);                               // 0x140430ea0
int32_t CreateXwmaDecoder(void* mem, uint32_t memSize, IDecoder** outDecoder);                              // 0x140430f10
int32_t DestroyDecoder(IDecoder* decoder, void** outMem);                                                   // 0x140431300

} // namespace ktsl2
