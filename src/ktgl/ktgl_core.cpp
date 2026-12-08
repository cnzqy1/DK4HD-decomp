#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <intrin.h>
#include <process.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

inline void* operator new(size_t, void* p) { return p; }

// ============================================================================
// KTGL 2.7.6 Core Types (`0x1402af0d0 .. 0x1402b3ff7`)
// ============================================================================

struct KtAllocHint {
    uint8_t category;
    uint8_t subCategory;
    uint16_t flags;
    const char* tag;

    __forceinline KtAllocHint(uint8_t c = 0xF, const char* t = NULL)
        : category(c), subCategory(0), flags(0), tag(t) {}
};
static_assert(sizeof(KtAllocHint) == 0x10, "KtAllocHint size");

// Forward declarations
class KtAllocator;
class KtHeapAllocator;
class KtSystemAllocator;
class KtThreadSafeAllocator;
class KtRefObject;
class KtSyncRefObject;
class KtThreadObj;
class KtCriticalSectionObj;
struct KtglContext;
struct KtShutdownNode;
struct KtFsManager;
struct KtFsCore;
struct KtFsConfig;
struct DIJOYSTATE2;
class KtPad;

// ============================================================================
// Globals
// ============================================================================

// GLOBAL: KTGL 0x14068b6cc
uint32_t g_ktglLogFlags = 0x820FBF87;
// GLOBAL: KTGL 0x1442ce4c8
void (*g_ktglLogLockCb)(bool unlock) = NULL;
// GLOBAL: KTGL 0x1442ce4d0
struct KtLogHandler* g_ktglLogHandler = NULL;
// GLOBAL: KTGL 0x1442ce4f0
struct KtAllocFailureHandler* g_ktglAllocFailureHandler = NULL;
// GLOBAL: KTGL 0x1442ce4fc
uint32_t g_ktglAllocCheckFlags = 0;
// GLOBAL: KTGL 0x1442ce508
KtglContext* g_ktgl = NULL;
// GLOBAL: KTGL 0x1442ce518
KtPad* g_ktglPadTail = NULL;
// GLOBAL: KTGL 0x1442ce520
uint8_t g_ktglPadCount = 0;
// GLOBAL: KTGL 0x1442ce521
uint8_t g_ktglXInputMask = 0;
// GLOBAL: KTGL 0x1442ce522
uint16_t g_ktglPadIndexMask = 0;

// External functions from ktgl_thread_input.cpp & CRT/base
struct KtglInitParam;
uint32_t KtFsManager_GetRequiredMemorySize(const KtFsConfig* cfg);              // 0x1402b60b0
int32_t KtFsManager_Create(KtFsCore** outFs, const KtFsConfig* cfg, void* mem, uint32_t memSize); // 0x1402b5f30
void* KtFsManager_Destroy(KtFsCore* fs);                                        // 0x1402b6020

// Pad parser callbacks in ktgl_thread_input.cpp
void KtGamepad_RemapDefault(DIJOYSTATE2* st, int32_t xMin, int32_t yMin, int32_t xMax, int32_t yMax);    // 0x1402b4800
void KtGamepad_RemapElecom(DIJOYSTATE2* st, int32_t xMin, int32_t yMin, int32_t xMax, int32_t yMax);     // 0x1402b4860
void KtGamepad_RemapGenericHat(DIJOYSTATE2* st, int32_t, int32_t, int32_t, int32_t);                     // 0x1402b4990
void KtGamepad_RemapXbox360DI(DIJOYSTATE2* st, int32_t, int32_t, int32_t, int32_t);                      // 0x1402b4af0
void KtGamepad_RemapPS3(DIJOYSTATE2* st, int32_t, int32_t, int32_t, int32_t);                            // 0x1402b4c40
void KtGamepad_RemapPS4(DIJOYSTATE2* st, int32_t, int32_t, int32_t, int32_t);                            // 0x1402b4d30

// ============================================================================
// Section 1: KTGL Logger (`0x1402af0d0 .. 0x1402afbe0`)
// ============================================================================

struct KtLogHandler {
    virtual ~KtLogHandler() {}                                                  // SDD 0x1402af110
    virtual void Output(int32_t level, uint32_t flags, const char* file,
                        int32_t line, const char* func, const char* msg) = 0;   // +0x08
};

struct KtDefaultLogHandler : public KtLogHandler {
    virtual ~KtDefaultLogHandler() {}                                           // SDD 0x1402af0d0
    virtual void Output(int32_t level, uint32_t flags, const char* file,
                        int32_t line, const char* func, const char* msg);       // 0x1402af4d0
};

// Forward declare logger functions
void KtDebugPrintf(const char* fmt, ...);                                       // 0x1402afb10

__forceinline bool KtHasLogFlag(uint32_t f, int bit) {
    return ((f >> bit) & 1) != 0;
}

// FUNCTION: KTGL 0x1402af150
void KtHexDump(const char* data, size_t size) {
    void (*lockCb)(bool) = g_ktglLogLockCb;
    if (lockCb) {
        lockCb(false);
    }
    char lineBuf[0x50];
    while (size != 0) {
        size_t chunk = 0x10;
        if (size < chunk) {
            chunk = size;
        }
        char* pHex = lineBuf;
        char* pAsc = lineBuf + 0x30;
        int32_t i = 0;
        if ((intptr_t)chunk > 0) {
            do {
                sprintf_s(pHex, 0x30, "%.2X ", *data);
                *pAsc = ((uint8_t)*data >= 0x20 && (uint8_t)*data <= 0x7E) ? *data : '.';
                ++i;
                pHex += 3;
                pAsc += 2;
                ++data;
            } while ((intptr_t)i < (intptr_t)chunk);
        }
        if ((intptr_t)chunk < 0x10) {
            for (int32_t j = (int32_t)chunk; j < 0x10; ++j) {
                *pHex++ = ' ';
                *pAsc++ = ' ';
            }
        }
        *pAsc = '\0';
        KtDebugPrintf("%.8X %s\n", lineBuf);
        size -= chunk;
    }
    OutputDebugStringA(lineBuf);
    if (lockCb) {
        lockCb(true);
    }
}

// FUNCTION: KTGL 0x1402af340
uint32_t KtGetLogFlags() {
    return g_ktglLogFlags;
}

// FUNCTION: KTGL 0x1402af370
void KtLogOutput(int32_t level, bool suppress, const char* file, int32_t line, const char* func, const char* fmt, ...) {
    if (!(g_ktglLogFlags & (1 << level)) || suppress) {
        return;
    }
    void (*lockCb)(bool) = g_ktglLogLockCb;
    if (lockCb) {
        lockCb(false);
    }
    char buf[0x400];
    va_list ap;
    va_start(ap, fmt);
    vsprintf_s(buf, sizeof(buf), fmt, ap);
    va_end(ap);

    if (!g_ktglLogHandler) {
        KtDefaultLogHandler def;
        def.Output(level, 0, file, line, func, buf);
    } else {
        g_ktglLogHandler->Output(level, 0, file, line, func, buf);
    }
    if (lockCb) {
        lockCb(true);
    }
}

// FUNCTION: KTGL 0x1402af4d0
void KtDefaultLogHandler::Output(int32_t level, uint32_t flags, const char* file,
                                 int32_t line, const char* func, const char* msg) {
    (void)flags;
    if (KtHasLogFlag(g_ktglLogFlags, 0)) {
        KtDebugPrintf("%s(%d):", file, line);
    }
    if (KtHasLogFlag(g_ktglLogFlags, 1)) {
        KtDebugPrintf("(TID:0x%llx):", (uint64_t)0);
    }
    if (KtHasLogFlag(g_ktglLogFlags, 2)) {
        KtDebugPrintf("(%s)", func);
    }
    char names[13][64] = {
        "log",
        "info_r",
        "war1_r",
        "war2_r",
        "war3_r",
        "err1_r",
        "err2_r",
        "info_f",
        "war1_f",
        "war2_f",
        "war3_f",
        "err1_f",
        "err2_f"
    };
    KtDebugPrintf(" - %s - ", names[level - 7]);
    OutputDebugStringA(msg);
}

// FUNCTION: KTGL 0x1402afb10
void KtDebugPrintf(const char* fmt, ...) {
    char buf[0x400];
    va_list ap;
    va_start(ap, fmt);
    vsprintf_s(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    OutputDebugStringA(buf);
}

// Note: 0x1402afbe0 is UCRT inline COMDAT `sprintf_s` (referenced by KtHexDump)

// ============================================================================
// Section 2: KTGL Heap Allocator (`0x1402afc50 .. 0x1402b11c0`)
// ============================================================================

struct KtAllocFailureHandler {
    KtAllocFailureHandler();                                                    // 0x1402afc70
    virtual ~KtAllocFailureHandler();                                           // 0x1402afcc0, SDD 0x1402afd20
    virtual void OnAllocFailed(size_t size, const KtAllocHint& hint) = 0;       // +0x08
    virtual void OnAllocAlignedFailed(size_t size, size_t align, const KtAllocHint& hint) = 0; // +0x10
    virtual void OnReallocFailed(void* ptr, size_t size, const KtAllocHint& hint) = 0;         // +0x18
    virtual void OnReallocAlignedFailed(void* ptr, size_t size, size_t align, const KtAllocHint& hint) = 0; // +0x20
};

KtAllocFailureHandler::KtAllocFailureHandler() {
}

KtAllocFailureHandler::~KtAllocFailureHandler() {
}

struct KtHeapBlock {
    KtHeapBlock* prevPhys;              // +0x00
    int64_t size;                       // +0x08 (>0 free, <0 allocated)
    union {
        struct {
            KtHeapBlock* prevFree;      // +0x10
            KtHeapBlock* nextFree;      // +0x18
        };
        KtAllocHint hint;               // +0x10
    };
};
static_assert(sizeof(KtHeapBlock) == 0x20, "KtHeapBlock size");

class KtAllocator {
public:
    __declspec(noinline) KtAllocator();                                         // 0x1402afc90
    __forceinline explicit KtAllocator(int) {}                                  // inlined base init for same-TU KtHeapAllocator
    virtual ~KtAllocator();                                                     // 0x1402afcd0, SDD 0x1402afd60

    virtual size_t GetLargestFreeSize() = 0;                                    // +0x08
    virtual size_t GetUsedSizeByCategory(uint16_t cat) = 0;                     // +0x10
    virtual size_t GetUsedSize() = 0;                                           // +0x18
    virtual size_t GetTotalSize() = 0;                                          // +0x20
    virtual void* Alloc(size_t size, const KtAllocHint& hint = KtAllocHint()) = 0;              // +0x28
    virtual void* Calloc(size_t size, const KtAllocHint& hint = KtAllocHint());                 // +0x30 (0x1402b04c0)
    virtual void* AllocAligned(size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()) = 0; // +0x38
    virtual void* CallocAligned(size_t size, size_t align, const KtAllocHint& hint = KtAllocHint());    // +0x40 (0x1402b0200)
    virtual void* Realloc(void* ptr, size_t size, const KtAllocHint& hint = KtAllocHint()) = 0; // +0x48
    virtual void* ReallocAligned(void* ptr, size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()) = 0; // +0x50
    virtual void Free(void* ptr) = 0;                                           // +0x58
    virtual int32_t DumpOrCountBlocks() = 0;                                    // +0x60
    virtual size_t GetPeakUsedSize() = 0;                                       // +0x68
    virtual void ResetPeakUsedSize() = 0;                                       // +0x70
    virtual size_t GetBlockSize(void* ptr) = 0;                                 // +0x78
    virtual bool IsThreadSafe() = 0;                                            // +0x80
    virtual const KtAllocHint* GetBlockHint(void* ptr) = 0;                     // +0x88
    virtual KtHeapAllocator* GetRawAllocator();                                 // +0x90 (0x1402b0520)
    virtual bool IsHeapAllocator();                                             // +0x98 (0x1402b0e00)
    virtual bool ContainsPtr(const void* ptr);                                  // +0xA0 (0x1402b0e30)
};

class KtHeapAllocator : public KtAllocator {
public:
    int64_t m_align;                    // +0x08
    int64_t m_heapSize;                 // +0x10
    int64_t m_headerSize;               // +0x18
    void* m_rawBuffer;                  // +0x20
    uint8_t* m_heapStart;               // +0x28
    uint8_t* m_heapEnd;                 // +0x30
    KtHeapBlock** m_freeLists;          // +0x38
    int32_t m_bucketShift;              // +0x40
    int32_t m_numBuckets;               // +0x44
    int32_t m_maxBucket;                // +0x48
    uint32_t m_pad4C;                   // +0x4C
    size_t m_peakUsed;                  // +0x50
    size_t m_currentUsed;               // +0x58

    __declspec(noinline) KtHeapAllocator();                                     // 0x1402afc50
    virtual ~KtHeapAllocator();                                                 // 0x1402afcb0, SDD 0x1402afce0

    virtual size_t GetLargestFreeSize();                                        // 0x1402b0c00
    virtual size_t GetUsedSizeByCategory(uint16_t cat);                         // 0x1402b0c90
    virtual size_t GetUsedSize();                                               // 0x1402b0d20
    virtual size_t GetTotalSize();                                              // 0x1402b0c70
    virtual void* Alloc(size_t size, const KtAllocHint& hint = KtAllocHint());  // 0x1402b0250
    virtual void* AllocAligned(size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()); // 0x1402afda0
    virtual void* Realloc(void* ptr, size_t size, const KtAllocHint& hint = KtAllocHint());         // 0x1402b1000
    virtual void* ReallocAligned(void* ptr, size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()); // 0x1402b0e50
    virtual void Free(void* ptr);                                               // 0x1402b09e0
    virtual int32_t DumpOrCountBlocks();                                        // 0x1402b0620
    virtual size_t GetPeakUsedSize();                                           // 0x1402b0d40
    virtual void ResetPeakUsedSize();                                           // 0x1402b0610
    virtual size_t GetBlockSize(void* ptr);                                     // 0x1402b11b0
    virtual bool IsThreadSafe();                                                // 0x1402b0e40
    virtual const KtAllocHint* GetBlockHint(void* ptr);                         // 0x1402b0bf0
    virtual KtHeapAllocator* GetRawAllocator();                                 // 0x1402b0510
    virtual bool IsHeapAllocator();                                             // 0x1402b0df0
    virtual bool ContainsPtr(const void* ptr);                                  // 0x1402b0e10

    __declspec(noinline) void Reset();                                          // 0x1402b0530
    int32_t CheckHeap();                                                        // 0x1402b06f0
    __declspec(noinline) void Init(void* buf, size_t size, int32_t alignShift,
                                   int32_t bucketShift, int32_t numBuckets);    // 0x1402b0d50
    __declspec(noinline) void Terminate();                                      // 0x1402b11c0

    __forceinline int64_t CalcBucket(int64_t sz) const {
        int64_t idx = (sz >> m_bucketShift) + 1;
        if (idx >= m_numBuckets) {
            idx = m_numBuckets;
        } else if (idx <= 1) {
            idx = 1;
        }
        return idx - 1;
    }

    __forceinline void InsertFree(KtHeapBlock* blk) {
        int64_t b = CalcBucket(blk->size);
        KtHeapBlock* head = m_freeLists[b];
        if (head) {
            head->prevFree = blk;
        }
        blk->nextFree = head;
        blk->prevFree = NULL;
        m_freeLists[b] = blk;
    }
};
static_assert(sizeof(KtHeapAllocator) == 0x60, "KtHeapAllocator size");

// FUNCTION: KTGL 0x1402afc90
KtAllocator::KtAllocator() {
}

// FUNCTION: KTGL 0x1402afc50
KtHeapAllocator::KtHeapAllocator() : KtAllocator(0), m_rawBuffer(NULL) {
}

// Note: KtAllocator::~KtAllocator (0x1402afcd0) and KtHeapAllocator::~KtHeapAllocator (0x1402afcb0)
// are defined after KtSystemAllocator::~KtSystemAllocator so KtSystemAllocator's SDD inlines its own
// dtor without inlining base/member dtors from separate original .objs.

// FUNCTION: KTGL 0x1402afda0
void* KtHeapAllocator::AllocAligned(size_t size, size_t align, const KtAllocHint& hint) {
    if (!m_rawBuffer) {
        if (g_ktglAllocFailureHandler) {
            g_ktglAllocFailureHandler->OnAllocAlignedFailed(size, align, hint);
        }
        return NULL;
    }
    if ((size_t)m_align >= align) {
        void* p = Alloc(size, hint);
        if (!p && g_ktglAllocFailureHandler) {
            g_ktglAllocFailureHandler->OnAllocAlignedFailed(size, align, hint);
        }
        return p;
    }

    int64_t a = m_align;
    int64_t alignedSize = (((int64_t)size - 1) + a) & -a;
    if (alignedSize == 0) {
        alignedSize = a;
    }
    int64_t hdrSize = m_headerSize;
    int64_t totalNeed = hdrSize + alignedSize;

    while (!m_freeLists[m_maxBucket]) {
        if (--m_maxBucket < 0) {
            m_maxBucket = 0;
            if (g_ktglAllocFailureHandler) {
                g_ktglAllocFailureHandler->OnAllocAlignedFailed(size, align, hint);
            }
            return NULL;
        }
    }

    KtHeapBlock* blk = m_freeLists[m_maxBucket];
    int64_t pad = 0;
    uint8_t* alignedPtr = NULL;
    if (blk) {
        KtHeapBlock* next;
        do {
            int64_t blkSize = blk->size;
            if (alignedSize <= blkSize) {
                uint8_t* dataStart = (uint8_t*)blk + hdrSize;
                alignedPtr = (uint8_t*)(((uintptr_t)dataStart + align - 1) & -(intptr_t)align);
                pad = alignedPtr - dataStart;
                if (pad > 0 && pad < hdrSize) {
                    alignedPtr = (uint8_t*)(((uintptr_t)(dataStart + hdrSize) + align - 1) & -(intptr_t)align);
                    pad = alignedPtr - dataStart;
                }
                if (totalNeed <= blkSize - pad) {
                    break;
                }
            }
            next = blk->nextFree;
            blk = next;
        } while (next);
    }

    if (!blk) {
        if (g_ktglAllocFailureHandler) {
            g_ktglAllocFailureHandler->OnAllocAlignedFailed(size, align, hint);
        }
        return NULL;
    }

    if (pad > 0) {
        KtHeapBlock* newBlk = (KtHeapBlock*)(alignedPtr - hdrSize);
        newBlk->prevPhys = blk;
        newBlk->size = blk->size - pad;
        newBlk->prevFree = NULL;
        newBlk->nextFree = NULL;

        blk->size = pad - m_headerSize;
        KtHeapBlock* nextFree = blk->nextFree;
        if (blk->prevFree) {
            blk->prevFree->nextFree = nextFree;
        } else {
            m_freeLists[m_maxBucket] = nextFree;
        }
        if (blk->nextFree) {
            blk->nextFree->prevFree = blk->prevFree;
        }
        InsertFree(blk);

        uint8_t* afterNew = (uint8_t*)newBlk + newBlk->size;
        afterNew += m_headerSize;
        if (afterNew < m_heapEnd) {
            ((KtHeapBlock*)afterNew)->prevPhys = newBlk;
        }

        blk = newBlk;
        KtHeapBlock* head = m_freeLists[m_maxBucket];
        newBlk->nextFree = head;
        if (head) {
            head->prevFree = newBlk;
        }
    }

    if (totalNeed < blk->size) {
        KtHeapBlock* rem = (KtHeapBlock*)((uint8_t*)blk + totalNeed);
        rem->prevPhys = blk;
        rem->size = blk->size - totalNeed;
        blk->size = -alignedSize;

        uint8_t* afterRem = (uint8_t*)rem + rem->size;
        afterRem += m_headerSize;
        if (afterRem < m_heapEnd) {
            ((KtHeapBlock*)afterRem)->prevPhys = rem;
        }

        KtHeapBlock* nextFree = blk->nextFree;
        if (blk->prevFree) {
            blk->prevFree->nextFree = nextFree;
        } else {
            m_freeLists[m_maxBucket] = nextFree;
        }
        if (blk->nextFree) {
            blk->nextFree->prevFree = blk->prevFree;
        }
        InsertFree(rem);
    } else {
        KtHeapBlock* nextFree = blk->nextFree;
        if (blk->prevFree) {
            blk->prevFree->nextFree = nextFree;
        } else {
            m_freeLists[m_maxBucket] = nextFree;
        }
        if (blk->nextFree) {
            blk->nextFree->prevFree = blk->prevFree;
        }
        blk->size = -blk->size;
    }

    m_currentUsed -= blk->size;
    if (m_peakUsed < m_currentUsed) {
        m_peakUsed = m_currentUsed;
    }
    blk->hint = hint;
    return (uint8_t*)blk + m_headerSize;
}

// FUNCTION: KTGL 0x1402b0200
void* KtAllocator::CallocAligned(size_t size, size_t align, const KtAllocHint& hint) {
    void* p = AllocAligned(size, align, hint);
    if (p) {
        memset(p, 0, size);
    }
    return p;
}

// FUNCTION: KTGL 0x1402b0250
void* KtHeapAllocator::Alloc(size_t size, const KtAllocHint& hint) {
    if (!m_rawBuffer) {
        if (g_ktglAllocFailureHandler) {
            g_ktglAllocFailureHandler->OnAllocFailed(size, hint);
        }
        return NULL;
    }

    int64_t a = m_align;
    int64_t alignedSize = (((int64_t)size - 1) + a) & -a;
    if (alignedSize == 0) {
        alignedSize = a;
    }
    int64_t totalNeed = m_headerSize + alignedSize;

    while (!m_freeLists[m_maxBucket]) {
        if (--m_maxBucket < 0) {
            m_maxBucket = 0;
            if (g_ktglAllocFailureHandler) {
                g_ktglAllocFailureHandler->OnAllocFailed(size, hint);
            }
            return NULL;
        }
    }

    KtHeapBlock* blk = m_freeLists[m_maxBucket];
    while (blk) {
        if (alignedSize <= blk->size) {
            break;
        }
        blk = blk->nextFree;
    }

    if (!blk) {
        if (g_ktglAllocFailureHandler) {
            g_ktglAllocFailureHandler->OnAllocFailed(size, hint);
        }
        return NULL;
    }

    if (totalNeed < blk->size) {
        KtHeapBlock* rem = (KtHeapBlock*)((uint8_t*)blk + totalNeed);
        rem->prevPhys = blk;
        rem->size = blk->size - totalNeed;
        blk->size = -alignedSize;

        uint8_t* afterRem = (uint8_t*)rem + m_headerSize + rem->size;
        if (afterRem < m_heapEnd) {
            ((KtHeapBlock*)afterRem)->prevPhys = rem;
        }

        KtHeapBlock* nextFree = blk->nextFree;
        if (blk->prevFree) {
            blk->prevFree->nextFree = nextFree;
        } else {
            m_freeLists[m_maxBucket] = nextFree;
        }
        if (blk->nextFree) {
            blk->nextFree->prevFree = blk->prevFree;
        }
        InsertFree(rem);
    } else {
        KtHeapBlock* nextFree = blk->nextFree;
        if (blk->prevFree) {
            blk->prevFree->nextFree = nextFree;
        } else {
            m_freeLists[m_maxBucket] = nextFree;
        }
        if (blk->nextFree) {
            blk->nextFree->prevFree = blk->prevFree;
        }
        blk->size = -blk->size;
    }

    m_currentUsed -= blk->size;
    if (m_peakUsed < m_currentUsed) {
        m_peakUsed = m_currentUsed;
    }
    blk->hint = hint;
    return (uint8_t*)blk + m_headerSize;
}

// FUNCTION: KTGL 0x1402b04c0
void* KtAllocator::Calloc(size_t size, const KtAllocHint& hint) {
    void* p = Alloc(size, hint);
    if (p) {
        memset(p, 0, size);
    }
    return p;
}

// FUNCTION: KTGL 0x1402b0510
KtHeapAllocator* KtHeapAllocator::GetRawAllocator() {
    return this;
}

// FUNCTION: KTGL 0x1402b0520
KtHeapAllocator* KtAllocator::GetRawAllocator() {
    return NULL;
}

// FUNCTION: KTGL 0x1402b0530
void KtHeapAllocator::Reset() {
    if (!m_rawBuffer) {
        return;
    }
    m_currentUsed = 0;
    m_peakUsed = 0;
    ((KtHeapBlock*)m_heapStart)->prevPhys = NULL;
    ((KtHeapBlock*)m_heapStart)->size = m_heapSize - m_headerSize;
    ((KtHeapBlock*)m_heapStart)->nextFree = NULL;
    ((KtHeapBlock*)m_heapStart)->prevFree = NULL;
    if (m_numBuckets == 1) {
        m_freeLists[0] = (KtHeapBlock*)m_heapStart;
        m_maxBucket = 0;
    } else {
        memset(m_freeLists, 0, (size_t)m_numBuckets * sizeof(KtHeapBlock*));
        KtHeapBlock* first = (KtHeapBlock*)m_heapStart;
        m_maxBucket = (int32_t)(first->size >> m_bucketShift) + 1;
        m_maxBucket = (m_maxBucket >= m_numBuckets ? m_numBuckets : (m_maxBucket <= 1 ? 1 : m_maxBucket)) - 1;
        m_freeLists[m_maxBucket] = first;
    }
}

// FUNCTION: KTGL 0x1402b0610
void KtHeapAllocator::ResetPeakUsedSize() {
    m_peakUsed = m_currentUsed;
}

// FUNCTION: KTGL 0x1402b0620
int32_t KtHeapAllocator::DumpOrCountBlocks() {
    if (!m_rawBuffer) {
        return -1;
    }
    int32_t count = 0;
    for (uint8_t* p = m_heapStart; p < m_heapEnd; ) {
        KtHeapBlock* blk = (KtHeapBlock*)p;
        int64_t sz = blk->size;
        if (sz < 0) {
            ++count;
        }
        if (sz < 0) {
            sz = -sz;
        }
        p += m_headerSize + sz;
    }
    for (int32_t i = 0; i < m_numBuckets; ++i) {
        KtHeapBlock* cur = m_freeLists[i];
        while (cur) {
            cur = cur->nextFree;
        }
    }
    for (uint8_t* p = m_heapStart; p < m_heapEnd; ) {
        KtHeapBlock* blk = (KtHeapBlock*)p;
        if (blk->size < 0) {
            p += m_headerSize - blk->size;
        } else {
            p += blk->size + m_headerSize;
        }
    }
    return count;
}

// FUNCTION: KTGL 0x1402b06f0
int32_t KtHeapAllocator::CheckHeap() {
    if (!m_rawBuffer) {
        return DumpOrCountBlocks();
    }
    uint8_t* heapStart = m_heapStart;
    uint8_t* p = heapStart;
    size_t usedSum = 0;
    int32_t allocCount = 0;
    int64_t totalFree = 0;
    int64_t totalSpan = 0;
    if (((KtHeapBlock*)p)->prevPhys != NULL) {
        return DumpOrCountBlocks();
    }
    uint8_t* heapEnd = m_heapEnd;
    while (p < heapEnd) {
        KtHeapBlock* blk = (KtHeapBlock*)p;
        int64_t sz = blk->size;
        if (sz < 0) {
            ++allocCount;
        }
        int64_t absSz = blk->size;
        if (sz < 0) {
            absSz = -sz;
        }
        uint8_t* next = p + m_headerSize + absSz;
        if (next < heapEnd) {
            if (sz < 0 && ((KtHeapBlock*)next)->prevPhys != blk) {
                return DumpOrCountBlocks();
            }
        }
        totalSpan += m_headerSize + ((sz < 0) ? -sz : blk->size);
        if (sz > 0) {
            totalFree += sz;
        }
        p = next;
    }
    if (totalSpan != m_heapSize) {
        return DumpOrCountBlocks();
    }

    int32_t freeCount = 0;
    int64_t listFreeSum = 0;
    int32_t minSz = -1;
    int32_t maxSz = 0;
    for (int32_t i = 0; i < m_numBuckets; ++i) {
        if (i < m_numBuckets - 1) {
            maxSz = (i + 1) << m_bucketShift;
        }
        KtHeapBlock* cur = m_freeLists[i];
        if (cur) {
            if (cur->prevFree != NULL) {
                return DumpOrCountBlocks();
            }
            while (cur) {
                int64_t sz = cur->size;
                listFreeSum += sz;
                if (sz < (int64_t)minSz) {
                    return DumpOrCountBlocks();
                }
                if (i < m_numBuckets - 1 && sz >= (int64_t)maxSz) {
                    return DumpOrCountBlocks();
                }
                cur = cur->nextFree;
                ++freeCount;
            }
        }
        minSz = maxSz;
    }
    if (totalFree != listFreeSum) {
        return DumpOrCountBlocks();
    }

    for (uint8_t* q = heapStart; q < heapEnd; ) {
        KtHeapBlock* blk = (KtHeapBlock*)q;
        int64_t sz = blk->size;
        if (sz >= 0) {
            q += sz + m_headerSize;
        } else {
            usedSum -= sz;
            q += m_headerSize - sz;
        }
    }
    if (usedSum != m_currentUsed || m_currentUsed > m_peakUsed) {
        return DumpOrCountBlocks();
    }
    return allocCount;
}

// FUNCTION: KTGL 0x1402b09a0
uint32_t KtSetAllocCheckFlags(bool a, bool b, bool c, bool queryOnly) {
    if (!queryOnly) {
        g_ktglAllocCheckFlags = (a ? 4u : 0u) | (b ? 2u : 0u) | (c ? 1u : 0u);
    }
    return g_ktglAllocCheckFlags;
}

// FUNCTION: KTGL 0x1402b09e0
void KtHeapAllocator::Free(void* ptr) {
    if (!ptr || !m_rawBuffer) {
        return;
    }
    KtHeapBlock* blk = (KtHeapBlock*)((uint8_t*)ptr - m_headerSize);
    int64_t sz = blk->size;
    m_currentUsed += sz;
    uint8_t* nextAddr = (uint8_t*)ptr - sz;

    if (blk->prevPhys && blk->prevPhys->size >= 0) {
        int64_t prevOldSize = blk->prevPhys->size;
        blk->prevPhys->size += m_headerSize - blk->size;
        if (nextAddr < m_heapEnd) {
            ((KtHeapBlock*)nextAddr)->prevPhys = blk->prevPhys;
        }
        blk = blk->prevPhys;
        if (blk->prevFree) {
            blk->prevFree->nextFree = blk->nextFree;
        } else {
            int64_t b = CalcBucket(prevOldSize);
            m_freeLists[b] = blk->nextFree;
        }
        if (blk->nextFree) {
            blk->nextFree->prevFree = blk->prevFree;
        }
    } else {
        blk->size = -blk->size;
    }

    if (nextAddr < m_heapEnd) {
        KtHeapBlock* next = (KtHeapBlock*)nextAddr;
        if (next->size >= 0) {
            blk->size += next->size + m_headerSize;
            uint8_t* afterNext = (uint8_t*)((intptr_t)m_headerSize + (intptr_t)next) + next->size;
            if (afterNext < m_heapEnd) {
                ((KtHeapBlock*)afterNext)->prevPhys = blk;
            }
            if (next->prevFree) {
                next->prevFree->nextFree = next->nextFree;
            } else {
                int64_t b = CalcBucket(next->size);
                m_freeLists[b] = next->nextFree;
            }
            if (next->nextFree) {
                next->nextFree->prevFree = next->prevFree;
            }
        }
    }

    int64_t b = CalcBucket(blk->size);
    KtHeapBlock* head = m_freeLists[b];
    if (head) {
        head->prevFree = blk;
    }
    blk->nextFree = head;
    blk->prevFree = NULL;
    m_freeLists[b] = blk;
    if (b > m_maxBucket) {
        m_maxBucket = (int32_t)b;
    }
}

// FUNCTION: KTGL 0x1402b0bf0
const KtAllocHint* KtHeapAllocator::GetBlockHint(void* ptr) {
    KtHeapBlock* blk = (KtHeapBlock*)((uint8_t*)ptr - m_headerSize);
    return &blk->hint;
}

// FUNCTION: KTGL 0x1402b0c00
size_t KtHeapAllocator::GetLargestFreeSize() {
    if (!m_rawBuffer) {
        return 0;
    }
    int64_t b = m_maxBucket;
    while (!m_freeLists[b]) {
        if (--b < 0) {
            return 0;
        }
    }
    KtHeapBlock* cur = m_freeLists[b];
    int64_t best = 0;
    while (cur) {
        if (cur->size > best) {
            best = cur->size;
        }
        cur = cur->nextFree;
    }
    return (size_t)best;
}

// FUNCTION: KTGL 0x1402b0c70
size_t KtHeapAllocator::GetTotalSize() {
    if (m_rawBuffer) {
        return (size_t)m_heapSize;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402b0c90
size_t KtHeapAllocator::GetUsedSizeByCategory(uint16_t cat) {
    if (!m_rawBuffer) {
        return 0;
    }
    size_t sum = 0;
    for (uint8_t* p = m_heapStart; p < m_heapEnd; ) {
        KtHeapBlock* blk = (KtHeapBlock*)p;
        int64_t sz = blk->size;
        if (sz < 0) {
            sz = -sz;
        }
        uint8_t* next = p + m_headerSize + sz;
        if (blk->size < 0 && *(const uint16_t*)&blk->hint == cat) {
            sum -= blk->size;
        }
        p = next;
    }
    return sum;
}

// FUNCTION: KTGL 0x1402b0d20
size_t KtHeapAllocator::GetUsedSize() {
    if (!m_rawBuffer) {
        return 0;
    }
    return m_currentUsed;
}
// Note: 0x1402b0d2a is the second block of 0x1402b0d20 (IDA FLIRT false split)

// FUNCTION: KTGL 0x1402b0d40
size_t KtHeapAllocator::GetPeakUsedSize() {
    return m_peakUsed;
}

// FUNCTION: KTGL 0x1402b0d50
void KtHeapAllocator::Init(void* buf, size_t size, int32_t alignShift,
                           int32_t bucketShift, int32_t numBuckets) {
    m_currentUsed = 0;
    m_peakUsed = 0;
    int64_t align = 1LL << alignShift;
    m_rawBuffer = buf;
    m_freeLists = (KtHeapBlock**)buf;
    m_align = align;
    m_headerSize = (align + 0x1F) & -align;
    int32_t bs = alignShift;
    if (bucketShift >= alignShift) {
        bs = bucketShift;
    }
    m_bucketShift = bs;
    m_numBuckets = numBuckets;
    uintptr_t start = ((uintptr_t)buf + (size_t)numBuckets * sizeof(KtHeapBlock*) + align - 1) & -align;
    m_heapStart = (uint8_t*)start;
    int64_t avail = ((intptr_t)buf - (intptr_t)start + (int64_t)size) & -align;
    m_heapSize = avail;
    m_heapEnd = (uint8_t*)(start + avail);
    Reset();
}

// FUNCTION: KTGL 0x1402b0df0
bool KtHeapAllocator::IsHeapAllocator() {
    return true;
}

// FUNCTION: KTGL 0x1402b0e00
bool KtAllocator::IsHeapAllocator() {
    return false;
}

// FUNCTION: KTGL 0x1402b0e10
bool KtHeapAllocator::ContainsPtr(const void* ptr) {
    if (ptr) {
        return (m_heapStart <= (const uint8_t*)ptr && (const uint8_t*)ptr < m_heapEnd) ? true : false;
    }
    return false;
}

// FUNCTION: KTGL 0x1402b0e30
bool KtAllocator::ContainsPtr(const void* ptr) {
    (void)ptr;
    return false;
}

// FUNCTION: KTGL 0x1402b0e40
bool KtHeapAllocator::IsThreadSafe() {
    return false;
}

// FUNCTION: KTGL 0x1402b0e50
void* KtHeapAllocator::ReallocAligned(void* ptr, size_t size, size_t align, const KtAllocHint& hint) {
    if (!m_rawBuffer) {
        if (g_ktglAllocFailureHandler) {
            g_ktglAllocFailureHandler->OnReallocAlignedFailed(ptr, size, align, hint);
        }
        return NULL;
    }
    if (!ptr) {
        void* p = AllocAligned(size, align, hint);
        if (!p && g_ktglAllocFailureHandler) {
            g_ktglAllocFailureHandler->OnReallocAlignedFailed(NULL, size, align, hint);
        }
        return p;
    }
    KtHeapBlock* blk = (KtHeapBlock*)((uint8_t*)ptr - m_headerSize);
    if (((uintptr_t)ptr & (align - 1)) == 0 && -blk->size >= (int64_t)size) {
        blk->hint = hint;
        return ptr;
    }
    void* newPtr = AllocAligned(size, align, hint);
    if (newPtr) {
        memmove(newPtr, ptr, (size_t)(-blk->size));
        Free(ptr);
    } else if (g_ktglAllocFailureHandler) {
        g_ktglAllocFailureHandler->OnReallocAlignedFailed(ptr, size, align, hint);
    }
    return newPtr;
}

// FUNCTION: KTGL 0x1402b1000
void* KtHeapAllocator::Realloc(void* ptr, size_t size, const KtAllocHint& hint) {
    if (!m_rawBuffer) {
        if (g_ktglAllocFailureHandler) {
            g_ktglAllocFailureHandler->OnReallocFailed(ptr, size, hint);
        }
        return NULL;
    }
    if (!ptr) {
        void* p = Alloc(size, hint);
        if (!p && g_ktglAllocFailureHandler) {
            g_ktglAllocFailureHandler->OnReallocFailed(NULL, size, hint);
        }
        return p;
    }
    KtHeapBlock* blk = (KtHeapBlock*)((uint8_t*)ptr - m_headerSize);
    if (-blk->size >= (int64_t)size) {
        blk->hint = hint;
        return ptr;
    }
    void* newPtr = Alloc(size, hint);
    if (newPtr) {
        memmove(newPtr, ptr, (size_t)(-blk->size));
        Free(ptr);
    } else if (g_ktglAllocFailureHandler) {
        g_ktglAllocFailureHandler->OnReallocFailed(ptr, size, hint);
    }
    return newPtr;
}

// FUNCTION: KTGL 0x1402b11b0
size_t KtHeapAllocator::GetBlockSize(void* ptr) {
    KtHeapBlock* blk = (KtHeapBlock*)((uint8_t*)ptr - m_headerSize);
    return (size_t)(-blk->size);
}

// FUNCTION: KTGL 0x1402b11c0
void KtHeapAllocator::Terminate() {
    m_rawBuffer = NULL;
}

// ============================================================================
// Section 3: RefObject, Sync Objects, Context & Locked Allocators
// (`0x1402b11f0 .. 0x1402b3720`)
// ============================================================================

class KtRefObject {
public:
    uint32_t m_refCount;                // +0x08

    KtRefObject() : m_refCount(0) {}
    virtual ~KtRefObject();             // 0x1404f8d40, SDD 0x1402b13a0
    virtual bool IsThreadSafe();        // 0x1404f8d50
    virtual uint32_t Release();         // 0x1404f8d60
    virtual void Destroy() = 0;         // +0x18

    static void operator delete(void*) {}
};
static_assert(sizeof(KtRefObject) == 0x10, "KtRefObject size");

class CKtglRefObject { public: int Release(); };  // the game's out-of-line copy (0x1400420e0, Base/DInputManager.cpp)

class KtSyncRefObject : public KtRefObject {
public:
    __declspec(noinline) virtual ~KtSyncRefObject(); // 0x1402b2200, SDD 0x1402b13f0
    virtual bool IsThreadSafe();        // 0x1402b1fb0
    virtual uint32_t Release();         // 0x1402b1ff0

    uint32_t AddRefSync();              // 0x1402b1460
    __forceinline uint32_t ReleaseSyncCall() {  // the game's copy (0x1400420e0, Base/DInputManager.cpp)
        return static_cast<uint32_t>(reinterpret_cast<CKtglRefObject*>(this)->Release());
    }

    __forceinline void AddRefSyncInline();
    __forceinline uint32_t ReleaseSyncInline();
};
static_assert(sizeof(KtSyncRefObject) == 0x10, "KtSyncRefObject size");

class KtCriticalSectionObj : public KtSyncRefObject {
public:
    CRITICAL_SECTION m_cs;              // +0x10 (size 0x28)

    KtCriticalSectionObj() {}
    __declspec(noinline) virtual ~KtCriticalSectionObj(); // 0x1402b3700, SDD 0x1402b12a0
    virtual void Destroy();                               // 0x1402b3720

    __forceinline void Lock() { EnterCriticalSection(&m_cs); }
    __forceinline void Unlock() { LeaveCriticalSection(&m_cs); }
};
static_assert(sizeof(KtCriticalSectionObj) == 0x38, "KtCriticalSectionObj size");

class KtThreadObj : public KtSyncRefObject {
public:
    uint32_t m_threadId;                // +0x10
    uint32_t m_pad14;                   // +0x14
    HANDLE m_threadHandle;              // +0x18
    HANDLE m_startEvent;                // +0x20
    uint32_t m_hasName;                 // +0x28
    uint32_t m_pad2C;                   // +0x2C

    KtThreadObj() {}
    KtThreadObj(uint32_t tid, HANDLE h, HANDLE ev, uint32_t hasName)
        : m_threadId(tid), m_threadHandle(h), m_startEvent(ev), m_hasName(hasName) {
        m_refCount = 1;
    }
    __declspec(noinline) virtual ~KtThreadObj(); // 0x1402b3530, SDD 0x1402b12f0
    virtual void Destroy();                      // 0x1402b3550

    uint32_t Join();                             // 0x1402b3570
};
static_assert(sizeof(KtThreadObj) == 0x30, "KtThreadObj size");

struct KtThreadObjFull : public KtThreadObj {
    void* m_userArg;                             // +0x30
    uint32_t (*m_entry)(KtThreadObj*, void*);    // +0x38
    // char m_name[] follows at +0x40
};
static_assert(sizeof(KtThreadObjFull) == 0x40, "KtThreadObjFull size");

struct KtShutdownNode {
    KtShutdownNode* m_next;                      // +0x08

    KtShutdownNode();
    virtual ~KtShutdownNode();                   // SDD 0x1402b22e0
    virtual void OnShutdown() = 0;               // +0x08

    __declspec(noinline) void ShutdownAll();     // 0x1402b29b0
};
static_assert(sizeof(KtShutdownNode) == 0x10, "KtShutdownNode size");

KtShutdownNode::KtShutdownNode() : m_next(NULL) {}
KtShutdownNode::~KtShutdownNode() {}

class KtSystemAllocator : public KtAllocator {
public:
    KtHeapAllocator m_heap;                      // +0x08 (size 0x60 -> +0x68)

    __declspec(noinline) KtSystemAllocator();    // 0x1402b20e0
    virtual ~KtSystemAllocator();                // 0x1402b21c0, SDD 0x1402b2280

    virtual size_t GetLargestFreeSize();         // 0x1402b2c00
    virtual size_t GetUsedSizeByCategory(uint16_t cat); // 0x1402b2de0
    virtual size_t GetUsedSize();                // 0x1402b2e50
    virtual size_t GetTotalSize();               // 0x1402b2cc0
    virtual void* Alloc(size_t size, const KtAllocHint& hint = KtAllocHint()); // 0x1402b2600
    virtual void* Calloc(size_t size, const KtAllocHint& hint = KtAllocHint()); // 0x1402b2700
    virtual void* AllocAligned(size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()); // 0x1402b23b0
    virtual void* CallocAligned(size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()); // 0x1402b24e0
    virtual void* Realloc(void* ptr, size_t size, const KtAllocHint& hint = KtAllocHint()); // 0x1402b3320
    virtual void* ReallocAligned(void* ptr, size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()); // 0x1402b31e0
    virtual void Free(void* ptr);                // 0x1402b2a50
    virtual int32_t DumpOrCountBlocks();         // 0x1402b2950
    virtual size_t GetPeakUsedSize();            // 0x1402b2f10
    virtual void ResetPeakUsedSize();            // 0x1402b2890
    virtual size_t GetBlockSize(void* ptr);      // 0x1402b3420
    virtual bool IsThreadSafe();                 // 0x1402b3130
    virtual const KtAllocHint* GetBlockHint(void* ptr); // 0x1402b2b30
    virtual KtHeapAllocator* GetRawAllocator();  // 0x1402b2790
    virtual bool IsHeapAllocator();              // 0x1402b30c0
    virtual bool ContainsPtr(const void* ptr);   // 0x1402b3100

    void Reset();                                // 0x1402b27f0
    __declspec(noinline) void Init(void* buf, size_t size, int32_t alignShift,
                                   int32_t bucketShift, int32_t numBuckets); // 0x1402b3000
    __declspec(noinline) void Terminate();       // 0x1402b34e0
};
static_assert(sizeof(KtSystemAllocator) == 0x68, "KtSystemAllocator size");

class KtThreadSafeAllocator : public KtAllocator {
public:
    KtHeapAllocator m_heap;                      // +0x08 (size 0x60 -> +0x68)
    KtCriticalSectionObj* m_lock;                // +0x68

    KtThreadSafeAllocator(KtCriticalSectionObj* lock); // 0x1402b2060
    __declspec(noinline) virtual ~KtThreadSafeAllocator(); // 0x1402b2120, SDD 0x1402b2230

    virtual size_t GetLargestFreeSize();         // 0x1402b2ba0
    virtual size_t GetUsedSizeByCategory(uint16_t cat); // 0x1402b2d20
    virtual size_t GetUsedSize();                // 0x1402b2d80
    virtual size_t GetTotalSize();               // 0x1402b2c60
    virtual void* Alloc(size_t size, const KtAllocHint& hint = KtAllocHint()); // 0x1402b2580
    virtual void* Calloc(size_t size, const KtAllocHint& hint = KtAllocHint()); // 0x1402b2680
    virtual void* AllocAligned(size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()); // 0x1402b2320
    virtual void* CallocAligned(size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()); // 0x1402b2450
    virtual void* Realloc(void* ptr, size_t size, const KtAllocHint& hint = KtAllocHint()); // 0x1402b3290
    virtual void* ReallocAligned(void* ptr, size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()); // 0x1402b3140
    virtual void Free(void* ptr);                // 0x1402b29f0
    virtual int32_t DumpOrCountBlocks();         // 0x1402b28f0
    virtual size_t GetPeakUsedSize();            // 0x1402b2eb0
    virtual void ResetPeakUsedSize();            // 0x1402b2840
    virtual size_t GetBlockSize(void* ptr);      // 0x1402b33c0
    virtual bool IsThreadSafe();                 // 0x1402b3120
    virtual const KtAllocHint* GetBlockHint(void* ptr); // 0x1402b2ac0
    virtual KtHeapAllocator* GetRawAllocator();  // 0x1402b2780
    virtual bool IsHeapAllocator();              // 0x1402b30a0
    virtual bool ContainsPtr(const void* ptr);   // 0x1402b30e0

    void Reset();                                // 0x1402b27a0
    void Init(void* buf, size_t size, int32_t alignShift,
              int32_t bucketShift, int32_t numBuckets); // 0x1402b2f70
    void Terminate();                            // 0x1402b3490
};
static_assert(sizeof(KtThreadSafeAllocator) == 0x70, "KtThreadSafeAllocator size");

struct KtglInitParam {
    uint32_t field_00;                  // +0x00 (default 0x20007)
    uint32_t field_04;                  // +0x04 (default 5)
    uint32_t field_08;                  // +0x08 (default 0)
    uint32_t field_0C;                  // +0x0C (default 1)
    uint32_t field_10;                  // +0x10 (default 0)
    uint32_t field_14;                  // +0x14 (default 0)
    KtglContext* existingContext;       // +0x18 (default NULL)

    KtglInitParam()
        : field_00(0x20007), field_04(5), field_08(0), field_0C(1),
          field_10(0), field_14(0), existingContext(NULL) {}
};
static_assert(sizeof(KtglInitParam) == 0x20, "KtglInitParam size");

struct KtglContext : public KtSyncRefObject {
public:
    bool m_hasCpuid;                    // +0x10
    bool m_hasTsc;                      // +0x11
    bool m_useQpc;                      // +0x12
    uint8_t m_pad13[5];                 // +0x13
    int64_t m_qpcFreq;                  // +0x18
    KtAllocator* m_defaultAllocator;    // +0x20
    KtSystemAllocator m_sysAllocator;   // +0x28 (size 0x68 -> +0x90)
    CRITICAL_SECTION m_refCountLock;    // +0x90 (size 0x28 -> +0xB8)
    CRITICAL_SECTION m_allocLock;       // +0xB8 (size 0x28 -> +0xE0)
    CRITICAL_SECTION m_logLock;         // +0xE0 (size 0x28 -> +0x108)
    KtFsManager* m_fsManager;           // +0x108
    KtShutdownNode* m_shutdownList;     // +0x110

    __declspec(noinline) KtglContext(); // 0x1402b11f0
    virtual ~KtglContext();             // 0x1402b1260, SDD 0x1402b1340
    virtual void Destroy();             // 0x1402b1e90

    KtCriticalSectionObj* CreateCriticalSection(); // 0x1402b14c0
    KtThreadObj* CreateThread(uint32_t (*entry)(KtThreadObj*, void*), void* arg,
                              size_t stackSize, int32_t priority, uint64_t reserved, const char* name); // 0x1402b1540
    static KtglContext* InitWithAllocator(KtAllocator* alloc, const KtglInitParam* param); // 0x1402b1740
    static KtglContext* InitWithBuffer(void* buf, size_t bufSize, const KtglInitParam* param); // 0x1402b18f0
    __declspec(noinline) void DestroyCriticalSection(KtCriticalSectionObj* cs); // 0x1402b1a80
    __declspec(noinline) void DestroyThread(KtThreadObj* thr);                  // 0x1402b1ae0
    static void FreeSelf();                                // 0x1402b1b40
    static int64_t GetTime();                              // 0x1402b1bb0
    __declspec(noinline) static KtglContext* InitCommon(void* buf, size_t bufSize, KtglInitParam param); // 0x1402b1bf0
    static void LogLockCallback(bool unlock);              // 0x1402b1fc0
};
static_assert(sizeof(KtglContext) == 0x118, "KtglContext size");
static_assert(offsetof(KtglContext, m_sysAllocator) == 0x28, "m_sysAllocator");
static_assert(offsetof(KtglContext, m_refCountLock) == 0x90, "m_refCountLock");
static_assert(offsetof(KtglContext, m_allocLock) == 0xB8, "m_allocLock");
static_assert(offsetof(KtglContext, m_logLock) == 0xE0, "m_logLock");
static_assert(offsetof(KtglContext, m_fsManager) == 0x108, "m_fsManager");
static_assert(offsetof(KtglContext, m_shutdownList) == 0x110, "m_shutdownList");

__forceinline void KtSyncRefObject::AddRefSyncInline() {
    EnterCriticalSection(&g_ktgl->m_refCountLock);
    ++m_refCount;
    LeaveCriticalSection(&g_ktgl->m_refCountLock);
}

__forceinline uint32_t KtSyncRefObject::ReleaseSyncInline() {
    EnterCriticalSection(&g_ktgl->m_refCountLock);
    uint32_t c = --m_refCount;
    LeaveCriticalSection(&g_ktgl->m_refCountLock);
    if (c == 0) {
        Destroy();
    }
    return c;
}

static unsigned __stdcall KtThreadProc(void* arg); // 0x1402b35c0

// FUNCTION: KTGL 0x1402b11f0
KtglContext::KtglContext()
    : m_hasCpuid(false), m_hasTsc(false), m_useQpc(false),
      m_qpcFreq(0), m_defaultAllocator(NULL), m_fsManager(NULL), m_shutdownList(NULL) {
}

#pragma inline_depth(0)
// FUNCTION: KTGL 0x1402b1260
KtglContext::~KtglContext() {
}
#pragma inline_depth()

// Note: 0x1402b12a0, 0x1402b12f0, 0x1402b1340, 0x1402b13a0, 0x1402b13f0 are compiler-generated SDDs

// FUNCTION: KTGL 0x1402b1460
uint32_t KtSyncRefObject::AddRefSync() {
    EnterCriticalSection(&g_ktgl->m_refCountLock);
    uint32_t c = ++m_refCount;
    LeaveCriticalSection(&g_ktgl->m_refCountLock);
    return c;
}

// FUNCTION: KTGL 0x1402b14c0
KtCriticalSectionObj* KtglContext::CreateCriticalSection() {
    KtCriticalSectionObj* obj = (KtCriticalSectionObj*)m_defaultAllocator->Calloc(sizeof(KtCriticalSectionObj), KtAllocHint(2, NULL));
    if (!obj) {
        return NULL;
    }
    new (obj) KtCriticalSectionObj();
    InitializeCriticalSection(&obj->m_cs);
    ++obj->m_refCount;
    return obj;
}

static inline int KtToWin32Priority(int32_t priority) {
    int prioTable[7] = {
        THREAD_PRIORITY_IDLE,
        THREAD_PRIORITY_LOWEST,
        THREAD_PRIORITY_BELOW_NORMAL,
        THREAD_PRIORITY_NORMAL,
        THREAD_PRIORITY_ABOVE_NORMAL,
        THREAD_PRIORITY_HIGHEST,
        THREAD_PRIORITY_TIME_CRITICAL
    };
    return prioTable[priority];
}

// FUNCTION: KTGL 0x1402b1540
KtThreadObj* KtglContext::CreateThread(uint32_t (*entry)(KtThreadObj*, void*), void* arg,
                                       size_t stackSize, int32_t priority, uint64_t reserved, const char* name) {
    (void)reserved;
    size_t nameLen = 0;
    if (name) {
        nameLen = strlen(name) + 1;
    }
    KtThreadObjFull* thr = (KtThreadObjFull*)m_defaultAllocator->Calloc(sizeof(KtThreadObjFull) + nameLen, KtAllocHint(2, NULL));
    if (!thr) {
        return NULL;
    }
    thr->m_userArg = arg;
    thr->m_entry = entry;
    HANDLE ev = CreateEventA(NULL, FALSE, FALSE, NULL);
    if (!ev) {
        m_defaultAllocator->Free(thr);
        return NULL;
    }
    unsigned tid;
    HANDLE h = (HANDLE)_beginthreadex(NULL, (unsigned)stackSize, &KtThreadProc, thr, CREATE_SUSPENDED, &tid);
    if (!h) {
        CloseHandle(ev);
        m_defaultAllocator->Free(thr);
        return NULL;
    }
    SetThreadPriority(h, KtToWin32Priority(priority));
    if (nameLen) {
        memmove(thr + 1, name, nameLen);
    }
    KtThreadObj* obj = new (thr) KtThreadObj(tid, h, ev, (nameLen != 0) ? 1 : 0);
    ResumeThread(h);
    return obj;
}

// FUNCTION: KTGL 0x1402b1740
KtglContext* KtglContext::InitWithAllocator(KtAllocator* alloc, const KtglInitParam* param) {
    if (!g_ktgl) {
        if (param && param->existingContext) {
            g_ktgl = param->existingContext;
            g_ktgl->AddRefSync();
        } else {
            if (!alloc || !alloc->IsThreadSafe()) {
                return NULL;
            }
            void* mem = alloc->Alloc(sizeof(KtglContext), KtAllocHint(2, NULL));
            if (!mem) {
                return NULL;
            }
            g_ktgl = new (mem) KtglContext();
            g_ktgl->m_defaultAllocator = alloc;
            if (param) {
                InitCommon(NULL, 0, *param);
            } else {
                KtglInitParam def;
                InitCommon(NULL, 0, def);
            }
        }
    } else {
        g_ktgl->AddRefSyncInline();
    }
    return g_ktgl;
}

// FUNCTION: KTGL 0x1402b18f0
KtglContext* KtglContext::InitWithBuffer(void* buf, size_t bufSize, const KtglInitParam* param) {
    if (param && param->existingContext) {
        g_ktgl = param->existingContext;
        g_ktgl->AddRefSyncInline();
    } else if (g_ktgl) {
        g_ktgl->AddRefSyncInline();
    } else {
        if (bufSize <= sizeof(KtglContext)) {
            return NULL;
        }
        bufSize -= sizeof(KtglContext);
        void* ctxMem = (uint8_t*)buf + bufSize;
        g_ktgl = ctxMem ? new (ctxMem) KtglContext() : NULL;
        g_ktgl->m_defaultAllocator = &g_ktgl->m_sysAllocator;
        if (param) {
            InitCommon(buf, bufSize, *param);
        } else {
            KtglInitParam def;
            InitCommon(buf, bufSize, def);
        }
    }
    return g_ktgl;
}

// FUNCTION: KTGL 0x1402b1a80
void KtglContext::DestroyCriticalSection(KtCriticalSectionObj* cs) {
    DeleteCriticalSection(&cs->m_cs);
    delete cs;
    m_defaultAllocator->Free(cs);
}

// FUNCTION: KTGL 0x1402b1ae0
void KtglContext::DestroyThread(KtThreadObj* thr) {
    CloseHandle(thr->m_startEvent);
    CloseHandle(thr->m_threadHandle);
    delete thr;
    m_defaultAllocator->Free(thr);
}

// FUNCTION: KTGL 0x1402b1b40
void KtglContext::FreeSelf() {
    KtglContext* ctx = g_ktgl;
    KtAllocator* alloc = ctx->m_defaultAllocator;
    if (alloc == &ctx->m_sysAllocator) {
        delete ctx;
        g_ktgl = NULL;
    } else {
        delete ctx;
        alloc->Free(g_ktgl);
        g_ktgl = NULL;
    }
}

// FUNCTION: KTGL 0x1402b1bb0
int64_t KtglContext::GetTime() {
    if (g_ktgl->m_useQpc) {
        LARGE_INTEGER li;
        QueryPerformanceCounter(&li);
        return li.QuadPart;
    }
    return clock();
}

// FUNCTION: KTGL 0x1402b1bf0
KtglContext* KtglContext::InitCommon(void* buf, size_t bufSize, KtglInitParam param) {
    InitializeCriticalSection(&g_ktgl->m_refCountLock);
    InitializeCriticalSection(&g_ktgl->m_allocLock);
    InitializeCriticalSection(&g_ktgl->m_logLock);

    int cpuInfo[4] = { -1 };
    __cpuid(cpuInfo, 0);
    g_ktgl->m_hasCpuid = (cpuInfo[0] > 0);
    if (g_ktgl->m_hasCpuid) {
        __cpuid(cpuInfo, 1);
        g_ktgl->m_hasTsc = (((uint32_t)cpuInfo[3] >> 4) & 1) != 0;
    } else {
        g_ktgl->m_hasTsc = false;
    }

    if (g_ktgl->m_hasTsc && QueryPerformanceFrequency((LARGE_INTEGER*)&g_ktgl->m_qpcFreq)) {
        g_ktgl->m_useQpc = true;
    } else {
        g_ktgl->m_useQpc = false;
        g_ktgl->m_qpcFreq = CLOCKS_PER_SEC;
    }

    if (buf && bufSize) {
        g_ktgl->m_sysAllocator.Init(buf, bufSize, 4, 4, 16);
    }

    g_ktglLogLockCb = &KtglContext::LogLockCallback;
    g_ktgl->AddRefSyncInline();

    if (param.field_00 != 0) {
        uint32_t fsMemSize = KtFsManager_GetRequiredMemorySize(reinterpret_cast<const KtFsConfig*>(&param));
        KtAllocator* alloc = g_ktgl->m_defaultAllocator;
        KtAllocHint hint(2, NULL);
        void* fsMem = alloc->Alloc(fsMemSize, hint);
        if (!fsMem) {
            g_ktgl->ReleaseSyncCall();
            g_ktgl = NULL;
            return NULL;
        }
        if (KtFsManager_Create(reinterpret_cast<KtFsCore**>(&g_ktgl->m_fsManager), reinterpret_cast<const KtFsConfig*>(&param), fsMem, fsMemSize) != 0) {
            g_ktgl->m_defaultAllocator->Free(fsMem);
            g_ktgl->ReleaseSyncCall();
            g_ktgl = NULL;
            return NULL;
        }
    }
    return g_ktgl;
}

// FUNCTION: KTGL 0x1402b1e90
void KtglContext::Destroy() {
    if (m_shutdownList) {
        m_shutdownList->ShutdownAll();
        m_shutdownList = NULL;
    }
    if (m_fsManager) {
        m_defaultAllocator->Free(KtFsManager_Destroy(reinterpret_cast<KtFsCore*>(m_fsManager)));
        m_fsManager = NULL;
    }
    if (m_defaultAllocator == &m_sysAllocator) {
        m_defaultAllocator->DumpOrCountBlocks();
    }
    m_sysAllocator.Terminate();
    g_ktglLogLockCb = NULL;
    DeleteCriticalSection(&m_refCountLock);
    DeleteCriticalSection(&m_allocLock);
    DeleteCriticalSection(&m_logLock);
    FreeSelf();
}

// FUNCTION: KTGL 0x1402b1fb0
bool KtSyncRefObject::IsThreadSafe() {
    return true;
}

// FUNCTION: KTGL 0x1402b1fc0
void KtglContext::LogLockCallback(bool unlock) {
    if (unlock) {
        LeaveCriticalSection(&g_ktgl->m_logLock);
    } else {
        EnterCriticalSection(&g_ktgl->m_logLock);
    }
}

// FUNCTION: KTGL 0x1402b1ff0
uint32_t KtSyncRefObject::Release() {
    EnterCriticalSection(&g_ktgl->m_refCountLock);
    --m_refCount;
    uint32_t c = m_refCount;
    LeaveCriticalSection(&g_ktgl->m_refCountLock);
    if (c == 0) {
        Destroy();
    }
    return c;
}

// FUNCTION: KTGL 0x1402b3130
bool KtSystemAllocator::IsThreadSafe() {
    return true;
}

#pragma inline_depth(0)
// FUNCTION: KTGL 0x1402b2060
KtThreadSafeAllocator::KtThreadSafeAllocator(KtCriticalSectionObj* lock) : m_lock(lock) {
    EnterCriticalSection(&g_ktgl->m_refCountLock);
    ++lock->m_refCount;
    LeaveCriticalSection(&g_ktgl->m_refCountLock);
}
#pragma inline_depth()

#pragma inline_depth(1)
// FUNCTION: KTGL 0x1402b20e0
KtSystemAllocator::KtSystemAllocator() {
}
#pragma inline_depth()

#pragma inline_depth(0)
// FUNCTION: KTGL 0x1402b2120
KtThreadSafeAllocator::~KtThreadSafeAllocator() {
    KtCriticalSectionObj* lock = m_lock;
    EnterCriticalSection(&g_ktgl->m_refCountLock);
    uint32_t c = --lock->m_refCount;
    LeaveCriticalSection(&g_ktgl->m_refCountLock);
    if (c == 0) {
        lock->Destroy();
    }
}

// FUNCTION: KTGL 0x1402b21c0
KtSystemAllocator::~KtSystemAllocator() {
}
#pragma inline_depth()

// FUNCTION: KTGL 0x1402afcd0
KtAllocator::~KtAllocator() {
}

// FUNCTION: KTGL 0x1402afcb0
KtHeapAllocator::~KtHeapAllocator() {
}

// FUNCTION: KTGL 0x1402b2200
KtSyncRefObject::~KtSyncRefObject() {
}

// Note: 0x1402b2230, 0x1402b2280, 0x1402b22e0 are compiler-generated SDDs

// ============================================================================
// Section 4: KtThreadSafeAllocator & KtSystemAllocator methods (`0x1402b2320 .. 0x1402b34e0`)
// ============================================================================

// FUNCTION: KTGL 0x1402b2320
void* KtThreadSafeAllocator::AllocAligned(size_t size, size_t align, const KtAllocHint& hint) {
    m_lock->Lock();
    void* p = m_heap.AllocAligned(size, align, hint);
    m_lock->Unlock();
    return p;
}

// FUNCTION: KTGL 0x1402b23b0
void* KtSystemAllocator::AllocAligned(size_t size, size_t align, const KtAllocHint& hint) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    void* p = m_heap.AllocAligned(size, align, hint);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return p;
}

// FUNCTION: KTGL 0x1402b2450
void* KtThreadSafeAllocator::CallocAligned(size_t size, size_t align, const KtAllocHint& hint) {
    m_lock->Lock();
    void* p = m_heap.CallocAligned(size, align, hint);
    m_lock->Unlock();
    return p;
}

// FUNCTION: KTGL 0x1402b24e0
void* KtSystemAllocator::CallocAligned(size_t size, size_t align, const KtAllocHint& hint) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    void* p = m_heap.CallocAligned(size, align, hint);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return p;
}

// FUNCTION: KTGL 0x1402b2580
void* KtThreadSafeAllocator::Alloc(size_t size, const KtAllocHint& hint) {
    m_lock->Lock();
    void* p = m_heap.Alloc(size, hint);
    m_lock->Unlock();
    return p;
}

// FUNCTION: KTGL 0x1402b2600
void* KtSystemAllocator::Alloc(size_t size, const KtAllocHint& hint) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    void* p = m_heap.Alloc(size, hint);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return p;
}

// FUNCTION: KTGL 0x1402b2680
void* KtThreadSafeAllocator::Calloc(size_t size, const KtAllocHint& hint) {
    m_lock->Lock();
    void* p = m_heap.Calloc(size, hint);
    m_lock->Unlock();
    return p;
}

// FUNCTION: KTGL 0x1402b2700
void* KtSystemAllocator::Calloc(size_t size, const KtAllocHint& hint) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    void* p = m_heap.Calloc(size, hint);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return p;
}

// FUNCTION: KTGL 0x1402b2780
KtHeapAllocator* KtThreadSafeAllocator::GetRawAllocator() {
    return &m_heap;
}

// FUNCTION: KTGL 0x1402b2790
KtHeapAllocator* KtSystemAllocator::GetRawAllocator() {
    return &m_heap;
}

// FUNCTION: KTGL 0x1402b27a0
void KtThreadSafeAllocator::Reset() {
    m_lock->Lock();
    m_heap.Reset();
    m_lock->Unlock();
}

// FUNCTION: KTGL 0x1402b27f0
void KtSystemAllocator::Reset() {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    m_heap.Reset();
    LeaveCriticalSection(&g_ktgl->m_allocLock);
}

// FUNCTION: KTGL 0x1402b2840
void KtThreadSafeAllocator::ResetPeakUsedSize() {
    m_lock->Lock();
    m_heap.ResetPeakUsedSize();
    m_lock->Unlock();
}

// FUNCTION: KTGL 0x1402b2890
void KtSystemAllocator::ResetPeakUsedSize() {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    m_heap.ResetPeakUsedSize();
    LeaveCriticalSection(&g_ktgl->m_allocLock);
}

// FUNCTION: KTGL 0x1402b28f0
int32_t KtThreadSafeAllocator::DumpOrCountBlocks() {
    m_lock->Lock();
    int32_t r = m_heap.DumpOrCountBlocks();
    m_lock->Unlock();
    return r;
}

// FUNCTION: KTGL 0x1402b2950
int32_t KtSystemAllocator::DumpOrCountBlocks() {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    int32_t r = m_heap.DumpOrCountBlocks();
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return r;
}

// FUNCTION: KTGL 0x1402b29b0
void KtShutdownNode::ShutdownAll() {
    OnShutdown();
    if (m_next) {
        m_next->ShutdownAll();
        m_next = NULL;
    }
}

// FUNCTION: KTGL 0x1402b29f0
void KtThreadSafeAllocator::Free(void* ptr) {
    m_lock->Lock();
    m_heap.Free(ptr);
    m_lock->Unlock();
}

// FUNCTION: KTGL 0x1402b2a50
void KtSystemAllocator::Free(void* ptr) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    m_heap.Free(ptr);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
}

// FUNCTION: KTGL 0x1402b2ac0
const KtAllocHint* KtThreadSafeAllocator::GetBlockHint(void* ptr) {
    m_lock->Lock();
    const KtAllocHint* r = m_heap.GetBlockHint(ptr);
    m_lock->Unlock();
    return r;
}

// FUNCTION: KTGL 0x1402b2b30
const KtAllocHint* KtSystemAllocator::GetBlockHint(void* ptr) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    const KtAllocHint* r = m_heap.GetBlockHint(ptr);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return r;
}

// FUNCTION: KTGL 0x1402b2ba0
size_t KtThreadSafeAllocator::GetLargestFreeSize() {
    m_lock->Lock();
    size_t r = m_heap.GetLargestFreeSize();
    m_lock->Unlock();
    return r;
}

// FUNCTION: KTGL 0x1402b2c00
size_t KtSystemAllocator::GetLargestFreeSize() {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    size_t r = m_heap.GetLargestFreeSize();
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return r;
}

// FUNCTION: KTGL 0x1402b2c60
size_t KtThreadSafeAllocator::GetTotalSize() {
    m_lock->Lock();
    size_t r = m_heap.GetTotalSize();
    m_lock->Unlock();
    return r;
}

// FUNCTION: KTGL 0x1402b2cc0
size_t KtSystemAllocator::GetTotalSize() {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    size_t r = m_heap.GetTotalSize();
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return r;
}

// FUNCTION: KTGL 0x1402b2d20
size_t KtThreadSafeAllocator::GetUsedSizeByCategory(uint16_t cat) {
    m_lock->Lock();
    size_t r = m_heap.GetUsedSizeByCategory(cat);
    m_lock->Unlock();
    return r;
}

// FUNCTION: KTGL 0x1402b2d80
size_t KtThreadSafeAllocator::GetUsedSize() {
    m_lock->Lock();
    size_t r = m_heap.GetUsedSize();
    m_lock->Unlock();
    return r;
}

// FUNCTION: KTGL 0x1402b2de0
size_t KtSystemAllocator::GetUsedSizeByCategory(uint16_t cat) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    size_t r = m_heap.GetUsedSizeByCategory(cat);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return r;
}

// FUNCTION: KTGL 0x1402b2e50
size_t KtSystemAllocator::GetUsedSize() {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    size_t r = m_heap.GetUsedSize();
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return r;
}

// FUNCTION: KTGL 0x1402b2eb0
size_t KtThreadSafeAllocator::GetPeakUsedSize() {
    m_lock->Lock();
    size_t r = m_heap.GetPeakUsedSize();
    m_lock->Unlock();
    return r;
}

// FUNCTION: KTGL 0x1402b2f10
size_t KtSystemAllocator::GetPeakUsedSize() {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    size_t r = m_heap.GetPeakUsedSize();
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return r;
}

// FUNCTION: KTGL 0x1402b2f70
void KtThreadSafeAllocator::Init(void* buf, size_t size, int32_t alignShift,
                                 int32_t bucketShift, int32_t numBuckets) {
    m_lock->Lock();
    m_heap.Init(buf, size, alignShift, bucketShift, numBuckets);
    m_lock->Unlock();
}

// FUNCTION: KTGL 0x1402b3000
void KtSystemAllocator::Init(void* buf, size_t size, int32_t alignShift,
                             int32_t bucketShift, int32_t numBuckets) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    m_heap.Init(buf, size, alignShift, bucketShift, numBuckets);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
}

// FUNCTION: KTGL 0x1402b30a0
bool KtThreadSafeAllocator::IsHeapAllocator() {
    return m_heap.IsHeapAllocator();
}

// FUNCTION: KTGL 0x1402b30c0
bool KtSystemAllocator::IsHeapAllocator() {
    return m_heap.IsHeapAllocator();
}

// FUNCTION: KTGL 0x1402b30e0
bool KtThreadSafeAllocator::ContainsPtr(const void* ptr) {
    return m_heap.ContainsPtr(ptr);
}

// FUNCTION: KTGL 0x1402b3100
bool KtSystemAllocator::ContainsPtr(const void* ptr) {
    return m_heap.ContainsPtr(ptr);
}

// FUNCTION: KTGL 0x1402b3120
bool KtThreadSafeAllocator::IsThreadSafe() {
    return true;
}

// FUNCTION: KTGL 0x1402b3140
void* KtThreadSafeAllocator::ReallocAligned(void* ptr, size_t size, size_t align, const KtAllocHint& hint) {
    m_lock->Lock();
    void* r = m_heap.ReallocAligned(ptr, size, align, hint);
    m_lock->Unlock();
    return r;
}

// FUNCTION: KTGL 0x1402b31e0
void* KtSystemAllocator::ReallocAligned(void* ptr, size_t size, size_t align, const KtAllocHint& hint) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    void* r = m_heap.ReallocAligned(ptr, size, align, hint);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return r;
}

// FUNCTION: KTGL 0x1402b3290
void* KtThreadSafeAllocator::Realloc(void* ptr, size_t size, const KtAllocHint& hint) {
    m_lock->Lock();
    void* r = m_heap.Realloc(ptr, size, hint);
    m_lock->Unlock();
    return r;
}

// FUNCTION: KTGL 0x1402b3320
void* KtSystemAllocator::Realloc(void* ptr, size_t size, const KtAllocHint& hint) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    void* r = m_heap.Realloc(ptr, size, hint);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return r;
}

// FUNCTION: KTGL 0x1402b33c0
size_t KtThreadSafeAllocator::GetBlockSize(void* ptr) {
    m_lock->Lock();
    size_t r = m_heap.GetBlockSize(ptr);
    m_lock->Unlock();
    return r;
}

// FUNCTION: KTGL 0x1402b3420
size_t KtSystemAllocator::GetBlockSize(void* ptr) {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    size_t r = m_heap.GetBlockSize(ptr);
    LeaveCriticalSection(&g_ktgl->m_allocLock);
    return r;
}

// FUNCTION: KTGL 0x1402b3490
void KtThreadSafeAllocator::Terminate() {
    m_lock->Lock();
    m_heap.Terminate();
    m_lock->Unlock();
}

// FUNCTION: KTGL 0x1402b34e0
void KtSystemAllocator::Terminate() {
    EnterCriticalSection(&g_ktgl->m_allocLock);
    m_heap.Terminate();
    LeaveCriticalSection(&g_ktgl->m_allocLock);
}

// ============================================================================
// Section 5: KtThreadObj & KtCriticalSectionObj (`0x1402b3530 .. 0x1402b3720`)
// ============================================================================

// FUNCTION: KTGL 0x1402b3530
KtThreadObj::~KtThreadObj() {
}

// FUNCTION: KTGL 0x1402b3550
void KtThreadObj::Destroy() {
    g_ktgl->DestroyThread(this);
}

// FUNCTION: KTGL 0x1402b3570
uint32_t KtThreadObj::Join() {
    DWORD exitCode = STILL_ACTIVE;
    WaitForSingleObject(m_threadHandle, INFINITE);
    GetExitCodeThread(m_threadHandle, &exitCode);
    return exitCode;
}

struct KtThreadNameInfo {
    DWORD dwType;
    LPCSTR szName;
    DWORD dwThreadID;
    DWORD dwFlags;
};

// FUNCTION: KTGL 0x1402b35c0
static unsigned __stdcall KtThreadProc(void* arg) {
    KtThreadObjFull* thr = (KtThreadObjFull*)arg;
    void* userArg = thr->m_userArg;
    uint32_t (**pEntry)(KtThreadObj*, void*) = &thr->m_entry;
    thr->AddRefSyncInline();
    if (thr->m_hasName & 1) {
        KtThreadNameInfo info;
        info.dwType = 0x1000;
        info.szName = (const char*)(pEntry + 1);
        info.dwThreadID = (DWORD)-1;
        info.dwFlags = 0;
        __try {
            RaiseException(0x406D1388, 0, sizeof(info) / sizeof(ULONG_PTR), (ULONG_PTR*)&info);
        } __except (EXCEPTION_CONTINUE_EXECUTION) {
        }
    }
    WaitForSingleObject(thr->m_startEvent, INFINITE);
    uint32_t ret = (*pEntry)(thr, userArg);
    thr->ReleaseSyncInline();
    _endthreadex(ret);
    return ret;
}

// FUNCTION: KTGL 0x1402b3700
KtCriticalSectionObj::~KtCriticalSectionObj() {
}

// FUNCTION: KTGL 0x1402b3720
void KtCriticalSectionObj::Destroy() {
    g_ktgl->DestroyCriticalSection(this);
}

// ============================================================================
// Section 6: KtPad (`0x1402b3740 .. 0x1402b3f40`)
// ============================================================================

struct KtDInputDevice {
    virtual HRESULT QueryInterface(const void*, void**) = 0; // +0x00
    virtual ULONG AddRef() = 0;                              // +0x08
    virtual ULONG Release() = 0;                             // +0x10
    virtual HRESULT GetCapabilities(void* caps) = 0;         // +0x18
    virtual HRESULT EnumObjects(void*, void*, DWORD) = 0;    // +0x20
    virtual HRESULT GetProperty(const void*, void*) = 0;     // +0x28
    virtual HRESULT SetProperty(const void* guid, const void* hdr) = 0; // +0x30
    virtual HRESULT Acquire() = 0;                           // +0x38
    virtual HRESULT Unacquire() = 0;                         // +0x40
};

struct KtDInput8 {
    virtual HRESULT QueryInterface(const void*, void**) = 0; // +0x00
    virtual ULONG AddRef() = 0;                              // +0x08
    virtual ULONG Release() = 0;                             // +0x10
    virtual HRESULT CreateDevice(const GUID* rguid, KtDInputDevice** outDev, void* unk) = 0; // +0x18
};

struct KtPadState {
    int16_t lx;       // +0x00
    int16_t ly;       // +0x02
    int16_t rx;       // +0x04
    int16_t ry;       // +0x06
    uint32_t buttons; // +0x08
};

struct KtPadRawState {
    uint8_t connected;  // +0x00 (+0x15c in KtPad)
    uint8_t pad_01[3];  // +0x01
    int32_t axis0;      // +0x04 (+0x160)
    int32_t axis1;      // +0x08 (+0x164)
    int32_t axis2;      // +0x0C (+0x168)
    int32_t axis3;      // +0x10 (+0x16C)
    int32_t axis4;      // +0x14 (+0x170)
    int32_t axis5;      // +0x18 (+0x174)
    uint8_t pad_1C[0x18]; // +0x1C (+0x178..0x18F)
    uint8_t btn[0x20];  // +0x34 (+0x190..0x1AF)
};

class KtPad : public KtSyncRefObject {
public:
    KtDInputDevice* m_diDev;            // +0x10
    GUID m_guidInstance;                // +0x18 (0x10B)
    GUID m_guidProduct;                 // +0x28 (0x10B)
    KtPad* m_prev;                      // +0x38
    KtPad* m_next;                      // +0x40
    uint8_t m_pad48[0x114];             // +0x48..0x15B
    KtPadRawState m_raw;                // +0x15C
    uint8_t m_pad1B0[0xC0];             // +0x1B0..0x26F
    float m_deadzoneF;                  // +0x270 (0.3f = 0x3e99999a)
    int32_t m_dzMinX;                   // +0x274 (-38 = 0xffffffda)
    int32_t m_dzMaxX;                   // +0x278 (38 = 0x26)
    int32_t m_dzMinY;                   // +0x27C (-37 = 0xffffffdb)
    int32_t m_dzMaxY;                   // +0x280 (39 = 0x27)
    int32_t m_slotIndex;                // +0x284
    uint32_t m_xinputIndex;             // +0x288
    uint32_t m_pad28C;                  // +0x28C
    void* m_unk290;                     // +0x290
    void* m_unk298;                     // +0x298
    void (*m_parseFunc)(DIJOYSTATE2*, int32_t, int32_t, int32_t, int32_t); // +0x2A0

    KtPad(KtDInputDevice* diDev, const GUID* guidInst, const GUID* guidProd, uint32_t xinputIdx); // 0x1402b3740
    // SDD 0x1402b3930
    virtual void Destroy();                                                                       // 0x1402b40b0 (in ktgl_thread_input.cpp)

    __forceinline bool IsBtnDown(int idx) const {
        return m_raw.connected ? (m_raw.btn[idx] != 0) : false;
    }

    void FillPadState(KtPadState* outState);                                                      // 0x1402b3980
    void DestroyImpl();                                                                           // 0x1402b3d70
};
static_assert(sizeof(KtPad) == 0x2A8, "KtPad size");
static_assert(offsetof(KtPad, m_raw) == 0x15C, "KtPad::m_raw");
static_assert(offsetof(KtPad, m_deadzoneF) == 0x270, "KtPad::m_deadzoneF");
static_assert(offsetof(KtPad, m_parseFunc) == 0x2A0, "KtPad::m_parseFunc");

// FUNCTION: KTGL 0x1402b3740
KtPad::KtPad(KtDInputDevice* diDev, const GUID* guidInst, const GUID* guidProd, uint32_t xinputIdx)
    : m_diDev(diDev),
      m_guidInstance(*guidInst),
      m_guidProduct(*guidProd),
      m_prev(g_ktglPadTail),
      m_next(NULL),
      m_xinputIndex(xinputIdx),
      m_unk290(NULL),
      m_unk298(NULL),
      m_parseFunc(NULL) {
    if (diDev) {
        switch (guidProd->Data1) {
        case 0x028E045Eu:
        case 0x02A1045Eu:
        case 0x02FF045Eu:
            m_parseFunc = &KtGamepad_RemapXbox360DI;
            break;
        case 0x0268054Cu:
            m_parseFunc = &KtGamepad_RemapPS3;
            break;
        case 0x03088888u:
            m_parseFunc = &KtGamepad_RemapGenericHat;
            break;
        case 0x05C4054Cu:
        case 0x09CC054Cu:
            m_parseFunc = &KtGamepad_RemapPS4;
            break;
        case 0x50441241u:
            m_parseFunc = &KtGamepad_RemapDefault;
            break;
        case 0xA0210583u:
            m_parseFunc = &KtGamepad_RemapElecom;
            break;
        default:
            m_parseFunc = &KtGamepad_RemapDefault;
            break;
        }
    }
    if (g_ktglPadTail) {
        g_ktglPadTail->m_next = this;
    }
    g_ktglPadTail = this;
    m_slotIndex = -1;
    for (int32_t i = 0; i < 16; ++i) {
        if ((g_ktglPadIndexMask & (1 << i)) == 0) {
            m_slotIndex = i;
            g_ktglPadIndexMask |= (1 << i);
            ++g_ktglPadCount;
            break;
        }
    }
    if (!m_diDev) {
        g_ktglXInputMask |= (uint8_t)(1u << m_xinputIndex);
    }
    m_deadzoneF = 0.3f;
    m_dzMinX = -38;
    m_dzMaxX = 38;
    m_dzMinY = -37;
    m_dzMaxY = 39;
}

// FUNCTION: KTGL 0x1402b3980
void KtPad::FillPadState(KtPadState* outState) {
    outState->buttons |= IsBtnDown(10) ? 0x0001u : 0u;
    outState->buttons |= IsBtnDown(11) ? 0x0002u : 0u;
    outState->buttons |= IsBtnDown(21) ? 0x0004u : 0u;
    outState->buttons |= IsBtnDown(22) ? 0x0008u : 0u;
    outState->buttons |= IsBtnDown(23) ? 0x0010u : 0u;
    outState->buttons |= IsBtnDown(24) ? 0x0020u : 0u;
    outState->buttons |= IsBtnDown(6)  ? 0x0040u : 0u;
    outState->buttons |= IsBtnDown(7)  ? 0x0080u : 0u;
    outState->buttons |= IsBtnDown(4)  ? 0x0100u : 0u;
    outState->buttons |= IsBtnDown(5)  ? 0x0200u : 0u;
    outState->buttons |= IsBtnDown(1)  ? 0x0400u : 0u;
    outState->buttons |= IsBtnDown(3)  ? 0x0800u : 0u;
    outState->buttons |= IsBtnDown(2)  ? 0x1000u : 0u;
    outState->buttons |= IsBtnDown(0)  ? 0x2000u : 0u;
    outState->buttons |= IsBtnDown(8)  ? 0x4000u : 0u;
    outState->buttons |= IsBtnDown(9)  ? 0x8000u : 0u;

    int32_t lx, ly;
    if (m_raw.connected) {
        int32_t ax0 = m_raw.axis0;
        if (m_dzMinX <= ax0 && ax0 <= m_dzMaxX) {
            lx = 0;
        } else {
            lx = ax0;
        }
        int32_t ax1 = m_raw.axis1;
        if (m_dzMinY <= ax1 && ax1 <= m_dzMaxY) {
            ly = 0;
        } else {
            ly = ~ax1;
        }
    } else {
        lx = 0;
        ly = 0;
    }
    outState->lx = (int16_t)lx;
    outState->ly = (int16_t)ly;

    int32_t rx, ry;
    if (m_raw.connected) {
        int32_t ax2 = m_raw.axis2;
        if (m_dzMinX <= ax2 && ax2 <= m_dzMaxX) {
            rx = 0;
        } else {
            rx = ax2;
        }
        ry = m_raw.axis5;
        if (m_dzMinY <= ry && ry <= m_dzMaxY) {
            ry = 0;
        } else {
            ry = ~ry;
        }
    } else {
        rx = 0;
        ry = 0;
    }
    outState->rx = (int16_t)rx;
    outState->ry = (int16_t)ry;
}

// FUNCTION: KTGL 0x1402b3d70
void KtPad::DestroyImpl() {
    EnterCriticalSection(&g_ktgl->m_refCountLock);
    if (m_diDev) {
        m_diDev->Unacquire();
        m_diDev->Release();
    }
    if (m_prev) {
        m_prev->m_next = m_next;
    }
    if (m_next) {
        m_next->m_prev = m_prev;
    } else if (this == g_ktglPadTail) {
        g_ktglPadTail = m_prev;
    }
    g_ktglPadIndexMask &= ~(1 << m_slotIndex);
    if (!m_diDev) {
        g_ktglXInputMask &= (uint8_t)~(1u << m_xinputIndex);
    }
    --g_ktglPadCount;
    delete this;
    g_ktgl->m_defaultAllocator->Free(this);
    LeaveCriticalSection(&g_ktgl->m_refCountLock);
}

struct KtDiPropHeader {
    DWORD dwSize;
    DWORD dwHeaderSize;
    DWORD dwObj;
    DWORD dwHow;
};

struct KtDiPropRange {
    KtDiPropHeader diph;
    LONG lMin;
    LONG lMax;
};

struct KtDiDeviceObjectInstance {
    uint8_t pad_00[0x18];
    DWORD dwType;
};

// FUNCTION: KTGL 0x1402b3e90
BOOL CALLBACK KtPad_EnumAxisCallback(const KtDiDeviceObjectInstance* obj, void* pvRef) {
    KtDInputDevice* dev = (KtDInputDevice*)pvRef;
    KtDiPropRange prop;
    memset(&prop, 0, sizeof(prop));
    prop.diph.dwObj = obj->dwType;
    prop.diph.dwSize = sizeof(KtDiPropRange);
    prop.diph.dwHeaderSize = sizeof(KtDiPropHeader);
    prop.diph.dwHow = 2; // DIPH_BYID
    prop.lMin = -128;
    prop.lMax = 127;
    return dev->SetProperty((const void*)4, &prop) == 0;
}

struct KtDiDeviceInstance {
    DWORD dwSize;        // +0x00
    GUID guidInstance;   // +0x04
    GUID guidProduct;    // +0x14
};

struct KtPadEnumCtx {
    uint8_t pad_00[0x08];
    KtDInput8* di8;          // +0x08
    uint8_t pad_10[0x08];
    KtDInputDevice* dev;     // +0x18
    uint32_t caps[11];       // +0x20 (size 0x2C)
    GUID guidInstance;       // +0x4C
    GUID guidProduct;        // +0x5C
};
static_assert(offsetof(KtPadEnumCtx, guidInstance) == 0x4C, "KtPadEnumCtx::guidInstance");
static_assert(offsetof(KtPadEnumCtx, guidProduct) == 0x5C, "KtPadEnumCtx::guidProduct");

// FUNCTION: KTGL 0x1402b3f40
BOOL CALLBACK KtPad_EnumDeviceCallback(const KtDiDeviceInstance* inst, void* pvRef) {
    KtPadEnumCtx* ctx = (KtPadEnumCtx*)pvRef;
    for (KtPad* p = g_ktglPadTail; p != NULL; p = p->m_prev) {
        if (memcmp(&p->m_guidInstance, &inst->guidInstance, sizeof(GUID)) == 0) {
            return TRUE;
        }
    }
    ctx->guidInstance = inst->guidInstance;
    ctx->guidProduct = inst->guidProduct;
    if (ctx->di8->CreateDevice(&inst->guidInstance, &ctx->dev, NULL) == 0) {
        KtDInputDevice* dev = ctx->dev;
        uint32_t* caps = ctx->caps;
        caps[0] = 0x2C;
        if (dev->GetCapabilities(caps) != 0) {
            ctx->dev->Release();
            return TRUE;
        }
        return FALSE;
    }
    return TRUE;
}
