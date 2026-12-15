#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

inline void* operator new(size_t, void* p) { return p; }

// ============================================================================
// KTGL 2.7.6 Core Internal Types & Interfaces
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
struct KtAllocator;
class KtCriticalSectionObj;
struct KtFsManager;
struct KtglContext;
struct KtDx11Device;

// GLOBAL: KTGL 0x1442ce508
extern KtglContext* g_ktgl;

// Inline ktgl helpers whose out-of-line COMDAT the original links from the game's /Od objects: ktgl code calls
// the game's copy (CKtglRefObject::Release 0x1400420e0, CKtglContext::SetTextureStage 0x14003ed70).
class CKtglRefObject { public: int Release(); };
struct CKtglTexResource;
class CKtglContext { public: void SetTextureStage(int nStage, int nSlot, CKtglTexResource* pRes); };

// The facade wrappers are defined in ktgl_fs_cache.cpp, apart from their KtFsFileReader callers (as in the original)
struct KtFsManager {
    int32_t Close(void** pHandle, uint8_t flag);                                // 0x1402b5ef0
    int32_t GetPriority(void* handle);                                          // 0x1402b6110
    uint64_t GetFileSize(void* handle);                                         // 0x1402b6120
    int32_t Open(const char* path, uint32_t a3, uint32_t a4,
                 void** outHandle, void* a6, bool a7);                          // 0x1402b61d0
    int32_t Read(void* handle, uint64_t offset, void* dst,
                 uint64_t size, uint64_t* outRead, bool async);                 // 0x1402b6240
    void SetPriority(void* handle, uint32_t prio);                              // 0x1402b62f0
};

struct KtglContext {
    uint8_t pad_00[0x18];               // +0x00
    uint64_t qpcFreq;                   // +0x18
    KtAllocator* defaultAllocator;      // +0x20
    uint8_t pad_28[0x68];               // +0x28
    CRITICAL_SECTION refCountLock;      // +0x90 (size 0x28 -> +0xB8)
    uint8_t pad_B8[0x50];               // +0xB8
    KtFsManager* fsManager;             // +0x108

    inline KtFsManager* GetFsManager() { return fsManager; }
    inline KtAllocator* GetDefaultAllocator() { return defaultAllocator; }
    KtCriticalSectionObj* CreateCriticalSection(); // 0x1402b14c0
    static int64_t GetTime();                      // 0x1402b1bb0
};
static_assert(offsetof(KtglContext, defaultAllocator) == 0x20, "KtglContext::defaultAllocator");
static_assert(offsetof(KtglContext, refCountLock) == 0x90, "KtglContext::refCountLock");
static_assert(offsetof(KtglContext, fsManager) == 0x108, "KtglContext::fsManager");

inline KtFsManager* KtGetFsManager() {
    return g_ktgl->fsManager;
}

// Base Allocator interface
struct KtAllocator {
    virtual ~KtAllocator() {}                                                   // +0x00
    virtual void vfunc_08() = 0;                                                // +0x08
    virtual void vfunc_10() = 0;                                                // +0x10
    virtual void vfunc_18() = 0;                                                // +0x18
    virtual void vfunc_20() = 0;                                                // +0x20
    virtual void* Alloc(uint32_t size, const KtAllocHint& hint = KtAllocHint()) = 0;            // +0x28
    virtual void* Alloc2(uint32_t size, const KtAllocHint& hint = KtAllocHint()) = 0;           // +0x30
    virtual void vfunc_38() = 0;                                                // +0x38
    virtual void* AllocAligned(uint32_t size, uint32_t align, const KtAllocHint& hint = KtAllocHint()) = 0; // +0x40
    virtual void vfunc_48() = 0;                                                // +0x48
    virtual void vfunc_50() = 0;                                                // +0x50
    virtual void Free(void* ptr) = 0;                                           // +0x58
    virtual void vfunc_60() = 0;                                                // +0x60
    virtual void vfunc_68() = 0;                                                // +0x68
    virtual void vfunc_70() = 0;                                                // +0x70
    virtual void vfunc_78() = 0;                                                // +0x78
    virtual bool IsValid() = 0;                                                 // +0x80
};

// Non-thread-safe reference-counted base object (vtable 0x1405bb7c8)
class KtRefObject {
public:
    uint32_t m_refCount;                // +0x08

    KtRefObject() : m_refCount(0) {}
    virtual ~KtRefObject();             // +0x00 (0x1404f8d40)
    virtual bool IsThreadSafe();        // +0x08 (0x1404f8d50)
    virtual uint32_t Release();         // +0x10 (0x1404f8d60)
    virtual void Destroy() = 0;         // +0x18

    static void operator delete(void*) {}

    __forceinline uint32_t ReleaseInline() {
        uint32_t c = --m_refCount;
        if (c == 0) {
            Destroy();
        }
        return c;
    }

    __forceinline void ReleaseNoRet() {
        if (--m_refCount == 0) {
            Destroy();
        }
    }

    __forceinline void AddRefNoLock() {
        ++m_refCount;
    }
};
static_assert(sizeof(KtRefObject) == 0x10, "KtRefObject size");

// Thread-safe reference-counted base object (vtable 0x1405bb7f0)
class KtSyncRefObject : public KtRefObject {
public:
    virtual ~KtSyncRefObject();         // +0x00 (0x1402b2200)
    virtual bool IsThreadSafe();        // +0x08 (0x1402b1fb0)
    virtual uint32_t Release();         // +0x10 (0x1402b1ff0)

    // Non-virtual thread-safe refcount helpers
    uint32_t AddRefSync();              // 0x1402b1460 (in ktgl_core.cpp)
    __forceinline uint32_t ReleaseSyncCall() {  // the game's copy (0x1400420e0, Base/DInputManager.cpp)
        return static_cast<uint32_t>(reinterpret_cast<CKtglRefObject*>(this)->Release());
    }

    __forceinline void AddRefSyncInline() {
        EnterCriticalSection(&g_ktgl->refCountLock);
        ++m_refCount;
        LeaveCriticalSection(&g_ktgl->refCountLock);
    }

    __forceinline uint32_t ReleaseSyncInline() {
        EnterCriticalSection(&g_ktgl->refCountLock);
        uint32_t c = --m_refCount;
        LeaveCriticalSection(&g_ktgl->refCountLock);
        if (c == 0) {
            Destroy();
        }
        return c;
    }
};
static_assert(sizeof(KtSyncRefObject) == 0x10, "KtSyncRefObject size");

// Critical section wrapper object (size 0x38, vtable 0x1405bb840)
class KtCriticalSectionObj : public KtSyncRefObject {
public:
    CRITICAL_SECTION m_cs;              // +0x10 (size 0x28)

    __forceinline void Lock() {
        EnterCriticalSection(&m_cs);
    }
    __forceinline void Unlock() {
        LeaveCriticalSection(&m_cs);
    }
};
static_assert(sizeof(KtCriticalSectionObj) == 0x38, "KtCriticalSectionObj size");
static_assert(offsetof(KtCriticalSectionObj, m_cs) == 0x10, "KtCriticalSectionObj::m_cs");

// Core / DX11 external helpers
__forceinline KtCriticalSectionObj* KtCreateCriticalSection(KtglContext* ctx) {
    return ctx->CreateCriticalSection();
}

// File reader interface passed into sound bridge Load/Init functions
struct KtFileReader {
    virtual ~KtFileReader() {}                                                  // +0x00
    virtual void vfunc_08() = 0;                                                // +0x08
    virtual void vfunc_10() = 0;                                                // +0x10
    virtual void vfunc_18() = 0;                                                // +0x18
    virtual uint64_t Read(void* dst, uint32_t flags, uint64_t size) = 0;        // +0x20
};

// KTSL2 interfaces used by ktgl_sound_bridge.cpp
struct Ktsl2Bank {
    virtual void vfunc_00() = 0;                                                // +0x00
    virtual uint32_t GetBufferSize() = 0;                                       // +0x08
    virtual int32_t LockBuffer(void** outPtr, uint32_t* outSize) = 0;           // +0x10
    virtual void UnlockBuffer() = 0;                                            // +0x18
};

struct Ktsl2StreamRaw {
    virtual void* vfunc_00() = 0;                                               // +0x00
    virtual int32_t vfunc_08() = 0;                                             // +0x08
    virtual int32_t vfunc_10() = 0;                                             // +0x10
};

struct __declspec(novtable) Ktsl2StreamAdapterBase {  // an interface: its ctor/dtor store no vptr
    virtual uint64_t GetSize() = 0;                                             // +0x00
    virtual int32_t Read(uint64_t offset, void* dst, uint64_t size, uint64_t* outRead) = 0; // +0x08
    virtual int32_t SetPriority(int32_t prio) = 0;                              // +0x10
    virtual int32_t GetPriority() = 0;                                          // +0x18
    virtual int32_t vfunc_20() = 0;                                             // +0x20
    virtual int32_t vfunc_28() = 0;                                             // +0x28
    virtual ~Ktsl2StreamAdapterBase() {}                                        // +0x30
};

struct Ktsl2StreamHandleBase {
    virtual void* vfunc_00() = 0;                                               // +0x00
    virtual int32_t vfunc_08() = 0;                                             // +0x08
    virtual int32_t vfunc_10() = 0;                                             // +0x10
    virtual ~Ktsl2StreamHandleBase() {}                                         // +0x18
};

struct Ktsl2Engine {
    virtual void vfunc_00() = 0;                                                // +0x00
    virtual void vfunc_08() = 0;                                                // +0x08
    virtual void SetUpdateCallback(void (*cb)(void*, void*, uint32_t), void* user) = 0; // +0x10
    virtual int32_t ApplyGlobalConfig(const void* data, uint32_t size) = 0;     // +0x18
    virtual void vfunc_20() = 0;                                                // +0x20
    virtual void vfunc_28() = 0;                                                // +0x28
    virtual int32_t RegisterStream(Ktsl2StreamAdapterBase* adapter, uint32_t flags,
                                   void (*closeCb)(void*, void*), Ktsl2StreamRaw** outStream) = 0; // +0x30
    virtual void UnregisterStream(Ktsl2StreamRaw* stream) = 0;                  // +0x38
    virtual int32_t CreateBank(uint32_t size, Ktsl2Bank** outBank, uint32_t flags) = 0; // +0x40
    virtual void vfunc_48() = 0;                                                // +0x48
    virtual void DestroyBank(Ktsl2Bank* bank) = 0;                              // +0x50
    virtual int32_t ActivateBank(Ktsl2Bank* bank) = 0;                          // +0x58
    virtual void vfunc_60() = 0;                                                // +0x60
    virtual void vfunc_68() = 0;                                                // +0x68
    virtual int32_t DeactivateBank(Ktsl2Bank* bank) = 0;                        // +0x70
    virtual int32_t BindStream(Ktsl2Bank* bank, Ktsl2StreamHandleBase* handle) = 0; // +0x78
    virtual int32_t UnbindStream(Ktsl2Bank* bank, void** outHandle) = 0;        // +0x80
    virtual void vfunc_88() = 0;                                                // +0x88
    virtual void vfunc_90() = 0;                                                // +0x90
    virtual void vfunc_98() = 0;                                                // +0x98
    virtual void vfunc_A0() = 0;                                                // +0xA0
    virtual void OnPresent() = 0;                                               // +0xA8
};

struct Ktsl2CreateParam {
    uint32_t field_00;          // +0x00
    uint32_t field_04;          // +0x04
    void* heap0;                // +0x08
    void* heap1;                // +0x10
    void* heap2;                // +0x18
    void* heap3;                // +0x20
    uint32_t field_28;          // +0x28
    uint32_t field_2C;          // +0x2C
    const void* configData;     // +0x30
    uint32_t configSize;        // +0x38
    uint32_t pad_3C;            // +0x3C
    void* extContext;           // +0x40
    uint32_t field_48;          // +0x48
    uint32_t field_4C;          // +0x4C
};
static_assert(sizeof(Ktsl2CreateParam) == 0x50, "Ktsl2CreateParam size");

// KTSL2 C API functions called by ktgl_sound_bridge.cpp
int32_t Ktsl2_CreateEngine(const Ktsl2CreateParam* param, Ktsl2Engine** outEngine);     // 0x14031f7b0
int32_t Ktsl2_DestroyEngine(Ktsl2Engine* engine);                                       // 0x140327310 (returns -1/0)
void Ktsl2_Api32BE00(void* a1);                                                         // 0x14032be00
void Ktsl2_Api33A380(uint32_t a1);                                                      // 0x14033a380
int32_t Ktsl2_CreateHeap(void* mem, uint32_t size, void** outHeap);                     // 0x14037a350
void Ktsl2_DestroyHeap(void* heap, void** outMem, uint32_t* outSize);                   // 0x14037a3f0
