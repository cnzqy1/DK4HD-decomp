#include "ktsl2_mf_decoder.h"
#include <string.h>

namespace ktsl2 {

// ============================================================================
// Factory / Size / Destroy Functions
// ============================================================================

// FUNCTION: KTSL2 0x140434bf0
uint32_t GetAacDecoderMemorySize(uint32_t maxChannels) {
    uint64_t blocks = ((uint64_t)maxChannels * 0x1000 + 15) >> 4;
    return ((uint32_t)(blocks * 3) << 4) + 0x170;
}

// FUNCTION: KTSL2 0x140434c10
uint32_t GetKvsDecoderMemorySize() {
    return 0x90;
}

// FUNCTION: KTSL2 0x140434c20
uint32_t GetWavDecoderMemorySize() {
    return 0x90;
}

// FUNCTION: KTSL2 0x140434c30
uint32_t GetXwmaDecoderMemorySize() {
    return 0xc8;
}

// FUNCTION: KTSL2 0x140430da0
int32_t CreateAacDecoder(void* mem, uint32_t memSize, const AacDecoderConfig* cfg, IDecoder** outDecoder) {
    if (mem == NULL || memSize == 0 || outDecoder == NULL) {
        return -1;
    }
    void* aligned = (void*)(((uintptr_t)mem + 7) & ~(uintptr_t)7);
    AacDecoder* dec = new (aligned) AacDecoder(mem, cfg);
    int32_t ret = dec->Initialize();
    if (ret == 0) {
        *outDecoder = dec;
    }
    return ret;
}

// FUNCTION: KTSL2 0x140430e30
int32_t CreateKvsDecoder(void* mem, uint32_t memSize, IDecoder** outDecoder) {
    if (mem == NULL || memSize == 0 || outDecoder == NULL) {
        return -1;
    }
    void* aligned = (void*)(((uintptr_t)mem + 7) & ~(uintptr_t)7);
    KvsDecoder* dec = new (aligned) KvsDecoder(mem);
    *outDecoder = dec;
    return 0;
}

// FUNCTION: KTSL2 0x140430ea0
int32_t CreateWavDecoder(void* mem, uint32_t memSize, IDecoder** outDecoder) {
    if (mem == NULL || memSize == 0 || outDecoder == NULL) {
        return -1;
    }
    void* aligned = (void*)(((uintptr_t)mem + 7) & ~(uintptr_t)7);
    WavDecoder* dec = new (aligned) WavDecoder(mem);
    *outDecoder = dec;
    return 0;
}

// FUNCTION: KTSL2 0x140430f10
int32_t CreateXwmaDecoder(void* mem, uint32_t memSize, IDecoder** outDecoder) {
    if (mem == NULL || memSize == 0 || outDecoder == NULL) {
        return -1;
    }
    void* aligned = (void*)(((uintptr_t)mem + 7) & ~(uintptr_t)7);
    XwmaDecoder* dec = new (aligned) XwmaDecoder(mem);
    *outDecoder = dec;
    return 0;
}

// FUNCTION: KTSL2 0x140431300
int32_t DestroyDecoder(IDecoder* decoder, void** outMem) {
    if (decoder == NULL) {
        return -1;
    }
    int32_t ret = decoder->Finalize(outMem);
    if (ret == 0) {
        decoder->~IDecoder();
        return 0;
    }
    return ret;
}

// ============================================================================
// Header Parsing Helpers
// ============================================================================

// KVS file header (0x30 bytes)
struct KvsFileHeader {
    uint32_t magic;             // +0x00 "KVS"
    uint32_t fileSize;          // +0x04
    uint32_t dataOffset;        // +0x08
    uint32_t subFormat;         // +0x0c
    uint32_t channels;          // +0x10
    uint32_t sampleRate;        // +0x14
    uint32_t bitsPerSample;     // +0x18
    uint32_t reserved1c;        // +0x1c
    uint32_t totalSamples;      // +0x20
    uint32_t loopStart;         // +0x24
    uint32_t loopLength;        // +0x28
    uint8_t isBigEndian;        // +0x2c
    uint8_t pad2d[3];           // +0x2d .. +0x2f
};
static_assert(sizeof(KvsFileHeader) == 0x30, "KvsFileHeader size");

static inline int32_t CheckKvsMagic(const void* data, uint32_t dataSize, uint64_t fileSize) {
    if (data == NULL || dataSize == 0 || fileSize == 0) {
        return -1;
    }
    uint32_t checkSize = dataSize;
    if (checkSize > fileSize) {
        checkSize = (uint32_t)fileSize;
    }
    if (checkSize < 4) {
        return -44;
    }
    return (*(const uint32_t*)data == 0x53564b56) ? 0 : -37;
}

// FUNCTION: KTSL2 0x1404326f0
__declspec(noinline) int32_t ParseKvsHeader(KvsHeaderInfo* outInfo, const void* data, uint32_t dataSize, uint64_t fileSize) {
    int32_t ret = CheckKvsMagic(data, dataSize, fileSize);
    if (ret != 0) {
        return ret;
    }
    const KvsFileHeader* hdr = (const KvsFileHeader*)data;
    if (dataSize < 0x30) {
        return -37;
    }
    outInfo->subFormat = hdr->subFormat;
    outInfo->channels = hdr->channels;
    outInfo->sampleRate = hdr->sampleRate;
    outInfo->samplesPerBlock = 1;
    // Read through a dword view (not the struct members): this keeps the
    // original imul operand order (+0x10 before +0x0c).
    outInfo->blockSize = ((const uint32_t*)data)[3] * ((const uint32_t*)data)[4]
        * ((((const uint32_t*)data)[6] + 7) >> 3);
    outInfo->totalSamples = hdr->totalSamples;
    outInfo->loopStart = hdr->loopStart;
    outInfo->loopLength = hdr->loopLength;
    outInfo->dataOffset = hdr->dataOffset;
    outInfo->isBigEndian = hdr->isBigEndian;
    return 0;
}

// FUNCTION: KTSL2 0x1404327d0
__declspec(noinline) int32_t ParseWavHeader(WavHeaderInfo* outInfo, const void* data, uint32_t dataSize, uint64_t fileSize) {
    if (data == NULL || dataSize == 0 || fileSize == 0) {
        return -1;
    }
    uint32_t checkSize = ((uint64_t)dataSize > fileSize) ? (uint32_t)fileSize : dataSize;
    if (checkSize < 0x0c) {
        return -44;
    }
    const uint8_t* bytes = (const uint8_t*)data;
    if (*(const uint32_t*)bytes != 0x46464952) { // "RIFF"
        return -37;
    }
    if (*(const uint32_t*)(bytes + 8) != 0x45564157) { // "WAVE"
        return -37;
    }
    uint32_t riffSize = *(const uint32_t*)(bytes + 4);
    if ((uint64_t)riffSize + 8 > fileSize) {
        return -37;
    }

    uint32_t rem = checkSize - 0x0c;
    const uint8_t* ptr = bytes + 0x0c;

    uint32_t blockAlign = 0;
    uint32_t fmtType = 0;
    uint32_t sampleRate = 0;
    uint32_t loopStart = 0;
    uint16_t channels = 0;
    uint32_t channelMask = 0;
    uint32_t loopLength = 0;
    uint32_t validBits = 0;
    uint32_t dataChunkSize = 0;
    uint32_t dataOffset = 0;

    while (rem != 0) {
        if (rem < 8) {
            return -44;
        }
        uint32_t chunkId = *(const uint32_t*)ptr;
        uint32_t chunkSize = *(const uint32_t*)(ptr + 4);
        const uint8_t* chunkData = ptr + 8;
        rem -= 8;

        if (chunkId == 0x20746d66) { // "fmt "
            if (chunkSize > rem) {
                return -44;
            }
            if (chunkSize < 0x10) {
                return -37;
            }
            uint16_t formatTag = *(const uint16_t*)chunkData;
            channels = *(const uint16_t*)(chunkData + 2);
            sampleRate = *(const uint32_t*)(chunkData + 4);
            blockAlign = *(const uint16_t*)(chunkData + 0x0c);
            uint32_t bitsPerSample;
            if (formatTag == WAVE_FORMAT_EXTENSIBLE) {
                if (chunkSize < 0x28) {
                    return -37;
                }
                if (*(const uint16_t*)(chunkData + 0x10) != 0x16) {
                    return -37;
                }
                uint16_t bits = *(const uint16_t*)(chunkData + 0x0e);
                bitsPerSample = bits;
                if ((bits & 7) != 0) {
                    return -37;
                }
                validBits = *(const uint16_t*)(chunkData + 0x12);
                channelMask = *(const uint32_t*)(chunkData + 0x14);
                const GUID* subFmt = (const GUID*)(chunkData + 0x18);
                if (memcmp(subFmt, &KSDATAFORMAT_SUBTYPE_PCM, sizeof(GUID)) == 0) {
                    if (bits < validBits) {
                        return -37;
                    }
                    switch (bitsPerSample) {
                    case 8:  fmtType = 1; break;
                    case 16: fmtType = 2; break;
                    case 24: fmtType = 3; break;
                    case 32: fmtType = 4; break;
                    default: return -37;
                    }
                } else if (memcmp(subFmt, &KSDATAFORMAT_SUBTYPE_IEEE_FLOAT, sizeof(GUID)) == 0) {
                    if (bits != 32 || validBits != 32) {
                        return -37;
                    }
                    fmtType = 5;
                } else {
                    return -37;
                }
            } else {
                uint16_t bits = *(const uint16_t*)(chunkData + 0x0e);
                bitsPerSample = bits;
                if ((bits & 7) != 0) {
                    return -37;
                }
                switch (formatTag) {
                case WAVE_FORMAT_PCM:
                    switch (bitsPerSample) {
                    case 8:  fmtType = 1; break;
                    case 16: fmtType = 2; break;
                    case 24: fmtType = 3; break;
                    case 32: fmtType = 4; break;
                    default: return -37;
                    }
                    break;
                case WAVE_FORMAT_IEEE_FLOAT:
                    if (bits != 32) {
                        return -37;
                    }
                    fmtType = 5;
                    break;
                default:
                    return -37;
                }
            }
            if ((uint32_t)blockAlign != (bitsPerSample >> 3) * (uint32_t)channels) {
                return -37;
            }
        } else if (chunkId == 0x6c706d73) { // "smpl"
            if (chunkSize > rem) {
                return -44;
            }
            if (chunkSize < 0x24) {
                return -37;
            }
            uint32_t numLoops = *(const uint32_t*)(chunkData + 0x1c);
            if (numLoops != 0) {
                if ((uint64_t)chunkSize < (uint64_t)(numLoops - 1) * 0x18 + 0x3c) {
                    return -37;
                }
                uint32_t start = *(const uint32_t*)(chunkData + 0x2c);
                if (*(const uint32_t*)(chunkData + 0x28) == 0) {
                    uint32_t end = *(const uint32_t*)(chunkData + 0x30);
                    loopStart = start;
                    loopLength = end - start + 1;
                }
            }
        } else if (chunkId == 0x61746164) { // "data"
            dataOffset = checkSize - rem;
            dataChunkSize = chunkSize;
            break;
        }

        uint32_t paddedSize = (chunkSize + 1) & ~1u;
        if (paddedSize > rem) {
            break;
        }
        rem -= paddedSize;
        ptr = chunkData + paddedSize;
    }

    if (dataOffset == 0) {
        if (rem != 0) {
            return -44;
        }
        return -37;
    }
    if (fmtType == 0 || channels == 0 || sampleRate == 0) {
        return -37;
    }

    memset(outInfo, 0, sizeof(WavHeaderInfo));
    outInfo->channels = channels;
    outInfo->sampleRate = sampleRate;
    outInfo->samplesPerBlock = 1;
    outInfo->validBitsPerSample = validBits;
    outInfo->channelMask = channelMask;

    switch (fmtType) {
    case 1:
        outInfo->sampleFormat = 2;
        outInfo->blockSize = channels;
        break;
    case 2:
        outInfo->sampleFormat = 5;
        outInfo->blockSize = channels * 2;
        break;
    case 3:
        outInfo->sampleFormat = 8;
        outInfo->blockSize = channels * 3;
        break;
    case 4:
        outInfo->sampleFormat = 11;
        outInfo->blockSize = channels * 4;
        break;
    case 5:
        outInfo->sampleFormat = 12;
        outInfo->blockSize = channels * 4;
        break;
    default:
        return -37;
    }

    uint32_t totalSamples = dataChunkSize / outInfo->blockSize;
    outInfo->totalSamples = totalSamples;
    if (loopStart < totalSamples && loopLength != 0) {
        outInfo->loopStart = loopStart;
        outInfo->loopLength = loopLength;
        if (loopStart + loopLength > totalSamples) {
            outInfo->loopLength = totalSamples - loopStart;
        }
    } else {
        outInfo->loopStart = 0;
        outInfo->loopLength = 0;
    }
    outInfo->dataOffset = dataOffset;
    return 0;
}

// FUNCTION: KTSL2 0x140430ba0
static __declspec(noinline) int32_t CheckXwmaRiff(const void* data, uint32_t dataSize, uint64_t fileSize, uint32_t* outRiffSize) {
    if (data == NULL || dataSize == 0 || fileSize == 0) {
        return -1;
    }
    uint32_t checkSize = ((uint64_t)dataSize > fileSize) ? (uint32_t)fileSize : dataSize;
    if (checkSize < 0x0c) {
        return -44;
    }
    const uint8_t* bytes = (const uint8_t*)data;
    if (*(const uint32_t*)bytes != 0x46464952) { // "RIFF"
        return -37;
    }
    if (*(const uint32_t*)(bytes + 8) != 0x414d5758) { // "XWMA"
        return -37;
    }
    uint32_t riffSize = *(const uint32_t*)(bytes + 4);
    if ((uint64_t)riffSize + 8 > fileSize) {
        return -37;
    }
    if (outRiffSize != NULL) {
        *outRiffSize = riffSize;
    }
    return 0;
}

// FUNCTION: KTSL2 0x1404324b0
__declspec(noinline) int32_t ParseKtacHeader(const void* data, uint32_t dataSize, uint64_t fileSize, KtacHeaderInfo* outInfo) {
    if (data == NULL || dataSize == 0 || fileSize == 0) {
        return -1;
    }
    uint32_t checkSize = ((uint64_t)dataSize > fileSize) ? (uint32_t)fileSize : dataSize;
    if (checkSize < 0x40) {
        return -44;
    }
    const uint8_t* bytes = (const uint8_t*)data;
    if (*(const uint32_t*)bytes != 0x4341544b) { // "KTAC"
        return -37;
    }
    if (outInfo == NULL) {
        return 0;
    }

    uint32_t totalTrim = (uint32_t)*(const uint16_t*)(bytes + 0x24) + (uint32_t)*(const uint16_t*)(bytes + 0x26);
    uint32_t fileBytes = *(const uint32_t*)(bytes + 0x08);
    if ((uint64_t)fileBytes > fileSize) {
        return -37;
    }
    struct KtacOffs { uint32_t a, b, c, off, sz; };
    if (((const KtacOffs*)data)->off + ((const KtacOffs*)data)->sz > fileBytes) {
        return -37;
    }
    if (*(const uint16_t*)(bytes + 0x22) != 0x400) {
        return -37;
    }
    uint16_t channels = *(const uint16_t*)(bytes + 0x20);
    if ((uint16_t)(channels - 1) > 5) {
        return -37;
    }
    if (*(const uint32_t*)(bytes + 0x1c) <= totalTrim) {
        return -37;
    }
    if (*(const uint32_t*)(bytes + 0x38) < 0x40) {
        return -37;
    }
    uint32_t frameCount = *(const uint32_t*)(bytes + 0x3c);
    if (frameCount < 1) {
        return -37;
    }
    if ((frameCount << 10) != *(const uint32_t*)(bytes + 0x1c)) {
        return -37;
    }

    outInfo->channels = channels;
    outInfo->coreSampleRate = *(const uint32_t*)(bytes + 0x18);
    outInfo->samplesPerBlock = *(const uint16_t*)(bytes + 0x22);
    outInfo->totalCoreSamples = *(const uint32_t*)(bytes + 0x1c) - totalTrim;
    outInfo->encoderDelay = *(const uint16_t*)(bytes + 0x24);
    outInfo->endPadding = *(const uint16_t*)(bytes + 0x26);
    outInfo->dataOffset = *(const uint32_t*)(bytes + 0x0c);
    outInfo->dataSize = *(const uint32_t*)(bytes + 0x10);
    outInfo->frameTableOffset = *(const uint32_t*)(bytes + 0x38);
    outInfo->frameCount = *(const uint32_t*)(bytes + 0x3c);

    if ((bytes[0x14] & 2) != 0) {
        outInfo->loopStartFrame = *(const uint32_t*)(bytes + 0x28);
        outInfo->loopStartSkip = *(const uint16_t*)(bytes + 0x30);
        outInfo->loopEndFrame = *(const uint32_t*)(bytes + 0x2c);
        outInfo->loopEndPad = *(const uint16_t*)(bytes + 0x32);
        uint32_t loopStart = *(const uint16_t*)(bytes + 0x22) * *(const uint32_t*)(bytes + 0x28)
                           + *(const uint16_t*)(bytes + 0x30);
        outInfo->loopStartCore = loopStart;
        uint32_t loopEnd = (*(const uint32_t*)(bytes + 0x2c) + 1) * *(const uint16_t*)(bytes + 0x22)
                         - *(const uint16_t*)(bytes + 0x32);
        outInfo->loopLengthCore = loopEnd - loopStart;
    } else {
        outInfo->loopStartFrame = outInfo->encoderDelay / *(const uint16_t*)(bytes + 0x22);
        outInfo->loopStartSkip = outInfo->encoderDelay % *(const uint16_t*)(bytes + 0x22);
        outInfo->loopEndFrame = outInfo->frameCount - 1;
        outInfo->loopEndPad = outInfo->endPadding;
        outInfo->loopStartCore = outInfo->encoderDelay;
        outInfo->loopLengthCore = 0;
    }

    outInfo->loopEndFrame -= outInfo->loopEndPad / *(const uint16_t*)(bytes + 0x22);
    outInfo->loopEndPad %= *(const uint16_t*)(bytes + 0x22);
    outInfo->sbrFactor = (*(const uint32_t*)(bytes + 0x14) & 1) + 1;
    return 0;
}

// ============================================================================
// KvsDecoder (0x14042ff20 .. 0x140437920)
// ============================================================================

// FUNCTION: KTSL2 0x14042ff20
KvsDecoder::~KvsDecoder() {
}

// FUNCTION: KTSL2 0x140430440
int32_t KvsDecoder::Attach(IStreamCacher* cacher) {
    DspScopedLock lock(&m_lock);
    if (m_cacher != NULL) {
        return -38;
    }
    if (cacher == NULL) {
        return -1;
    }
    uint64_t fileSize = cacher->GetFileSize();
    if (fileSize == 0) {
        return -1;
    }
    uint64_t rangeStart;
    uint64_t rangeEnd;
    int32_t ret = cacher->GetRange(&rangeStart, &rangeEnd, NULL);
    if (ret != 0) {
        return ret;
    }
    uint64_t needBytes = (fileSize < 0x800) ? fileSize : 0x800;
    uint64_t cap = cacher->GetCacheCapacity();
    if (needBytes > cap) {
        needBytes = cap;
    }
    if (rangeStart != 0 || rangeEnd < needBytes) {
        cacher->SetRange(0, fileSize, kCacherInvalidPos);
    }
    cacher->Seek(0);
    cacher->RequestRead(0x800, 0x800);
    m_cacher = cacher;
    m_decodedSamples = 0;
    m_field80 = 0;
    m_state = 1;
    return 0;
}

// FUNCTION: KTSL2 0x140431440
IStreamCacher* KvsDecoder::Detach() {
    DspScopedLock lock(&m_lock);
    IStreamCacher* cacher = m_cacher;
    if (cacher == NULL) {
        return NULL;
    }
    m_cacher = NULL;
    m_decodedSamples = 0;
    m_field80 = 0;
    m_state = 0;
    return cacher;
}

// FUNCTION: KTSL2 0x140434090
uint32_t KvsDecoder::GetState() {
    DspScopedLock lock(&m_lock);
    return m_state;
}

// FUNCTION: KTSL2 0x140437920
uint32_t KvsDecoder::Update() {
    DspScopedLock lock(&m_lock);
    if (m_state == 1) {
        uint64_t fileSize = m_cacher->GetFileSize();
        uint64_t needBytes = (fileSize < 0x800) ? fileSize : 0x800;
        uint64_t cap = m_cacher->GetCacheCapacity();
        if (needBytes > cap) {
            needBytes = cap;
        }
        uint32_t avail;
        const void* ptr = m_cacher->GetReadPtr(&avail);
        if (ptr == NULL || avail < needBytes) {
            return 1;
        }
        if (ParseKvsHeader(&m_info, ptr, avail, m_cacher->GetFileSize()) != 0) {
            m_state = 4;
        } else {
            int32_t setRet;
            if (m_info.loopLength != 0) {
                uint32_t loopEnd = m_info.loopStart + m_info.loopLength;
                uint32_t endBytes = (loopEnd / m_info.samplesPerBlock) * m_info.blockSize;
                uint32_t loopBytes = (m_info.loopStart / m_info.samplesPerBlock) * m_info.blockSize;
                setRet = m_cacher->SetRange(m_info.dataOffset, m_info.dataOffset + endBytes, m_info.dataOffset + loopBytes);
                m_loopEnabled = true;
            } else {
                uint32_t endBytes = (m_info.totalSamples / m_info.samplesPerBlock) * m_info.blockSize;
                setRet = m_cacher->SetRange(m_info.dataOffset, m_info.dataOffset + endBytes, kCacherInvalidPos);
                m_loopEnabled = false;
            }
            m_state = (setRet == 0) ? 2 : 4;
        }
    } else if (m_state == 2) {
        if (!m_cacher->IsAllCached() && m_cacher->GetStatus() == 0) {
            uint64_t cached = m_cacher->GetCachedBytes();
            uint64_t cap = m_cacher->GetCacheCapacity();
            if (cached * 4 < cap) {
                uint32_t totalBytes = (m_info.totalSamples / m_info.samplesPerBlock) * m_info.blockSize;
                uint32_t threeSecBytes = ((m_info.sampleRate * 3) / m_info.samplesPerBlock) * m_info.blockSize;
                m_cacher->RequestRead(totalBytes, (threeSecBytes > 0x20000) ? threeSecBytes : 0x20000);
            }
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1404330b0
uint32_t KvsDecoder::GetOutputFormat() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return 0x1000;
}

// FUNCTION: KTSL2 0x1404320f0
uint32_t KvsDecoder::GetChannelCount() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.channels;
}

// FUNCTION: KTSL2 0x140433f10
uint32_t KvsDecoder::GetSampleRate() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.sampleRate;
}

// FUNCTION: KTSL2 0x140434390
uint32_t KvsDecoder::GetSubFormat() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.subFormat;
}

// FUNCTION: KTSL2 0x140433ca0
uint32_t KvsDecoder::GetSamplesPerBlock() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.samplesPerBlock;
}

// FUNCTION: KTSL2 0x140431bd0
uint32_t KvsDecoder::GetBlockSize() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.blockSize;
}

// FUNCTION: KTSL2 0x140434200
uint32_t KvsDecoder::GetTotalSamples() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.totalSamples;
}

// FUNCTION: KTSL2 0x140433330
int32_t KvsDecoder::GetLoopInfo(uint32_t* outStart, uint32_t* outLength) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2:
        if (outStart != NULL) {
            *outStart = (m_info.loopLength > 0) ? m_info.loopStart : 0;
        }
        if (outLength != NULL) {
            *outLength = m_info.loopLength;
        }
        return 0;
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1404316a0
int32_t KvsDecoder::SetLoop(bool enable) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2:
        if (m_info.loopLength == 0) {
            return -25;
        }
        m_loopEnabled = enable;
        return 0;
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140431de0
float KvsDecoder::GetCacheRatio() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0.0f;
    }
    uint64_t cached = m_cacher->GetCachedBytes();
    uint64_t cap = m_cacher->GetCacheCapacity();
    return (float)cached / (float)cap;
}

// FUNCTION: KTSL2 0x140434620
bool KvsDecoder::IsCached() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return false;
    }
    return m_cacher->IsAllCached();
}

// FUNCTION: KTSL2 0x140432290
uint32_t KvsDecoder::GetCurrentSample() {
    DspScopedLock lock(&m_lock);
    uint32_t ret;
    switch (m_state) {
    case 2:
        ret = (uint32_t)(m_cacher->GetCurrentPos() / m_info.blockSize);
        ret *= m_info.samplesPerBlock;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

// FUNCTION: KTSL2 0x140435790
int32_t KvsDecoder::Seek(uint32_t sample) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        if (sample >= m_info.totalSamples) {
            return -1;
        }
        uint32_t blockIdx = sample / m_info.samplesPerBlock;
        if (m_info.loopLength != 0) {
            uint32_t loopEnd = m_info.loopStart + m_info.loopLength;
            if (sample < loopEnd) {
                uint32_t endBytes = (loopEnd / m_info.samplesPerBlock) * m_info.blockSize;
                uint32_t loopBytes = (m_info.loopStart / m_info.samplesPerBlock) * m_info.blockSize;
                int32_t ret = m_cacher->SetRange(m_info.dataOffset, m_info.dataOffset + endBytes, m_info.dataOffset + loopBytes);
                if (ret != 0) {
                    return ret;
                }
            } else {
                uint32_t endBytes = (m_info.totalSamples / m_info.samplesPerBlock) * m_info.blockSize;
                int32_t ret = m_cacher->SetRange(m_info.dataOffset, m_info.dataOffset + endBytes, kCacherInvalidPos);
                if (ret != 0) {
                    return ret;
                }
            }
        }
        return m_cacher->Seek(blockIdx * m_info.blockSize);
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140433860
uint32_t KvsDecoder::GetReadableSamples(bool* outEof) {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    uint32_t availSamples = (uint32_t)(m_cacher->GetCachedBytes() / m_info.blockSize);
    availSamples *= m_info.samplesPerBlock;
    if (m_info.loopLength != 0) {
        uint32_t loopEnd = m_info.loopStart + m_info.loopLength;
        if (loopEnd < m_info.totalSamples) {
            if (outEof != NULL) {
                *outEof = false;
            }
            return 0;
        }
        uint32_t curSample = (uint32_t)(m_cacher->GetCurrentPos() / m_info.blockSize);
        curSample *= m_info.samplesPerBlock;
        uint32_t ret;
        if (!m_loopEnabled && curSample + availSamples >= loopEnd) {
            if (outEof != NULL) {
                *outEof = true;
            }
            ret = loopEnd - curSample;
        } else {
            if (outEof != NULL) {
                *outEof = false;
            }
            ret = availSamples;
        }
        return ret;
    }
    if (outEof != NULL) {
        uint32_t curSample = (uint32_t)(m_cacher->GetCurrentPos() / m_info.blockSize);
        curSample *= m_info.samplesPerBlock;
        *outEof = (curSample + availSamples >= m_info.totalSamples);
    }
    return availSamples;
}

// FUNCTION: KTSL2 0x140434f40
int32_t KvsDecoder::Read(DecoderPacketHeader* pktHdr, bool* outEof) {
    if (pktHdr->type != 0x1000) {
        return -23;
    }
    if (pktHdr->structSize < 0x20) {
        return -22;
    }
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        PcmReadPacket* pkt = (PcmReadPacket*)pktHdr;
        uint8_t* dst = (uint8_t*)pkt->buffer;
        uint32_t readBytes = (pkt->byteSize / m_info.blockSize) * m_info.blockSize;
        if (dst == NULL || readBytes == 0) {
            return -1;
        }
        bool eof = false;
        bool checkEof = true;
        if (m_info.loopLength != 0) {
            if (m_info.loopStart + m_info.loopLength < m_info.totalSamples) {
                return -44;
            }
            if (m_loopEnabled) {
                checkEof = false;
            }
        }
        if (checkEof) {
            uint64_t curPos = m_cacher->GetCurrentPos();
            uint32_t totalBlocks = m_info.totalSamples / m_info.samplesPerBlock;
            uint64_t endPos = (uint64_t)readBytes + curPos;
            if (endPos >= (uint64_t)(totalBlocks * m_info.blockSize)) {
                eof = true;
                readBytes = totalBlocks * m_info.blockSize - (uint32_t)curPos;
            }
        }
        if (m_cacher->GetCachedBytes() < readBytes) {
            return -44;
        }
        uint32_t rem = readBytes;
        while (rem != 0) {
            uint32_t avail;
            const void* src = m_cacher->GetReadPtr(&avail);
            uint32_t copyBytes = (rem < avail) ? rem : avail;
            memcpy(dst, src, copyBytes);
            dst += copyBytes;
            m_cacher->Advance(copyBytes);
            rem -= copyBytes;
        }
        m_decodedSamples += (readBytes / m_info.blockSize) * m_info.samplesPerBlock;
        pkt->byteSize = readBytes;
        if (outEof != NULL) {
            *outEof = eof;
        }
        return 0;
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140432d90
int32_t KvsDecoder::GetFormatInfo(void* outInfo, size_t infoSize) {
    if (outInfo == NULL) {
        return -1;
    }
    if (infoSize != 0x10) {
        return -1;
    }
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        PcmFormatInfoOut* info = (PcmFormatInfoOut*)outInfo;
        info->sampleFormat = 3;
        info->validBitsPerSample = 0;
        info->channelMask = 0;
        info->isBigEndian = (m_info.isBigEndian != 0) ? 1 : 0;
        return 0;
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140431180
int32_t KvsDecoder::Finalize(void** outMem) {
    DspScopedLock lock(&m_lock);
    if (m_cacher != NULL) {
        return -2;
    }
    if (outMem != NULL) {
        *outMem = m_mem;
    }
    return 0;
}

// ============================================================================
// WavDecoder (0x14042fd90 .. 0x140437b90)
// ============================================================================

// FUNCTION: KTSL2 0x14042fd90
WavDecoder::WavDecoder(void* mem)
    : m_mem(mem)
    , m_cacher(NULL)
    , m_state(0)
    , m_decodedSamples(0)
    , m_field80(0)
    , m_loopEnabled(false) {
}

// FUNCTION: KTSL2 0x14042ff80
WavDecoder::~WavDecoder() {
}

// FUNCTION: KTSL2 0x1404305a0
int32_t WavDecoder::Attach(IStreamCacher* cacher) {
    DspScopedLock lock(&m_lock);
    if (m_cacher != NULL) {
        return -38;
    }
    if (cacher == NULL) {
        return -1;
    }
    uint64_t fileSize = cacher->GetFileSize();
    if (fileSize == 0) {
        return -1;
    }
    uint64_t rangeStart;
    uint64_t rangeEnd;
    int32_t ret = cacher->GetRange(&rangeStart, &rangeEnd, NULL);
    if (ret != 0) {
        return ret;
    }
    uint64_t needBytes = (fileSize < 0x4000) ? fileSize : 0x4000;
    uint64_t cap = cacher->GetCacheCapacity();
    if (needBytes > cap) {
        needBytes = cap;
    }
    if (rangeStart != 0 || rangeEnd < needBytes) {
        cacher->SetRange(0, fileSize, kCacherInvalidPos);
    }
    cacher->Seek(0);
    cacher->RequestRead(0x4000, 0x4000);
    m_cacher = cacher;
    m_decodedSamples = 0;
    m_field80 = 0;
    m_state = 1;
    return 0;
}

// FUNCTION: KTSL2 0x1404314c0
IStreamCacher* WavDecoder::Detach() {
    DspScopedLock lock(&m_lock);
    IStreamCacher* cacher = m_cacher;
    if (cacher == NULL) {
        return NULL;
    }
    m_cacher = NULL;
    m_decodedSamples = 0;
    m_field80 = 0;
    m_state = 0;
    return cacher;
}

// FUNCTION: KTSL2 0x1404340e0
uint32_t WavDecoder::GetState() {
    DspScopedLock lock(&m_lock);
    return m_state;
}

// FUNCTION: KTSL2 0x140437b90
uint32_t WavDecoder::Update() {
    DspScopedLock lock(&m_lock);
    if (m_state == 1) {
        int32_t status = m_cacher->GetStatus();
        if (status != 0 && status != -2) {
            m_state = 4;
            return 4;
        }
        uint64_t fileSize = m_cacher->GetFileSize();
        uint64_t needBytes = (fileSize < 0x4000) ? fileSize : 0x4000;
        uint64_t cap = m_cacher->GetCacheCapacity();
        if (needBytes > cap) {
            needBytes = cap;
        }
        uint32_t avail;
        const void* ptr = m_cacher->GetReadPtr(&avail);
        if (ptr == NULL || avail < needBytes) {
            return 1;
        }
        if (ParseWavHeader(&m_info, ptr, avail, m_cacher->GetFileSize()) != 0) {
            m_state = 4;
        } else {
            int32_t setRet;
            if (m_info.loopLength != 0) {
                uint32_t loopEnd = m_info.loopStart + m_info.loopLength;
                uint32_t endBytes = (loopEnd / m_info.samplesPerBlock) * m_info.blockSize;
                uint32_t loopBytes = (m_info.loopStart / m_info.samplesPerBlock) * m_info.blockSize;
                setRet = m_cacher->SetRange(m_info.dataOffset, m_info.dataOffset + endBytes, m_info.dataOffset + loopBytes);
                m_loopEnabled = true;
            } else {
                uint32_t endBytes = (m_info.totalSamples / m_info.samplesPerBlock) * m_info.blockSize;
                setRet = m_cacher->SetRange(m_info.dataOffset, m_info.dataOffset + endBytes, kCacherInvalidPos);
                m_loopEnabled = false;
            }
            m_state = (setRet == 0) ? 2 : 4;
        }
    } else if (m_state == 2) {
        if (!m_cacher->IsAllCached()) {
            int32_t status = m_cacher->GetStatus();
            if (status != 0) {
                if (status != -2) {
                    m_state = 4;
                }
            } else {
                uint64_t cached = m_cacher->GetCachedBytes();
                uint64_t cap = m_cacher->GetCacheCapacity();
                if (cached * 4 < cap) {
                    uint32_t totalBytes = (m_info.totalSamples / m_info.samplesPerBlock) * m_info.blockSize;
                    uint32_t threeSecBytes = ((m_info.sampleRate * 3) / m_info.samplesPerBlock) * m_info.blockSize;
                    m_cacher->RequestRead(totalBytes, (threeSecBytes > 0x20000) ? threeSecBytes : 0x20000);
                }
            }
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x140433120
uint32_t WavDecoder::GetOutputFormat() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    if (m_info.channelMask == 0 && m_info.validBitsPerSample == 0) {
        return m_info.sampleFormat;
    }
    return 0x1000;
}

// FUNCTION: KTSL2 0x140432150
uint32_t WavDecoder::GetChannelCount() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.channels;
}

// FUNCTION: KTSL2 0x140433f70
uint32_t WavDecoder::GetSampleRate() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.sampleRate;
}

// FUNCTION: KTSL2 0x1404343f0
uint32_t WavDecoder::GetSubFormat() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return 1;
}

// FUNCTION: KTSL2 0x140433d00
uint32_t WavDecoder::GetSamplesPerBlock() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.samplesPerBlock;
}

// FUNCTION: KTSL2 0x140431c30
uint32_t WavDecoder::GetBlockSize() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.blockSize;
}

// FUNCTION: KTSL2 0x140434260
uint32_t WavDecoder::GetTotalSamples() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.totalSamples;
}

// FUNCTION: KTSL2 0x140433420
int32_t WavDecoder::GetLoopInfo(uint32_t* outStart, uint32_t* outLength) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2:
        if (outStart != NULL) {
            *outStart = (m_info.loopLength > 0) ? m_info.loopStart : 0;
        }
        if (outLength != NULL) {
            *outLength = m_info.loopLength;
        }
        return 0;
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140431760
int32_t WavDecoder::SetLoop(bool enable) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2:
        if (m_info.loopLength == 0) {
            return -25;
        }
        m_loopEnabled = enable;
        return 0;
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140431ec0
float WavDecoder::GetCacheRatio() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0.0f;
    }
    uint64_t cached = m_cacher->GetCachedBytes();
    uint64_t cap = m_cacher->GetCacheCapacity();
    return (float)cached / (float)cap;
}

// FUNCTION: KTSL2 0x1404346a0
bool WavDecoder::IsCached() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return false;
    }
    return m_cacher->IsAllCached();
}

// FUNCTION: KTSL2 0x140432330
uint32_t WavDecoder::GetCurrentSample() {
    DspScopedLock lock(&m_lock);
    uint32_t ret;
    switch (m_state) {
    case 2:
        ret = (uint32_t)(m_cacher->GetCurrentPos() / m_info.blockSize);
        ret *= m_info.samplesPerBlock;
        break;
    default:
        ret = 0;
        break;
    }
    return ret;
}

// FUNCTION: KTSL2 0x140435920
int32_t WavDecoder::Seek(uint32_t sample) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        if (sample >= m_info.totalSamples) {
            return -1;
        }
        uint32_t blockIdx = sample / m_info.samplesPerBlock;
        if (m_info.loopLength != 0) {
            uint32_t loopEnd = m_info.loopStart + m_info.loopLength;
            if (sample < loopEnd) {
                uint32_t endBytes = (loopEnd / m_info.samplesPerBlock) * m_info.blockSize;
                uint32_t loopBytes = (m_info.loopStart / m_info.samplesPerBlock) * m_info.blockSize;
                int32_t ret = m_cacher->SetRange(m_info.dataOffset, m_info.dataOffset + endBytes, m_info.dataOffset + loopBytes);
                if (ret != 0) {
                    return ret;
                }
            } else {
                uint32_t endBytes = (m_info.totalSamples / m_info.samplesPerBlock) * m_info.blockSize;
                int32_t ret = m_cacher->SetRange(m_info.dataOffset, m_info.dataOffset + endBytes, kCacherInvalidPos);
                if (ret != 0) {
                    return ret;
                }
            }
        }
        return m_cacher->Seek(blockIdx * m_info.blockSize);
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1404339b0
uint32_t WavDecoder::GetReadableSamples(bool* outEof) {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    uint32_t availSamples = (uint32_t)(m_cacher->GetCachedBytes() / m_info.blockSize);
    availSamples *= m_info.samplesPerBlock;
    if (m_info.loopLength != 0) {
        uint32_t loopEnd = m_info.loopStart + m_info.loopLength;
        if (loopEnd < m_info.totalSamples) {
            if (outEof != NULL) {
                *outEof = false;
            }
            return 0;
        }
        uint32_t curSample = (uint32_t)(m_cacher->GetCurrentPos() / m_info.blockSize);
        curSample *= m_info.samplesPerBlock;
        uint32_t ret;
        if (!m_loopEnabled && curSample + availSamples >= loopEnd) {
            if (outEof != NULL) {
                *outEof = true;
            }
            ret = loopEnd - curSample;
        } else {
            if (outEof != NULL) {
                *outEof = false;
            }
            ret = availSamples;
        }
        return ret;
    }
    if (outEof != NULL) {
        uint32_t curSample = (uint32_t)(m_cacher->GetCurrentPos() / m_info.blockSize);
        curSample *= m_info.samplesPerBlock;
        *outEof = (curSample + availSamples >= m_info.totalSamples);
    }
    return availSamples;
}

// FUNCTION: KTSL2 0x1404351a0
int32_t WavDecoder::Read(DecoderPacketHeader* pktHdr, bool* outEof) {
    if (pktHdr->type != 0x1000) {
        return -23;
    }
    if (pktHdr->structSize < 0x20) {
        return -22;
    }
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        PcmReadPacket* pkt = (PcmReadPacket*)pktHdr;
        uint8_t* dst = (uint8_t*)pkt->buffer;
        uint32_t readBytes = (pkt->byteSize / m_info.blockSize) * m_info.blockSize;
        if (dst == NULL || readBytes == 0) {
            return -1;
        }
        bool eof = false;
        bool checkEof = true;
        if (m_info.loopLength != 0) {
            if (m_info.loopStart + m_info.loopLength < m_info.totalSamples) {
                return -44;
            }
            if (m_loopEnabled) {
                checkEof = false;
            }
        }
        if (checkEof) {
            uint64_t curPos = m_cacher->GetCurrentPos();
            uint32_t totalBlocks = m_info.totalSamples / m_info.samplesPerBlock;
            uint64_t endPos = (uint64_t)readBytes + curPos;
            if (endPos >= (uint64_t)(totalBlocks * m_info.blockSize)) {
                eof = true;
                readBytes = totalBlocks * m_info.blockSize - (uint32_t)curPos;
            }
        }
        if (m_cacher->GetCachedBytes() < readBytes) {
            return -44;
        }
        uint32_t rem = readBytes;
        while (rem != 0) {
            uint32_t avail;
            const void* src = m_cacher->GetReadPtr(&avail);
            uint32_t copyBytes = (rem < avail) ? rem : avail;
            memcpy(dst, src, copyBytes);
            dst += copyBytes;
            m_cacher->Advance(copyBytes);
            rem -= copyBytes;
        }
        m_decodedSamples += (readBytes / m_info.blockSize) * m_info.samplesPerBlock;
        pkt->byteSize = readBytes;
        if (outEof != NULL) {
            *outEof = eof;
        }
        return 0;
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140432e70
int32_t WavDecoder::GetFormatInfo(void* outInfo, size_t infoSize) {
    if (outInfo == NULL) {
        return -1;
    }
    if (infoSize != 0x10) {
        return -1;
    }
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        PcmFormatInfoOut* info = (PcmFormatInfoOut*)outInfo;
        info->sampleFormat = m_info.sampleFormat;
        info->validBitsPerSample = m_info.validBitsPerSample;
        info->channelMask = m_info.channelMask;
        info->isBigEndian = 0;
        return 0;
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140431200
int32_t WavDecoder::Finalize(void** outMem) {
    DspScopedLock lock(&m_lock);
    if (m_cacher != NULL) {
        return -2;
    }
    if (outMem != NULL) {
        *outMem = m_mem;
    }
    return 0;
}

// ============================================================================
// XwmaDecoder (0x14042fe10 .. 0x140437e30)
// ============================================================================

// FUNCTION: KTSL2 0x14042fe10
XwmaDecoder::XwmaDecoder(void* mem)
    : m_mem(mem)
    , m_dpdsTable(NULL)
    , m_cacher(NULL)
    , m_state(0)
    , m_decodedSamples(0)
    , m_fieldB4(0)
    , m_loopEnabled(false) {
}

// FUNCTION: KTSL2 0x14042ffe0
XwmaDecoder::~XwmaDecoder() {
}

// FUNCTION: KTSL2 0x140430700
int32_t XwmaDecoder::Attach(IStreamCacher* cacher) {
    DspScopedLock lock(&m_lock);
    if (m_cacher != NULL) {
        return -38;
    }
    if (cacher == NULL) {
        return -1;
    }
    uint64_t fileSize = cacher->GetFileSize();
    if (fileSize == 0) {
        return -1;
    }
    uint64_t rangeStart;
    uint64_t rangeEnd;
    int32_t ret = cacher->GetRange(&rangeStart, &rangeEnd, NULL);
    if (ret != 0) {
        return ret;
    }
    uint64_t needBytes = (fileSize < 0x4000) ? fileSize : 0x4000;
    uint64_t cap = cacher->GetCacheCapacity();
    if (needBytes > cap) {
        needBytes = cap;
    }
    if (rangeStart != 0 || rangeEnd < needBytes) {
        cacher->SetRange(0, fileSize, kCacherInvalidPos);
    }
    cacher->Seek(0);
    cacher->RequestRead(0x4000, 0x4000);
    m_cacher = cacher;
    m_decodedSamples = 0;
    m_seekOffsetSamples = 0;
    m_fieldB4 = 0;
    m_state = 1;
    m_loadPhase = 0;
    return 0;
}

// FUNCTION: KTSL2 0x140431540
IStreamCacher* XwmaDecoder::Detach() {
    DspScopedLock lock(&m_lock);
    IStreamCacher* cacher = m_cacher;
    if (cacher == NULL) {
        return NULL;
    }
    m_cacher = NULL;
    m_decodedSamples = 0;
    m_fieldB4 = 0;
    m_state = 0;
    return cacher;
}

// FUNCTION: KTSL2 0x140434130
uint32_t XwmaDecoder::GetState() {
    DspScopedLock lock(&m_lock);
    return m_state;
}

// FUNCTION: KTSL2 0x1404347b0
int32_t XwmaDecoder::ParseHeader() {
    if (m_info.riffSize == 0) {
        uint64_t fileSize = m_cacher->GetFileSize();
        uint64_t needBytes = (fileSize < 0x4000) ? fileSize : 0x4000;
        uint64_t cap = m_cacher->GetCacheCapacity();
        if (needBytes > cap) {
            needBytes = cap;
        }
        uint32_t avail;
        const void* ptr = m_cacher->GetReadPtr(&avail);
        if (ptr == NULL || avail < needBytes) {
            return -2;
        }
        int32_t ret = CheckXwmaRiff(ptr, avail, fileSize, &m_info.riffSize);
        if (ret != 0) {
            return ret;
        }
        const uint8_t* p = (const uint8_t*)ptr + 0x0c;
        uint32_t rem = m_info.riffSize - 4;
        bool foundFmt = false;
        while (rem != 0) {
            if (rem < 8) {
                return -44;
            }
            const uint32_t* hdr = (const uint32_t*)p;
            uint32_t chunkSize = hdr[1];
            p += 8;
            rem -= 8;
            if (rem < chunkSize) {
                return -44;
            }
            if (hdr[0] == 0x20746d66) { // "fmt "
                if (chunkSize > 0x28) {
                    return -37;
                }
                memcpy(&m_info.wfext, p, chunkSize);
                uint16_t tag = m_info.wfext.Format.wFormatTag;
                if (tag == WAVE_FORMAT_EXTENSIBLE) {
                    tag = (uint16_t)m_info.wfext.SubFormat.Data1;
                }
                switch (tag) {
                case 0x161:
                case 0x162:
                    break;
                default:
                    return -37;
                }
                foundFmt = true;
                break;
            }
            uint32_t padded = (chunkSize + 1) & ~1u;
            if (padded > rem) {
                break;
            }
            p += padded;
            rem -= padded;
        }
        if (!foundFmt) {
            return (rem != 0) ? -44 : -37;
        }
        int32_t advRet = m_cacher->Advance(0x0c);
        if (advRet != 0) {
            return advRet;
        }
    }

    while (m_cacher->GetCurrentPos() <= m_info.riffSize) {
        IStreamCacher* cacher = m_cacher;
        if (cacher->GetCachedBytes() < 8) {
            int32_t reqRet = cacher->RequestRead(8, 8);
            return (reqRet == 0) ? -2 : reqRet;
        }
        uint32_t chunkHdr[2];
        uint32_t avail;
        const void* ptr = cacher->GetReadPtr(&avail);
        uint32_t firstCopy = (avail >= 8) ? 8 : avail;
        memcpy(chunkHdr, ptr, firstCopy);
        cacher->Advance(firstCopy);
        if (firstCopy < 8) {
            uint32_t secondCopy = 8 - firstCopy;
            ptr = cacher->GetReadPtr(&avail);
            memcpy((uint8_t*)chunkHdr + secondCopy, ptr, secondCopy);
            cacher->Advance(secondCopy);
        }

        uint64_t pos = m_cacher->GetCurrentPos();
        uint32_t chunkId = chunkHdr[0];
        uint32_t chunkSize = chunkHdr[1];

        switch (chunkId) {
        case 0x61746164: // "data"
            if (m_info.dataSize != 0 || chunkSize == 0) {
                return -37;
            }
            m_info.dataSize = chunkSize;
            m_info.dataOffset = (uint32_t)pos;
            break;
        case 0x73647064: // "dpds"
            if (m_info.dpdsSize != 0 || chunkSize == 0) {
                return -37;
            }
            m_info.dpdsSize = chunkSize;
            m_info.dpdsOffset = (uint32_t)pos;
            break;
        }

        if (m_info.dataSize != 0 && m_info.dpdsSize != 0) {
            break;
        }

        uint32_t padded = (chunkSize + 1) & ~1u;
        if (m_cacher->Advance(padded) != 0) {
            uint32_t nextPos = (uint32_t)pos + padded;
            if (nextPos < m_cacher->GetFileSize()) {
                int32_t seekRet = m_cacher->Seek(nextPos);
                if (seekRet != 0) {
                    return seekRet;
                }
            }
        }
    }

    if (m_info.dataOffset == 0 || m_info.dpdsOffset == 0 || m_info.dataSize == 0 || m_info.dpdsSize == 0) {
        return -37;
    }
    if ((uint16_t)(m_info.wfext.Format.nChannels - 1) > 5) {
        return -37;
    }
    if (!(m_info.wfext.Format.nSamplesPerSec > 0)) {
        return -37;
    }
    uint32_t packetCount = m_info.dpdsSize >> 2;
    if ((uint32_t)m_info.wfext.Format.nBlockAlign * packetCount != m_info.dataSize) {
        return -37;
    }
    m_info.packetCount = packetCount;
    m_info.totalSamples = 0;
    m_info.loopStart = 0;
    m_info.loopLength = 0;
    return 0;
}

// FUNCTION: KTSL2 0x140437e30
uint32_t XwmaDecoder::Update() {
    DspScopedLock lock(&m_lock);
    if (m_state == 1) {
        if (m_loadPhase == 0) {
            memset(&m_info, 0, sizeof(m_info));
            m_loadPhase = 1;
        }
        int32_t status = m_cacher->GetStatus();
        if (status != 0 && status != -2) {
            m_state = 4;
            m_loadPhase = 4;
        }
        if (m_loadPhase == 1) {
            int32_t ret = ParseHeader();
            if (ret == -2) {
                return 1;
            }
            if (ret == 0) {
                m_loadPhase = 2;
            } else {
                m_state = 4;
                m_loadPhase = 4;
            }
        }
        if (m_loadPhase == 2) {
            int32_t ret = m_cacher->LoadExtraData(m_info.dpdsOffset, m_info.dpdsSize);
            if (ret == -2) {
                return 1;
            }
            if (ret == 0) {
                m_loadPhase = 3;
            } else {
                m_state = 4;
                m_loadPhase = 4;
            }
        }
        if (m_loadPhase == 3) {
            uint32_t* dpds = (uint32_t*)m_cacher->GetExtraData();
            if (dpds == NULL) {
                return 1;
            }
            m_dpdsTable = dpds;
            uint32_t totalDecodedBytes = dpds[m_info.packetCount - 1];
            int32_t bytesPerSample = (m_info.wfext.Format.wBitsPerSample * m_info.wfext.Format.nChannels) / 8;
            m_info.totalSamples = totalDecodedBytes / (uint32_t)bytesPerSample;
            int32_t setRet = m_cacher->SetRange(m_info.dataOffset, m_info.dataOffset + m_info.dataSize, kCacherInvalidPos);
            m_loopEnabled = false;
            m_loadPhase = 4;
            m_state = (setRet == 0) ? 2 : 4;
        }
    } else if (m_state == 2) {
        if (!m_cacher->IsAllCached() && m_cacher->GetStatus() == 0) {
            uint64_t cached = m_cacher->GetCachedBytes();
            uint64_t cap = m_cacher->GetCacheCapacity();
            if (cached * 4 < cap) {
                uint32_t threeSecBytes = (uint32_t)(((uint64_t)m_info.wfext.Format.nSamplesPerSec * m_info.dataSize * 3) / m_info.totalSamples);
                m_cacher->RequestRead(m_info.dataSize, (threeSecBytes > 0x20000) ? threeSecBytes : 0x20000);
            }
        }
    }
    return m_state;
}

// FUNCTION: KTSL2 0x1404331a0
uint32_t XwmaDecoder::GetOutputFormat() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return 0x1002;
}

// FUNCTION: KTSL2 0x1404321b0
uint32_t XwmaDecoder::GetChannelCount() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.wfext.Format.nChannels;
}

// FUNCTION: KTSL2 0x140433fd0
uint32_t XwmaDecoder::GetSampleRate() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.wfext.Format.nSamplesPerSec;
}

// FUNCTION: KTSL2 0x140434460
uint32_t XwmaDecoder::GetSubFormat() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return 1;
}

// FUNCTION: KTSL2 0x140433d60
uint32_t XwmaDecoder::GetSamplesPerBlock() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return 1;
}

// FUNCTION: KTSL2 0x140431c90
uint32_t XwmaDecoder::GetBlockSize() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.wfext.Format.nBlockAlign;
}

// FUNCTION: KTSL2 0x1404342c0
uint32_t XwmaDecoder::GetTotalSamples() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.totalSamples;
}

// FUNCTION: KTSL2 0x140433510
int32_t XwmaDecoder::GetLoopInfo(uint32_t* outStart, uint32_t* outLength) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2:
        if (outStart != NULL) {
            *outStart = 0;
        }
        if (outLength != NULL) {
            *outLength = 0;
        }
        return 0;
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140431820
int32_t XwmaDecoder::SetLoop(bool) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2:
        return -25;
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140431fa0
float XwmaDecoder::GetCacheRatio() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0.0f;
    }
    uint64_t cached = m_cacher->GetCachedBytes();
    uint64_t cap = m_cacher->GetCacheCapacity();
    return (float)cached / (float)cap;
}

// FUNCTION: KTSL2 0x140434720
bool XwmaDecoder::IsCached() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return false;
    }
    return m_cacher->IsAllCached();
}

// FUNCTION: KTSL2 0x1404323d0
uint32_t XwmaDecoder::GetCurrentSample() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    uint32_t pktIdx = (uint32_t)(m_cacher->GetCurrentPos() / m_info.wfext.Format.nBlockAlign);
    int32_t bps = m_info.wfext.Format.wBitsPerSample;
    int32_t bytesPerSample = (bps * m_info.wfext.Format.nChannels) / 8;
    uint32_t baseSamples = (pktIdx != 0) ? (m_dpdsTable[pktIdx - 1] / (uint32_t)bytesPerSample) : 0;
    return baseSamples + m_seekOffsetSamples;
}

// FUNCTION: KTSL2 0x140435ab0
int32_t XwmaDecoder::Seek(uint32_t sample) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        if (sample >= m_info.totalSamples) {
            return -1;
        }
        int32_t bps = m_info.wfext.Format.wBitsPerSample;
        int32_t bytesPerSample = (bps * m_info.wfext.Format.nChannels) / 8;
        uint32_t targetBytes = (uint32_t)bytesPerSample * sample;
        uint32_t pktIdx = 0;
        for (; pktIdx < m_info.packetCount; ++pktIdx) {
            if (targetBytes < m_dpdsTable[pktIdx]) {
                int32_t ret = m_cacher->Seek((uint32_t)m_info.wfext.Format.nBlockAlign * pktIdx);
                uint32_t prevSamples = (pktIdx != 0) ? (m_dpdsTable[pktIdx - 1] / (uint32_t)bytesPerSample) : 0;
                m_seekOffsetSamples = sample - prevSamples;
                return ret;
            }
        }
        return -4;
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140433b00
uint32_t XwmaDecoder::GetReadableSamples(bool* outEof) {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    uint32_t cachedPkts = (uint32_t)(m_cacher->GetCachedBytes() / m_info.wfext.Format.nBlockAlign);
    uint32_t curPkt = (uint32_t)(m_cacher->GetCurrentPos() / m_info.wfext.Format.nBlockAlign);
    if (cachedPkts == 0) {
        if (outEof != NULL) {
            *outEof = (curPkt >= m_info.packetCount);
        }
        return 0;
    }
    uint32_t startBytes = (curPkt != 0) ? m_dpdsTable[curPkt - 1] : 0;
    uint32_t endPkt = curPkt + cachedPkts;
    uint32_t endBytes = m_dpdsTable[endPkt - 1];
    if (outEof != NULL) {
        *outEof = (endPkt >= m_info.packetCount);
    }
    return endBytes - m_seekOffsetSamples - startBytes;
}

// FUNCTION: KTSL2 0x140435400
int32_t XwmaDecoder::Read(DecoderPacketHeader* pktHdr, bool* outEof) {
    if (pktHdr->type != 0x2000) {
        return -23;
    }
    if (pktHdr->structSize < 0x38) {
        return -22;
    }
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        XwmaReadPacket* pkt = (XwmaReadPacket*)pktHdr;
        uint8_t* dst = (uint8_t*)pkt->buffer;
        uint32_t maxPkts = pkt->byteSize / m_info.wfext.Format.nBlockAlign;
        if (dst == NULL || maxPkts == 0) {
            return -1;
        }
        uint64_t curPos = m_cacher->GetCurrentPos();
        uint64_t blockAlign = m_info.wfext.Format.nBlockAlign;
        uint32_t pktIdx = (uint32_t)(curPos / blockAlign);
        uint32_t rem = (uint32_t)blockAlign;
        while (rem != 0) {
            uint32_t avail;
            const void* src = m_cacher->GetReadPtr(&avail);
            uint32_t copyBytes = (rem < avail) ? rem : avail;
            memcpy(dst, src, copyBytes);
            dst += copyBytes;
            m_cacher->Advance(copyBytes);
            rem -= copyBytes;
        }
        uint32_t prevBytes = (pktIdx != 0) ? m_dpdsTable[pktIdx - 1] : 0;
        uint32_t pktDecodedBytes = m_dpdsTable[pktIdx] - prevBytes;
        int32_t bytesPerSample = (m_info.wfext.Format.wBitsPerSample * m_info.wfext.Format.nChannels) / 8;
        uint32_t pktSamples = pktDecodedBytes / (uint32_t)bytesPerSample;
        m_decodedSamples += pktSamples;
        pkt->byteSize = (uint32_t)blockAlign;
        pkt->packetCount = 1;
        pkt->decodedByteSize = pktDecodedBytes;
        pkt->playBegin = m_seekOffsetSamples;
        pkt->playLength = pktSamples - m_seekOffsetSamples;
        m_seekOffsetSamples = 0;
        bool eof = (pktIdx + 1 >= m_info.packetCount);
        if (outEof != NULL) {
            *outEof = eof;
        }
        return 0;
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140432f40
int32_t XwmaDecoder::GetFormatInfo(void* outInfo, size_t infoSize) {
    if (outInfo == NULL) {
        return -1;
    }
    if (infoSize < 0x20) {
        return -1;
    }
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        XwmaFormatInfoOut* info = (XwmaFormatInfoOut*)outInfo;
        info->formatTag = m_info.wfext.Format.wFormatTag;
        info->blockAlign = m_info.wfext.Format.nBlockAlign;
        info->bitsPerSample = m_info.wfext.Format.wBitsPerSample;
        info->validBitsPerSample = m_info.wfext.Samples.wValidBitsPerSample;
        info->channelMask = m_info.wfext.dwChannelMask;
        info->avgBytesPerSec = m_info.wfext.Format.nAvgBytesPerSec;
        info->subFormat = m_info.wfext.SubFormat;
        return 0;
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140431280
int32_t XwmaDecoder::Finalize(void** outMem) {
    DspScopedLock lock(&m_lock);
    if (m_cacher != NULL) {
        return -2;
    }
    if (outMem != NULL) {
        *outMem = m_mem;
    }
    return 0;
}

// ============================================================================
// Media Foundation AAC Helpers
// ============================================================================

// FUNCTION: KTSL2 0x140433dd0
__declspec(noinline) uint8_t SampleRateToAacFreqIndex(uint32_t sampleRate) {
    switch (sampleRate) {
    case 96000: return 0;
    case 88200: return 1;
    case 64000: return 2;
    case 48000: return 3;
    case 44100: return 4;
    case 32000: return 5;
    case 24000: return 6;
    case 22050: return 7;
    case 16000: return 8;
    case 12000: return 9;
    case 11025: return 10;
    case 8000:  return 11;
    case 7350:  return 12;
    default:    return 15;
    }
}

// FUNCTION: KTSL2 0x140435c30
__declspec(noinline) HRESULT SetMfInputType(IMFTransform* mft, uint32_t channels, uint32_t inSampleRate, uint32_t outSampleRate) {
    if (mft == NULL) {
        return E_POINTER;
    }
    uint8_t freqIdx = SampleRateToAacFreqIndex(inSampleRate);
    if (freqIdx > 12) {
        return E_FAIL;
    }
    uint16_t chCfg;
    switch (channels) {
    case 8: chCfg = 0x38; break;
    case 6: chCfg = 0x30; break;
    case 5: chCfg = 0x28; break;
    case 4: chCfg = 0x20; break;
    case 3: chCfg = 0x18; break;
    case 2: chCfg = 0x10; break;
    case 1: chCfg = 0x08; break;
    default: return E_FAIL;
    }

    IMFMediaType* mediaType = NULL;
    HRESULT hr = MFCreateMediaType(&mediaType);
    if (SUCCEEDED(hr)) {
        hr = mediaType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    }
    if (SUCCEEDED(hr)) {
        hr = mediaType->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_AAC);
    }
    if (SUCCEEDED(hr)) {
        hr = mediaType->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, inSampleRate);
    }
    if (SUCCEEDED(hr)) {
        hr = mediaType->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, channels);
    }
    if (SUCCEEDED(hr)) {
        hr = mediaType->SetUINT32(MF_MT_AAC_PAYLOAD_TYPE, 0);
    }
    if (SUCCEEDED(hr)) {
        uint8_t userData[17];
        *(uint16_t*)(userData + 0) = 0;
        *(uint16_t*)(userData + 2) = 0x2a;
        *(uint16_t*)(userData + 4) = 0;
        *(uint16_t*)(userData + 6) = 0;
        *(uint32_t*)(userData + 8) = 0;
        uint16_t asc = (uint16_t)(((uint16_t)(0x20 | (freqIdx & 0x0f)) << 7) | chCfg);
        userData[12] = (uint8_t)(asc >> 8);
        userData[13] = (uint8_t)asc;
        uint32_t userDataSize = 14;
        if (outSampleRate != inSampleRate) {
            uint8_t extFreqIdx = SampleRateToAacFreqIndex(outSampleRate);
            userData[16] = (uint8_t)((extFreqIdx | 0xf0) << 3);
            userData[14] = 0x56;
            userData[15] = 0xe5;
            userDataSize = 17;
        }
        hr = mediaType->SetBlob(MF_MT_USER_DATA, userData, userDataSize);
    }
    if (SUCCEEDED(hr)) {
        hr = mft->SetInputType(0, mediaType, 0);
    }
    if (mediaType != NULL) {
        mediaType->Release();
    }
    return hr;
}

// FUNCTION: KTSL2 0x140435f50
__declspec(noinline) HRESULT SetMfOutputType(IMFTransform* mft, uint32_t channels, uint32_t sampleRate) {
    if (mft == NULL) {
        return E_POINTER;
    }
    IMFMediaType* mediaType = NULL;
    HRESULT hr = MFCreateMediaType(&mediaType);
    if (SUCCEEDED(hr)) {
        hr = mediaType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Audio);
    }
    if (SUCCEEDED(hr)) {
        hr = mediaType->SetGUID(MF_MT_SUBTYPE, MFAudioFormat_PCM);
    }
    if (SUCCEEDED(hr)) {
        hr = mediaType->SetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, 16);
    }
    if (SUCCEEDED(hr)) {
        hr = mediaType->SetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, sampleRate);
    }
    if (SUCCEEDED(hr)) {
        hr = mediaType->SetUINT32(MF_MT_AUDIO_NUM_CHANNELS, channels);
    }
    if (SUCCEEDED(hr) && channels == 4) {
        hr = mediaType->SetUINT32(MF_MT_AUDIO_CHANNEL_MASK, 0x107);
    }
    if (SUCCEEDED(hr)) {
        hr = mft->SetOutputType(0, mediaType, 0);
    }
    if (mediaType != NULL) {
        mediaType->Release();
    }
    return hr;
}

// FUNCTION: KTSL2 0x140430c10
__declspec(noinline) IMFTransform* CreateMfAacTransform(uint32_t channels, uint32_t inSampleRate, uint32_t outSampleRate, bool* outDownmixStereo) {
    *outDownmixStereo = false;
    IMFTransform* mft = NULL;
    if (FAILED(CoCreateInstance(CLSID_CMSAACDecMFT, NULL, CLSCTX_INPROC_SERVER, IID_IMFTransform, (void**)&mft))) {
        return NULL;
    }
    HRESULT hr = SetMfInputType(mft, channels, inSampleRate, outSampleRate);
    if (SUCCEEDED(hr)) {
        hr = SetMfOutputType(mft, channels, outSampleRate);
        if (FAILED(hr) && channels == 1 && inSampleRate * 2 == outSampleRate) {
            *outDownmixStereo = true;
            hr = SetMfOutputType(mft, 2, outSampleRate);
        }
    } else if (hr == MF_E_TRANSFORM_TYPE_NOT_SET) {
        hr = SetMfOutputType(mft, channels, outSampleRate);
        if (FAILED(hr) && channels == 1 && inSampleRate * 2 == outSampleRate) {
            *outDownmixStereo = true;
            hr = SetMfOutputType(mft, 2, outSampleRate);
        }
        if (SUCCEEDED(hr)) {
            hr = SetMfInputType(mft, channels, inSampleRate, outSampleRate);
        }
    }
    if (SUCCEEDED(hr)) {
        hr = mft->ProcessMessage(MFT_MESSAGE_NOTIFY_BEGIN_STREAMING, 0);
        if (SUCCEEDED(hr)) {
            return mft;
        }
    }
    mft->Release();
    return NULL;
}

// FUNCTION: KTSL2 0x140430f80
HRESULT CreateMfSampleFromBuffer(IMFSample** outSample, uint32_t byteSize, const void* data) {
    if (outSample == NULL) {
        return E_POINTER;
    }
    IMFMediaBuffer* buf;
    HRESULT hr = MFCreateMemoryBuffer(byteSize, &buf);
    if (SUCCEEDED(hr)) {
        BYTE* dst;
        hr = buf->Lock(&dst, NULL, NULL);
        if (SUCCEEDED(hr)) {
            memcpy(dst, data, byteSize);
            hr = buf->Unlock();
            if (SUCCEEDED(hr)) {
                IMFSample* sample;
                hr = MFCreateSample(&sample);
                if (SUCCEEDED(hr)) {
                    hr = sample->AddBuffer(buf);
                    if (SUCCEEDED(hr)) {
                        *outSample = sample;
                    }
                }
            }
        }
        buf->Release();
    }
    return hr;
}

// ============================================================================
// AacDecoder (0x14042feb0 .. 0x140437880)
// ============================================================================

// FUNCTION: KTSL2 0x14042feb0
AacDecoder::~AacDecoder() {
}

// FUNCTION: KTSL2 0x1404344d0
int32_t AacDecoder::Initialize() {
    DspScopedLock lock(&m_lock);
    int32_t ret = m_thread.Create(ThreadEntry, this, 1, m_threadPriority, L"Ktsl2AacDec");
    if (ret == 0) {
        m_thread.Resume();
    }
    return ret;
}

// FUNCTION: KTSL2 0x1404318b0
__declspec(noinline) uint32_t AacDecoder::CalcFrameOffset(uint32_t frameIdx) {
    uint32_t frameCount = m_info.frameCount;
    uint32_t offset;
    if (frameIdx < (frameCount >> 1)) {
        offset = 0;
        for (uint32_t i = 0; i < frameIdx; ++i) {
            offset += m_frameSizes[i];
        }
    } else {
        offset = m_info.dataSize;
        for (uint32_t i = frameIdx; i < frameCount; ++i) {
            offset -= m_frameSizes[i];
        }
    }
    return offset;
}

// FUNCTION: KTSL2 0x1404302a0
int32_t AacDecoder::Attach(IStreamCacher* cacher) {
    DspScopedLock lock(&m_lock);
    if (m_cacher != NULL) {
        return -38;
    }
    if (cacher == NULL) {
        return -1;
    }
    uint64_t fileSize = cacher->GetFileSize();
    if (fileSize == 0) {
        return -1;
    }
    uint64_t rangeStart;
    uint64_t rangeEnd;
    int32_t ret = cacher->GetRange(&rangeStart, &rangeEnd, NULL);
    if (ret != 0) {
        return ret;
    }
    uint64_t needBytes = (fileSize < 0x4000) ? fileSize : 0x4000;
    uint64_t cap = cacher->GetCacheCapacity();
    if (needBytes > cap) {
        needBytes = cap;
    }
    if (rangeStart != 0 || rangeEnd < needBytes) {
        cacher->SetRange(0, fileSize, kCacherInvalidPos);
    }
    cacher->Seek(0);
    cacher->RequestRead(0x4000, 0x4000);
    m_cacher = cacher;
    m_currentSample = 0;
    m_pendingSeekSample = 0xffffffff;
    m_currentFrame = 0;
    m_decodedSamples = 0;
    m_field150 = 0;
    m_loopEnabled = false;
    m_eofReached = false;
    m_ringCount = 0;
    m_ringReadIdx = 0;
    m_state = 1;
    return 0;
}

// FUNCTION: KTSL2 0x140431350
IStreamCacher* AacDecoder::Detach() {
    DspScopedLock lock(&m_lock);
    IStreamCacher* cacher = m_cacher;
    if (cacher == NULL) {
        return NULL;
    }
    m_cacher = NULL;
    m_currentSample = 0;
    m_pendingSeekSample = 0xffffffff;
    m_currentFrame = 0;
    m_decodedSamples = 0;
    m_field150 = 0;
    m_loopEnabled = false;
    m_eofReached = false;
    m_ringCount = 0;
    m_ringReadIdx = 0;
    m_state = 3;
    m_reqEvent.Signal();
    return cacher;
}

// FUNCTION: KTSL2 0x140434030
uint32_t AacDecoder::GetState() {
    DspScopedLock lock(&m_lock);
    return m_state;
}

// FUNCTION: KTSL2 0x140437880
uint32_t AacDecoder::Update() {
    DspScopedLock lock(&m_lock);
    if (m_state == 1) {
        if (m_cacher->GetStatus() != -2) {
            m_reqEvent.Signal();
        }
    } else if (m_state == 2) {
        m_reqEvent.Signal();
    }
    return m_state;
}

// FUNCTION: KTSL2 0x140433040
uint32_t AacDecoder::GetOutputFormat() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return 5;
}

// FUNCTION: KTSL2 0x140432080
uint32_t AacDecoder::GetChannelCount() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.channels;
}

// FUNCTION: KTSL2 0x140433e90
uint32_t AacDecoder::GetSampleRate() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.sbrFactor * m_info.coreSampleRate;
}

// FUNCTION: KTSL2 0x140434320
uint32_t AacDecoder::GetSubFormat() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return 1;
}

// FUNCTION: KTSL2 0x140433c30
uint32_t AacDecoder::GetSamplesPerBlock() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.samplesPerBlock;
}

// FUNCTION: KTSL2 0x140431b60
uint32_t AacDecoder::GetBlockSize() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.blockSize;
}

// FUNCTION: KTSL2 0x140434180
uint32_t AacDecoder::GetTotalSamples() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    return m_info.totalCoreSamples * m_info.sbrFactor;
}

// FUNCTION: KTSL2 0x140433210
int32_t AacDecoder::GetLoopInfo(uint32_t* outStart, uint32_t* outLength) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
    case 3:
        return -39;
    case 1:
        return -43;
    case 2:
        if (outStart != NULL) {
            *outStart = (m_info.loopLengthCore > 0)
                ? (m_info.loopStartCore - m_info.encoderDelay) * m_info.sbrFactor
                : 0;
        }
        if (outLength != NULL) {
            *outLength = m_info.loopLengthCore * m_info.sbrFactor;
        }
        return 0;
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1404315d0
int32_t AacDecoder::SetLoop(bool enable) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
    case 3:
        return -39;
    case 1:
        return -43;
    case 2:
        if (m_info.loopLengthCore == 0) {
            return -25;
        }
        m_loopEnabled = enable;
        return 0;
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140431cf0
float AacDecoder::GetCacheRatio() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0.0f;
    }
    uint64_t cached = m_cacher->GetCachedBytes();
    uint64_t cap = m_cacher->GetCacheCapacity();
    return (float)cached / (float)cap;
}

// FUNCTION: KTSL2 0x140434590
bool AacDecoder::IsCached() {
    DspScopedLock lock(&m_lock);
    return (m_state == 2 && m_ringCount >= 3 && m_cacher->IsAllCached());
}

// FUNCTION: KTSL2 0x140432210
uint32_t AacDecoder::GetCurrentSample() {
    DspScopedLock lock(&m_lock);
    if (m_state != 2) {
        return 0;
    }
    if (m_pendingSeekSample != 0xffffffff) {
        return m_pendingSeekSample;
    }
    return m_currentSample;
}

// FUNCTION: KTSL2 0x140435680
int32_t AacDecoder::Seek(uint32_t sample) {
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
    case 3:
        return -39;
    case 1:
        return -43;
    case 2:
        if (sample >= m_info.totalCoreSamples * m_info.sbrFactor) {
            return -1;
        }
        m_pendingSeekSample = sample;
        m_eofReached = false;
        m_ringCount = 0;
        m_ringReadIdx = 0;
        m_field150 = 0;
        m_reqEvent.Signal();
        return 0;
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x1404335d0
uint32_t AacDecoder::GetReadableSamples(bool* outEof) {
    DspScopedLock lock(&m_lock);
    if (m_state != 2 || m_pendingSeekSample != 0xffffffff) {
        return 0;
    }
    uint32_t decoded = 0;
    for (uint32_t i = 0; i < m_ringCount; ++i) {
        decoded += m_ringSamples[(m_ringReadIdx + i) % 3];
    }
    bool eof = m_eofReached;
    if (m_ringCount >= 3) {
        uint32_t samplesPerFrame = m_info.sbrFactor << 10;
        uint64_t cachedBytes = m_cacher->GetCachedBytes();
        uint32_t extraSamples = 0;
        if (m_info.loopLengthCore > 0) {
            uint32_t loopEndFrameCount = m_info.loopEndFrame + 1;
            for (uint32_t f = m_currentFrame; f < loopEndFrameCount; ++f) {
                uint32_t fsz = m_frameSizes[f];
                if (cachedBytes < fsz) {
                    break;
                }
                cachedBytes -= fsz;
                extraSamples += samplesPerFrame;
            }
            while (cachedBytes != 0) {
                bool broke = false;
                for (uint32_t f = m_info.loopStartFrame; f < loopEndFrameCount; ++f) {
                    uint32_t fsz = m_frameSizes[f];
                    if (cachedBytes < fsz) {
                        broke = true;
                        break;
                    }
                    cachedBytes -= fsz;
                    extraSamples += samplesPerFrame;
                }
                if (broke) {
                    break;
                }
            }
            extraSamples = (extraSamples / samplesPerFrame) * samplesPerFrame;
        } else if (m_cacher->IsAllCached()) {
            uint32_t rem = m_info.totalCoreSamples - m_currentSample;
            eof = true;
            extraSamples = (rem > decoded) ? (rem - decoded) : 0;
        } else if (m_info.frameCount != 0) {
            eof = true;
            for (uint32_t f = m_currentFrame; f < m_info.frameCount; ++f) {
                uint32_t fsz = m_frameSizes[f];
                if (cachedBytes < fsz) {
                    eof = false;
                    break;
                }
                cachedBytes -= fsz;
                extraSamples += samplesPerFrame;
            }
            extraSamples = (extraSamples / samplesPerFrame) * samplesPerFrame;
        }
        decoded += extraSamples;
    }
    if (outEof != NULL) {
        *outEof = eof;
    }
    return decoded;
}

static inline uint32_t KtacBlockSize(const KtacHeaderInfo& info) {
    return info.blockSize;
}

// FUNCTION: KTSL2 0x140434c40
int32_t AacDecoder::Read(DecoderPacketHeader* pktHdr, bool* outEof) {
    if (pktHdr->type != 0x1000) {
        return -23;
    }
    if (pktHdr->structSize < 0x20) {
        return -22;
    }
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
    case 3:
        return -39;
    case 1:
        return -43;
    case 2: {
        PcmReadPacket* pkt = (PcmReadPacket*)pktHdr;
        uint8_t* dst = (uint8_t*)pkt->buffer;
        uint32_t reqSamples = pkt->byteSize / m_info.blockSize;
        if (dst == NULL || reqSamples == 0) {
            return -1;
        }
        if (m_ringCount <= 0) {
            if (outEof != NULL) {
                *outEof = m_eofReached;
            }
            return -44;
        }
        bool eof = false;
        uint32_t remSamples = reqSamples;
        while (remSamples != 0) {
            uint32_t slotSamples = m_ringSamples[m_ringReadIdx];
            uint32_t copySamples = (remSamples < slotSamples) ? remSamples : slotSamples;

            size_t copyBytes = copySamples * KtacBlockSize(m_info);
            memcpy(dst, m_ringBuf[m_ringReadIdx], copyBytes);
            dst += copyBytes;
            remSamples -= copySamples;
            if (copySamples < m_ringSamples[m_ringReadIdx]) {
                m_ringSamples[m_ringReadIdx] -= copySamples;
                memmove(m_ringBuf[m_ringReadIdx],
                        (uint8_t*)m_ringBuf[m_ringReadIdx] + copyBytes,
                        m_ringSamples[m_ringReadIdx] * m_info.blockSize);
            } else {
                m_ringSamples[m_ringReadIdx] = 0;
                m_ringReadIdx = (m_ringReadIdx + 1) % 3;
                --m_ringCount;
                if (m_ringCount == 0) {
                    if (m_eofReached) {
                        eof = true;
                    }
                    break;
                }
                if (!m_eofReached) {
                    m_reqEvent.Signal();
                }
            }
        }
        uint32_t writtenSamples = (remSamples != 0) ? (reqSamples - remSamples) : reqSamples;
        m_decodedSamples += writtenSamples;
        pkt->byteSize = writtenSamples * KtacBlockSize(m_info);
        if (outEof != NULL) {
            *outEof = eof;
        }
        return 0;
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140432cd0
int32_t AacDecoder::GetFormatInfo(void* outInfo, size_t infoSize) {
    if (outInfo == NULL) {
        return -1;
    }
    if (infoSize != 0x10) {
        return -1;
    }
    DspScopedLock lock(&m_lock);
    switch (m_state) {
    case 0:
        return -39;
    case 1:
        return -43;
    case 2: {
        PcmFormatInfoOut* info = (PcmFormatInfoOut*)outInfo;
        info->sampleFormat = 5;
        info->validBitsPerSample = 0;
        info->channelMask = 0;
        info->isBigEndian = 0;
        return 0;
    }
    case 4:
        return -37;
    default:
        return -4;
    }
}

// FUNCTION: KTSL2 0x140431080
int32_t AacDecoder::Finalize(void** outMem) {
    DspScopedLock lock(&m_lock);
    if (m_cacher != NULL) {
        return -2;
    }
    if (m_thread.IsValid()) {
        if (m_state != 0) {
            m_state = 3;
            m_reqEvent.Signal();
        }
        lock.Unlock();
        uint32_t exitCode;
        m_thread.Join(&exitCode);
        lock.Lock();
    }
    if (outMem != NULL) {
        *outMem = m_mem;
    }
    return 0;
}

// FUNCTION: KTSL2 0x140436110
unsigned int AacDecoder::ThreadEntry(void* param) {
    HRESULT hr = CoInitializeEx(NULL, COINIT_MULTITHREADED);
    unsigned int ret = static_cast<AacDecoder*>(param)->DecodeThreadMain();
    if (SUCCEEDED(hr)) {
        CoUninitialize();
    }
    return ret;
}

// FUNCTION: KTSL2 0x140436160
uint32_t AacDecoder::DecodeThreadMain() {
    IMFTransform* mft = NULL;
    IMFMediaBuffer* outBuf = NULL;
    IMFSample* pendingLastSample = NULL;
    bool inputEof = false;
    bool isLooping = false;
    bool needCacheReq = false;
    uint32_t frameIdx = 0;
    uint32_t decodedSamplePos = 0;
    uint32_t readAheadBytes = 0;
    MFT_OUTPUT_STREAM_INFO outStreamInfo = { 0 };
    bool downmixStereo = false;

    bool done = false;
    while (!done) {
        bool didWork = false;
        m_reqEvent.Wait(0);
        DspScopedLock lock(&m_lock);

        if (m_state == 3) {
            break;
        }
        IStreamCacher* cacher = m_cacher;

        if (m_state == 1) {
            if (!cacher->IsAllCached()) {
                int32_t st = cacher->GetStatus();
                if (st != 0) {
                    if (st == -2) {
                        continue;
                    }
                    m_state = 4;
                    break;
                }
            }
            uint64_t fileSize = cacher->GetFileSize();
            uint64_t needBytes = (fileSize < 0x4000) ? fileSize : 0x4000;
            uint64_t cap = cacher->GetCacheCapacity();
            if (needBytes > cap) {
                needBytes = cap;
            }
            uint32_t avail;
            const void* ptr = cacher->GetReadPtr(&avail);
            if (ptr == NULL || avail < needBytes) {
                continue;
            }
            if (ParseKtacHeader(ptr, avail, (uint32_t)fileSize, &m_info) != 0) {
                m_state = 4;
                break;
            }
            if (m_info.channels > m_maxChannels) {
                m_state = 4;
                break;
            }
            if (cacher->LoadExtraData(m_info.frameTableOffset, m_info.frameCount * 4) != 0) {
                m_state = 4;
                break;
            }

            {
                KtacHeaderInfo infoCopy = m_info;
                lock.Unlock();
                mft = CreateMfAacTransform(infoCopy.channels, infoCopy.coreSampleRate,
                                           infoCopy.coreSampleRate * infoCopy.sbrFactor, &downmixStereo);
                lock.Lock();
            }
            if (m_state == 3) {
                break;
            }
            if (mft == NULL) {
                m_state = 4;
                break;
            }

            MFT_INPUT_STREAM_INFO inStreamInfo;
            mft->GetInputStreamInfo(0, &inStreamInfo);
            mft->GetOutputStreamInfo(0, &outStreamInfo);

            m_frameSizes = (uint32_t*)cacher->GetExtraData();
            while (m_frameSizes == NULL) {
                lock.Unlock();
                int32_t wret = cacher->WaitRead(1);
                lock.Lock();
                if (m_state == 3) {
                    break;
                }
                if (wret != 0 && wret != -3) {
                    break;
                }
                m_frameSizes = (uint32_t*)cacher->GetExtraData();
            }
            if (m_state == 3) {
                break;
            }
            if (m_frameSizes == NULL) {
                m_state = 4;
                break;
            }

            m_info.samplesPerBlock = 1;
            m_info.blockSize = m_info.channels * 2;

            if (m_info.endPadding >= 0x400) {
                uint32_t dropFrames = m_info.endPadding >> 10;
                uint32_t newFrameCount = m_info.frameCount - dropFrames;
                uint32_t newDataSize = CalcFrameOffset(newFrameCount);
                m_info.frameCount = newFrameCount;
                m_info.dataSize = newDataSize;
                m_info.endPadding -= (dropFrames << 10);
            }

            if (m_info.loopLengthCore != 0) {
                m_info.totalCoreSamples = (m_info.loopStartCore - m_info.encoderDelay) + m_info.loopLengthCore;
                m_info.endPadding = m_info.loopEndPad;
                uint32_t newFrameCount = m_info.loopEndFrame + 1;
                uint32_t newDataSize = CalcFrameOffset(newFrameCount);
                m_info.frameCount = newFrameCount;
                m_info.dataSize = newDataSize;
                if (m_info.loopStartFrame != 0) {
                    --m_info.loopStartFrame;
                    m_info.loopStartSkip += 0x400;
                }
            }

            m_loopEnabled = (m_info.loopLengthCore != 0);
            m_eofReached = false;

            if (m_loopEnabled) {
                m_loopStartByteOffset = CalcFrameOffset(m_info.loopStartFrame);
                if (cacher->SetRange(m_info.dataOffset, m_info.dataOffset + CalcFrameOffset(m_info.loopEndFrame + 1),
                                     m_info.dataOffset + m_loopStartByteOffset) != 0) {
                    m_state = 4;
                    break;
                }
            } else {
                if (cacher->SetRange(m_info.dataOffset, m_info.dataOffset + m_info.dataSize, kCacherInvalidPos) != 0) {
                    m_state = 4;
                    break;
                }
                m_loopStartByteOffset = 0;
            }

            uint32_t startSample = (m_pendingSeekSample != 0xffffffff) ? m_pendingSeekSample : m_currentSample;
            uint32_t corePos = (startSample / m_info.sbrFactor) + m_info.encoderDelay;
            frameIdx = corePos >> 10;
            decodedSamplePos = (m_info.sbrFactor * frameIdx) << 10;
            m_skipSamples = (m_info.sbrFactor * corePos) - decodedSamplePos;
            if (frameIdx != 0) {
                --frameIdx;
                uint32_t step = m_info.sbrFactor << 10;
                decodedSamplePos -= step;
                m_skipSamples += step;
            }
            if (cacher->Seek(CalcFrameOffset(frameIdx)) != 0) {
                m_state = 4;
                break;
            }
            inputEof = false;
            if (m_pendingSeekSample != 0xffffffff) {
                m_currentSample = m_pendingSeekSample;
                m_pendingSeekSample = 0xffffffff;
                m_currentFrame = frameIdx;
            }
            readAheadBytes = (uint32_t)(((uint64_t)m_info.dataSize * m_info.coreSampleRate * 3) / m_info.totalCoreSamples);

            m_state = 2;
        } else if (m_state != 2) {
            continue;
        }

        // State == 2: Running decode loop step
        if (!cacher->IsAllCached()) {
            int32_t st = cacher->GetStatus();
            if (st != 0) {
                if (st != -2) {
                    m_state = 4;
                    break;
                }
            } else {
                uint64_t cached = cacher->GetCachedBytes();
                uint64_t cap = cacher->GetCacheCapacity();
                if (needCacheReq || cached * 4 < cap) {
                    needCacheReq = false;
                    cacher->RequestRead(m_info.dataSize, (readAheadBytes > 0x20000) ? readAheadBytes : 0x20000);
                }
            }
        }

        // Handle pending seek
        if (m_pendingSeekSample != 0xffffffff) {
            if (outBuf != NULL) {
                outBuf->Release();
                outBuf = NULL;
            }
            if (FAILED(mft->ProcessMessage(MFT_MESSAGE_COMMAND_FLUSH, 0))) {
                m_state = 4;
                break;
            }
            uint32_t corePos = (m_pendingSeekSample / m_info.sbrFactor) + m_info.encoderDelay;
            frameIdx = corePos >> 10;
            decodedSamplePos = (m_info.sbrFactor * frameIdx) << 10;
            m_skipSamples = (m_info.sbrFactor * corePos) - decodedSamplePos;
            if (frameIdx != 0) {
                --frameIdx;
                uint32_t step = m_info.sbrFactor << 10;
                decodedSamplePos -= step;
                m_skipSamples += step;
            }
            if (cacher->Seek(CalcFrameOffset(frameIdx)) != 0) {
                m_state = 4;
                break;
            }
            needCacheReq = true;
            inputEof = false;
            m_currentSample = m_pendingSeekSample;
            m_pendingSeekSample = 0xffffffff;
            m_currentFrame = frameIdx;
            m_ringCount = 0;
            m_ringReadIdx = 0;
        }

        // Feed input frame if MFT accepts input
        DWORD inputStatus = 0;
        HRESULT hr = mft->GetInputStatus(0, &inputStatus);
        if (FAILED(hr)) {
            m_state = 4;
            break;
        }
        if (!inputEof && (inputStatus & MFT_INPUT_STATUS_ACCEPT_DATA) != 0) {
            uint32_t frameBytes = m_frameSizes[frameIdx];
            if (pendingLastSample != NULL || cacher->GetCachedBytes() >= frameBytes) {
                KtacHeaderInfo infoCopy = m_info;
                lock.Unlock();
                if (pendingLastSample != NULL) {
                    hr = mft->ProcessInput(0, pendingLastSample, 0);
                    pendingLastSample->Release();
                    pendingLastSample = NULL;
                } else {
                    IMFMediaBuffer* inBuf = NULL;
                    hr = MFCreateMemoryBuffer(frameBytes, &inBuf);
                    if (SUCCEEDED(hr)) {
                        BYTE* dst;
                        hr = inBuf->Lock(&dst, NULL, NULL);
                        if (SUCCEEDED(hr)) {
                            uint32_t rem = frameBytes;
                            while (rem != 0) {
                                uint32_t avail;
                                const void* src = cacher->GetReadPtr(&avail);
                                uint32_t copyBytes = (rem < avail) ? rem : avail;
                                memcpy(dst, src, copyBytes);
                                dst += copyBytes;
                                cacher->Advance(copyBytes);
                                rem -= copyBytes;
                            }
                            inBuf->Unlock();
                            hr = inBuf->SetCurrentLength(frameBytes);
                            if (SUCCEEDED(hr)) {
                                IMFSample* inSample;
                                hr = MFCreateSample(&inSample);
                                if (SUCCEEDED(hr)) {
                                    hr = inSample->AddBuffer(inBuf);
                                    if (SUCCEEDED(hr)) {
                                        LONGLONG dur = (LONGLONG)10240000000ULL / infoCopy.coreSampleRate;
                                        hr = inSample->SetSampleDuration(dur);
                                        if (SUCCEEDED(hr)) {
                                            LONGLONG ts = ((uint64_t)(frameIdx << 10) * 10000000ULL) / infoCopy.coreSampleRate;
                                            hr = inSample->SetSampleTime(ts);
                                            if (SUCCEEDED(hr)) {
                                                hr = mft->ProcessInput(0, inSample, 0);
                                                if (SUCCEEDED(hr) && !isLooping && (frameIdx + 1) >= infoCopy.frameCount) {
                                                    pendingLastSample = inSample;
                                                    inSample->AddRef();
                                                }
                                            }
                                        }
                                    }
                                    inSample->Release();
                                }
                            }
                        }
                        inBuf->Release();
                    }
                    didWork = true;
                }
                lock.Lock();
                if (m_state == 3) {
                    break;
                }
                if (FAILED(hr)) {
                    m_state = 4;
                    break;
                }
                if (!m_eofReached && m_pendingSeekSample != 0xffffffff) {
                    m_reqEvent.Signal();
                    continue;
                }
                if (pendingLastSample == NULL) {
                    ++frameIdx;
                    m_currentFrame = frameIdx;
                    isLooping = (m_loopEnabled != 0);
                    if (m_loopEnabled) {
                        if (frameIdx > m_info.loopEndFrame) {
                            frameIdx = m_info.loopStartFrame;
                        }
                    } else if (frameIdx >= m_info.frameCount) {
                        inputEof = true;
                        hr = mft->ProcessMessage(MFT_MESSAGE_COMMAND_DRAIN, 0);
                        if (FAILED(hr)) {
                            m_state = 4;
                            break;
                        }
                        didWork = true;
                    }
                }
            }
        }

        // Pull output frame if not EOF and no buffered output
        if (!m_eofReached && outBuf == NULL) {
            KtacHeaderInfo infoCopy = m_info;
            lock.Unlock();

            IMFSample* outSample = NULL;
            if (outStreamInfo.cbSize != 0) {
                if (outStreamInfo.cbAlignment != 0) {
                    hr = MFCreateAlignedMemoryBuffer(outStreamInfo.cbSize, outStreamInfo.cbAlignment - 1, &outBuf);
                } else {
                    hr = MFCreateMemoryBuffer(outStreamInfo.cbSize, &outBuf);
                }
                if (SUCCEEDED(hr)) {
                    hr = MFCreateSample(&outSample);
                    if (SUCCEEDED(hr)) {
                        hr = outSample->AddBuffer(outBuf);
                    }
                }
            }

            if (SUCCEEDED(hr)) {
                MFT_OUTPUT_DATA_BUFFER outData;
                outData.dwStreamID = 0;
                outData.dwStatus = 0;
                outData.pEvents = NULL;
                outData.pSample = outSample;
                DWORD status;
                hr = mft->ProcessOutput(0, 1, &outData, &status);
                if (outData.pEvents != NULL) {
                    outData.pEvents->Release();
                    outData.pEvents = NULL;
                }
                didWork = true;

                if (hr == MF_E_TRANSFORM_STREAM_CHANGE) {
                    IMFMediaType* availType = NULL;
                    for (DWORD typeIdx = 0; ; ++typeIdx) {
                        if (availType != NULL) {
                            availType->Release();
                            availType = NULL;
                        }
                        if (FAILED(mft->GetOutputAvailableType(0, typeIdx, &availType))) {
                            break;
                        }
                        GUID guid;
                        if (FAILED(availType->GetGUID(MF_MT_MAJOR_TYPE, &guid)) || guid != MFMediaType_Audio) {
                            continue;
                        }
                        if (FAILED(availType->GetGUID(MF_MT_SUBTYPE, &guid)) || guid != MFAudioFormat_PCM) {
                            continue;
                        }
                        UINT32 bits;
                        if (FAILED(availType->GetUINT32(MF_MT_AUDIO_BITS_PER_SAMPLE, &bits)) || bits != 16) {
                            continue;
                        }
                        UINT32 sr;
                        if (FAILED(availType->GetUINT32(MF_MT_AUDIO_SAMPLES_PER_SECOND, &sr)) || sr != infoCopy.coreSampleRate * infoCopy.sbrFactor) {
                            continue;
                        }
                        UINT32 ch;
                        if (FAILED(availType->GetUINT32(MF_MT_AUDIO_NUM_CHANNELS, &ch)) || ch != infoCopy.channels) {
                            continue;
                        }
                        hr = mft->SetOutputType(0, availType, 0);
                        break;
                    }
                    if (availType != NULL) {
                        availType->Release();
                    }
                }
            }

            if (outSample != NULL) {
                outSample->Release();
                outSample = NULL;
            }

            lock.Lock();
            if (m_state == 3) {
                break;
            }
            if (FAILED(hr)) {
                if (outBuf != NULL) {
                    outBuf->Release();
                    outBuf = NULL;
                }
                if (hr != MF_E_TRANSFORM_NEED_MORE_INPUT) {
                    m_state = 4;
                    break;
                }
            }
            if (!m_eofReached && m_pendingSeekSample != 0xffffffff) {
                m_reqEvent.Signal();
                continue;
            }
        }

        // Copy decoded output into ring buffer if room
        if (!m_eofReached && m_ringCount < 3) {
            if (outBuf != NULL) {
                DWORD curLen;
                if (SUCCEEDED(outBuf->GetCurrentLength(&curLen)) && curLen != 0) {
                    if (downmixStereo) {
                        curLen >>= 1;
                    }
                    uint32_t skipBytes = m_skipSamples * m_info.blockSize;
                    if (skipBytes < curLen) {
                        m_skipSamples = 0;
                        BYTE* src;
                        if (SUCCEEDED(outBuf->Lock(&src, NULL, NULL))) {
                            uint32_t outSamples = (curLen - skipBytes) / m_info.blockSize;
                            uint32_t pos = decodedSamplePos + curLen / m_info.blockSize;
                            decodedSamplePos = pos;
                            if (isLooping) {
                                uint32_t loopEnd = (m_info.loopLengthCore + m_info.loopStartCore) * m_info.sbrFactor;
                                if (pos >= loopEnd) {
                                    outSamples += (loopEnd - pos);
                                    decodedSamplePos = (m_info.loopStartFrame * m_info.sbrFactor) << 10;
                                    m_skipSamples = m_info.loopStartSkip * m_info.sbrFactor;
                                }
                            } else {
                                uint32_t totalEnd = (m_info.encoderDelay + m_info.totalCoreSamples) * m_info.sbrFactor;
                                if (decodedSamplePos >= totalEnd) {
                                    outSamples += (totalEnd - decodedSamplePos);
                                    decodedSamplePos = totalEnd;
                                    m_eofReached = true;
                                }
                            }
                            uint32_t writeIdx = (m_ringReadIdx + m_ringCount) % 3;
                            if (downmixStereo) {
                                int16_t* dst16 = (int16_t*)m_ringBuf[writeIdx];
                                const int16_t* src16 = (const int16_t*)(src + skipBytes * 2);
                                for (uint32_t i = 0; i < outSamples; ++i) {
                                    *dst16 = *src16;
                                    ++dst16;
                                    src16 += 2;
                                }
                            } else {
                                memcpy(m_ringBuf[writeIdx], src + skipBytes, outSamples * m_info.blockSize);
                            }
                            m_ringSamples[writeIdx] = outSamples;
                            ++m_ringCount;
                            outBuf->Unlock();
                        }
                    } else {
                        uint32_t skipped = curLen / m_info.blockSize;
                        decodedSamplePos += skipped;
                        m_skipSamples -= skipped;
                    }
                }
                outBuf->Release();
                outBuf = NULL;
            }
            if (!m_eofReached && m_ringCount < 3 && didWork) {
                m_reqEvent.Signal();
            }
        }
    }

    if (outBuf != NULL) {
        outBuf->Release();
        outBuf = NULL;
    }
    if (pendingLastSample != NULL) {
        pendingLastSample->Release();
    }
    if (mft != NULL) {
        mft->Release();
    }

    bool waitDone = false;
    do {
        DspScopedLock lock(&m_lock);
        if (m_state == 3) {
            m_state = 0;
            break;
        }
        lock.Unlock();
        m_reqEvent.Wait(0);
    } while (!waitDone);
    return 0;
}

} // namespace ktsl2
