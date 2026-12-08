#include "ktsl2_ogg_decoder.h"

namespace ktsl2 {

// ============================================================================
// Ktsl2FileCacher remaining 7 methods (0x140428220 .. 0x1404294dd)
// ============================================================================

// FUNCTION: KTSL2 0x140428220
int Ktsl2FileCacher::SetBlockAlign(uint32_t align) {
    DspScopedLock lock(&m_lock);
    if (m_file == NULL) {
        return -39;
    }
    m_bufCapacity = (GetMaxBufferSize() / align) * align;
    m_bufReadPos = (m_rangeEnd <= m_bufCapacity) ? ((uint32_t)m_curPos + (uint32_t)m_rangeStart) : 0;
    m_bufValidLen = 0;
    m_reqPos = 0;
    m_reqLen = 0;
    m_reqFlags = 0;
    m_status = 0;
    return 0;
}

// FUNCTION: KTSL2 0x140428320
int Ktsl2FileCacher::SetCallback(void (*cb)(int, void*), void* ctx) {
    DspScopedLock lock(&m_lock);
    m_cb = cb;
    m_cbCtx = ctx;
    return 0;
}

// FUNCTION: KTSL2 0x140428420
int Ktsl2FileCacher::SetRange(uint64_t start, uint64_t end, uint64_t loopPoint) {
    DspScopedLock lock(&m_lock);
    if (m_file == NULL) {
        return -39;
    }
    uint64_t fileSize = m_fileSize;
    if (start >= fileSize || end > fileSize || start >= end) {
        return -1;
    }
    if (loopPoint != (uint64_t)-1 && (loopPoint < start || loopPoint >= end)) {
        return -1;
    }
    uint64_t oldStart = m_rangeStart;
    if (oldStart == start && m_rangeEnd == end && m_loopPoint == loopPoint) {
        return 0;
    }
    uint32_t cap = m_bufCapacity;
    if (end > cap) {
        uint64_t oldEnd = m_rangeEnd;
        uint64_t bufStart;
        if (oldEnd > cap) {
            bufStart = m_curPos + oldStart;
        } else {
            bufStart = m_bufReadPos;
        }
        uint32_t validLen = m_bufValidLen;
        uint64_t availEnd;
        if (validLen + bufStart > oldEnd) {
            availEnd = oldEnd - bufStart;
        } else {
            availEnd = validLen;
        }
        if (start >= bufStart && start < availEnd) {
            uint64_t diff = start - bufStart;
            m_bufReadPos = (uint32_t)((m_bufReadPos + diff) % cap);
            uint32_t newEnd = (availEnd < end) ? (uint32_t)availEnd : (uint32_t)end;
            m_bufValidLen = newEnd - (uint32_t)start;
        } else {
            m_bufReadPos = 0;
            m_bufValidLen = 0;
        }
    } else {
        uint64_t oldEnd = m_rangeEnd;
        if (oldEnd <= cap) {
            uint32_t readPos = m_bufReadPos;
            uint32_t validLen = m_bufValidLen;
            uint64_t availEnd;
            if ((uint64_t)validLen + readPos > oldEnd) {
                availEnd = oldEnd - readPos;
            } else {
                availEnd = validLen;
            }
            if (start >= readPos && start < availEnd) {
                uint32_t newEnd = (availEnd < end) ? (uint32_t)availEnd : (uint32_t)end;
                m_bufValidLen = newEnd - (uint32_t)start;
            } else {
                m_bufValidLen = 0;
            }
        } else {
            m_bufValidLen = 0;
        }
        m_bufReadPos = (uint32_t)start;
    }
    m_curPos = 0;
    m_rangeStart = start;
    m_rangeEnd = end;
    m_loopPoint = loopPoint;
    m_reqPos = 0;
    m_reqLen = 0;
    m_reqFlags = 0;
    m_status = 0;
    return 0;
}

// FUNCTION: KTSL2 0x1404286a0
int Ktsl2FileCacher::Seek(uint64_t pos) {
    DspScopedLock lock(&m_lock);
    uint64_t curPos = m_curPos;
    if (curPos == pos) {
        return 0;
    }
    uint64_t rangeEnd = m_rangeEnd;
    uint64_t rangeStart = m_rangeStart;
    uint64_t rangeLen = rangeEnd - rangeStart;
    if (pos >= rangeLen) {
        return -40;
    }
    uint32_t cap = m_bufCapacity;
    bool reset = false;
    if (rangeEnd > cap) {
        uint64_t loopPt = m_loopPoint;
        if (pos >= curPos) {
            uint64_t diff = pos - curPos;
            if (diff <= m_bufValidLen) {
                m_bufValidLen -= (uint32_t)diff;
                m_bufReadPos = (uint32_t)((m_bufReadPos + diff) % cap);
            } else {
                reset = true;
            }
        } else if (loopPt != (uint64_t)-1) {
                uint64_t validLen = m_bufValidLen;
                uint64_t validEnd = validLen + curPos;
                if (validEnd > rangeLen) {
                    uint64_t loopLen = rangeEnd - loopPt;
                    uint64_t loopRel = loopPt - rangeStart;
                    uint64_t wrappedEnd = loopRel + ((validEnd - loopRel) % loopLen);
                    if (pos >= loopRel && pos <= wrappedEnd) {
                        uint64_t diff = (rangeLen - curPos) + (pos - loopRel);
                        m_bufValidLen = (uint32_t)(validLen - diff);
                        m_bufReadPos = (uint32_t)((m_bufReadPos + diff) % cap);
                    } else {
                        reset = true;
                    }
                } else {
                    reset = true;
                }
        } else {
            reset = true;
        }
        if (reset) {
            m_bufReadPos = 0;
            m_bufValidLen = 0;
        }
    } else {
        uint64_t loopPt = m_loopPoint;
        if (loopPt != (uint64_t)-1) {
            uint64_t bufStartRel = (uint64_t)m_bufReadPos - rangeStart;
            if (pos >= bufStartRel) {
                reset = (pos - bufStartRel) > m_bufValidLen;
            } else if (rangeStart + pos < loopPt) {
                reset = true;
            } else {
                uint64_t loopLen = rangeEnd - loopPt;
                uint64_t bufEndRel = bufStartRel + m_bufValidLen;
                reset = (loopLen + pos) > bufEndRel;
            }
        } else {
            uint64_t bufStartRel = (uint64_t)m_bufReadPos - rangeStart;
            uint64_t bufEndRel = bufStartRel + m_bufValidLen;
            if (pos < bufStartRel || pos > bufEndRel) {
                reset = true;
            }
        }
        if (reset) {
            m_bufReadPos = (uint32_t)(pos + rangeStart);
            m_bufValidLen = 0;
        }
    }
    if (reset) {
        m_status = 0;
        m_reqLen = 0;
        m_reqFlags = 0;
        m_reqPos = 0;
    }
    m_curPos = pos;
    return 0;
}

// FUNCTION: KTSL2 0x1404288e0
unsigned int Ktsl2FileCacher::ThreadEntry(void* param) {
    return ((Ktsl2FileCacher*)param)->ThreadMain();
}

// FUNCTION: KTSL2 0x1404288f0
unsigned int Ktsl2FileCacher::ThreadMain() {
    bool streamOpen = false;
    bool done = false;
    do {
        m_wakeEvent.Wait(0);
        DspScopedLock lock(&m_lock);
        if (m_stopFlag) {
            if (m_reqLen > 0) {
                m_reqPos = 0;
                m_reqLen = 0;
                m_reqFlags = 0;
                m_status = -41;
            }
            if (streamOpen) {
                if (m_file != NULL) {
                    m_file->EndRead();
                }
            }
            m_doneEvent.Signal();
            done = true;
            continue;
        }
        PreRead(&lock);
        uint32_t reqLen = m_reqLen;
        if (reqLen == 0) {
            if (streamOpen) {
                if (m_file != NULL) {
                    m_file->EndRead();
                }
                streamOpen = false;
            }
            m_doneEvent.Signal();
            continue;
        }

        uint64_t rangeStart = m_rangeStart;
        uint64_t rangeEnd = m_rangeEnd;
        uint64_t loopPt = m_loopPoint;
        uint64_t reqPos = m_reqPos;
        uint64_t rangeLen = rangeEnd - rangeStart;
        uint32_t cap = m_bufCapacity;

        bool valid = true;
        if (rangeEnd > cap) {
            uint64_t validLen = m_bufValidLen;
            if (loopPt != (uint64_t)-1) {
                uint64_t loopLen = rangeEnd - loopPt;
                uint64_t loopRel = loopPt - rangeStart;
                uint64_t expected = m_curPos + validLen;
                if (expected >= rangeLen) {
                    expected = loopRel + ((expected - loopRel) % loopLen);
                }
                if (reqPos != expected) {
                    valid = false;
                }
            } else {
                if (reqPos != (uint64_t)m_bufValidLen + m_curPos) {

                    valid = false;
                }
            }
            if (valid && reqLen > (uint32_t)cap - (uint32_t)validLen) {
                valid = false;
            }
        } else {
            uint32_t validLen = m_bufValidLen;
            if (loopPt != (uint64_t)-1) {
                uint32_t endAbs = m_bufReadPos + validLen;
                if (endAbs >= rangeEnd) {
                    uint64_t loopLen = rangeEnd - loopPt;
                    uint64_t loopRel = loopPt - rangeStart;
                    uint64_t expected = loopRel + (((uint64_t)endAbs - loopPt) % loopLen);
                    if (reqPos != expected) {
                        valid = false;
                    }
                } else {
                    if (reqPos != (uint64_t)endAbs - rangeStart) {
                        valid = false;
                    }
                }
            } else {
                uint32_t endAbs = m_bufReadPos + validLen;
                if (reqPos != (uint64_t)endAbs - rangeStart) {
                    valid = false;
                }
            }
            if (valid && reqLen > rangeLen - validLen) {
                valid = false;
            }
        }

        if (valid) {
            uint32_t toRead;
            if (reqLen <= rangeLen - reqPos) {
                toRead = reqLen;
            } else {
                toRead = (uint32_t)rangeLen - (uint32_t)reqPos;
            }
            uint64_t fileOffset = reqPos + rangeStart + m_baseOffset;
            bool readErr = false;
            uint32_t readLen = 0;
            uint32_t writeOff = 0;

            if (rangeEnd <= cap && loopPt != (uint64_t)-1) {
                uint32_t readPos = m_bufReadPos;
                uint32_t endAbs = readPos + m_bufValidLen;
                if (endAbs >= rangeEnd) {
                    uint32_t wrapOff = endAbs - (uint32_t)rangeEnd;
                    writeOff = (uint32_t)loopPt + wrapOff;
                    uint32_t availSpace = readPos - (uint32_t)loopPt;
                    if (availSpace > wrapOff) {
                        uint32_t unit = m_reqFlags;
                        if (toRead < unit) {
                            unit = toRead;
                        }
                        readLen = availSpace - wrapOff;
                        if (unit <= readLen) {
                            readLen = unit;
                        }
                        void* dst = m_buf + writeOff;
                        lock.Unlock();
                        if (!streamOpen) {
                            m_file->BeginRead();
                            streamOpen = true;
                        }
                        uint64_t bytesRead;
                        if (ReadFromFile(fileOffset, dst, readLen, &bytesRead) != 0) {
                            readErr = true;
                        } else if (bytesRead != readLen) {
                            readErr = true;
                        }
                        lock.Lock();
                    }
                } else {
                    writeOff = endAbs;
                    readLen = m_reqFlags;
                    if (toRead < readLen) {
                        readLen = toRead;
                    }
                    if (readLen > rangeEnd - endAbs) {
                        readLen = (uint32_t)rangeEnd - endAbs;
                    }
                    void* dst = m_buf + endAbs;
                    lock.Unlock();
                    if (!streamOpen) {
                        m_file->BeginRead();
                        streamOpen = true;
                    }
                    uint64_t bytesRead;
                    if (ReadFromFile(fileOffset, dst, readLen, &bytesRead) != 0) {
                        readErr = true;
                    } else if (bytesRead != readLen) {
                        readErr = true;
                    }
                    lock.Lock();
                }
            } else {
                writeOff = (m_bufReadPos + m_bufValidLen) % cap;
                readLen = m_reqFlags;
                if (toRead < readLen) {
                    readLen = toRead;
                }
                if (readLen > cap - writeOff) {
                    readLen = cap - writeOff;
                }
                void* dst = m_buf + writeOff;
                lock.Unlock();
                if (!streamOpen) {
                    m_file->BeginRead();
                    streamOpen = true;
                }
                uint64_t bytesRead;
                if (ReadFromFile(fileOffset, dst, readLen, &bytesRead) != 0) {
                    readErr = true;
                } else if (bytesRead != readLen) {
                    readErr = true;
                }
                lock.Lock();
            }

            if (m_stopFlag) {
                if (m_reqLen > 0) {
                    m_reqPos = 0;
                    m_reqLen = 0;
                    m_reqFlags = 0;
                    m_status = -41;
                }
                if (streamOpen) {
                    if (m_file != NULL) {
                        m_file->EndRead();
                    }
                }
                m_doneEvent.Signal();
                done = true;
                continue;
            }

            bool stateValid = true;
            if (rangeStart != m_rangeStart || rangeEnd != m_rangeEnd || loopPt != m_loopPoint ||
                reqPos != m_reqPos || reqLen != m_reqLen ||
                fileOffset != reqPos + rangeStart + m_baseOffset) {
                stateValid = false;
            }

            if (stateValid) {
                uint32_t curCap = m_bufCapacity;
                if (rangeEnd > curCap) {
                    uint32_t curValidLen = m_bufValidLen;
                    if (writeOff != (m_bufReadPos + curValidLen) % curCap) {
                        stateValid = false;
                    } else if (loopPt != (uint64_t)-1) {
                        uint64_t loopLen = rangeEnd - loopPt;
                        uint64_t loopRel = loopPt - rangeStart;
                        uint64_t expected = m_curPos + curValidLen;
                        if (expected >= rangeLen) {
                            expected = loopRel + ((expected - loopRel) % loopLen);
                        }
                        if (reqPos != expected) {
                            stateValid = false;
                        }
                    } else {
                        if (reqPos != (uint64_t)curValidLen + m_curPos) {
                            stateValid = false;
                        }
                    }
                    if (stateValid && reqLen > curCap - curValidLen) {
                        stateValid = false;
                    }
                    if (stateValid) {
                        uint32_t maxReq = reqLen;
                        if (maxReq > (rangeEnd - rangeStart) - reqPos) {
                            maxReq = (uint32_t)(rangeEnd - rangeStart) - (uint32_t)reqPos;
                        }
                        uint32_t space = curCap - writeOff;
                        if (maxReq <= space) {
                            if (readLen > maxReq) {
                                readLen = maxReq;
                            }
                        } else {
                            if (readLen > space) {
                                readLen = space;
                            }
                        }
                    }
                } else {
                    uint32_t curValidLen = m_bufValidLen;
                    uint32_t endAbs = m_bufReadPos + curValidLen;
                    if (loopPt != (uint64_t)-1) {
                        if (endAbs >= rangeEnd) {
                            uint64_t loopLen = rangeEnd - loopPt;
                            if ((uint64_t)writeOff != (uint64_t)endAbs - loopLen) {
                                stateValid = false;
                            } else {
                                uint64_t loopRel = loopPt - rangeStart;
                                uint64_t expected = loopRel + (((uint64_t)endAbs - loopPt) % loopLen);
                                if (reqPos != expected) {
                                    stateValid = false;
                                }
                            }
                        } else {
                            if (writeOff != endAbs || reqPos != (uint64_t)endAbs - rangeStart) {
                                stateValid = false;
                            }
                        }
                    } else {
                        if (writeOff != endAbs || reqPos != (uint64_t)endAbs - rangeStart) {
                            stateValid = false;
                        }
                    }
                    if (stateValid && reqLen > rangeLen - curValidLen) {
                        stateValid = false;
                    }
                    if (stateValid) {
                        uint32_t maxReq = reqLen;
                        if (maxReq > (rangeEnd - rangeStart) - reqPos) {
                            maxReq = (uint32_t)(rangeEnd - rangeStart) - (uint32_t)reqPos;
                        }
                        uint64_t space = rangeEnd - writeOff;
                        if (maxReq <= space) {
                            if (readLen > maxReq) {
                                readLen = maxReq;
                            }
                        } else {
                            if (readLen > space) {
                                readLen = (uint32_t)rangeEnd - writeOff;
                            }
                        }
                    }
                }
            }

            if (stateValid) {
                if (!readErr) {
                    m_bufValidLen += readLen;
                    m_reqLen -= readLen;
                    m_reqPos += readLen;
                    if (loopPt != (uint64_t)-1 && m_reqPos >= rangeLen) {
                        uint64_t loopLen = rangeEnd - loopPt;
                        uint64_t loopRel = loopPt - rangeStart;
                        m_reqPos = loopRel + ((m_reqPos - loopRel) % loopLen);
                    }

                    if (m_reqLen == 0) {
                        m_status = 0;
                        m_reqPos = 0;
                        m_reqFlags = 0;
                        if (streamOpen) {
                            if (m_file != NULL) {
                                m_file->EndRead();
                            }
                            streamOpen = false;
                        }
                        m_doneEvent.Signal();
                        if (m_cb != NULL) {
                            m_cb(0, m_cbCtx);
                        }
                    }

                    if (m_reqLen > 0) {
                        m_wakeEvent.Signal();
                    } else if (streamOpen) {
                        if (m_file != NULL) {
                            m_file->EndRead();
                        }
                        streamOpen = false;
                    }
                    continue;
                } else {
                    m_status = -42;
                    m_reqPos = 0;
                    m_reqLen = 0;
                    m_reqFlags = 0;
                    if (streamOpen) {
                        if (m_file != NULL) {
                            m_file->EndRead();
                        }
                        streamOpen = false;
                    }
                    m_doneEvent.Signal();
                    if (m_cb != NULL) {
                        m_cb(-42, m_cbCtx);
                    }
                    continue;
                }
            } else {
                if (m_reqLen > 0) {
                    m_wakeEvent.Signal();
                } else {
                    if (streamOpen) {
                        if (m_file != NULL) {
                            m_file->EndRead();
                        }
                        streamOpen = false;
                    }
                    m_doneEvent.Signal();
                }
                continue;
            }
        } else {
            m_status = -4;
            m_reqPos = 0;
            m_reqLen = 0;
            m_reqFlags = 0;
            if (streamOpen) {
                if (m_file != NULL) {
                    m_file->EndRead();
                }
                streamOpen = false;
            }
            m_doneEvent.Signal();
            if (m_cb != NULL) {
                m_cb(-4, m_cbCtx);
            }
            continue;
        }
    } while (!done);
    return 0;
}

// FUNCTION: KTSL2 0x140429430
int Ktsl2FileCacher::WaitRead(uint32_t timeoutMs) {
    DspScopedLock lock(&m_lock);
    if (m_reqLen > 0) {
        m_doneEvent.Reset();
        lock.Unlock();
        int ret = m_doneEvent.Wait(timeoutMs);
        if (ret != 0) {
            return ret;
        }
        return m_status;
    }
    int ret = m_doneEvent.Wait(timeoutMs);
    if (ret != 0) {
        return ret;
    }
    return m_status;
}

// ============================================================================
// Note on 0x140429510 .. 0x14042fa8c (45 inventory funcs + 7 leaf funcs):
// That entire range is third_party/libvorbis/lib/vorbisfile.c compiled with
// /GS enabled (libvorbisfile.lib), already built by CMake's libvorbis target.
// ============================================================================

// ============================================================================
// COM Smart-Pointer Destructors & AAC Decoder Ctors (0x14042fac0 .. 0x14042fd75)
// ============================================================================

// FUNCTION: KTSL2 0x14042fac0
template <>
DspComPtr<ComIfaceA>::~DspComPtr() noexcept(false) {
    if (m_ptr != NULL) {
        m_ptr->Release();
        m_ptr = NULL;
    }
}

// FUNCTION: KTSL2 0x14042faf0
template <>
DspComPtr<ComIfaceB>::~DspComPtr() noexcept(false) {
    if (m_ptr != NULL) {
        m_ptr->Release();
        m_ptr = NULL;
    }
}

// FUNCTION: KTSL2 0x14042fb20
template <>
DspComPtr<ComIfaceC>::~DspComPtr() noexcept(false) {
    if (m_ptr != NULL) {
        m_ptr->Release();
        m_ptr = NULL;
    }
}

// FUNCTION: KTSL2 0x14042fb50
template <>
DspComPtr<ComIfaceD>::~DspComPtr() noexcept(false) {
    if (m_ptr != NULL) {
        m_ptr->Release();
        m_ptr = NULL;
    }
}

// FUNCTION: KTSL2 0x140428210
int Ktsl2MemCacher::SetBlockAlign(uint32_t) {
    return 0;
}

// FUNCTION: KTSL2 0x140428310
int Ktsl2MemCacher::SetCallback(void (*cb)(int, void*), void* ctx) {
    m_cb = cb;
    m_cbCtx = ctx;
    return 0;
}

// FUNCTION: KTSL2 0x1404283a0
int Ktsl2MemCacher::SetRange(uint64_t start, uint64_t end, uint64_t loopPoint) {
    int ret = -1;
    if (start <= m_size && end <= m_size && start < end) {
        if (loopPoint == (uint64_t)-1 || (loopPoint >= start && loopPoint < end)) {
            m_rangeBase = (uint8_t*)m_base + start;
            m_rangeLen = end - start;
            uint64_t lp = (loopPoint != (uint64_t)-1) ? (loopPoint - start) : (uint64_t)-1;
            m_curPos = 0;
            m_loopPos = lp;
            ret = 0;
        }
    }
    return ret;
}

// FUNCTION: KTSL2 0x140428680
int Ktsl2MemCacher::Seek(uint64_t pos) {
    if (pos >= m_rangeLen) {
        return -40;
    }
    m_curPos = pos;
    return 0;
}

// FUNCTION: KTSL2 0x140429420
int Ktsl2MemCacher::WaitRead(uint32_t) {
    return 0;
}

// FUNCTION: KTSL2 0x14042fb80
AacDecoder::AacDecoder(void* mem, const AacDecoderConfig* cfg)
    : m_mem(mem)
    , m_lock()
    , m_thread(cfg->stackSize != 0 ? cfg->stackSize : 0x4000)
    , m_threadPriority(cfg->threadPriority)
    , m_threadAffinity(cfg->threadAffinity)
{
    m_reqEvent.m_handle = NULL;
    Event_Create(&m_reqEvent.m_handle, 0, 0, L"AacDecReq");
    m_maxChannels = cfg->maxChannels;
    m_ringCount = 0;
    m_ringReadIdx = 0;
    m_cacher = NULL;
    m_state = 0;
    m_currentSample = 0;
    m_pendingSeekSample = (uint32_t)-1;
    m_currentFrame = 0;
    m_decodedSamples = 0;
    m_field150 = 0;
    m_loopEnabled = false;
    m_eofReached = false;
    uint8_t* p = (uint8_t*)(((uintptr_t)(this + 1) + 15) & ~(uintptr_t)15);
    uintptr_t rawStride = (uintptr_t)cfg->maxChannels * 0x1000 + 15;
    uint32_t stride = (uint32_t)rawStride & ~15u;
    for (int i = 0; i < 3; ++i) {
        m_ringBuf[i] = p;
        m_ringSamples[i] = 0;
        p += stride;
    }
}

// FUNCTION: KTSL2 0x14042fd10
KvsDecoder::KvsDecoder(void* mem)
    : m_mem(mem)
    , m_lock()
{
    m_cacher = NULL;
    m_state = 0;
    m_decodedSamples = 0;
    m_field80 = 0;
    m_loopEnabled = false;
}

} // namespace ktsl2
