#include "ktgl_internal.h"

// ============================================================================
// KTGL Sound Bridge Structures & Classes (`0x1403021b0 .. 0x1403050e7`)
// ============================================================================

struct KtSoundExtension;
class KtSoundSystem;
class KtSoundBank;
class KtSoundStream;
class KtSoundStreamHandle;
class KtKtsl2StreamAdapter;

struct KtSoundExtension : public KtSyncRefObject {
    virtual void* GetKtsl2Context() = 0;                // +0x20
    virtual bool OnEngineCreated(KtSoundSystem* sys) = 0; // +0x28
    virtual void OnEngineDestroy() = 0;                 // +0x30
};

struct KtSoundCallbackInterface {
    virtual void OnUpdate(uint32_t delta) = 0;          // +0x00
};

struct KtSoundCallbackNode : public KtRefObject {
    uint8_t pad_10[0x18];                               // +0x10
    KtSoundCallbackInterface* m_cb;                     // +0x28
    KtSoundCallbackNode* m_next;                        // +0x30
};

struct KtSoundInitParam {
    Ktsl2Engine* externalEngine;                        // +0x00
    uint32_t field_08;                                  // +0x08
    uint32_t field_0C;                                  // +0x0C
    uint32_t heapSize0;                                 // +0x10
    uint32_t heapSize1;                                 // +0x14
    uint32_t heapSize2;                                 // +0x18
    uint32_t heapSize3;                                 // +0x1C
    uint32_t field_20;                                  // +0x20
    uint32_t field_24;                                  // +0x24
    KtSoundExtension* ext;                              // +0x28
    uint32_t field_30;                                  // +0x30
    uint32_t field_34;                                  // +0x34
    KtSoundSystem* existingSystem;                      // +0x38
};
static_assert(sizeof(KtSoundInitParam) == 0x40, "KtSoundInitParam size");

struct KtsrFileHeader {
    char magic[4];                                      // +0x00
    uint32_t field_04;                                  // +0x04
    uint64_t field_08;                                  // +0x08
    uint64_t field_10;                                  // +0x10
    uint32_t totalSize;                                 // +0x18
    uint32_t field_1C;                                  // +0x1C
    uint8_t pad_20[0x20];                               // +0x20

    KtsrFileHeader()
        : field_04(0), field_08(0), field_10(0), totalSize(0), field_1C(0) {}
};
static_assert(sizeof(KtsrFileHeader) == 0x40, "KtsrFileHeader size");

// RAII lazy critical section helper used by KtKtsl2StreamAdapter
struct KtScopedLazyLock {
    KtCriticalSectionObj* m_lock;

    __forceinline KtScopedLazyLock(KtCriticalSectionObj*& lockRef) : m_lock(NULL) {
        if (lockRef || (lockRef = KtCreateCriticalSection(g_ktgl)) != NULL) {
            m_lock = lockRef;
            m_lock->Lock();
        }
    }
    __forceinline ~KtScopedLazyLock() {
        if (m_lock) {
            m_lock->Unlock();
        }
    }
};

// GLOBAL: KTGL 0x1442ce570
extern KtSoundSystem* g_ktglSoundSystems[8];

// ============================================================================
// KtSoundStreamHandle (vtable 0x1405c1088, size 0x18)
// ============================================================================
class KtSoundStreamHandle : public Ktsl2StreamHandleBase {
public:
    KtSoundStream* m_stream;                            // +0x08
    Ktsl2StreamRaw* m_ktslStream;                       // +0x10

    KtSoundStreamHandle(KtSoundStream* stream, Ktsl2StreamRaw* ktslStream)
        : m_stream(stream), m_ktslStream(ktslStream) {}

    virtual void* vfunc_00();                           // 0x140303b00
    virtual int32_t vfunc_08();                         // 0x1403023a0
    virtual int32_t vfunc_10();                         // 0x140304170
    virtual ~KtSoundStreamHandle();                     // SDD 0x1403022c0 (43B)
};
static_assert(sizeof(KtSoundStreamHandle) == 0x18, "KtSoundStreamHandle size");

// ============================================================================
// KtSoundBank (vtable 0x1405c10d8, size 0x38)
// Compiler-synthesized scalar deleting dtor: KTGL 0x140304660 (65B)
// ============================================================================
class KtSoundBank : public KtRefObject {
public:
    KtSoundSystem* m_system;                            // +0x10
    KtAllocator* m_alloc;                               // +0x18
    Ktsl2Bank* m_ktslBank;                              // +0x20
    KtSoundStream* m_boundStream;                       // +0x28
    KtSoundBank* m_next;                                // +0x30

    __declspec(noinline) KtSoundBank(KtSoundSystem* sys, KtAllocator* alloc, Ktsl2Bank* bank); // 0x140304600
    virtual ~KtSoundBank() {}                           // SDD 0x140304660 (65B)
    virtual void Destroy();                             // 0x1403046c0

    bool ReloadFromFile(KtFileReader* reader);          // 0x1403046d0
};
static_assert(sizeof(KtSoundBank) == 0x38, "KtSoundBank size");

// ============================================================================
// KtKtsl2StreamAdapter (vtable 0x1405c1100, size 0x38)
// Compiler-synthesized scalar deleting dtor: KTGL 0x140304ab0 (43B)
// ============================================================================
class KtKtsl2StreamAdapter : public Ktsl2StreamAdapterBase {
public:
    KtSoundStream* m_owner;                             // +0x08
    KtCriticalSectionObj* m_lock;                       // +0x10
    void* m_fsHandle;                                   // +0x18
    void* m_memPtr;                                     // +0x20
    uint64_t m_size;                                    // +0x28
    int32_t m_unk30;                                    // +0x30

    KtKtsl2StreamAdapter(KtSoundStream* owner, KtCriticalSectionObj* lock, void* fsHandle); // 0x140304890
    KtKtsl2StreamAdapter(KtSoundStream* owner, void* memPtr, uint32_t size)
        : m_owner(owner), m_lock(NULL), m_fsHandle(NULL), m_memPtr(memPtr), m_size(size), m_unk30(0) {}

    virtual uint64_t GetSize();                         // 0x140304b70
    virtual int32_t Read(uint64_t offset, void* dst, uint64_t size, uint64_t* outRead); // 0x140304ea0
    virtual int32_t SetPriority(int32_t prio);          // 0x140305010
    virtual int32_t GetPriority();                      // 0x140304b80
    virtual int32_t vfunc_20();                         // 0x140304b50
    virtual int32_t vfunc_28();                         // 0x140304b60
};
static_assert(sizeof(KtKtsl2StreamAdapter) == 0x38, "KtKtsl2StreamAdapter size");

// ============================================================================
// KtSoundStream (vtable 0x1405c1148, size 0x80)
// Compiler-synthesized scalar deleting dtor: KTGL 0x140304af0 (76B)
// ============================================================================
class KtSoundStream : public KtSyncRefObject {
public:
    KtSoundSystem* m_system;                            // +0x10
    KtAllocator* m_alloc;                               // +0x18
    KtKtsl2StreamAdapter m_adapter;                     // +0x20 (size 0x38 -> +0x58)
    KtSoundStreamHandle* m_handle;                      // +0x58
    KtSoundBank* m_boundBank;                           // +0x60
    KtSoundStream* m_next;                              // +0x68
    void (*m_destroyCb)(KtSoundStream*, void*);         // +0x70
    void* m_destroyCbUser;                              // +0x78

    __declspec(noinline) KtSoundStream(KtSoundSystem* sys, KtCriticalSectionObj* lock, void* fsHandle, KtAllocator* alloc); // 0x140304940
    __declspec(noinline) KtSoundStream(KtSoundSystem* sys, void* memPtr, uint32_t size, KtAllocator* alloc);                // 0x1403049f0
    virtual ~KtSoundStream() {}                         // SDD 0x140304af0 (76B)
    virtual void Destroy();                             // 0x140304c80

    static void OnCloseMemStream(void* unused, void* adapterVoid);  // 0x140304c90
    static void OnCloseFileStream(void* unused, void* adapterVoid); // 0x140304d60
};
static_assert(sizeof(KtSoundStream) == 0x80, "KtSoundStream size");
static_assert(offsetof(KtSoundStream, m_adapter) == 0x20, "KtSoundStream::m_adapter");
static_assert(offsetof(KtSoundStream, m_handle) == 0x58, "KtSoundStream::m_handle");

// ============================================================================
// KtSoundSystem (vtable 0x1405c10b0, size 0xC0)
// ============================================================================
class KtSoundSystem : public KtSyncRefObject {
public:
    KtAllocator* m_alloc;                               // +0x10
    KtAllocator* m_streamAlloc;                         // +0x18
    void* m_streamMem;                                  // +0x20
    KtCriticalSectionObj* m_lock1;                      // +0x28
    KtCriticalSectionObj* m_lock2;                      // +0x30
    Ktsl2Engine* m_engine;                              // +0x38
    void* m_heap0;                                      // +0x40
    void* m_heap1;                                      // +0x48
    void* m_heap2;                                      // +0x50
    void* m_heap3;                                      // +0x58
    uint8_t m_index;                                    // +0x60
    bool m_ownsEngine;                                  // +0x61
    uint8_t pad_62[6];                                  // +0x62
    KtSoundInitParam m_param;                           // +0x68 (size 0x40 -> +0xA8)
    KtSoundBank* m_bankList;                            // +0xA8
    KtSoundStream* m_streamList;                        // +0xB0
    KtSoundCallbackNode* m_callbackList;                // +0xB8

    KtSoundSystem(KtAllocator* alloc, KtCriticalSectionObj* lock1, KtCriticalSectionObj* lock2,
                  Ktsl2Engine* extEngine, uint8_t index, const KtSoundInitParam* param,
                  KtAllocator* streamAlloc, void* streamMem); // 0x1403021b0
    virtual ~KtSoundSystem();                           // SDD 0x140302300 (65B)
    virtual void Destroy();                             // 0x140303b20

    KtSoundBank* CreateBank(uint32_t size, KtAllocator* alloc); // 0x140302410
    bool ShutdownEngine();                              // 0x140302570
    static KtSoundSystem* Create(int32_t index, const KtSoundInitParam* param,
                                 KtAllocator* alloc, KtAllocator* streamAlloc); // 0x1403026a0
    KtSoundBank* LoadBankFromFile(KtFileReader* reader, KtAllocator* alloc);    // 0x140302ae0
    KtSoundStream* OpenStreamFromFile(const char* path, uint32_t a3, void* a4, KtAllocator* alloc); // 0x140302d90
    KtSoundStream* OpenStreamFromMemory(void* memPtr, uint32_t size, KtAllocator* alloc); // 0x140303060
    KtSoundStream* OpenStreamFromFsHandle(void* fsHandle, KtAllocator* alloc);  // 0x140303230
    void DestroySystem();                               // 0x140303410
    void DestroyBank(KtSoundBank* bank);                // 0x1403037a0
    void DestroyStream(KtSoundStream* stream);          // 0x140303910
    bool InitFromGlobalConfigFile(KtFileReader* reader, KtAllocator* alloc);    // 0x140303b30
    bool InitFromGlobalConfigMemory(const void* data, uint32_t size);           // 0x140303cf0
    bool ActivateBank(KtSoundBank* bank);               // 0x140304080
    bool BindStreamToBank(KtSoundBank* bank, KtSoundStream* stream); // 0x1403040e0
    bool ApplyGlobalConfigFile(KtFileReader* reader, KtAllocator* alloc); // 0x140304200
    bool ApplyGlobalConfigMemory(const void* data, uint32_t size); // 0x1403043f0
    bool DeactivateBank(KtSoundBank* bank);             // 0x140304430
    KtSoundStream* UnbindStreamFromBank(KtSoundBank* bank); // 0x1403044a0
    static void OnKtsl2UpdateCallback(void* unused, void* sysVoid, uint32_t delta); // 0x140304580
};
static_assert(sizeof(KtSoundSystem) == 0xC0, "KtSoundSystem size");
static_assert(offsetof(KtSoundSystem, m_param) == 0x68, "KtSoundSystem::m_param");
static_assert(offsetof(KtSoundSystem, m_bankList) == 0xA8, "KtSoundSystem::m_bankList");

// ============================================================================
// Implementations
// ============================================================================

// FUNCTION: KTGL 0x1403021b0
KtSoundSystem::KtSoundSystem(
    KtAllocator* alloc, KtCriticalSectionObj* lock1, KtCriticalSectionObj* lock2,
    Ktsl2Engine* extEngine, uint8_t index, const KtSoundInitParam* param,
    KtAllocator* streamAlloc, void* streamMem)
    : m_alloc(alloc),
      m_streamAlloc(streamAlloc),
      m_streamMem(streamMem),
      m_lock1(lock1),
      m_lock2(lock2),
      m_engine(extEngine),
      m_heap0(NULL),
      m_heap1(NULL),
      m_heap2(NULL),
      m_heap3(NULL),
      m_index(index),
      m_ownsEngine(extEngine == NULL),
      m_param(*param),
      m_bankList(NULL),
      m_streamList(NULL),
      m_callbackList(NULL) {
}

KtSoundStreamHandle::~KtSoundStreamHandle() {
}

KtSoundSystem::~KtSoundSystem() {
}

// FUNCTION: KTGL 0x1403023a0
int32_t KtSoundStreamHandle::vfunc_08() {
    int32_t r = m_ktslStream->vfunc_08();
    m_stream->AddRefSyncInline();
    return r;
}

// FUNCTION: KTGL 0x140302410
KtSoundBank* KtSoundSystem::CreateBank(uint32_t size, KtAllocator* alloc) {
    m_lock1->Lock();
    if (!m_engine) {
        m_lock1->Unlock();
        return NULL;
    }
    Ktsl2Bank* ktslBank = NULL;
    if (m_engine->CreateBank(size, &ktslBank, 0) != 0) {
        m_lock1->Unlock();
        return NULL;
    }
    if (!alloc) {
        alloc = m_alloc;
    }
    void* mem = alloc->AllocAligned(sizeof(KtSoundBank), 16, KtAllocHint(0xF, NULL));
    if (!mem) {
        m_engine->DestroyBank(ktslBank);
        m_lock1->Unlock();
        return NULL;
    }
    KtSoundBank* bank = new (mem) KtSoundBank(this, alloc, ktslBank);
    bank->AddRefNoLock();
    bank->m_next = m_bankList;
    m_bankList = bank;
    m_lock1->Unlock();
    return bank;
}

// FUNCTION: KTGL 0x140302570
bool KtSoundSystem::ShutdownEngine() {
    if (!m_ownsEngine) {
        return false;
    }
    if (m_engine) {
        m_engine->SetUpdateCallback(NULL, NULL);
        if (m_param.ext) {
            m_param.ext->OnEngineDestroy();
        }
        Ktsl2_DestroyEngine(m_engine);
        m_engine = NULL;
    }
    if (m_heap0) {
        void* mem = NULL;
        uint32_t sz = 0;
        Ktsl2_DestroyHeap(m_heap0, &mem, &sz);
        m_heap0 = NULL;
    }
    if (m_heap1) {
        void* mem = NULL;
        uint32_t sz = 0;
        Ktsl2_DestroyHeap(m_heap1, &mem, &sz);
        m_heap1 = NULL;
    }
    if (m_heap2) {
        void* mem = NULL;
        uint32_t sz = 0;
        Ktsl2_DestroyHeap(m_heap2, &mem, &sz);
        m_heap2 = NULL;
    }
    if (m_heap3) {
        void* mem = NULL;
        uint32_t sz = 0;
        Ktsl2_DestroyHeap(m_heap3, &mem, &sz);
        m_heap3 = NULL;
    }
    return true;
}

// FUNCTION: KTGL 0x1403026a0
KtSoundSystem* KtSoundSystem::Create(int32_t index, const KtSoundInitParam* param,
                                     KtAllocator* alloc, KtAllocator* streamAlloc) {
    EnterCriticalSection(&g_ktgl->refCountLock);
    if (param->existingSystem) {
        g_ktglSoundSystems[index] = param->existingSystem;
        param->existingSystem->AddRefSyncInline();
        LeaveCriticalSection(&g_ktgl->refCountLock);
        return g_ktglSoundSystems[index];
    }

    KtSoundSystem* sys = g_ktglSoundSystems[index];
    if (!sys) {
        if (!param->externalEngine) {
            if (param->heapSize0 <= 0 || param->heapSize1 <= 0 || param->heapSize2 <= 0) {
                LeaveCriticalSection(&g_ktgl->refCountLock);
                return NULL;
            }
        }

        if (!alloc) {
            alloc = g_ktgl->defaultAllocator;
        }
        if (!alloc->IsValid()) {
            LeaveCriticalSection(&g_ktgl->refCountLock);
            return NULL;
        }
        if (streamAlloc && !streamAlloc->IsValid()) {
            LeaveCriticalSection(&g_ktgl->refCountLock);
            return NULL;
        }

        KtCriticalSectionObj* lock1 = KtCreateCriticalSection(g_ktgl);
        if (!lock1) {
            LeaveCriticalSection(&g_ktgl->refCountLock);
            return NULL;
        }
        KtCriticalSectionObj* lock2 = KtCreateCriticalSection(g_ktgl);
        if (!lock2) {
            lock1->ReleaseSyncInline();
            LeaveCriticalSection(&g_ktgl->refCountLock);
            return NULL;
        }

        uint32_t sz0 = !param->externalEngine ? param->heapSize0 : 0;
        uint32_t sz1 = !param->externalEngine ? param->heapSize1 : 0;
        uint32_t sz2 = !param->externalEngine ? param->heapSize2 : 0;
        uint32_t sz3Main = (!param->externalEngine && !streamAlloc) ? param->heapSize3 : 0;
        uint32_t sz3Stream = (!param->externalEngine && streamAlloc) ? param->heapSize3 : 0;

        void* mem = alloc->AllocAligned(sizeof(KtSoundSystem) + sz0 + sz1 + sz2 + sz3Main, 0x10);
        if (!mem) {
            lock1->ReleaseSyncCall();
            lock2->ReleaseSyncCall();
            LeaveCriticalSection(&g_ktgl->refCountLock);
            return NULL;
        }

        void* streamMem = NULL;
        if (sz3Stream != 0) {
            streamMem = streamAlloc->AllocAligned(sz3Stream, 0x10);
            if (!streamMem) {
                alloc->Free(mem);
                lock1->ReleaseSyncCall();
                lock2->ReleaseSyncCall();
                LeaveCriticalSection(&g_ktgl->refCountLock);
                return NULL;
            }
        }

        sys = new (mem) KtSoundSystem(alloc, lock1, lock2, param->externalEngine,
                                      (uint8_t)index, param, streamAlloc, streamMem);
        sys->AddRefSync();
        if (sys->m_param.ext) {
            sys->m_param.ext->AddRefSync();
        }
        g_ktglSoundSystems[index] = sys;
    } else {
        sys->AddRefSyncInline();
    }
    LeaveCriticalSection(&g_ktgl->refCountLock);
    return sys;
}

// FUNCTION: KTGL 0x140302ae0
KtSoundBank* KtSoundSystem::LoadBankFromFile(KtFileReader* reader, KtAllocator* alloc) {
    m_lock1->Lock();
    if (!m_engine) {
        m_lock1->Unlock();
        return NULL;
    }

    KtsrFileHeader hdr;
    if (reader->Read(&hdr, 0, sizeof(KtsrFileHeader)) == sizeof(KtsrFileHeader) &&
        hdr.magic[0] == 'K' && hdr.magic[1] == 'T' && hdr.magic[2] == 'S' && hdr.magic[3] == 'R') {
        Ktsl2Bank* ktslBank = NULL;
        if (m_engine->CreateBank(hdr.totalSize, &ktslBank, 0) == 0) {
            void* buf = NULL;
            uint32_t bufSize = 0;
            if (ktslBank->LockBuffer(&buf, &bufSize) == 0) {
                if (!alloc) {
                    alloc = m_alloc;
                }
                void* mem = alloc->AllocAligned(sizeof(KtSoundBank), 0x10);
                if (!mem) {
                    ktslBank->UnlockBuffer();
                    m_engine->DestroyBank(ktslBank);
                    m_lock1->Unlock();
                    return NULL;
                }
                memcpy(buf, &hdr, sizeof(KtsrFileHeader));
                if (reader->Read((uint8_t*)buf + sizeof(KtsrFileHeader), 0,
                                 (uint64_t)hdr.totalSize - sizeof(KtsrFileHeader)) !=
                    (uint64_t)hdr.totalSize - sizeof(KtsrFileHeader)) {
                    ktslBank->UnlockBuffer();
                    m_engine->DestroyBank(ktslBank);
                    alloc->Free(mem);
                    m_lock1->Unlock();
                    return NULL;
                }
                ktslBank->UnlockBuffer();
                KtSoundBank* bank = new (mem) KtSoundBank(this, alloc, ktslBank);
                bank->AddRefNoLock();
                bank->m_next = m_bankList;
                m_bankList = bank;
                m_lock1->Unlock();
                return bank;
            }
            m_engine->DestroyBank(ktslBank);
        }
    }
    m_lock1->Unlock();
    return NULL;
}

// FUNCTION: KTGL 0x140302d90
KtSoundStream* KtSoundSystem::OpenStreamFromFile(const char* path, uint32_t a3, void* a4, KtAllocator* alloc) {
    m_lock1->Lock();
    if (!m_engine) {
        m_lock1->Unlock();
        return NULL;
    }

    if (!alloc) {
        alloc = m_alloc;
    }
    void* mem = alloc->AllocAligned(sizeof(KtSoundStream) + sizeof(KtSoundStreamHandle), 0x10);
    if (!mem) {
        m_lock1->Unlock();
        return NULL;
    }

    KtglContext* ctx = g_ktgl;
    KtCriticalSectionObj* lock = KtCreateCriticalSection(ctx);
    if (!lock) {
        alloc->Free(mem);
        m_lock1->Unlock();
        return NULL;
    }

    KtFsManager* fs = ctx->fsManager;
    void* fsHandle = NULL;
    if (fs->Open(path, a3, 2, &fsHandle, a4, false) != 0) {
        alloc->Free(mem);
        lock->ReleaseSyncCall();
        m_lock1->Unlock();
        return NULL;
    }

    KtSoundStream* stream = new (mem) KtSoundStream(this, lock, fsHandle, alloc);
    Ktsl2StreamRaw* ktslStream = NULL;
    if (m_engine->RegisterStream(&stream->m_adapter, 0, &KtSoundStream::OnCloseFileStream, &ktslStream) != 0) {
        DestroyStream(stream);
        fs->Close(&fsHandle, 0);
        stream->~KtSoundStream();
        m_lock1->Unlock();
        return NULL;
    }

    KtSoundStreamHandle* handle = new ((uint8_t*)mem + sizeof(KtSoundStream)) KtSoundStreamHandle(stream, ktslStream);
    stream->m_handle = handle;
    stream->AddRefSync();
    stream->m_next = m_streamList;
    m_streamList = stream;
    m_lock1->Unlock();
    return stream;
}

// FUNCTION: KTGL 0x140303060
KtSoundStream* KtSoundSystem::OpenStreamFromMemory(void* memPtr, uint32_t size, KtAllocator* alloc) {
    m_lock1->Lock();
    if (!m_engine) {
        m_lock1->Unlock();
        return NULL;
    }

    if (!alloc) {
        alloc = m_alloc;
    }
    void* mem = alloc->AllocAligned(sizeof(KtSoundStream) + sizeof(KtSoundStreamHandle), 0x10);
    if (!mem) {
        m_lock1->Unlock();
        return NULL;
    }

    KtSoundStream* stream = new (mem) KtSoundStream(this, memPtr, size, alloc);
    Ktsl2StreamRaw* ktslStream = NULL;
    if (m_engine->RegisterStream(&stream->m_adapter, 0, &KtSoundStream::OnCloseMemStream, &ktslStream) != 0) {
        DestroyStream(stream);
        stream->~KtSoundStream();
        m_lock1->Unlock();
        return NULL;
    }

    KtSoundStreamHandle* handle = new ((uint8_t*)mem + sizeof(KtSoundStream)) KtSoundStreamHandle(stream, ktslStream);
    stream->m_handle = handle;
    stream->AddRefSync();
    stream->m_next = m_streamList;
    m_streamList = stream;
    m_lock1->Unlock();
    return stream;
}

// FUNCTION: KTGL 0x140303230
KtSoundStream* KtSoundSystem::OpenStreamFromFsHandle(void* fsHandle, KtAllocator* alloc) {
    m_lock1->Lock();
    if (!m_engine) {
        m_lock1->Unlock();
        return NULL;
    }

    if (!alloc) {
        alloc = m_alloc;
    }
    void* mem = alloc->AllocAligned(sizeof(KtSoundStream) + sizeof(KtSoundStreamHandle), 0x10);
    if (!mem) {
        m_lock1->Unlock();
        return NULL;
    }

    KtCriticalSectionObj* lock = KtCreateCriticalSection(g_ktgl);
    if (!lock) {
        alloc->Free(mem);
        m_lock1->Unlock();
        return NULL;
    }

    KtSoundStream* stream = new (mem) KtSoundStream(this, lock, fsHandle, alloc);
    Ktsl2StreamRaw* ktslStream = NULL;
    if (m_engine->RegisterStream(&stream->m_adapter, 0, &KtSoundStream::OnCloseMemStream, &ktslStream) != 0) {
        DestroyStream(stream);
        stream->~KtSoundStream();
        m_lock1->Unlock();
        return NULL;
    }

    KtSoundStreamHandle* handle = new ((uint8_t*)mem + sizeof(KtSoundStream)) KtSoundStreamHandle(stream, ktslStream);
    stream->m_handle = handle;
    stream->AddRefSync();
    stream->m_next = m_streamList;
    m_streamList = stream;
    m_lock1->Unlock();
    return stream;
}

// FUNCTION: KTGL 0x140303410
void KtSoundSystem::DestroySystem() {
    m_lock1->Lock();

    KtSoundBank* bank = m_bankList;
    while (bank) {
        KtSoundBank* next = bank->m_next;
        if (bank->m_boundStream) {
            void* outHandle = NULL;
            m_engine->UnbindStream(bank->m_ktslBank, &outHandle);
            bank->m_boundStream->m_boundBank = NULL;
            if (bank->m_boundStream) {
                bank->m_boundStream->ReleaseSyncInline();
                bank->m_boundStream = NULL;
            }
            bank->ReleaseNoRet();
        }
        bank = next;
    }

    bank = m_bankList;
    while (bank) {
        KtSoundBank* next = bank->m_next;
        bank->ReleaseNoRet();
        bank = next;
    }

    KtSoundStream* stream = m_streamList;
    while (stream) {
        KtSoundStream* next = stream->m_next;
        stream->ReleaseSyncInline();
        stream = next;
    }

    m_lock2->Lock();
    KtSoundCallbackNode* cb = m_callbackList;
    while (cb) {
        KtSoundCallbackNode* next = cb->m_next;
        cb->ReleaseNoRet();
        cb = next;
    }
    m_lock2->Unlock();

    m_lock1->Unlock();

    ShutdownEngine();

    if (m_param.ext) {
        m_param.ext->ReleaseSyncInline();
    }

    KtCriticalSectionObj* lock1 = m_lock1;
    KtCriticalSectionObj* lock2 = m_lock2;
    g_ktglSoundSystems[m_index] = NULL;

    KtAllocator* alloc = m_alloc;
    KtAllocator* streamAlloc = m_streamAlloc;
    void* streamMem = m_streamMem;

    delete this;
    alloc->Free(this);
    if (streamMem) {
        streamAlloc->Free(streamMem);
    }
    if (lock1) {
        lock1->ReleaseSyncInline();
    }
    if (lock2) {
        lock2->ReleaseSyncInline();
    }
}

// FUNCTION: KTGL 0x1403037a0
void KtSoundSystem::DestroyBank(KtSoundBank* bank) {
    m_lock1->Lock();
    if (bank->m_ktslBank) {
        if (bank->m_boundStream) {
            void* outHandle = NULL;
            m_engine->UnbindStream(bank->m_ktslBank, &outHandle);
            bank->m_boundStream->m_boundBank = NULL;
            if (bank->m_boundStream) {
                bank->m_boundStream->ReleaseSyncCall();
                bank->m_boundStream = NULL;
            }
            bank->ReleaseNoRet();
        }
        int32_t res = bank->m_system->m_engine->DeactivateBank(bank->m_ktslBank);
        if (res == 0 || res == -0x37) {
            bank->m_system->m_engine->DestroyBank(bank->m_ktslBank);
        }
    }

    KtSoundBank* cur = m_bankList;
    if (bank == cur) {
        m_bankList = bank->m_next;
    } else if (cur) {
        while (cur->m_next != bank) {
            cur = cur->m_next;
        }
        cur->m_next = bank->m_next;
    }
    bank->m_next = NULL;

    m_lock1->Unlock();

    KtAllocator* alloc = bank->m_alloc;
    delete bank;
    alloc->Free(bank);
}

// FUNCTION: KTGL 0x140303910
void KtSoundSystem::DestroyStream(KtSoundStream* stream) {
    m_lock1->Lock();
    if (stream->m_handle) {
        if (stream->m_boundBank) {
            void* outHandle = NULL;
            stream->m_system->m_engine->UnbindStream(stream->m_boundBank->m_ktslBank, &outHandle);
            stream->m_boundBank->m_boundStream = NULL;
            if (stream->m_boundBank) {
                stream->m_boundBank->ReleaseNoRet();
                stream->m_boundBank = NULL;
            }
            stream->ReleaseSyncCall();
        }
        stream->m_adapter.m_owner = NULL;
        stream->m_system->m_engine->UnregisterStream(stream->m_handle->m_ktslStream);
        stream->m_handle->~KtSoundStreamHandle();
        stream->m_handle = NULL;
    }

    if (stream->m_destroyCb) {
        stream->m_destroyCb(stream, stream->m_destroyCbUser);
    }

    KtSoundStream* cur = m_streamList;
    if (stream == cur) {
        m_streamList = stream->m_next;
    } else if (cur) {
        while (cur->m_next != stream) {
            cur = cur->m_next;
        }
        cur->m_next = stream->m_next;
    }
    stream->m_next = NULL;

    m_lock1->Unlock();

    KtCriticalSectionObj* adapterLock = stream->m_adapter.m_lock;
    KtAllocator* alloc = stream->m_alloc;
    delete stream;
    alloc->Free(stream);
    if (adapterLock) {
        adapterLock->ReleaseSyncInline();
    }
}

// FUNCTION: KTGL 0x140303af0
extern "C" void KtSoundGlobalTerm(void* a1) {
    Ktsl2_Api32BE00(a1);
}

// FUNCTION: KTGL 0x140303b00
void* KtSoundStreamHandle::vfunc_00() {
    return m_ktslStream->vfunc_00();
}

// FUNCTION: KTGL 0x140303b10
void KtSound_Wrapper303B10() {
    Ktsl2_Api33A380(0);
}

// FUNCTION: KTGL 0x140303b20
void KtSoundSystem::Destroy() {
    DestroySystem();
}

// FUNCTION: KTGL 0x140303b30
bool KtSoundSystem::InitFromGlobalConfigFile(KtFileReader* reader, KtAllocator* alloc) {
    if (!m_ownsEngine || m_engine) {
        return false;
    }

    KtsrFileHeader hdr;
    if (reader->Read(&hdr, 0, sizeof(KtsrFileHeader)) == sizeof(KtsrFileHeader) &&
        hdr.magic[0] == 'K' && hdr.magic[1] == 'T' && hdr.magic[2] == 'S' && hdr.magic[3] == 'R') {
        if (!alloc) {
            alloc = g_ktgl->defaultAllocator;
        }
        void* buf = alloc->Alloc(hdr.totalSize);
        if (buf) {
            memcpy(buf, &hdr, sizeof(KtsrFileHeader));
            if (reader->Read((uint8_t*)buf + sizeof(KtsrFileHeader), 0,
                             (uint64_t)hdr.totalSize - sizeof(KtsrFileHeader)) !=
                (uint64_t)hdr.totalSize - sizeof(KtsrFileHeader)) {
                alloc->Free(buf);
                return false;
            }
            bool ok = InitFromGlobalConfigMemory(buf, hdr.totalSize);
            alloc->Free(buf);
            return ok;
        }
    }
    return false;
}

// FUNCTION: KTGL 0x140303cf0
bool KtSoundSystem::InitFromGlobalConfigMemory(const void* data, uint32_t size) {
    if (!m_ownsEngine || m_engine) {
        return false;
    }
    if (m_param.heapSize0 == 0 || m_param.heapSize1 <= 0 || m_param.heapSize2 <= 0) {
        return false;
    }

    uint8_t* ptr = (uint8_t*)(this + 1);
    if (Ktsl2_CreateHeap(ptr, m_param.heapSize0, &m_heap0) == 0) {
        ptr += m_param.heapSize0;
        if (Ktsl2_CreateHeap(ptr, m_param.heapSize1, &m_heap1) == 0) {
            ptr += m_param.heapSize1;
            if (Ktsl2_CreateHeap(ptr, m_param.heapSize2, &m_heap2) == 0) {
                bool ok3 = true;
                if (m_param.heapSize3 != 0) {
                    void* mem3 = m_streamMem ? m_streamMem : (ptr + m_param.heapSize2);
                    if (Ktsl2_CreateHeap(mem3, m_param.heapSize3, &m_heap3) != 0) {
                        ok3 = false;
                    }
                }
                if (ok3) {
                    Ktsl2CreateParam cp;
                    memset(&cp, 0, sizeof(cp));
                    cp.field_00 = m_param.field_08;
                    cp.field_04 = m_param.field_0C;
                    cp.field_28 = m_param.field_20;
                    cp.field_2C = m_param.field_24;
                    cp.field_48 = m_param.field_30;
                    cp.field_4C = m_param.field_34;
                    cp.heap0 = m_heap0;
                    cp.heap1 = m_heap1;
                    cp.heap2 = m_heap2;
                    cp.heap3 = m_heap3;
                    cp.configData = data;
                    cp.configSize = size;
                    if (m_param.ext) {
                        cp.extContext = m_param.ext->GetKtsl2Context();
                    }

                    Ktsl2Engine* engine = NULL;
                    if (Ktsl2_CreateEngine(&cp, &engine) == 0) {
                        engine->SetUpdateCallback(&KtSoundSystem::OnKtsl2UpdateCallback, this);
                        m_engine = engine;
                        if (m_param.ext && !m_param.ext->OnEngineCreated(this)) {
                            Ktsl2_DestroyEngine(engine);
                            m_engine = NULL;
                        }
                    }
                }
            }
        }
    }

    if (!m_engine) {
        if (m_heap0) {
            void* mem = NULL;
            uint32_t sz = 0;
            Ktsl2_DestroyHeap(m_heap0, &mem, &sz);
            m_heap0 = NULL;
        }
        if (m_heap1) {
            void* mem = NULL;
            uint32_t sz = 0;
            Ktsl2_DestroyHeap(m_heap1, &mem, &sz);
            m_heap1 = NULL;
        }
        if (m_heap2) {
            void* mem = NULL;
            uint32_t sz = 0;
            Ktsl2_DestroyHeap(m_heap2, &mem, &sz);
            m_heap2 = NULL;
        }
        if (m_heap3) {
            void* mem = NULL;
            uint32_t sz = 0;
            Ktsl2_DestroyHeap(m_heap3, &mem, &sz);
            m_heap3 = NULL;
        }
        return false;
    }
    return true;
}

struct KtDx11PresentParam;
struct KtDx11Device {
    void Present(const KtDx11PresentParam* param);      // 0x1402f68a0
};

// FUNCTION: KTGL 0x140304030
void KtSound_PresentBridge(KtDx11Device* dev, KtSoundSystem* sys, void* param) {
    if (sys && sys->m_engine) {
        sys->m_engine->OnPresent();
    }
    dev->Present(reinterpret_cast<const KtDx11PresentParam*>(param));
}

// FUNCTION: KTGL 0x140304080
bool KtSoundSystem::ActivateBank(KtSoundBank* bank) {
    if (!m_engine || !bank || bank->m_system != this) {
        return false;
    }
    if (m_engine->ActivateBank(bank->m_ktslBank) != 0) {
        return false;
    }
    bank->AddRefNoLock();
    return true;
}

// FUNCTION: KTGL 0x1403040e0
bool KtSoundSystem::BindStreamToBank(KtSoundBank* bank, KtSoundStream* stream) {
    if (!m_engine || !bank || bank->m_system != this || !stream || stream->m_system != this) {
        return false;
    }
    if (m_engine->BindStream(bank->m_ktslBank, stream->m_handle) != 0) {
        return false;
    }
    stream->AddRefSync();
    bank->AddRefNoLock();
    bank->m_boundStream = stream;
    stream->m_boundBank = bank;
    return true;
}

// FUNCTION: KTGL 0x140304170
int32_t KtSoundStreamHandle::vfunc_10() {
    int32_t res = m_ktslStream->vfunc_10();
    m_stream->ReleaseSyncInline();
    return res;
}

// FUNCTION: KTGL 0x140304200
bool KtSoundSystem::ApplyGlobalConfigFile(KtFileReader* reader, KtAllocator* alloc) {
    if (!m_engine) {
        return InitFromGlobalConfigFile(reader, alloc);
    }

    KtsrFileHeader hdr;
    if (reader->Read(&hdr, 0, sizeof(KtsrFileHeader)) == sizeof(KtsrFileHeader) &&
        hdr.magic[0] == 'K' && hdr.magic[1] == 'T' && hdr.magic[2] == 'S' && hdr.magic[3] == 'R') {
        if (!alloc) {
            alloc = g_ktgl->defaultAllocator;
        }
        void* buf = alloc->Alloc(hdr.totalSize);
        if (buf) {
            memcpy(buf, &hdr, sizeof(KtsrFileHeader));
            if (reader->Read((uint8_t*)buf + sizeof(KtsrFileHeader), 0,
                             (uint64_t)hdr.totalSize - sizeof(KtsrFileHeader)) !=
                (uint64_t)hdr.totalSize - sizeof(KtsrFileHeader)) {
                alloc->Free(buf);
                return false;
            }
            bool ok = ApplyGlobalConfigMemory(buf, hdr.totalSize);
            alloc->Free(buf);
            return ok;
        }
    }
    return false;
}

// FUNCTION: KTGL 0x1403043f0
bool KtSoundSystem::ApplyGlobalConfigMemory(const void* data, uint32_t size) {
    if (!m_engine) {
        return InitFromGlobalConfigMemory(data, size);
    }
    return m_engine->ApplyGlobalConfig(data, size) == 0;
}

// FUNCTION: KTGL 0x140304430
bool KtSoundSystem::DeactivateBank(KtSoundBank* bank) {
    if (!m_engine || !bank || bank->m_system != this) {
        return false;
    }
    int32_t res = m_engine->DeactivateBank(bank->m_ktslBank);
    if (res != 0) {
        if (res == -0x37) {
            return true;
        }
        return false;
    }
    bank->ReleaseNoRet();
    return true;
}

// FUNCTION: KTGL 0x1403044a0
KtSoundStream* KtSoundSystem::UnbindStreamFromBank(KtSoundBank* bank) {
    if (!m_engine || !bank || bank->m_system != this) {
        return NULL;
    }
    if (!bank->m_boundStream) {
        return NULL;
    }
    void* outHandle = NULL;
    if (m_engine->UnbindStream(bank->m_ktslBank, &outHandle) != 0) {
        return NULL;
    }
    bank->m_boundStream->m_boundBank = NULL;
    KtSoundStream* stream = bank->m_boundStream;
    uint32_t ref = stream->ReleaseSyncCall();
    bank->m_boundStream = NULL;
    bank->ReleaseInline();
    return ref != 0 ? stream : NULL;
}

// FUNCTION: KTGL 0x140304580
void KtSoundSystem::OnKtsl2UpdateCallback(void* unused, void* sysVoid, uint32_t delta) {
    (void)unused;
    KtSoundSystem* sys = (KtSoundSystem*)sysVoid;
    sys->m_lock2->Lock();
    KtSoundCallbackNode* node = sys->m_callbackList;
    while (node) {
        if (node->m_cb) {
            node->m_cb->OnUpdate(delta);
        }
        node = node->m_next;
    }
    sys->m_lock2->Unlock();
}

// FUNCTION: KTGL 0x140304600
KtSoundBank::KtSoundBank(KtSoundSystem* sys, KtAllocator* alloc, Ktsl2Bank* bank)
    : m_system(sys), m_alloc(alloc), m_ktslBank(bank), m_boundStream(NULL), m_next(NULL) {
}

// FUNCTION: KTGL 0x1403046c0
void KtSoundBank::Destroy() {
    m_system->DestroyBank(this);
}

// FUNCTION: KTGL 0x1403046d0
bool KtSoundBank::ReloadFromFile(KtFileReader* reader) {
    KtsrFileHeader hdr;
    if (reader->Read(&hdr, 0, sizeof(KtsrFileHeader)) == sizeof(KtsrFileHeader) &&
        hdr.magic[0] == 'K' && hdr.magic[1] == 'T' && hdr.magic[2] == 'S' && hdr.magic[3] == 'R') {
        uint32_t totalSize = hdr.totalSize;
        if (totalSize <= m_ktslBank->GetBufferSize()) {
            void* buf = NULL;
            uint32_t bufSize = 0;
            if (m_ktslBank->LockBuffer(&buf, &bufSize) == 0) {
                memcpy(buf, &hdr, sizeof(KtsrFileHeader));
                if (reader->Read((uint8_t*)buf + sizeof(KtsrFileHeader), 0,
                                 (uint64_t)hdr.totalSize - sizeof(KtsrFileHeader)) !=
                    (uint64_t)hdr.totalSize - sizeof(KtsrFileHeader)) {
                    m_ktslBank->UnlockBuffer();
                    return false;
                }
                m_ktslBank->UnlockBuffer();
                return true;
            }
        }
    }
    return false;
}

// FUNCTION: KTGL 0x140304890
KtKtsl2StreamAdapter::KtKtsl2StreamAdapter(KtSoundStream* owner, KtCriticalSectionObj* lock, void* fsHandle)
    : m_owner(owner), m_lock(lock), m_fsHandle(fsHandle), m_memPtr(NULL) {
    m_size = KtGetFsManager()->GetFileSize(fsHandle);
    m_unk30 = 0;
}

// FUNCTION: KTGL 0x140304940
KtSoundStream::KtSoundStream(KtSoundSystem* sys, KtCriticalSectionObj* lock, void* fsHandle, KtAllocator* alloc)
    : m_system(sys), m_alloc(alloc), m_adapter(this, lock, fsHandle),
      m_handle(NULL), m_boundBank(NULL), m_next(NULL), m_destroyCb(NULL), m_destroyCbUser(NULL) {
}

// FUNCTION: KTGL 0x1403049f0
KtSoundStream::KtSoundStream(KtSoundSystem* sys, void* memPtr, uint32_t size, KtAllocator* alloc)
    : m_system(sys), m_alloc(alloc), m_adapter(this, memPtr, size),
      m_handle(NULL), m_boundBank(NULL), m_next(NULL), m_destroyCb(NULL), m_destroyCbUser(NULL) {
}

// FUNCTION: KTGL 0x140304b50
int32_t KtKtsl2StreamAdapter::vfunc_20() {
    return -26;
}

// FUNCTION: KTGL 0x140304b60
int32_t KtKtsl2StreamAdapter::vfunc_28() {
    return -26;
}

// FUNCTION: KTGL 0x140304b70
uint64_t KtKtsl2StreamAdapter::GetSize() {
    return m_size;
}

// FUNCTION: KTGL 0x140304b80
int32_t KtKtsl2StreamAdapter::GetPriority() {
    if (m_memPtr) {
        return 2;
    }
    KtScopedLazyLock lock(m_lock);
    int32_t res = 0;
    int32_t fsPrio = KtGetFsManager()->GetPriority(m_fsHandle);
    switch (fsPrio) {
    case 0: res = 0; break;
    case 1: res = 1; break;
    case 2: res = 2; break;
    case 3: res = 3; break;
    case 4: res = 4; break;
    default: res = 2; break;
    }
    return res;
}

// FUNCTION: KTGL 0x140304c80
void KtSoundStream::Destroy() {
    m_system->DestroyStream(this);
}

// FUNCTION: KTGL 0x140304c90
void KtSoundStream::OnCloseMemStream(void* unused, void* adapterVoid) {
    (void)unused;
    KtKtsl2StreamAdapter* adapter = (KtKtsl2StreamAdapter*)adapterVoid;
    if (adapter->m_owner) {
        adapter->m_owner->m_system->m_lock1->Lock();
        adapter->m_owner->m_handle = NULL;
        adapter->m_owner->m_system->m_lock1->Unlock();
        adapter->m_owner->ReleaseSyncInline();
    }
}

// FUNCTION: KTGL 0x140304d60
void KtSoundStream::OnCloseFileStream(void* unused, void* adapterVoid) {
    (void)unused;
    KtKtsl2StreamAdapter* adapter = (KtKtsl2StreamAdapter*)adapterVoid;
    if (adapter->m_fsHandle) {
        KtScopedLazyLock lock(adapter->m_lock);
        KtFsManager* fs = KtGetFsManager();
        void* h = adapter->m_fsHandle;
        fs->Close(&h, 0);
    }
    if (adapter->m_owner) {
        adapter->m_owner->m_system->m_lock1->Lock();
        adapter->m_owner->m_handle = NULL;
        adapter->m_owner->m_system->m_lock1->Unlock();
        adapter->m_owner->ReleaseSyncInline();
    }
}

// FUNCTION: KTGL 0x140304ea0
int32_t KtKtsl2StreamAdapter::Read(uint64_t offset, void* dst, uint64_t size, uint64_t* outRead) {
    if (m_memPtr) {
        if (offset >= m_size) {
            return -42;
        }
        uint64_t avail = m_size - offset;
        if (avail > size) {
            avail = size;
        }
        memmove(dst, (uint8_t*)m_memPtr + offset, avail);
        if (outRead) {
            *outRead = avail;
        }
        return 0;
    } else {
        KtScopedLazyLock lock(m_lock);
        KtFsManager* fs = KtGetFsManager();
        uint64_t bytesRead = 0;
        if (fs->Read(m_fsHandle, offset, dst, size, &bytesRead, false) != 0) {
            return -42;
        }
        if (outRead) {
            *outRead = bytesRead;
        }
        return 0;
    }
}

// FUNCTION: KTGL 0x140305010
int32_t KtKtsl2StreamAdapter::SetPriority(int32_t prio) {
    if (m_memPtr) {
        return 0;
    }
    KtScopedLazyLock lock(m_lock);
    int32_t res = 0;
    KtFsManager* fs = KtGetFsManager();
    switch (prio) {
    case 0: fs->SetPriority(m_fsHandle, 0); break;
    case 1: fs->SetPriority(m_fsHandle, 1); break;
    case 2: fs->SetPriority(m_fsHandle, 2); break;
    case 3: fs->SetPriority(m_fsHandle, 3); break;
    case 4: fs->SetPriority(m_fsHandle, 4); break;
    default: res = -1; break;
    }
    return res;
}
