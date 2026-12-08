#pragma once

#include "ktsl2_common.h"

namespace ktsl2 {

struct DspScopedLock {
    bool m_locked;      // +0x00
    ILock* m_lock;      // +0x08

    explicit DspScopedLock(ILock* lock) : m_locked(true), m_lock(lock) {
        m_lock->Lock();
    }
    ~DspScopedLock() {
        if (m_locked) {
            m_lock->Unlock();
        }
    }
    void Unlock() {
        if (m_locked) {
            m_lock->Unlock();
            m_locked = false;
        }
    }
    void Lock() {
        if (!m_locked) {
            m_lock->Lock();
            m_locked = true;
        }
    }
};
static_assert(sizeof(DspScopedLock) == 0x10, "DspScopedLock size");

struct Ktsl2Event {
    HANDLE m_handle; // +0x00

    Ktsl2Event() : m_handle(NULL) {}
    Ktsl2Event(bool initialState, bool manualReset, const wchar_t* name) : m_handle(NULL) {
        Event_Create(&m_handle, initialState, manualReset, name);
    }
    ~Ktsl2Event() { Event_Destroy(&m_handle); }

    int Reset() { return Event_Reset(&m_handle); }
    int Signal() { return Event_Set(&m_handle); }
    int Poll() { return Event_TryWait(&m_handle); }
    int Wait(unsigned int timeoutMs) { return Event_Wait(&m_handle, timeoutMs); }
};
static_assert(sizeof(Ktsl2Event) == 0x08, "Ktsl2Event size");

struct Ktsl2Thread {
    HANDLE m_hThread;                       // +0x00
    unsigned int m_threadId;                // +0x08
    unsigned int (*m_func)(void*);          // +0x10
    void* m_arg;                            // +0x18
    unsigned int m_exitCode;                // +0x20
    char m_name[32];                        // +0x24

    void Init();
    bool IsValid() const;
    int Create(unsigned int (*func)(void*), void* arg, unsigned int flags, int priority, unsigned int stackSize, const wchar_t* name);
    int Join(unsigned int* outExitCode);
    int Resume();
    static int SleepMs(unsigned int ms);
    static unsigned int __stdcall ThreadProc(void* param);
};
static_assert(sizeof(Ktsl2Thread) == 0x48, "Ktsl2Thread size");

struct ThreadWrapper {
    Ktsl2Thread m_thread;       // +0x00 .. +0x47
    uint32_t m_stackSize;       // +0x48

    ThreadWrapper() {}
    explicit ThreadWrapper(uint32_t stackSize); // 0x140382510
    __declspec(noinline) ~ThreadWrapper();      // 0x140382540
    int32_t Create(unsigned int (*func)(void*), void* arg, uint32_t flags, int32_t priority, const wchar_t* name); // 0x140382570
    bool IsValid() const;                       // 0x1403825a0
    int32_t Join(uint32_t* outExitCode);        // 0x1403825b0
    int32_t Resume();                           // 0x1403825c0
};
static_assert(sizeof(ThreadWrapper) == 0x50, "ThreadWrapper size");

struct Ktsl2FileStream {
    virtual uint64_t GetSize() = 0;     // +0x00
    virtual int Read(uint64_t offset, void* dst, uint64_t size, uint64_t* outRead) = 0; // +0x08
    virtual void vfunc_10() = 0;        // +0x10
    virtual void vfunc_18() = 0;        // +0x18
    virtual void BeginRead() = 0;       // +0x20
    virtual void EndRead() = 0;         // +0x28
};

struct Ktsl2FileCacherConfig {
    int priority;       // +0x00
    uint32_t flags;     // +0x04
    uint32_t stackSize; // +0x08
};

extern const uint64_t kCacherInvalidPos;   // defined in ktsl2_data.cpp

// The cachers' common base (vtable 0x1405caf30): every cacher vtable holds its two defaults
struct ISoundCacherBase {
    virtual int SetRange(uint64_t start, uint64_t end, uint64_t loopPoint) = 0;         // +0x00
    virtual int GetRange(uint64_t* outStart, uint64_t* outEnd, uint64_t* outLoop) = 0;  // +0x08
    virtual int SetBlockAlign(uint32_t align) = 0;                                      // +0x10
    virtual bool IsCached() = 0;                                                        // +0x18
    virtual bool IsEof() = 0;                                                           // +0x20
    virtual uint64_t GetSize() = 0;                                                     // +0x28
    virtual int Seek(uint64_t pos) = 0;                                                 // +0x30
    virtual int Advance(uint64_t delta) = 0;                                            // +0x38
    virtual uint64_t GetPos() = 0;                                                      // +0x40
    virtual uint64_t GetBufferCapacity() = 0;                                           // +0x48
    virtual uint64_t GetAvailableSize() = 0;                                            // +0x50
    virtual void* GetBufferPtr(uint32_t* outSize) = 0;                                  // +0x58
    virtual int RequestRead(uint32_t size, uint32_t flags) = 0;                         // +0x60
    virtual void CancelRead() = 0;                                                      // +0x68
    virtual int WaitRead(uint32_t timeoutMs) = 0;                                       // +0x70
    virtual int PollRead() = 0;                                                         // +0x78
    virtual int SetCallback(void (*cb)(int, void*), void* ctx) = 0;                     // +0x80
    virtual ~ISoundCacherBase() = default;                                              // +0x88
    // FUNCTION: KTSL2 0x1403901a0
    virtual int RequestPreRead(uint64_t, uint32_t) { return -26; }                      // +0x90
    // FUNCTION: KTSL2 0x14038f1a0
    virtual void* GetPreReadPtr() { return NULL; }                                      // +0x98
};

struct Ktsl2MemCacher : public ISoundCacherBase {
    void* m_mem;        // +0x08
    void* m_base;       // +0x10
    uint64_t m_size;    // +0x18
    void* m_rangeBase;  // +0x20
    uint64_t m_rangeLen;// +0x28
    uint64_t m_loopPos; // +0x30
    uint64_t m_curPos;  // +0x38
    void (*m_cb)(int, void*); // +0x40
    void* m_cbCtx;      // +0x48

    // Base ctor with a mem-initializer list: the original's inlined Ktsl2SoundMemCacher ctor stores the intermediate
    // ISoundCacherBase/Ktsl2MemCacher vptrs before initialising these fields (CreateSoundMemCacher 0x14038ecb0).
    explicit Ktsl2MemCacher(void* mem)
        : m_mem(mem), m_base(NULL), m_size(0), m_rangeBase(NULL), m_rangeLen(0),
          m_loopPos(kCacherInvalidPos), m_curPos(0), m_cb(NULL), m_cbCtx(NULL) {}

    static void* operator new(size_t, void* p) { return p; }
    // FUNCTION: KTSL2 0x1404267e0
    static void operator delete(void*, void*) {}  // the cleanup a placement new's EH funclet calls
    static void operator delete(void*) {}

    virtual int SetRange(uint64_t start, uint64_t end, uint64_t loopPoint); // +0x00 (0x1404283a0)
    virtual int GetRange(uint64_t* outStart, uint64_t* outEnd, uint64_t* outLoop); // +0x08 (0x1404273b0)
    virtual int SetBlockAlign(uint32_t align);          // +0x10 (0x140428210)
    virtual bool IsCached();                            // +0x18 (0x140427700)
    virtual bool IsEof();                               // +0x20 (0x140427850)
    virtual uint64_t GetSize();                         // +0x28 (0x1404274e0)
    virtual int Seek(uint64_t pos);                     // +0x30 (0x140428680)
    virtual int Advance(uint64_t delta);                // +0x38 (0x1404279c0)
    virtual uint64_t GetPos();                          // +0x40 (0x140427550)
    virtual uint64_t GetBufferCapacity();               // +0x48 (0x140426f30)
    virtual uint64_t GetAvailableSize();                // +0x50 (0x1404271c0)
    virtual void* GetBufferPtr(uint32_t* outSize);      // +0x58 (0x140426fa0)
    virtual int RequestRead(uint32_t size, uint32_t flags); // +0x60 (0x140427d20)
    virtual void CancelRead();                          // +0x68 (0x1404269b0)
    virtual int WaitRead(uint32_t timeoutMs);           // +0x70 (0x140429420)
    virtual int PollRead();                             // +0x78 (0x140427910)
    virtual int SetCallback(void (*cb)(int, void*), void* ctx); // +0x80 (0x140428310)
    virtual ~Ktsl2MemCacher();                          // +0x88 (0x14038ea70)
    // RequestPreRead / GetPreReadPtr: ISoundCacherBase's (0x1403901a0 / 0x14038f1a0)
    virtual int AttachMemory(void* ptr, uint64_t size); // +0xa0 (0x1404267f0)
    virtual void* DetachMemory(uint64_t* outSize);      // +0xa8 (0x140426c60)
};

struct Ktsl2FileCacher : public ISoundCacherBase {
    void* m_mem;                // +0x08
    Ktsl2FileStream* m_file;    // +0x10
    ThreadWrapper m_thread;     // +0x18 .. +0x67
    bool m_stopFlag;            // +0x68
    uint8_t m_pad69[7];         // +0x69 .. +0x6F
    CriticalSectionLock m_lock; // +0x70 .. +0x9F
    Ktsl2Event m_wakeEvent;     // +0xA0
    Ktsl2Event m_doneEvent;     // +0xA8
    int m_status;               // +0xB0
    uint32_t m_padB4;           // +0xB4
    uint8_t* m_buf;             // +0xB8
    uint32_t m_bufTotalSize;    // +0xC0
    uint32_t m_padC4;           // +0xC4
    uint64_t m_baseOffset;      // +0xC8
    uint64_t m_fileSize;        // +0xD0
    uint64_t m_rangeStart;      // +0xD8
    uint64_t m_rangeEnd;        // +0xE0
    uint64_t m_loopPoint;       // +0xE8
    uint32_t m_bufCapacity;     // +0xF0
    uint32_t m_bufReadPos;      // +0xF4
    uint32_t m_bufValidLen;     // +0xF8
    uint32_t m_padFC;           // +0xFC
    uint64_t m_curPos;          // +0x100
    uint64_t m_reqPos;          // +0x108
    uint32_t m_reqLen;          // +0x110
    uint32_t m_reqFlags;        // +0x114
    void (*m_cb)(int, void*);   // +0x118
    void* m_cbCtx;              // +0x120

    Ktsl2FileCacher(void* mem, const Ktsl2FileCacherConfig* cfg, void* cacheBuf, uint32_t cacheBufSize); // 0x14038e730

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual int SetRange(uint64_t start, uint64_t end, uint64_t loopPoint); // +0x00 (0x140428420)
    virtual int GetRange(uint64_t* outStart, uint64_t* outEnd, uint64_t* outLoop); // +0x08 (0x140427410)
    virtual int SetBlockAlign(uint32_t align);          // +0x10 (0x140428220)
    virtual bool IsCached();                            // +0x18 (0x140427710)
    virtual bool IsEof();                               // +0x20 (0x140427880)
    virtual uint64_t GetSize();                         // +0x28 (0x1404274f0)
    virtual int Seek(uint64_t pos);                     // +0x30 (0x1404286a0)
    virtual int Advance(uint64_t delta);                // +0x38 (0x140427a40)
    virtual uint64_t GetPos();                          // +0x40 (0x140427560)
    virtual uint64_t GetBufferCapacity();               // +0x48 (0x140426f40)
    virtual uint64_t GetAvailableSize();                // +0x50 (0x1404271f0)
    virtual void* GetBufferPtr(uint32_t* outSize);      // +0x58 (0x140426fc0)
    virtual int RequestRead(uint32_t size, uint32_t flags); // +0x60 (0x140427d50)
    virtual void CancelRead();                          // +0x68 (0x1404269c0)
    virtual int WaitRead(uint32_t timeoutMs);           // +0x70 (0x140429430)
    virtual int PollRead();                             // +0x78 (0x140427920)
    virtual int SetCallback(void (*cb)(int, void*), void* ctx); // +0x80 (0x140428320)
    virtual ~Ktsl2FileCacher();                         // +0x88 (0x14038eaf0)
    // RequestPreRead / GetPreReadPtr: ISoundCacherBase's (0x1403901a0 / 0x14038f1a0)
    virtual int AttachFile(Ktsl2FileStream* file, uint64_t offset, uint64_t size); // +0xa0 (0x140426850)
    virtual Ktsl2FileStream* DetachFile();              // +0xa8 (0x140426cb0)
    virtual uint32_t GetMaxBufferSize();                // +0xb0 (0x14038ef70)
    virtual void OnAttach();                            // +0xb8 (0x14038f2c0)
    virtual void OnDetach();                            // +0xc0 (0x14038f300)
    virtual int PreRead(DspScopedLock* lock);           // +0xc8 (0x14038f390)
    virtual int ReadFromFile(uint64_t fileOffset, void* dst, uint64_t size, uint64_t* outRead); // +0xd0

    int Init(const Ktsl2FileCacherConfig* cfg);         // 0x1404275c0
    int Term();                                         // 0x140426e00
    unsigned int ThreadMain();                          // 0x1404288f0
    static unsigned int ThreadEntry(void* param);       // 0x1404288e0
};
static_assert(offsetof(Ktsl2FileCacher, m_lock) == 0x70, "m_lock offset");
static_assert(offsetof(Ktsl2FileCacher, m_buf) == 0xB8, "m_buf offset");
static_assert(offsetof(Ktsl2FileCacher, m_curPos) == 0x100, "m_curPos offset");
static_assert(offsetof(Ktsl2FileCacher, m_cbCtx) == 0x120, "m_cbCtx offset");

} // namespace ktsl2
