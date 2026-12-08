#pragma once

#include "ktsl2_common.h"
#include "ktsl2_dsp.h"
#include "ktsl2_engine_graph.h"
#include "ktsl2_bank_playback.h"
#include <objbase.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

namespace ktsl2 {

// Forward declarations for canonical cross-TU SoundPlayerImpl ctor params
struct RefCountedAsset;
struct SoundParamDesc;
struct SoundOwnerSub278;

// Embedded IMMNotificationClient in MixerExtension (vtable 0x1405c77a8, methods in ktsl2_engine_core)
struct Ktsl2ExtNotificationClient : public IUnknown {
    volatile LONG m_refCount;       // +0x08 (+0x88 in MixerExtension)
    volatile LONG m_deviceChanged;  // +0x0c (+0x8c in MixerExtension)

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

// ============================================================================
// Sync / RAII helpers
// ============================================================================

struct SRWLockObj {
    SRWLOCK m_lock;

    SRWLockObj() {
        SRWLock_Create(&m_lock);
    }
    ~SRWLockObj() {
        SRWLock_Destroy(&m_lock);
    }
};
static_assert(sizeof(SRWLockObj) == 0x08, "SRWLockObj size");

struct Ktsl2NamedEvent {
    HANDLE m_handle;

    Ktsl2NamedEvent(bool initialState, bool manualReset, const wchar_t* name)
        : m_handle(NULL) {
        (void)name;
        Event_Create(&m_handle, initialState ? 1 : 0, manualReset ? 1 : 0);
    }
    ~Ktsl2NamedEvent() {
        Event_Destroy(&m_handle);
    }

    int32_t Reset() { return Event_Reset(&m_handle); }
    int32_t Signal() { return Event_Set(&m_handle); }
    int32_t Poll() { return Event_TryWait(&m_handle); }
    int32_t Wait(uint32_t timeoutMs) { return Event_Wait(&m_handle, timeoutMs); }
};
static_assert(sizeof(Ktsl2NamedEvent) == 0x08, "Ktsl2NamedEvent size");

// RAII ScopedSRWWriteLock (size 0x10; ~ScopedSRWWriteLock at 0x1403094d0)
class ScopedSRWWriteLock {
public:
    bool m_locked;
    SRWLOCK* m_lock;

    explicit ScopedSRWWriteLock(SRWLOCK& lock) : m_locked(true), m_lock(&lock) {
        SRWLock_LockExclusive(m_lock);
    }
    ~ScopedSRWWriteLock();
    void Unlock() {
        if (m_locked) {
            SRWLock_UnlockExclusive(m_lock);
            m_locked = false;
        }
    }
};
static_assert(sizeof(ScopedSRWWriteLock) == 0x10, "ScopedSRWWriteLock size");

class SoundEngineBase;

// RAII guard for engine callback + sync event signal (~ at 0x140308aa0)
struct ScopedEngineCallbackGuard {
    SoundEngineBase* m_engine;                          // +0x00
    void (*m_callback)(SoundEngineBase*, void*, uint32_t); // +0x08
    void* m_userData;                                   // +0x10
    uint32_t m_arg;                                     // +0x18
    uint32_t m_pad1c;                                   // +0x1c

    ~ScopedEngineCallbackGuard();
};
static_assert(sizeof(ScopedEngineCallbackGuard) == 0x20, "ScopedEngineCallbackGuard size");

// ============================================================================
// Derived IntrusiveList (separate vtable for base/derived dtor transitions)
// ============================================================================

template <typename T>
class DerivedIntrusiveList : public IntrusiveList<T> {
public:
    DerivedIntrusiveList() {}
    virtual ~DerivedIntrusiveList() {}
};

// ============================================================================
// Intrusive AVL Tree (unique key at +0x28, size 0x30 node, 0x10 tree)
// ============================================================================

template <typename T>
class AvlNodeLinks {
public:
    T* m_parent;        // +0x08
    T* m_left;          // +0x10
    T* m_right;         // +0x18
    uint32_t m_height;  // +0x20
    uint32_t m_pad24;   // +0x24

    AvlNodeLinks() : m_parent(NULL), m_left(NULL), m_right(NULL), m_height(0) {}
    virtual ~AvlNodeLinks() {}
};

template <typename T>
class AvlNode : public AvlNodeLinks<T> {
public:
    uint32_t m_key;     // +0x28
    uint32_t m_pad2c;   // +0x2c

    AvlNode() : AvlNodeLinks<T>(), m_key(0) {}
    explicit AvlNode(uint32_t key) : AvlNodeLinks<T>(), m_key(key) {}
    virtual ~AvlNode() {}
};

template <typename T>
class AvlTreeBase {
public:
    T* m_root;          // +0x08

    AvlTreeBase() : m_root(NULL) {}
    virtual ~AvlTreeBase() {}

    // explicit specializations in ktsl2_engine_core.cpp (0x140355cb0 .. 0x140359db0)
    static __declspec(noinline) T* RotateLeft(T* node);

    // explicit specializations in ktsl2_engine_core.cpp (0x140355cb0 .. 0x140359db0)
    static __declspec(noinline) T* RotateRight(T* node);

    // explicit specializations in ktsl2_engine_core.cpp (0x140355cb0 .. 0x140359db0)
    static __declspec(noinline) T* RotateLR(T* node);

    // explicit specializations in ktsl2_engine_core.cpp (0x140355cb0 .. 0x140359db0)
    static __declspec(noinline) T* RotateRL(T* node);

    static __forceinline T* BalanceImpl(T* node) {
        T* left = node->m_left;
        int32_t lh = (left != NULL) ? (int32_t)(left->m_height + 1) : 0;
        T* right = node->m_right;
        int32_t rh = (right != NULL) ? (int32_t)(right->m_height + 1) : 0;
        int32_t diff = rh - lh;
        if (diff >= 2) {
            int32_t rlh = (right->m_left != NULL) ? (int32_t)(right->m_left->m_height + 1) : 0;
            int32_t rrh = (right->m_right != NULL) ? (int32_t)(right->m_right->m_height + 1) : 0;
            if (rrh - rlh >= 0) {
                return RotateLeft(node);
            }
            return RotateRL(node);
        }
        if (diff <= -2) {
            int32_t llh = (left->m_left != NULL) ? (int32_t)(left->m_left->m_height + 1) : 0;
            int32_t lrh = (left->m_right != NULL) ? (int32_t)(left->m_right->m_height + 1) : 0;
            if (lrh - llh <= 0) {
                return RotateRight(node);
            }
            return RotateLR(node);
        }
        return node;
    }

    static __forceinline T* ExtractMinRightImpl(T* node, T** outParent) {
        T* cur = node->m_right;
        T* parent = node;
        if (cur->m_left == NULL) {
            T* r = cur->m_right;
            node->m_right = r;
            if (r != NULL) {
                r->m_parent = node;
                node->m_height = node->m_right->m_height + 1;
                if (node->m_left != NULL && node->m_height <= node->m_left->m_height) {
                    node->m_height = node->m_left->m_height + 1;
                }
            } else {
                uint32_t lh = (node->m_left != NULL) ? (node->m_left->m_height + 1) : 0;
                node->m_height = lh;
            }
            cur->m_right = NULL;
            cur->m_parent = NULL;
            cur->m_height = 0;
            *outParent = parent;
            return cur;
        }
        do {
            parent = cur;
            cur = cur->m_left;
        } while (cur->m_left != NULL);

        T* r = cur->m_right;
        parent->m_left = r;
        if (r != NULL) {
            r->m_parent = parent;
            parent->m_height = parent->m_left->m_height + 1;
            if (parent->m_right != NULL && parent->m_height <= parent->m_right->m_height) {
                parent->m_height = parent->m_right->m_height + 1;
            }
        } else {
            uint32_t rh = (parent->m_right != NULL) ? (parent->m_right->m_height + 1) : 0;
            parent->m_height = rh;
        }
        cur->m_right = NULL;
        cur->m_parent = NULL;
        *outParent = parent;
        return cur;
    }

    static __forceinline T* ExtractMaxLeftImpl(T* node, T** outParent) {
        T* cur = node->m_left;
        T* parent = node;
        if (cur->m_right == NULL) {
            T* l = cur->m_left;
            node->m_left = l;
            if (l != NULL) {
                l->m_parent = node;
                node->m_height = node->m_left->m_height + 1;
                if (node->m_right != NULL && node->m_height <= node->m_right->m_height) {
                    node->m_height = node->m_right->m_height + 1;
                }
            } else {
                uint32_t rh = (node->m_right != NULL) ? (node->m_right->m_height + 1) : 0;
                node->m_height = rh;
            }
            cur->m_left = NULL;
            cur->m_parent = NULL;
            cur->m_height = 0;
            *outParent = parent;
            return cur;
        }
        do {
            parent = cur;
            cur = cur->m_right;
        } while (cur->m_right != NULL);

        T* l = cur->m_left;
        parent->m_right = l;
        if (l != NULL) {
            l->m_parent = parent;
            parent->m_height = parent->m_right->m_height + 1;
            if (parent->m_left != NULL && parent->m_height <= parent->m_left->m_height) {
                parent->m_height = parent->m_left->m_height + 1;
            }
        } else {
            uint32_t lh = (parent->m_left != NULL) ? (parent->m_left->m_height + 1) : 0;
            parent->m_height = lh;
        }
        cur->m_left = NULL;
        cur->m_parent = NULL;
        *outParent = parent;
        return cur;
    }

    static T* Balance(T* node);
    static T* ExtractMinRight(T* node, T** outParent);
    static T* ExtractMaxLeft(T* node, T** outParent);

    __forceinline void InsertImpl(T* node) {
        T* cur = m_root;
        if (cur == NULL) {
            m_root = node;
            return;
        }
        uint32_t key = node->m_key;
        for (;;) {
            uint32_t curKey = cur->m_key;
            int32_t cmp = (key == curKey) ? 0 : ((key > curKey) ? 1 : -1);
            if (cmp < 0) {
                T* next = cur->m_left;
                if (next == NULL) {
                    cur->m_left = node;
                    cur->m_height = (cur->m_right != NULL) ? (cur->m_right->m_height + 1) : 1;
                    break;
                }
                cur = next;
            } else {
                T* next = cur->m_right;
                if (next == NULL) {
                    cur->m_right = node;
                    cur->m_height = (cur->m_left != NULL) ? (cur->m_left->m_height + 1) : 1;
                    break;
                }
                cur = next;
            }
        }
        node->m_parent = cur;

        do {
            T* parent = cur->m_parent;
            if (parent != NULL) {
                if (parent->m_left == cur) {
                    T* bal = Balance(cur);
                    parent->m_left = bal;
                    uint32_t h = bal->m_height + 1;
                    parent->m_height = h;
                    T* sib = parent->m_right;
                    if (sib != NULL && h <= sib->m_height) {
                        parent->m_height = sib->m_height + 1;
                    }
                } else if (parent->m_right == cur) {
                    T* bal = Balance(cur);
                    parent->m_right = bal;
                    uint32_t h = bal->m_height + 1;
                    parent->m_height = h;
                    T* sib = parent->m_left;
                    if (sib != NULL && h <= sib->m_height) {
                        parent->m_height = sib->m_height + 1;
                    }
                }
            } else {
                m_root = Balance(cur);
            }
            cur = parent;
        } while (cur != NULL);
    }

    __forceinline void RemoveImpl(T* target) {
        T* cur = m_root;
        T* parent = NULL;
        while (cur != NULL) {
            if (cur == target) {
                if (cur->m_left == NULL && cur->m_right == NULL) {
                    if (parent != NULL) {
                        if (parent->m_left == cur) {
                            T* sib = parent->m_right;
                            parent->m_left = NULL;
                            parent->m_height = (sib != NULL) ? (sib->m_height + 1) : 0;
                            cur->m_parent = NULL;
                        } else {
                            T* sib = parent->m_left;
                            parent->m_right = NULL;
                            parent->m_height = (sib != NULL) ? (sib->m_height + 1) : 0;
                            cur->m_parent = NULL;
                        }
                    } else {
                        m_root = NULL;
                    }
                } else {
                    uint32_t lh = (cur->m_left != NULL) ? (cur->m_left->m_height + 1) : 0;
                    uint32_t rh = (cur->m_right != NULL) ? (cur->m_right->m_height + 1) : 0;
                    T* startParent = NULL;
                    T* rep;
                    if (lh > rh) {
                        rep = ExtractMaxLeft(cur, &startParent);
                    } else {
                        rep = ExtractMinRight(cur, &startParent);
                    }
                    rep->m_left = cur->m_left;
                    if (rep->m_left != NULL) {
                        rep->m_left->m_parent = rep;
                    }
                    rep->m_right = cur->m_right;
                    if (rep->m_right != NULL) {
                        rep->m_right->m_parent = rep;
                    }
                    rep->m_height = cur->m_height;
                    if (parent != NULL) {
                        if (parent->m_left == cur) {
                            parent->m_left = rep;
                        } else {
                            parent->m_right = rep;
                        }
                        rep->m_parent = parent;
                        cur->m_parent = NULL;
                    } else {
                        m_root = rep;
                    }
                    if (startParent == cur) {
                        if (parent != NULL) {
                            uint32_t h = (parent->m_left != NULL) ? (parent->m_left->m_height + 1) : 0;
                            parent->m_height = h;
                            if (parent->m_right != NULL && h <= parent->m_right->m_height) {
                                parent->m_height = parent->m_right->m_height + 1;
                            }
                        }
                    } else {
                        parent = startParent;
                    }
                }
                target->m_right = NULL;
                target->m_left = NULL;
                target->m_height = 0;

                if (parent != NULL) {
                    do {
                        T* gp = parent->m_parent;
                        if (gp != NULL) {
                            if (gp->m_left == parent) {
                                T* bal = Balance(parent);
                                gp->m_left = bal;
                                uint32_t h = bal->m_height + 1;
                                gp->m_height = h;
                                T* sib = gp->m_right;
                                if (sib != NULL && h <= sib->m_height) {
                                    gp->m_height = sib->m_height + 1;
                                }
                            } else if (gp->m_right == parent) {
                                T* bal = Balance(parent);
                                gp->m_right = bal;
                                uint32_t h = bal->m_height + 1;
                                gp->m_height = h;
                                T* sib = gp->m_left;
                                if (sib != NULL && h <= sib->m_height) {
                                    gp->m_height = sib->m_height + 1;
                                }
                            }
                        } else {
                            m_root = Balance(parent);
                        }
                        parent = gp;
                    } while (parent != NULL);
                }
                return;
            }
            parent = cur;
            uint32_t k1 = target->m_key;
            uint32_t k2 = cur->m_key;
            int32_t cmp = (k1 == k2) ? 0 : ((k1 > k2) ? 1 : -1);
            if (cmp < 0) {
                cur = cur->m_left;
            } else {
                cur = cur->m_right;
            }
        }
    }

    void Insert(T* node);
    void Remove(T* target);
};

template <typename T>
class AvlTree : public AvlTreeBase<T> {
public:
    AvlTree() {}
    virtual ~AvlTree() {}
};

// ============================================================================
// Intrusive AVL Multi-Tree (duplicate chain at +0x28, key +0x30, val +0x38, ref +0x40)
// ============================================================================

struct AliasTableData {
    uint8_t pad_00[0x0c];
    uint32_t count;     // +0x0c
    uint32_t tableOff;  // +0x10
};

struct AliasEntry {
    uint32_t srcId;
    uint32_t dstId;
};

struct AliasNode : public IntrusiveNode<AliasNode> {
    AliasTableData* m_data; // +0x18
};

template <typename T>
class AvlMultiNodeLinks : public AvlNodeLinks<T> {
public:
    T* m_dupNext;           // +0x28

    AvlMultiNodeLinks() : AvlNodeLinks<T>(), m_dupNext(NULL) {}
    virtual ~AvlMultiNodeLinks() {}
};

template <typename T>
class AvlMultiNode : public AvlMultiNodeLinks<T> {
public:
    uint32_t m_key;         // +0x30
    uint32_t m_pad34;       // +0x34
    void* m_value;          // +0x38
    volatile LONG m_refCount; // +0x40
    uint32_t m_pad44;       // +0x44

    AvlMultiNode()
        : AvlMultiNodeLinks<T>()
        , m_key(0), m_value(NULL), m_refCount(0) {}
    AvlMultiNode(uint32_t key, void* val)
        : AvlMultiNodeLinks<T>()
        , m_key(key), m_value(val), m_refCount(0) {}
    virtual ~AvlMultiNode() {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}
};

template <typename T>
class AvlMultiTreeBase {
public:
    T* m_root;              // +0x08

    AvlMultiTreeBase() : m_root(NULL) {}
    virtual ~AvlMultiTreeBase() {}

    // explicit specializations in ktsl2_engine_core.cpp (0x140355cb0 .. 0x140359db0)
    static __declspec(noinline) T* RotateLeft(T* node);

    // explicit specializations in ktsl2_engine_core.cpp (0x140355cb0 .. 0x140359db0)
    static __declspec(noinline) T* RotateRight(T* node);

    // explicit specializations in ktsl2_engine_core.cpp (0x140355cb0 .. 0x140359db0)
    static __declspec(noinline) T* RotateLR(T* node);

    // explicit specializations in ktsl2_engine_core.cpp (0x140355cb0 .. 0x140359db0)
    static __declspec(noinline) T* RotateRL(T* node);

    static __forceinline T* BalanceImpl(T* node) {
        T* left = node->m_left;
        int32_t lh = (left != NULL) ? (int32_t)(left->m_height + 1) : 0;
        T* right = node->m_right;
        int32_t rh = (right != NULL) ? (int32_t)(right->m_height + 1) : 0;
        int32_t diff = rh - lh;
        if (diff >= 2) {
            int32_t rlh = (right->m_left != NULL) ? (int32_t)(right->m_left->m_height + 1) : 0;
            int32_t rrh = (right->m_right != NULL) ? (int32_t)(right->m_right->m_height + 1) : 0;
            if (rrh - rlh >= 0) return RotateLeft(node);
            return RotateRL(node);
        }
        if (diff <= -2) {
            int32_t llh = (left->m_left != NULL) ? (int32_t)(left->m_left->m_height + 1) : 0;
            int32_t lrh = (left->m_right != NULL) ? (int32_t)(left->m_right->m_height + 1) : 0;
            if (lrh - llh <= 0) return RotateRight(node);
            return RotateLR(node);
        }
        return node;
    }

    static __forceinline T* ExtractMinRightImpl(T* node, T** outParent) {
        T* cur = node->m_right;
        T* parent = node;
        if (cur->m_left == NULL) {
            T* r = cur->m_right;
            node->m_right = r;
            if (r != NULL) {
                r->m_parent = node;
                node->m_height = node->m_right->m_height + 1;
                if (node->m_left != NULL && node->m_height <= node->m_left->m_height) node->m_height = node->m_left->m_height + 1;
            } else {
                uint32_t lh = (node->m_left != NULL) ? (node->m_left->m_height + 1) : 0;
                node->m_height = lh;
            }
            cur->m_right = NULL;
            cur->m_parent = NULL;
            cur->m_height = 0;
            *outParent = parent;
            return cur;
        }
        do {
            parent = cur;
            cur = cur->m_left;
        } while (cur->m_left != NULL);
        T* r = cur->m_right;
        parent->m_left = r;
        if (r != NULL) {
            r->m_parent = parent;
            parent->m_height = parent->m_left->m_height + 1;
            if (parent->m_right != NULL && parent->m_height <= parent->m_right->m_height) parent->m_height = parent->m_right->m_height + 1;
        } else {
            uint32_t rh = (parent->m_right != NULL) ? (parent->m_right->m_height + 1) : 0;
            parent->m_height = rh;
        }
        cur->m_right = NULL;
        cur->m_parent = NULL;
        *outParent = parent;
        return cur;
    }

    static __forceinline T* ExtractMaxLeftImpl(T* node, T** outParent) {
        T* cur = node->m_left;
        T* parent = node;
        if (cur->m_right == NULL) {
            T* l = cur->m_left;
            node->m_left = l;
            if (l != NULL) {
                l->m_parent = node;
                node->m_height = node->m_left->m_height + 1;
                if (node->m_right != NULL && node->m_height <= node->m_right->m_height) node->m_height = node->m_right->m_height + 1;
            } else {
                uint32_t rh = (node->m_right != NULL) ? (node->m_right->m_height + 1) : 0;
                node->m_height = rh;
            }
            cur->m_left = NULL;
            cur->m_parent = NULL;
            cur->m_height = 0;
            *outParent = parent;
            return cur;
        }
        do {
            parent = cur;
            cur = cur->m_right;
        } while (cur->m_right != NULL);
        T* l = cur->m_left;
        parent->m_right = l;
        if (l != NULL) {
            l->m_parent = parent;
            parent->m_height = parent->m_right->m_height + 1;
            if (parent->m_left != NULL && parent->m_height <= parent->m_left->m_height) parent->m_height = parent->m_left->m_height + 1;
        } else {
            uint32_t lh = (parent->m_left != NULL) ? (parent->m_left->m_height + 1) : 0;
            parent->m_height = lh;
        }
        cur->m_left = NULL;
        cur->m_parent = NULL;
        *outParent = parent;
        return cur;
    }

    static T* Balance(T* node);
    static T* ExtractMinRight(T* node, T** outParent);
    static T* ExtractMaxLeft(T* node, T** outParent);

    __forceinline void InsertImpl(T* node, bool replaceFront) {
        T* cur = m_root;
        if (cur == NULL) {
            m_root = node;
            return;
        }
        uint32_t key = node->m_key;
        bool wentLeft = false;
        for (;;) {
            uint32_t curKey = cur->m_key;
            int32_t cmp = (key == curKey) ? 0 : ((key > curKey) ? 1 : -1);
            if (cmp == 0) {
                if (replaceFront) {
                    node->m_dupNext = cur;
                    T* parent = cur->m_parent;
                    node->m_parent = parent;
                    if (parent != NULL) {
                        if (wentLeft) {
                            parent->m_left = node;
                        } else {
                            parent->m_right = node;
                        }
                    } else {
                        m_root = node;
                    }
                    node->m_left = cur->m_left;
                    if (node->m_left != NULL) {
                        node->m_left->m_parent = node;
                    }
                    node->m_right = cur->m_right;
                    if (node->m_right != NULL) {
                        node->m_right->m_parent = node;
                    }
                    node->m_height = cur->m_height;
                    cur->m_right = NULL;
                    cur->m_left = NULL;
                    cur->m_parent = NULL;
                    cur->m_height = 0;
                } else {
                    while (cur->m_dupNext != NULL) {
                        cur = cur->m_dupNext;
                    }
                    cur->m_dupNext = node;
                }
                return;
            }
            if (cmp < 0) {
                T* next = cur->m_left;
                if (next == NULL) {
                    cur->m_left = node;
                    cur->m_height = (cur->m_right != NULL) ? (cur->m_right->m_height + 1) : 1;
                    break;
                }
                cur = next;
                wentLeft = true;
            } else {
                T* next = cur->m_right;
                if (next == NULL) {
                    cur->m_right = node;
                    cur->m_height = (cur->m_left != NULL) ? (cur->m_left->m_height + 1) : 1;
                    break;
                }
                cur = next;
                wentLeft = false;
            }
        }
        node->m_parent = cur;

        do {
            T* parent = cur->m_parent;
            if (parent != NULL) {
                if (parent->m_left == cur) {
                    T* bal = Balance(cur);
                    parent->m_left = bal;
                    uint32_t h = bal->m_height + 1;
                    parent->m_height = h;
                    T* sib = parent->m_right;
                    if (sib != NULL && h <= sib->m_height) {
                        parent->m_height = sib->m_height + 1;
                    }
                } else if (parent->m_right == cur) {
                    T* bal = Balance(cur);
                    parent->m_right = bal;
                    uint32_t h = bal->m_height + 1;
                    parent->m_height = h;
                    T* sib = parent->m_left;
                    if (sib != NULL && h <= sib->m_height) {
                        parent->m_height = sib->m_height + 1;
                    }
                }
            } else {
                m_root = Balance(cur);
            }
            cur = parent;
        } while (cur != NULL);
    }

    __forceinline void RemoveNodeImpl(T* parent, T* bucketHead, T* target) {
        if (bucketHead != target) {
            T* prev = bucketHead;
            do {
                T* next = prev->m_dupNext;
                if (next == target) {
                    prev->m_dupNext = target->m_dupNext;
                    target->m_dupNext = NULL;
                    break;
                }
                prev = next;
            } while (prev != NULL);
        } else if (bucketHead->m_dupNext != NULL) {
            T* next = bucketHead->m_dupNext;
            next->m_parent = parent;
            next->m_left = bucketHead->m_left;
            if (next->m_left != NULL) {
                next->m_left->m_parent = next;
            }
            next->m_right = bucketHead->m_right;
            if (next->m_right != NULL) {
                next->m_right->m_parent = next;
            }
            if (parent != NULL) {
                if (parent->m_left == bucketHead) {
                    parent->m_left = next;
                } else {
                    parent->m_right = next;
                }
            } else {
                m_root = next;
            }
            next->m_height = bucketHead->m_height;
            bucketHead->m_dupNext = NULL;
            bucketHead->m_parent = NULL;
        } else if (bucketHead->m_left == NULL && bucketHead->m_right == NULL) {
            if (parent != NULL) {
                if (parent->m_left == bucketHead) {
                    T* sib = parent->m_right;
                    parent->m_left = NULL;
                    parent->m_height = (sib != NULL) ? (sib->m_height + 1) : 0;
                    bucketHead->m_parent = NULL;
                } else {
                    T* sib = parent->m_left;
                    parent->m_right = NULL;
                    parent->m_height = (sib != NULL) ? (sib->m_height + 1) : 0;
                    bucketHead->m_parent = NULL;
                }
            } else {
                m_root = NULL;
            }
        } else {
            uint32_t lh = (bucketHead->m_left != NULL) ? (bucketHead->m_left->m_height + 1) : 0;
            uint32_t rh = (bucketHead->m_right != NULL) ? (bucketHead->m_right->m_height + 1) : 0;
            T* startParent = NULL;
            T* rep;
            if (lh > rh) {
                rep = ExtractMaxLeft(bucketHead, &startParent);
            } else {
                rep = ExtractMinRight(bucketHead, &startParent);
            }
            rep->m_left = bucketHead->m_left;
            if (rep->m_left != NULL) {
                rep->m_left->m_parent = rep;
            }
            rep->m_right = bucketHead->m_right;
            if (rep->m_right != NULL) {
                rep->m_right->m_parent = rep;
            }
            rep->m_height = bucketHead->m_height;
            if (parent != NULL) {
                if (parent->m_left == bucketHead) {
                    parent->m_left = rep;
                } else {
                    parent->m_right = rep;
                }
                rep->m_parent = parent;
                bucketHead->m_parent = NULL;
            } else {
                m_root = rep;
            }
            if (startParent == bucketHead) {
                if (parent != NULL) {
                    uint32_t h = (parent->m_left != NULL) ? (parent->m_left->m_height + 1) : 0;
                    parent->m_height = h;
                    if (parent->m_right != NULL && h <= parent->m_right->m_height) {
                        parent->m_height = parent->m_right->m_height + 1;
                    }
                }
            } else {
                parent = startParent;
            }
        }
        target->m_right = NULL;
        target->m_left = NULL;
        target->m_height = 0;

        if (parent != NULL) {
            do {
                T* gp = parent->m_parent;
                if (gp != NULL) {
                    if (gp->m_left == parent) {
                        T* bal = Balance(parent);
                        gp->m_left = bal;
                        uint32_t h = bal->m_height + 1;
                        gp->m_height = h;
                        T* sib = gp->m_right;
                        if (sib != NULL && h <= sib->m_height) {
                            gp->m_height = sib->m_height + 1;
                        }
                    } else if (gp->m_right == parent) {
                        T* bal = Balance(parent);
                        gp->m_right = bal;
                        uint32_t h = bal->m_height + 1;
                        gp->m_height = h;
                        T* sib = gp->m_left;
                        if (sib != NULL && h <= sib->m_height) {
                            gp->m_height = sib->m_height + 1;
                        }
                    }
                } else {
                    m_root = Balance(parent);
                }
                parent = gp;
            } while (parent != NULL);
        }
    }

    __forceinline T* RemoveByKeyAndValImpl(uint32_t key, void* val) {
        T* parent = NULL;
        T* cur = m_root;
        while (cur != NULL) {
            if (cur->m_key == key) {
                T* it = cur;
                do {
                    if (it->m_value == val) {
                        RemoveNode(parent, cur, it);
                        return it;
                    }
                    it = it->m_dupNext;
                } while (it != NULL);
                return NULL;
            }
            parent = cur;
            if (cur->m_key > key) {
                cur = cur->m_left;
            } else {
                cur = cur->m_right;
            }
        }
        return NULL;
    }

    __forceinline bool RemoveByPtrImpl(T* node) {
        T* cur = m_root;
        T* parent = NULL;
        uint32_t key = node->m_key;
        while (cur != NULL) {
            if (cur->m_key == key) {
                T* it = cur;
                do {
                    if (it == node) {
                        RemoveNode(parent, cur, it);
                        return true;
                    }
                    it = it->m_dupNext;
                } while (it != NULL);
                return false;
            }
            parent = cur;
            if (cur->m_key > key) {
                cur = cur->m_left;
            } else {
                cur = cur->m_right;
            }
        }
        return false;
    }

    static __forceinline T* FindInTreeImpl(T* root, uint32_t key) {
        T* cur = root;
        while (cur != NULL) {
            uint32_t k = cur->m_key;
            if (k == key) {
                return cur;
            }
            if (key < k) {
                cur = cur->m_left;
            } else {
                cur = cur->m_right;
            }
        }
        return NULL;
    }

    __forceinline T* FindWithAliasImpl(uint32_t key, IntrusiveList<AliasNode>* aliases) {
        T* root = m_root;
        T* cur = FindInTreeImpl(root, key);
        if (cur != NULL) {
            return cur;
        }
        AliasNode* an = aliases->m_head;
        while (an != NULL) {
            AliasTableData* tbl = an->m_data;
            uint32_t i = 0;
            AliasEntry* entries = (AliasEntry*)((uint8_t*)tbl + tbl->tableOff);
            uint32_t cnt = tbl->count;
            for (; i < cnt; ++i, ++entries) {
                if (entries->srcId == key) {
                    uint32_t mapped = entries->dstId;
                    if (mapped != 0) {
                        while (root != NULL) {
                            uint32_t nk = root->m_key;
                            if (nk == mapped) {
                                goto done;
                            }
                            if (mapped < nk) {
                                root = root->m_left;
                            } else {
                                root = root->m_right;
                            }
                        }
                        goto not_found;
                    }
                    break;
                }
            }
            an = an->m_next;
        }
    not_found:
        root = NULL;
    done:
        return root;
    }

    static __forceinline void ClearSubtreeImpl(T* node) {
        while (node->m_dupNext != NULL) {
            T* dup = node->m_dupNext;
            node->m_dupNext = dup->m_dupNext;
            dup->m_dupNext = NULL;
            _InterlockedDecrement(&dup->m_refCount);
            dup->~T();
        }
        if (node->m_left != NULL) {
            T* left = node->m_left;
            ClearSubtree(left);
            _InterlockedDecrement(&left->m_refCount);
            left->~T();
            node->m_left = NULL;
        }
        if (node->m_right != NULL) {
            T* right = node->m_right;
            ClearSubtree(right);
            _InterlockedDecrement(&right->m_refCount);
            right->~T();
            node->m_right = NULL;
        }
    }

    void Insert(T* node, bool replaceFront);
    void RemoveNode(T* parent, T* bucketHead, T* target);
    T* RemoveByKeyAndVal(uint32_t key, void* val);
    bool RemoveByPtr(T* node);
    T* FindWithAlias(uint32_t key, IntrusiveList<AliasNode>* aliases);
    static void ClearSubtree(T* node);
};

template <typename T>
class AvlMultiTree : public AvlMultiTreeBase<T> {
public:
    AvlMultiTree() {}
    virtual ~AvlMultiTree() {}
};

// ============================================================================
// Helper & Domain Classes (sizes verified against disassembly)
// ============================================================================

// FadeController / ParamCurve (VT 0x1405c5e60, size 0x20)
class ParamCurve {
public:
    float m_cur;        // +0x08
    float m_start;      // +0x0c
    float m_target;     // +0x10
    uint32_t m_elapsed; // +0x14
    uint32_t m_duration;// +0x18
    uint32_t m_pad1c;   // +0x1c

    // One ctor with a default argument: arrays of ParamCurve construct through its default-ctor closure, which is
    // 0x140309c60 (compiler-generated, no line info, so no marker; check_match compares it by code)
    explicit ParamCurve(float initVal = 0.0f)
        : m_cur(initVal), m_start(initVal), m_target(initVal), m_elapsed(0), m_duration(0) {}
    void SetImmediate(float v) {
        m_target = v;
        m_start = v;
        m_cur = v;
        m_elapsed = 0;
        m_duration = 0;
    }
    virtual ~ParamCurve() {}
    virtual float Step(uint32_t deltaSamples); // [1] +0x08 -> OwnerRampLinear::Step (0x1403755a0)
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}
};
static_assert(sizeof(ParamCurve) == 0x20, "ParamCurve size");

struct FadeArray8 {
    ParamCurve m_curves[8]; // +0x00..+0xFF

    explicit FadeArray8(const float* initVals); // 0x140307ef0
};
static_assert(sizeof(FadeArray8) == 0x100, "FadeArray8 size");

// VoiceChannelState (ctor 0x140305460, size 0x178)
struct ChannelSlot36 {
    uint32_t m_state;   // +0x00
    uint64_t m_q04;     // +0x04 (unaligned in 0x24 stride -> stored as 4x uint64 from +4)
    uint64_t m_q0c;     // +0x0c
    uint64_t m_q14;     // +0x14
    uint64_t m_q1c;     // +0x1c
};
struct VoiceChannelState {
    uint32_t m_f00;         // +0x00
    uint8_t m_f04;          // +0x04
    uint8_t m_pad05[3];     // +0x05
    uint64_t m_f08;         // +0x08
    uint64_t m_f10;         // +0x10
    uint32_t m_f18;         // +0x18
    float m_f1c;            // +0x1c (1.0f)
    float m_gains[8];       // +0x20..+0x3f (1.0f)
    float m_f40;            // +0x40 (1.0f)
    uint32_t m_f44;         // +0x44
    uint64_t m_f48;         // +0x48
    uint32_t m_f50;         // +0x50
    uint32_t m_slots[8][9]; // +0x54..+0x173 (8 * 0x24 = 0x120)
    uint32_t m_pad174;      // +0x174

    VoiceChannelState(); // 0x140305460
};
static_assert(sizeof(VoiceChannelState) == 0x178, "VoiceChannelState size");

// IdRingMap (ctor 0x140305510, size 0x20 header + inline arrays)
struct IdRingMap {
    uint32_t m_capacity;    // +0x00
    uint32_t m_pad04;       // +0x04
    uint32_t* m_keys;       // +0x08
    float* m_vals;          // +0x10
    uint32_t m_count;       // +0x18
    uint32_t m_pad1c;       // +0x1c

    __declspec(noinline) explicit IdRingMap(uint32_t capacity); // 0x140305510 (never inlined in the original: 8 call sites call it)
};
static_assert(sizeof(IdRingMap) == 0x20, "IdRingMap size");

// Zero16 (ctor 0x140305580, size 0x10)
struct Zero16 {
    uint64_t m_a;
    uint64_t m_b;

    Zero16(); // 0x140305580
};
static_assert(sizeof(Zero16) == 0x10, "Zero16 size");

// SoundPlayerImpl (VT 0x1405c5e78, size 0x2F0; dtor 0x140309500)
struct SoundPlayerImpl {
    uint8_t m_data08[0x1a0];    // +0x08..+0x1a7
    ParamCurve m_curve0;        // +0x1a8..+0x1c7
    ParamCurve m_curve1;        // +0x1c8..+0x1e7
    ParamCurve m_curve2;        // +0x1e8..+0x207
    ParamCurve m_curve3;        // +0x208..+0x227
    uint8_t m_data228[0x28];    // +0x228..+0x24f
    ParamCurve m_curve4;        // +0x250..+0x26f
    uint8_t m_data270[0x80];    // +0x270..+0x2ef

    SoundPlayerImpl() {}
    SoundPlayerImpl(
        uint8_t* trackBusBuf,
        RefCountedAsset* asset,
        const SoundParamDesc* paramDesc,
        void* tag10,
        uint32_t trackCount,
        const uint8_t* initTrackMap,
        float f0c,
        float f14,
        float f1c,
        float f24,
        RefCountedAsset* p30,
        SoundOwnerSub278* p38,
        float fB8,
        uint32_t uB0,
        void* p48,
        uint32_t initFlags,
        uint32_t optBC,
        uint32_t u20); // 0x140392ab0
    SoundPlayerImpl(
        uint8_t* trackBusBuf,
        uint32_t soundType,
        void* tag10,
        uint32_t trackCount,
        const uint8_t* initTrackMap,
        float f0c,
        float f14,
        float f1c,
        float f24,
        RefCountedAsset* p30,
        SoundOwnerSub278* p38,
        float fB8,
        void* p48,
        uint32_t initFlags,
        uint32_t optBC,
        uint32_t u20); // 0x140392f60
    virtual ~SoundPlayerImpl();                                     // [0] +0x00 (0x140309500)
    virtual void UpdateSnapshotVfn();                               // [1] +0x08 -> UpdateSnapshot (0x140394690)
    virtual void SetParam(uint32_t id, float val) = 0;              // [2] +0x10 (_purecall; def in ktsl2_dsp_filters)
    virtual int32_t DispatchVfn38(uint32_t a1) = 0;                 // [3] +0x18 (_purecall; def in ktsl2_dsp_filters)
    virtual int8_t OnChildRemoved(SoundPlayerImpl* child);          // [4] +0x20 (0x140350220)
    virtual int32_t GetPlaybackPos(float* out1, uint32_t* out2) = 0;// [5] +0x28 (_purecall; def in ktsl2_dsp_filters)
    virtual int32_t GetPlaybackSample(uint32_t* out1) = 0;          // [6] +0x30 (_purecall; def in ktsl2_dsp_filters)
    void UpdateSnapshot();                                          // 0x140394690
    void GetSnapshot(void* out) const;                              // 0x1403937e0
};
static_assert(sizeof(SoundPlayerImpl) == 0x2f0, "SoundPlayerImpl size");

// ============================================================================
// 10 AvlMultiTree Node Types (for SoundEngineBase +0x430, +0x528..+0x5c8)
// ============================================================================

struct MultiNode0 : public AvlMultiNode<MultiNode0> {   // +0x568 (size 0x48)
    MultiNode0() {}
    MultiNode0(uint32_t key, const void* desc) : AvlMultiNode<MultiNode0>(key, const_cast<void*>(desc)) {}
    virtual ~MultiNode0() {}
};
struct MultiNode1 : public AvlMultiNode<MultiNode1> {   // +0x430 (FadeController / CategoryWorkNode, size 0xa0)
    uint32_t m_id48;        // +0x48
    float m_baseScale4c;    // +0x4c
    ParamCurve m_curve50;   // +0x50..+0x6f
    float m_cachedVol70;    // +0x70
    uint32_t m_f74;         // +0x74
    uint32_t m_f78;         // +0x78
    float m_targetVol7c;    // +0x7c
    uint32_t m_pad80;       // +0x80
    uint32_t m_f84;         // +0x84
    uint32_t m_f88;         // +0x88
    float m_activeVol8c;    // +0x8c
    uint32_t m_pad90;       // +0x90
    uint16_t m_flags94;     // +0x94
    uint16_t m_pad96;       // +0x96
    float m_outVol98;       // +0x98
    float m_outVol9c;       // +0x9c

    MultiNode1() {}
    MultiNode1(uint32_t key, uint32_t idx, float f4, float f8)
        : AvlMultiNode<MultiNode1>(key, NULL)
        , m_id48(idx)
        , m_baseScale4c(f8)
        , m_curve50(f4)
        , m_cachedVol70(f4)
        , m_f74(0)
        , m_f78(0)
        , m_targetVol7c(f4)
        , m_f84(0)
        , m_f88(0)
        , m_activeVol8c(f4)
        , m_flags94(1)
        , m_outVol98(f4 * f8)
        , m_outVol9c(f4 * f8) {}
    virtual ~MultiNode1() {}
};
static_assert(sizeof(MultiNode1) == 0xa0, "MultiNode1 size");

struct MultiNode2 : public AvlMultiNode<MultiNode2> {   // +0x538 (BankEntryNode, ctor 0x140305590, size 0x58)
    void* m_bankOwner;      // +0x48
    uint32_t m_subCount;    // +0x50
    uint32_t m_pad54;       // +0x54

    uint8_t* Slots() { return reinterpret_cast<uint8_t*>(this + 1); }
    const uint8_t* Slots() const { return reinterpret_cast<const uint8_t*>(this + 1); }

    MultiNode2() {}
    MultiNode2(void* bankOwner, void* desc, uint32_t subCount); // 0x140305590
    virtual ~MultiNode2() {}
};
static_assert(sizeof(MultiNode2) == 0x58, "MultiNode2 size");

struct MultiNode3 : public AvlMultiNode<MultiNode3> {   // +0x528 (SoundBankNode, ctor 0x1403068f0, size 0x70)
    uint8_t m_flag48;       // +0x48
    uint8_t m_pad49[3];     // +0x49
    uint32_t m_f4c;         // +0x4c
    float m_f50;            // +0x50
    uint32_t m_f54;         // +0x54
    uint32_t m_f58;         // +0x58
    uint32_t m_pad5c;       // +0x5c
    uint8_t* m_arr0;        // +0x60
    uint8_t* m_arr1;        // +0x68

    MultiNode3() {}
    MultiNode3(void* desc, uint32_t f4c, float f50, uint32_t f54, uint8_t* arrBuf, uint8_t flag48); // 0x1403068f0
    virtual ~MultiNode3() {}
};
static_assert(sizeof(MultiNode3) == 0x70, "MultiNode3 size");

struct MultiNode4 : public AvlMultiNode<MultiNode4> {   // +0x558
    virtual ~MultiNode4() {}
};
struct MultiNode5 : public AvlMultiNode<MultiNode5> {   // +0x548 (size 0x50)
    void* m_bankOwner;      // +0x48
    MultiNode5() {}
    MultiNode5(uint32_t key, const void* desc, void* bank)
        : AvlMultiNode<MultiNode5>(key, const_cast<void*>(desc)), m_bankOwner(bank) {}
    virtual ~MultiNode5() {}
};
static_assert(sizeof(MultiNode5) == 0x50, "MultiNode5 size");

struct MultiNode6 : public AvlMultiNode<MultiNode6> {   // +0x598 (size 0x50)
    void* m_bankOwner;      // +0x48
    MultiNode6() {}
    MultiNode6(uint32_t key, const void* desc, void* bank)
        : AvlMultiNode<MultiNode6>(key, const_cast<void*>(desc)), m_bankOwner(bank) {}
    virtual ~MultiNode6() {}
};
static_assert(sizeof(MultiNode6) == 0x50, "MultiNode6 size");

struct MultiNode7 : public AvlMultiNode<MultiNode7> {   // +0x5b8 (size 0x50)
    void* m_bankOwner;      // +0x48
    MultiNode7() {}
    MultiNode7(uint32_t key, const void* desc, void* bank)
        : AvlMultiNode<MultiNode7>(key, const_cast<void*>(desc)), m_bankOwner(bank) {}
    virtual ~MultiNode7() {}
};
static_assert(sizeof(MultiNode7) == 0x50, "MultiNode7 size");

struct MultiNode8 : public AvlMultiNode<MultiNode8> {   // +0x5c8 (size 0x48)
    MultiNode8() {}
    MultiNode8(uint32_t key, void* val) : AvlMultiNode<MultiNode8>(key, val) {}
    virtual ~MultiNode8() {}
};
static_assert(sizeof(MultiNode8) == 0x48, "MultiNode8 size");

struct MultiNode9 : public AvlMultiNode<MultiNode9> {   // +0x5a8 (size 0x50)
    void* m_bankOwner;      // +0x48
    MultiNode9() {}
    MultiNode9(uint32_t key, const void* desc, void* bank)
        : AvlMultiNode<MultiNode9>(key, const_cast<void*>(desc)), m_bankOwner(bank) {}
    virtual ~MultiNode9() {}
};
static_assert(sizeof(MultiNode9) == 0x50, "MultiNode9 size");

// ============================================================================
// 11 AvlTree Node Types & Domain Objects
// ============================================================================

// Tree0 (+0x988)
class TreeNode0 : public AvlNode<TreeNode0>, public IntrusiveNode<TreeNode0> {
public:
    virtual ~TreeNode0() {}
};

// Tree1 (+0x888)
class TreeNode1 : public AvlNode<TreeNode1>, public IntrusiveNode<TreeNode1> {
public:
    virtual ~TreeNode1() {}
};

// Tree2 (+0x7e8) - CategoryNode (dtor 0x1403089b0)
class CategoryChildNode : public IntrusiveNode<CategoryChildNode> {
public:
    void* m_owner18;        // +0x18
    uint32_t m_id20;        // +0x20
    uint8_t m_flag24;       // +0x24
    uint8_t m_flag25;       // +0x25
    uint16_t m_pad26;       // +0x26
    uint32_t m_ticks28;     // +0x28
    uint32_t m_ticks2c;     // +0x2c
    uint32_t m_f30;         // +0x30
    uint32_t m_pad34;       // +0x34
    void* m_f38;            // +0x38
    void* m_f40;            // +0x40

    CategoryChildNode() throw() {}
    CategoryChildNode(void* owner, uint32_t id, uint8_t flag, uint32_t ticks) throw()
        : m_owner18(owner), m_id20(id), m_flag24(flag), m_flag25(flag), m_pad26(0)
        , m_ticks28(ticks), m_ticks2c(ticks), m_f30(0), m_f38(NULL), m_f40(NULL) {}
    virtual ~CategoryChildNode() {}
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) throw() {}
    static void operator delete(void*) {}
};
static_assert(sizeof(CategoryChildNode) == 0x48, "CategoryChildNode size");

class TreeNode2 : public AvlNode<TreeNode2>, public IntrusiveNode<TreeNode2> {
public:
    MultiNode2* m_node;                         // +0x48
    uint32_t m_groupId;                         // +0x50
    uint32_t m_f54;                             // +0x54
    uint8_t m_f58;                              // +0x58
    IntrusiveList<CategoryChildNode> m_children;// +0x60..+0x7f
    TreeNode2() {}
    TreeNode2(uint32_t key, MultiNode2* node, uint32_t groupId)
        : AvlNode<TreeNode2>(key), m_node(node), m_groupId(groupId), m_f54(0), m_f58(0) {}
    virtual ~TreeNode2();                       // 0x1403089b0
};
static_assert(sizeof(TreeNode2) == 0x80, "TreeNode2 size");

// Tree3 (+0x978)
class TreeNode3 : public AvlNode<TreeNode3>, public IntrusiveNode<TreeNode3> {
public:
    virtual ~TreeNode3() {}
};

// Tree4 (+0x898) - Emitter3DBase (ctor 0x1403065d0, size 0x1b0)
struct EmitterSlot16 {
    uint64_t m_ptr;         // +0x00
    uint8_t m_flag;         // +0x08
    uint8_t m_pad[7];       // +0x09

    EmitterSlot16() : m_ptr(0), m_flag(0) {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(EmitterSlot16) == 0x10, "EmitterSlot16 size");

// Position / velocity / scale triple (pos = identity-w, vel = 0, scale = 1); ctor defined in ktsl2_engine_core.cpp
struct XformState3 {
    __m128 m_pos;           // +0x00
    __m128 m_vel;           // +0x10
    __m128 m_scale;         // +0x20

    XformState3();
};
static_assert(sizeof(XformState3) == 0x30, "XformState3 size");

struct EmitterStateBlock {
    uint32_t m_f00;         // +0x00
    uint32_t m_pad04;       // +0x04
    uint32_t m_f08;         // +0x08
    float m_f0c;            // +0x0c (1.0f)
    uint32_t m_f10;         // +0x10
    uint32_t m_f14;         // +0x14
    uint32_t m_pad18[2];    // +0x18..+0x1f
    XformState3 m_xf;       // +0x20..+0x4f
    EmitterSlot16* m_slots; // +0x50
    uint32_t m_slotCount;   // +0x58
    uint32_t m_pad5c;       // +0x5c

    __forceinline EmitterStateBlock(EmitterSlot16* slots, uint32_t slotCount)
        : m_f00(0), m_f08(0), m_f0c(1.0f), m_f10(0), m_f14(0), m_slots(slots), m_slotCount(slotCount) {
        for (uint32_t i = 0; i < m_slotCount; ++i) {
            new (&m_slots[i]) EmitterSlot16();
        }
    }
};
static_assert(sizeof(EmitterStateBlock) == 0x60, "EmitterStateBlock size");

class SoundZoneBase;  // ktsl2_dsp_mixer.h
class Emitter3DBase : public AvlNode<Emitter3DBase>, public IntrusiveNode<Emitter3DBase> {
public:
    uint32_t m_type;            // +0x48
    uint32_t m_f4c;             // +0x4c
    EmitterStateBlock m_state0; // +0x50..+0xaf
    EmitterStateBlock m_state1; // +0xb0..+0x10f
    ParamCurve m_curve;         // +0x110..+0x12f
    uint8_t m_flag130;          // +0x130
    uint8_t m_pad131[3];        // +0x131
    uint32_t m_f134;            // +0x134
    uint32_t m_f138;            // +0x138
    float m_f13c;               // +0x13c
    uint32_t m_f140;            // +0x140
    uint32_t m_f144;            // +0x144
    uint32_t m_pad148[2];       // +0x148..+0x14f
    XformState3 m_xf2;          // +0x150..+0x17f
    uint16_t m_f180;            // +0x180
    uint16_t m_pad182;          // +0x182
    uint32_t m_slotCount2;      // +0x184
    EmitterSlot16* m_slots2;    // +0x188
    uint64_t m_f190;            // +0x190
    uint64_t m_f198;            // +0x198
    uint64_t m_f1a0;            // +0x1a0
    uint64_t m_pad1a8;          // +0x1a8

    Emitter3DBase(uint32_t id, uint32_t type, void* memBuf, uint32_t slotCount, uint32_t f4c); // 0x1403065d0
    int32_t RemoveZone(SoundZoneBase* obj, bool immediate);                                         // 0x1404047a0 (ktsl2_dsp_mixer.cpp)
    virtual ~Emitter3DBase() {}                                                                     // [0]  +0x00
    virtual void CommitDirtyParams();                                                               // [1]  +0x08 (0x140404370)
    virtual void ApplyTransformParams();                                                            // [2]  +0x10 (0x1404028f0)
    virtual bool UpdateFadeAndParams();                                                             // [3]  +0x18 (0x1404025e0)
    virtual void UpdateFlag130();                                                                   // [4]  +0x20 (0x140341ac0)
    virtual void ComputeGainAndCutoff(float factor, float* outGain, float* outCutoff);              // [5]  +0x28 (0x140405630)
    virtual bool EvalPointInShape(uint32_t mask, const __m128* pt, float weight,
                                  float* outGain, float* outCutoff, bool* outMatch) = 0;            // [6]  +0x30
    virtual bool EvalObstructionSplit(const __m128* pA, const __m128* pB,
                                      float weight, float* g0, float* c0, float* g1, float* c1,
                                      float* g2, float* c2, float* outD0, float* outD1,
                                      float* outT0, float* outT1) = 0;                              // [7]  +0x38
    virtual bool EvalObstruction(const __m128* pA, const __m128* pB,
                                 float weight, float* outGain, float* outCutoff) = 0;               // [8]  +0x40
    virtual void EvalZoneAttenuation(const __m128* pt, float* outAll, float* outUnflagged);         // [9]  +0x48 (0x140405210)
    virtual float EvalZoneSpread(const __m128* pt);                                                 // [10] +0x50 (0x140405480)
    virtual bool GetBoundingSphere(__m128* outCenter, float* outRad) = 0;                           // [11] +0x58
    virtual float CalcDistanceToPoint(const __m128* pt) = 0;                                        // [12] +0x60
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}
};
static_assert(sizeof(Emitter3DBase) == 0x1b0, "Emitter3DBase size");

struct Mat4x4 {
    __m128 row[4];
};
static_assert(sizeof(Mat4x4) == 0x40, "Mat4x4 size");

const Mat4x4* GetDefaultEmitterMatrix(); // 0x140345ae0
const Mat4x4* GetDefaultListenerMatrix(); // 0x140345ba0

class Emitter3DPoint : public Emitter3DBase {
public:
    __m128 m_vec1b0;            // +0x1b0
    uint8_t m_f1c0;             // +0x1c0
    uint8_t m_f1c1;             // +0x1c1
    uint8_t m_f1c2;             // +0x1c2
    uint8_t m_pad1c3;           // +0x1c3
    uint32_t m_f1c4;            // +0x1c4
    uint32_t m_f1c8;            // +0x1c8
    uint32_t m_f1cc;            // +0x1cc
    Mat4x4 m_mat0;              // +0x1d0..+0x20f
    Mat4x4 m_mat1;              // +0x210..+0x24f
    uint64_t m_f250;            // +0x250
    uint64_t m_pad258;          // +0x258 (16B aligned because of __m128)

    Emitter3DPoint(uint32_t id, void* memBuf, const __m128* vec, uint32_t slotCount, uint32_t f4c); // 0x140305230
    virtual ~Emitter3DPoint() {}
    virtual void ApplyTransformParams();                                                            // [2]  +0x10 (0x140402820)
    virtual bool EvalPointInShape(uint32_t mask, const __m128* pt, float weight,
                                  float* outGain, float* outCutoff, bool* outMatch);                // [6]  +0x30 (0x140404a60)
    virtual bool EvalObstructionSplit(const __m128* pA, const __m128* pB,
                                      float weight, float* g0, float* c0, float* g1, float* c1,
                                      float* g2, float* c2, float* outD0, float* outD1,
                                      float* outT0, float* outT1);                                  // [7]  +0x38 (0x140405a80)
    virtual bool EvalObstruction(const __m128* pA, const __m128* pB,
                                 float weight, float* outGain, float* outCutoff);                   // [8]  +0x40 (0x140405c40)
    virtual bool GetBoundingSphere(__m128* outCenter, float* outRad);                               // [11] +0x58 (0x140405770)
    virtual float CalcDistanceToPoint(const __m128* pt);                                            // [12] +0x60 (0x140403060)
};
static_assert(offsetof(Emitter3DPoint, m_f250) == 0x250, "Emitter3DPoint::m_f250 offset");

class Emitter3DAmbient : public Emitter3DBase {
public:
    uint64_t m_f1b0;            // +0x1b0
    uint64_t m_f1b8;            // +0x1b8
    uint64_t m_f1c0;            // +0x1c0
    uint64_t m_f1c8;            // +0x1c8

    int32_t AddChild(Emitter3DBase* child);         // 0x140402a20 (ktsl2_dsp_mixer.cpp)
    int32_t RemoveChild(Emitter3DBase* child);      // 0x140404650 (ktsl2_dsp_mixer.cpp)
    Emitter3DAmbient(uint32_t id, uint32_t f4c); // 0x140305610
    virtual ~Emitter3DAmbient() {}
    virtual bool EvalPointInShape(uint32_t mask, const __m128* pt, float weight,
                                  float* outGain, float* outCutoff, bool* outMatch);                // [6]  +0x30 (0x140404bf0)
    virtual bool EvalObstructionSplit(const __m128* pA, const __m128* pB,
                                      float weight, float* g0, float* c0, float* g1, float* c1,
                                      float* g2, float* c2, float* outD0, float* outD1,
                                      float* outT0, float* outT1);                                  // [7]  +0x38 (0x140405d80)
    virtual bool EvalObstruction(const __m128* pA, const __m128* pB,
                                 float weight, float* outGain, float* outCutoff);                   // [8]  +0x40 (0x1404060b0)
    virtual float EvalZoneSpread(const __m128* pt);                                                 // [10] +0x50 (0x1404053f0)
    virtual bool GetBoundingSphere(__m128* outCenter, float* outRad);                               // [11] +0x58 (0x140331220)
    virtual float CalcDistanceToPoint(const __m128* pt);                                            // [12] +0x60 (0x140313e80)
};
static_assert(sizeof(Emitter3DAmbient) == 0x1d0, "Emitter3DAmbient size");

// Tree5 (+0x908) - Listener3DBase (ctor 0x1403069c0, size 0x150)
class Listener3DBase : public AvlNode<Listener3DBase>, public IntrusiveNode<Listener3DBase> {
public:
    uint32_t m_type;            // +0x48
    uint32_t m_f4c;             // +0x4c
    uint32_t m_f50;             // +0x50
    uint8_t m_pad54[0x0c];      // +0x54..+0x5f
    uint32_t m_f60;             // +0x60
    uint32_t m_pad64;           // +0x64
    uint64_t m_f68;             // +0x68
    XformState3 m_xf0;          // +0x70..+0x9f
    uint32_t m_fa0;             // +0xa0
    uint32_t m_pada4;           // +0xa4
    uint64_t m_fa8;             // +0xa8
    XformState3 m_xf1;          // +0xb0..+0xdf
    ParamCurve m_curve;         // +0xe0..+0xff
    uint8_t m_flag100;          // +0x100
    uint8_t m_pad101[3];        // +0x101
    uint32_t m_f104;            // +0x104
    uint32_t m_f108;            // +0x108
    uint32_t m_pad10c;          // +0x10c
    XformState3 m_xf2;          // +0x110..+0x13f
    uint16_t m_f140;            // +0x140
    uint8_t m_pad142[0x0e];     // +0x142..+0x14f

    Listener3DBase(uint32_t id, uint32_t type, uint32_t f4c); // 0x1403069c0
    virtual ~Listener3DBase() {}                                                                    // [0] +0x00
    virtual void CommitDirtyParams();                                                               // [1] +0x08 (0x14040f9d0)
    virtual void ApplyTransformParams();                                                            // [2] +0x10 (0x14040f6d0)
    virtual bool UpdateFadeAndParams();                                                             // [3] +0x18 (0x14040f490)
    virtual void UpdateFlag100();                                                                   // [4] +0x20 (0x140341b00)
    virtual bool GetBoundingSphere(__m128* outCenter, float* outRad) = 0;                           // [5] +0x28
    virtual float CalcDistanceToPoint(const __m128* pt) = 0;                                        // [6] +0x30
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}
};
static_assert(sizeof(Listener3DBase) == 0x150, "Listener3DBase size");

class Listener3D : public Listener3DBase {
public:
    __m128 m_vec150;            // +0x150
    uint8_t m_f160;             // +0x160
    uint8_t m_f161;             // +0x161
    uint16_t m_pad162;          // +0x162
    uint32_t m_f164;            // +0x164
    uint32_t m_f168;            // +0x168
    uint32_t m_f16c;            // +0x16c
    Mat4x4 m_mat0;              // +0x170..+0x1af
    Mat4x4 m_mat1;              // +0x1b0..+0x1ef
    float m_f1f0;               // +0x1f0 (-1.0f)
    uint32_t m_pad1f4[3];       // +0x1f4..+0x1ff

    Listener3D(uint32_t id, void* memBuf, const __m128* vec, uint32_t f4c); // 0x140305350
    virtual ~Listener3D() {}
    virtual void ApplyTransformParams();                                                            // [2] +0x10 (0x14040f600)
    virtual bool GetBoundingSphere(__m128* outCenter, float* outRad);                               // [5] +0x28 (0x14040fb20)
    virtual float CalcDistanceToPoint(const __m128* pt);                                            // [6] +0x30 (0x14040f730)
};
static_assert(offsetof(Listener3D, m_f1f0) == 0x1f0, "Listener3D::m_f1f0 offset");

// Tree6 (+0x9a8, +0x9b8, size 0x30, SDD 0x14030c870)
class TreeNode6 : public AvlNode<TreeNode6> {
public:
    explicit TreeNode6(uint32_t key = 0) throw() : AvlNode<TreeNode6>(key) {}
    virtual ~TreeNode6() {}
    static void* operator new(size_t, void* p) throw() { return p; }
    static void operator delete(void*, void*) throw() {}
    static void operator delete(void*) {}
};
static_assert(sizeof(TreeNode6) == 0x30, "TreeNode6 size");

// Tree7 (+0x858) - GroupNode (dtor 0x1403092d0, SDD 0x14030c970)
class GroupChildNode : public IntrusiveNode<GroupChildNode> {
public:
    virtual ~GroupChildNode() {}
};

class TreeNode7 : public AvlNode<TreeNode7>, public IntrusiveNode<TreeNode7> {
public:
    uint8_t m_pad48[0x10];                  // +0x48..+0x57
    IntrusiveList<GroupChildNode> m_list0;  // +0x58..+0x77
    IntrusiveList<GroupChildNode> m_list1;  // +0x78..+0x97
    virtual ~TreeNode7();                   // 0x1403092d0
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}
};

// Tree8 (+0x698) - SfxSoundInstance (ctor 0x140306b20, size 0x350)
class SfxSubNode : public AvlNode<SfxSubNode> {};
class SfxSoundInstance : public AvlNode<SfxSoundInstance>, public IntrusiveNode<SfxSoundInstance>, public SoundPlayerImpl {
public:
    uint16_t m_f338;                    // +0x338
    uint8_t m_pad33a[6];                // +0x33a
    AvlTreeBase<SfxSubNode> m_subTree;  // +0x340..+0x34f

    SfxSoundInstance(uint32_t id, void* asset, const void* paramDesc,
        void* tag10, uint32_t trackCount, const uint8_t* initTrackMap,
        float f0c, float f14, float f1c, float f24,
        void* p30, void* p38, float fB8, void* p48,
        uint32_t initFlags, uint32_t optBC, uint32_t u20); // 0x140306b20
    virtual ~SfxSoundInstance() {}
    // the player slots: defined in ktsl2_dsp_filters.cpp (its SoundOwner is this class)
    virtual void SetParam(uint32_t id, float val);                  // [2] 0x1403ad4c0
    virtual int32_t DispatchVfn38(uint32_t a1);                     // [3] 0x1403ad850
    virtual int32_t GetPlaybackPos(float* out1, uint32_t* out2);    // [5] 0x1403a6360
    virtual int32_t GetPlaybackSample(uint32_t* out1);              // [6] 0x1403a61c0
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}
};
static_assert(sizeof(SfxSoundInstance) == 0x350, "SfxSoundInstance size");

// Tree9 (+0x778) - MemorySoundInstance (ctors 0x1403077f0 / 0x140307a60, dtor 0x140309880, size 0x4d8)
class MemSubNode : public AvlNode<MemSubNode> {};
struct ChannelFadeBlock8 {
    uint32_t m_flag;        // +0x00
    float m_cur[8];         // +0x04..+0x23
    uint32_t m_aux[8];      // +0x24..+0x43
    ChannelFadeBlock8() : m_flag(0) {}
    explicit ChannelFadeBlock8(const float* initGains) : m_flag(0) {
        for (int i = 0; i < 8; ++i) {
            m_cur[i] = initGains[i];
            m_aux[i] = 0;
        }
    }
};
static_assert(sizeof(ChannelFadeBlock8) == 0x44, "ChannelFadeBlock8 size");

class MemorySoundInstance : public AvlNode<MemorySoundInstance>, public IntrusiveNode<MemorySoundInstance>, public SoundPlayerImpl {
public:
    uint8_t m_f338;                     // +0x338
    uint8_t m_pad339[3];                // +0x339
    ChannelFadeBlock8 m_blk0;           // +0x33c..+0x37f
    ChannelFadeBlock8 m_blk1;           // +0x380..+0x3c3
    uint32_t m_pad3c4;                  // +0x3c4
    FadeArray8 m_fades;                 // +0x3c8..+0x4c7
    AvlTreeBase<MemSubNode> m_subTree;  // +0x4c8..+0x4d7

    MemorySoundInstance(uint32_t id, void* asset, const void* paramDesc,
        void* tag10, uint32_t trackCount, const uint8_t* initTrackMap,
        float f0c, const float* initGains, float f14, float f1c, float f24,
        void* p30, void* p38, float fB8, void* p48,
        uint32_t initFlags, uint32_t optBC, uint32_t u20); // 0x1403077f0
    MemorySoundInstance(uint32_t id, uint32_t soundType, void* tag10,
        uint32_t trackCount, const uint8_t* initTrackMap,
        float f0c, const float* initGains, float f14, float f1c, float f24,
        void* p30, void* p38, float fB8, void* p48,
        uint32_t initFlags, uint32_t optBC, uint32_t u20); // 0x140307a60
    virtual ~MemorySoundInstance(); // 0x140309880
    // the player slots: defined in ktsl2_dsp_effects.cpp (its EffectOwner is this class)
    virtual void SetParam(uint32_t id, float val);                  // [2] 0x1403cd3f0
    virtual int32_t DispatchVfn38(uint32_t a1);                     // [3] 0x1403cd730
    virtual int32_t GetPlaybackPos(float* out1, uint32_t* out2);    // [5] 0x1403c5420
    virtual int32_t GetPlaybackSample(uint32_t* out1);              // [6] 0x1403c5250
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}
};
static_assert(sizeof(MemorySoundInstance) == 0x4d8, "MemorySoundInstance size");

// Tree10 (+0x708) - StreamSoundInstance (ctor 0x140306ec0, dtor 0x140309570, size 0x5d8)
class StreamSubTrack : public IntrusiveNode<StreamSubTrack> {
public:
    uint32_t m_index;           // +0x18
    uint32_t m_f1c;             // +0x1c
    uint64_t m_f20;             // +0x20
    uint64_t m_f28;             // +0x28
    uint64_t m_f30;             // +0x30
    uint32_t m_f38;             // +0x38
    uint8_t m_pad3c[0x5c];      // +0x3c..+0x97
    uint16_t m_f98;             // +0x98
    uint8_t m_pad9a[6];         // +0x9a..+0x9f
    float m_fa0;                // +0xa0 (1.0f)
    float m_fa4;                // +0xa4 (-1.0f)
    uint64_t m_fa8;             // +0xa8
    float m_fb0;                // +0xb0 (-1.0f)
    uint32_t m_fb4;             // +0xb4
    uint32_t m_fb8;             // +0xb8
    float m_fbc;                // +0xbc (1.0f)
    float m_fc0;                // +0xc0 (1.0f)
    float m_fc4;                // +0xc4 (1.0f)
    uint32_t m_fc8;             // +0xc8
    uint32_t m_fcc;             // +0xcc
    uint32_t m_fd0;             // +0xd0
    uint32_t m_fd4;             // +0xd4
    uint32_t m_fd8;             // +0xd8
    uint32_t m_fdc;             // +0xdc
    uint32_t m_fe0;             // +0xe0
    uint32_t m_pad_e4;          // +0xe4

    explicit StreamSubTrack(uint32_t idx)
        : m_index(idx), m_f1c(0), m_f20(0), m_f28(0), m_f30(0), m_f38(0)
        , m_f98(0), m_fa0(1.0f), m_fa4(-1.0f), m_fa8(0), m_fb0(-1.0f)
        , m_fb4(0), m_fb8(0), m_fbc(1.0f), m_fc0(1.0f), m_fc4(1.0f)
        , m_fc8(0), m_fcc(0), m_fd0(0), m_fd4(0), m_fd8(0), m_fdc(0), m_fe0(0) {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    virtual ~StreamSubTrack() {}
};
static_assert(sizeof(StreamSubTrack) == 0xe8, "StreamSubTrack size");

class StreamSubEvent : public IntrusiveNode<StreamSubEvent> {
public:
    uint64_t m_f18;             // +0x18

    StreamSubEvent() : m_f18(0) {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    virtual ~StreamSubEvent() {}
};
static_assert(sizeof(StreamSubEvent) == 0x20, "StreamSubEvent size");

class StreamSoundInstance : public AvlNode<StreamSoundInstance>, public IntrusiveNode<StreamSoundInstance>, public SoundPlayerImpl {
public:
    uint64_t m_f338;                            // +0x338 (1)
    uint32_t m_trackCount;                      // +0x340
    uint32_t m_pad344;                          // +0x344
    StreamSubTrack* m_tracks;                   // +0x348
    IntrusiveList<StreamSubTrack> m_trackList0; // +0x350..+0x36f
    IntrusiveList<StreamSubTrack> m_trackList1; // +0x370..+0x38f
    uint32_t m_paramCount;                      // +0x390
    uint32_t m_pad394;                          // +0x394
    float* m_paramVals0;                        // +0x398
    uint32_t* m_paramVals1;                     // +0x3a0
    uint32_t m_eventCount;                      // +0x3a8
    uint32_t m_pad3ac;                          // +0x3ac
    StreamSubEvent* m_events;                   // +0x3b0
    IntrusiveList<StreamSubEvent> m_eventList0; // +0x3b8..+0x3d7
    IntrusiveList<StreamSubEvent> m_eventList1; // +0x3d8..+0x3f7
    ChannelFadeBlock8 m_blk0;                   // +0x3f8..+0x43b
    ChannelFadeBlock8 m_blk1;                   // +0x43c..+0x47f
    FadeArray8 m_fades;                         // +0x480..+0x57f
    uint32_t m_f580;                            // +0x580
    uint32_t m_f584;                            // +0x584
    uint64_t m_f588;                            // +0x588
    uint32_t m_f590;                            // +0x590
    uint32_t m_f594;                            // +0x594
    uint32_t m_f598;                            // +0x598
    uint32_t m_f59c;                            // +0x59c
    uint32_t m_f5a0;                            // +0x5a0
    float m_f5a4;                               // +0x5a4
    uint64_t m_f5a8;                            // +0x5a8
    float m_f5b0;                               // +0x5b0 (1.0f)
    float m_f5b4;                               // +0x5b4 (1.0f)
    float m_f5b8;                               // +0x5b8 (1.0f)
    uint32_t m_f5bc;                            // +0x5bc
    uint64_t m_f5c0;                            // +0x5c0

    StreamSoundInstance(uint32_t id, void* asset, const void* paramDesc,
        void* tag10, uint32_t paramCount, uint32_t trackCount, uint32_t eventCount,
        bool hasParam0, bool hasParam1, uint32_t spTrackCount, const uint8_t* initTrackMap,
        float f0c, const float* initGains, float f14, float f1c, float f24,
        void* p30, void* p38, float fB8, uint32_t uB0, void* p48,
        uint32_t initFlags, float f5a4, uint32_t optBC, uint32_t u20, uint32_t f584); // 0x140306ec0
    virtual ~StreamSoundInstance(); // 0x140309570
    virtual void UpdateSnapshotVfn();                               // [1] 0x1403d7020
    virtual void SetParam(uint32_t id, float val);                  // [2] 0x1403d6d30
    virtual int32_t DispatchVfn38(uint32_t a1);                     // [3] 0x1403d6f50
    virtual int8_t OnChildRemoved(SoundPlayerImpl* child);          // [4] 0x1403d69d0
    virtual int32_t GetPlaybackPos(float* out1, uint32_t* out2);    // [5] 0x1403d5790
    virtual int32_t GetPlaybackSample(uint32_t* out1);              // [6] 0x1403d5720
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}
};
static_assert(sizeof(StreamSoundInstance) == 0x5c8, "StreamSoundInstance size");

// Other list item types in SoundEngineBase
class EngineSubNode1B0 : public IntrusiveNode<EngineSubNode1B0> {
public:
    virtual ~EngineSubNode1B0() {}
};

class IBank370Base {
public:
    virtual ~IBank370Base() {}
};

class EngineSubNode370 : public IBank370Base, public IntrusiveNode<EngineSubNode370> {
public:
    virtual ~EngineSubNode370() {}
};

class BankRefNode : public IntrusiveNode<BankRefNode> {
public:
    virtual ~BankRefNode() {}
};

class PendingStopNode : public IntrusiveNode<PendingStopNode> {
public:
    virtual ~PendingStopNode() {}
};

// MixerExtension (at SoundEngineBase + 0x178, placement-new calls 0x140412230)
struct MixerNotifyBase {
    virtual void OnNotify() = 0; // +0x00 (VT 0x1405c77a8 -> 0x140341ca0)
};

struct MixerDeviceCom {
    virtual void v00() = 0;
    virtual void v08() = 0;
    virtual void Release() = 0;                 // +0x10
    virtual void v18() = 0;
    virtual void v20() = 0;
    virtual void v28() = 0;
    virtual void v30() = 0;
    virtual void Unregister(void* notify) = 0;  // +0x38
};

struct AudioEngineContext;
class AudioMixer;

struct MixerExtension {
    uint8_t m_pad00[0x10];          // +0x00..+0x0f
    HANDLE m_syncEvent;             // +0x10
    uint8_t m_pad18[0x50];          // +0x18..+0x67
    volatile int64_t m_cbPtr0;      // +0x68
    volatile int64_t m_cbPtr1;      // +0x70
    MixerDeviceCom* m_device;       // +0x78
    MixerNotifyBase* m_notifyVptr;  // +0x80 (embedded notify object)

    MixerExtension();
    int32_t Init(AudioEngineContext* ctx, const void* data, uint32_t size);
    int32_t Term(AudioEngineContext* ctx);
    int32_t PreMix(AudioMixer* mixer, uint32_t frames);
    int32_t ResetSync(AudioEngineContext* ctx);
    int32_t SetMute(AudioEngineContext* ctx);
    int32_t WaitSync(AudioEngineContext* ctx);
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};

// EngineCreateParam passed to SoundEngineBase ctor (0x140305690)
struct EngineCreateParam {
    uint32_t m_flags;               // +0x00
    uint32_t m_subObjCount;         // +0x04
    IAllocator* m_alloc0;           // +0x08
    IAllocator* m_alloc1;           // +0x10
    IAllocator* m_alloc2;           // +0x18
    IAllocator* m_alloc3;           // +0x20
    uint32_t m_thread0Stack;        // +0x28
    uint8_t m_pad2c[0x14];          // +0x2c..+0x3f
    void* m_meterCb;                // +0x40
    uint32_t m_thread1Stack;        // +0x48
    uint32_t m_f4c;                 // +0x4c
};

// External helper ctors called by SoundEngineBase::SoundEngineBase
extern int32_t MixerExtension_GetMemorySize(); // 0x140415cb0
struct AudioListenerData {
    AudioListenerData(); // 0x1403da750
    void CommitInputs(float, float, float, float); // 0x1403da780
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
struct SpeakerAngleTable {
    int32_t InitPreset(uint32_t arg); // 0x1403db260
};
static __forceinline void MixerExtension_Init(void* ext, const EngineCreateParam*) {
    new (ext) MixerExtension();
}
static __forceinline uint32_t Platform_GetMixerExtSize(const EngineCreateParam*) {
    return static_cast<uint32_t>(MixerExtension_GetMemorySize());
}
static __forceinline void EngineSubObj390_Ctor(void* obj) {
    new (obj) AudioListenerData();
}
static __forceinline void EngineSubObj3B4_Ctor(void* obj, uint32_t arg) {
    reinterpret_cast<SpeakerAngleTable*>(obj)->InitPreset(arg);
}

struct SpeakerAngleObj {
    uint8_t m_data[0x0c];
    SpeakerAngleObj() { EngineSubObj3B4_Ctor(m_data, 1); }
};
static_assert(sizeof(SpeakerAngleObj) == 0x0c, "SpeakerAngleObj size");

struct EngineF480Block {
    uint64_t m_q[16];
    EngineF480Block() {
        for (int i = 0; i < 16; ++i) m_q[i] = 0;
    }
};
static_assert(sizeof(EngineF480Block) == 0x80, "EngineF480Block size");

// ============================================================================
// ISoundEngine (VT 0x1405c47c8, 235 slots: 0..233 pure virtual + 234 dtor)
// ============================================================================

class ISoundEngine {
public:
virtual int32_t vfn_000() = 0; // [0] 0x14033cdc0: is-ready check
    virtual int32_t vfn_001(uint8_t* a0) = 0; // [1] 0x140332910 Engine_GetStats
    virtual int32_t vfn_002(void* a0, void* a1) = 0; // [2] 0x14036c680 SoundEngineGraph::SetCallback258
    virtual int32_t vfn_003(const void* a0, uint32_t a1) = 0; // [3] 0x140354030 Engine_ResetGlobalBank
    virtual int32_t vfn_004() = 0; // [4] 0x140314610 Engine_SyncCommit
    virtual int32_t vfn_005(const void* a0, uint32_t a1, void* a2, void** a3) = 0; // [5] 0x14031e230 Engine_CreateStreamReaderMem
    virtual int32_t vfn_006(const void* a0, uint32_t a1, void* a2, void** a3) = 0; // [6] 0x14031e070 Engine_CreateStreamReaderCb
    virtual int32_t vfn_007(void* a0) = 0; // [7] 0x140326ca0 Engine_DestroyDspEffect
    virtual int32_t vfn_008(uint32_t a0, void** a1, IAllocator* a2) = 0; // [8] 0x14030ef10 Engine_CreateMemoryBank2
    virtual int32_t vfn_009(uint32_t a0, void** a1, IAllocator* a2) = 0; // [9] 0x14030ecd0 Engine_CreateMemoryBank
    virtual int32_t vfn_010(void* a0) = 0; // [10] 0x14032e3f0 Engine_FreeStreamReader
    virtual int32_t vfn_011(void* a0) = 0; // [11] 0x140346090 Engine_RegisterLoadedBank
    virtual int32_t vfn_012(const void* a0, uint32_t a1, void** a2, void* a3) = 0; // [12] 0x140346240 Engine_LoadBank
    virtual int32_t vfn_013(const void* a0, uint32_t a1, void** a2, void* a3) = 0; // [13] 0x140345d60 Engine_LoadPatchBank
    virtual int32_t vfn_014(void* a0) = 0; // [14] 0x14036f040 SoundEngineGraph::UnloadBank
    virtual int32_t vfn_015(void* a0, void* a1) = 0; // [15] 0x1403481c0 Engine_AttachBankStream
    virtual int32_t vfn_016(void* a0, void** a1) = 0; // [16] 0x140374680 SoundEngineGraph::DetachStreamBank
    virtual int32_t vfn_017(const uint8_t* a0, uint32_t a1) = 0; // [17] 0x14033d3e0 Engine_RegisterKtsrSubBank
    virtual int32_t vfn_018() = 0; // [18] 0x14033cc60 Engine_UnloadAllBanks
    virtual int32_t vfn_019(uint32_t a0) = 0; // [19] 0x14033ca60 Engine_UnloadBankById
    virtual int32_t vfn_020(uint32_t a0, const uint32_t* a1) = 0; // [20] 0x140317200 Engine_CommitHandles
    virtual int32_t vfn_021() = 0; // [21] 0x140319380 Engine_Commit
    virtual int32_t vfn_022(uint32_t a0, uint32_t a1, const void* a2) = 0; // [22] 0x14035e200 SoundEngineGraph::SetSubObj390Params
    virtual int32_t vfn_023(uint32_t a0, uint32_t a1, uint8_t* a2) = 0; // [23] 0x140333050 Engine_GetListener3DParams
    virtual int32_t vfn_024(uint32_t a0, uint32_t a1, const void* a2) = 0; // [24] 0x14035dd20 SoundEngineGraph::SetBusParams
    virtual int32_t vfn_025(uint32_t a0, uint32_t a1, uint8_t* a2) = 0; // [25] 0x1403327a0 Engine_GetDrcDefaultParams
    virtual int32_t vfn_026(uint32_t a0, uint32_t a1, uint8_t* a2) = 0; // [26] 0x140332590 Engine_GetDrcParams
    virtual int32_t vfn_027(uint32_t* a0) = 0; // [27] 0x140332520: DRC count
    virtual int32_t vfn_028(uint32_t a0, uint32_t* a1) = 0; // [28] 0x140332700 Engine_GetDrcIdByIndex
    virtual int32_t vfn_029(uint32_t a0, float a1, float a2) = 0; // [29] 0x14035a9a0 SoundEngineGraph::SetBusFadeTime
    virtual int32_t vfn_030(uint32_t a0, float a1, float a2) = 0; // [30] 0x14035abe0 SoundEngineGraph::SetBusFadeRate
    virtual int32_t vfn_031(uint32_t a0, float* a1, float* a2) = 0; // [31] 0x140332030 Engine_GetCategoryVolume
    virtual int32_t vfn_032(uint32_t* a0) = 0; // [32] 0x140331fc0: category count
    virtual int32_t vfn_033(uint32_t a0, uint32_t* a1) = 0; // [33] 0x140332130 Engine_GetCategoryIdByIndex
    virtual int32_t vfn_034(uint32_t* a0) = 0; // [34] 0x140320210 Engine_CreatePointSpatialEmitter
    virtual int32_t vfn_035(float a0, uint32_t* a1) = 0; // [35] 0x140321e20 Engine_CreateSphereEmitter
    virtual int32_t vfn_036(const float* a0, uint32_t* a1) = 0; // [36] 0x14031d260 Engine_CreateBoxEmitter
    virtual int32_t vfn_037(uint32_t a0, const void* a1, uint32_t a2, const void* a3, uint32_t* a4) = 0; // [37] 0x14031ef80 Engine_CreatePolyLineEmitter
    virtual int32_t vfn_038(float a0, uint32_t a1, const void* a2, uint32_t a3, const uint32_t* a4, uint32_t* a5) = 0; // [38] 0x1403205a0 Engine_CreatePolygonEmitter
    virtual int32_t vfn_039(uint32_t a0, const void* a1, uint32_t a2, uint32_t* a3) = 0; // [39] 0x14031fc70 Engine_CreatePointCloudEmitter
    virtual int32_t vfn_040(const void* a0, uint32_t a1, uint32_t a2, uint32_t a3, const void* a4, float a5, uint32_t a6, uint32_t* a7) = 0; // [40] 0x140322220 Engine_CreateGrid2DEmitter
    virtual int32_t vfn_041(const void* a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, const void* a5, float a6, uint32_t a7, uint32_t* a8) = 0; // [41] 0x140325bd0 Engine_CreateVoxelGridEmitter
    virtual int32_t vfn_042(uint32_t a0) = 0; // [42] 0x140326ac0 Engine_DestroyListener
    virtual int32_t vfn_043(uint32_t a0, uint32_t a1, const void* a2) = 0; // [43] 0x14035a3b0 SoundEngineGraph::SetSub278Params
    virtual int32_t vfn_044(uint32_t a0, uint32_t a1, uint8_t* a2) = 0; // [44] 0x140331ca0 Engine_GetEmitter3DTransform
    virtual int32_t vfn_045(uint32_t a0, uint32_t a1, float* a2) = 0; // [45] 0x1403319c0 Engine_GetEmitter3DDistance
    virtual int32_t vfn_046(uint32_t a0, uint32_t* a1) = 0; // [46] 0x140331ea0 Engine_GetEmitter3DShapeType
    virtual int32_t vfn_047(uint32_t a0, void* a1, void* a2) = 0; // [47] 0x140331880 Engine_GetEmitter3DCalcResult
    virtual int32_t vfn_048(const float* a0, uint32_t a1, uint32_t a2, uint32_t* a3) = 0; // [48] 0x14031d700 Engine_CreatePointEmitter
    virtual int32_t vfn_049(float a0, uint32_t a1, const void* a2, uint32_t a3, const uint32_t* a4, uint32_t a5, uint32_t a6, uint32_t* a7) = 0; // [49] 0x140321210 Engine_CreatePolygonAmbientEmitter
    virtual int32_t vfn_050(uint32_t a0, uint32_t* a1) = 0; // [50] 0x14031ed00 Engine_CreateAmbientEmitter
    virtual int32_t vfn_051(uint32_t a0, uint32_t a1) = 0; // [51] 0x140312a50 Engine_AttachEmitterToAmbient
    virtual int32_t vfn_052(uint32_t a0, uint32_t a1) = 0; // [52] 0x1403274e0 Engine_DetachEmitter3DChild
    virtual int32_t vfn_053(uint32_t a0) = 0; // [53] 0x140327090 Engine_DisableEmitter3D
    virtual int32_t vfn_054(uint32_t a0, uint32_t* a1) = 0; // [54] 0x140331540 Engine_GetEmitter3DZoneFlags
    virtual int32_t vfn_055(uint32_t a0, uint32_t a1) = 0; // [55] 0x14035a020 SoundEngineGraph::SetEmitterTag
    virtual int32_t vfn_056(uint32_t a0, uint32_t a1, const void* a2) = 0; // [56] 0x14035eb60 SoundEngineGraph::SetEmitterParams
    virtual int32_t vfn_057(uint32_t a0, uint32_t a1, uint8_t* a2) = 0; // [57] 0x140333960 Engine_GetEmitter3DZoneParams
    virtual int32_t vfn_058(uint32_t a0, float a1) = 0; // [58] 0x14030d810 Engine_SetEmitterFadeTime
    virtual int32_t vfn_059(uint32_t a0, float a1) = 0; // [59] 0x140337100 Engine_FadeEmitter3D
    virtual int32_t vfn_060(uint32_t a0, uint32_t a1, uint32_t a2, const void* a3) = 0; // [60] 0x14035f140 SoundEngineGraph::SetAllEmitterParams
    virtual int32_t vfn_061(uint32_t a0, uint32_t a1, float a2) = 0; // [61] 0x14030d9e0 Engine_SetEmitterFadeTimeByTag
    virtual int32_t vfn_062(uint32_t a0, uint32_t a1, float a2) = 0; // [62] 0x1403372d0 Engine_FadeEmitter3DByFilter
    virtual int32_t vfn_063(uint32_t a0, float a1, uint32_t a2, uint32_t a3, float a4) = 0; // [63] 0x14030db30 Engine_SetEmitterParamByTag
    virtual int32_t vfn_064(uint32_t a0, float a1, uint32_t a2, uint32_t a3, float a4) = 0; // [64] 0x140337420 Engine_SetEmitter3DFadeParamByFilter
    virtual int32_t vfn_065(const float* a0, uint32_t a1, uint32_t* a2) = 0; // [65] 0x14031dad0 Engine_CreateListener
    virtual int32_t vfn_066(uint32_t a0) = 0; // [66] 0x1403271d0 Engine_DisableEffectGroup3D
    virtual int32_t vfn_067(uint32_t a0, uint32_t* a1) = 0; // [67] 0x140331610 Engine_GetEffectGroupFlags
    virtual int32_t vfn_068(uint32_t a0, uint32_t a1) = 0; // [68] 0x14035a160 SoundEngineGraph::SetListenerTag
    virtual int32_t vfn_069(uint32_t a0, uint32_t a1, const void* a2) = 0; // [69] 0x14035fbd0 SoundEngineGraph::SetListenerParams
    virtual int32_t vfn_070(uint32_t a0, uint32_t a1, uint8_t* a2) = 0; // [70] 0x140333c90 Engine_GetEffectGroupParams
    virtual int32_t vfn_071(uint32_t a0, float a1) = 0; // [71] 0x14030de90 Engine_SetListenerFadeTime
    virtual int32_t vfn_072(uint32_t a0, float a1) = 0; // [72] 0x140337780 Engine_FadeEffectGroup
    virtual int32_t vfn_073(uint32_t a0, uint32_t a1, uint32_t a2, const void* a3) = 0; // [73] 0x140360110 SoundEngineGraph::SetAllListenerParams
    virtual int32_t vfn_074(uint32_t a0, uint32_t a1, float a2) = 0; // [74] 0x14030e060 Engine_SetListenerFadeTimeByTag
    virtual int32_t vfn_075(uint32_t a0, uint32_t a1, float a2) = 0; // [75] 0x140337950 Engine_FadeEffectGroupByFilter
    virtual int32_t vfn_076(uint32_t a0, float a1, uint32_t a2, uint32_t a3, float a4) = 0; // [76] 0x14030e1b0 Engine_SetListenerParamByTag
    virtual int32_t vfn_077(uint32_t a0, float a1, uint32_t a2, uint32_t a3, float a4) = 0; // [77] 0x140337aa0 Engine_SetEffectGroupFadeParamByFilter
    virtual int32_t vfn_078(uint32_t a0, uint32_t a1, bool a2) = 0; // [78] 0x140312c00 Engine_LinkEmitterListener
    virtual int32_t vfn_079(uint32_t a0, uint32_t a1) = 0; // [79] 0x1403276d0 Engine_DetachEffectGroupFromEmitter
    virtual int32_t vfn_080(uint32_t a0, const float* a1, float* a2, float* a3) = 0; // [80] 0x140331060 Engine_CalcEmitterAttenuation
    virtual int32_t vfn_081(const void* a0, const void* a1, float* a2, float* a3) = 0; // [81] 0x140331b10 Engine_GetOcclusionBetween
    virtual int32_t vfn_082(uint32_t a0) = 0; // [82] 0x140314530 Engine_HasSoundAsset598
    virtual int32_t vfn_083(uint32_t a0, uint32_t a1, void* a2) = 0; // [83] 0x140334b00 Engine_GetSoundInfo
    virtual int32_t vfn_084(uint32_t a0, uint32_t* a1) = 0; // [84] 0x140335980 Engine_GetSoundSubKeyCount
    virtual int32_t vfn_085(uint32_t a0, uint32_t a1, uint32_t* a2) = 0; // [85] 0x140335ab0 Engine_GetSoundSubKeyIndex
    virtual int32_t vfn_086(uint32_t a0, uint32_t a1, void* a2) = 0; // [86] 0x140335c80 Engine_GetSoundSubKeyInfo
    virtual int32_t vfn_087(uint32_t a0, uint32_t* a1) = 0; // [87] 0x1403351d0 Engine_GetSoundSectionCount
    virtual int32_t vfn_088(uint32_t a0, uint32_t a1, uint32_t* a2) = 0; // [88] 0x1403352f0 Engine_GetSoundSectionIndexById
    virtual int32_t vfn_089(uint32_t a0, uint32_t a1, uint32_t* a2) = 0; // [89] 0x140335480 Engine_GetSoundSectionInfo
    virtual int32_t vfn_090(uint32_t a0, uint32_t a1, uint32_t* a2, uint32_t a3) = 0; // [90] 0x1403357a0 Engine_GetSoundSectionTransitions
    virtual int32_t vfn_091(uint32_t a0, char* a1, uint32_t a2) = 0; // [91] 0x140334ff0 Engine_GetSoundName
    virtual int32_t vfn_092(uint32_t a0, uint32_t a1, char* a2, uint32_t a3) = 0; // [92] 0x140335f10 Engine_GetSoundSubKeyName
    virtual int32_t vfn_093(uint32_t a0, uint32_t a1, char* a2, uint32_t a3) = 0; // [93] 0x1403355e0 Engine_GetSoundSectionName
    virtual int32_t vfn_094(uint32_t a0, uint32_t a1, void* a2, uint32_t a3) = 0; // [94] 0x140334d70 Engine_GetSoundUserData
    virtual int32_t vfn_095(const void* a0, uint32_t* a1) = 0; // [95] 0x140340ce0 Engine_PlaySound
    virtual int32_t vfn_096(const void* a0, uint32_t* a1) = 0; // [96] 0x1403412d0 Engine_PlayCustomStream
    virtual int32_t vfn_097(uint32_t a0) = 0; // [97] 0x1403798f0 EngineWaitStub::WaitStreamLoad
    virtual int32_t vfn_098(uint32_t a0, void** a1, bool a2) = 0; // [98] 0x1403337a0 Engine_AcquireStreamBlock
    virtual int32_t vfn_099(uint32_t a0, uint32_t a1, bool a2) = 0; // [99] 0x14033d270 Engine_PushStreamBlock
    virtual uint32_t vfn_100(const uint32_t* a0, uint32_t a1, uint8_t* a2, int32_t* a3) = 0; // [100] 0x140336440 Engine_GetPlayerSnapshotsBatch
    virtual int32_t vfn_101(uint32_t a0, void* a1) = 0; // [101] 0x140336330 Engine_GetPlayerSnapshot
    virtual uint32_t vfn_102(const uint32_t* a0, uint32_t a1, uint32_t* a2, int32_t* a3) = 0; // [102] 0x140336710 Engine_GetPlayerStatesBatch
    virtual int32_t vfn_103(uint32_t a0, uint32_t* a1) = 0; // [103] 0x140336600 Engine_GetPlayerState
    virtual int32_t vfn_104(uint32_t a0, uint32_t* a1) = 0; // [104] 0x140336110 Engine_GetPlayerStreamSectionCount
    virtual int32_t vfn_105(uint32_t a0, uint32_t a1, void* a2, void* a3) = 0; // [105] 0x1403361e0 Engine_GetPlayerStreamInfo
    virtual int32_t vfn_106(uint32_t a0, float a1, float a2) = 0; // [106] 0x1403629f0 SoundEngineGraph::SetSoundParam02
    virtual int32_t vfn_107(uint32_t a0, uint32_t a1, float a2, float a3) = 0; // [107] 0x140369b70 SoundEngineGraph::SetSoundTrackGain
    virtual int32_t vfn_108(uint32_t a0, uint32_t a1, const uint32_t* a2, const float* a3, const float* a4) = 0; // [108] 0x14036a9f0 SoundEngineGraph::SetSoundTrackGains
    virtual int32_t vfn_109(uint32_t a0, float a1, float a2) = 0; // [109] 0x1403669a0 SoundEngineGraph::SetSoundParam04
    virtual int32_t vfn_110(uint32_t a0, float a1, float a2) = 0; // [110] 0x140364500 SoundEngineGraph::SetSoundParam08
    virtual int32_t vfn_111(uint32_t a0, float a1, float a2) = 0; // [111] 0x140363760 SoundEngineGraph::SetSoundParam10
    virtual int32_t vfn_112(uint32_t a0, uint32_t a1) = 0; // [112] 0x140365280 SoundEngineGraph::SetSoundAsset
    virtual int32_t vfn_113(uint32_t a0, uint32_t a1) = 0; // [113] 0x140360540 SoundEngineGraph::SetSoundSub278
    virtual int32_t vfn_114(uint32_t a0, uint32_t a1, const void* a2) = 0; // [114] 0x140361250 SoundEngineGraph::SetSoundSub278Params
    virtual int32_t vfn_115(uint32_t a0, uint32_t a1, uint8_t* a2) = 0; // [115] 0x140334840 Engine_GetPlayerEmitter3DTransform
    virtual int32_t vfn_116(uint32_t a0, uint32_t a1, float* a2) = 0; // [116] 0x140334740 Engine_GetPlayerDistance
    virtual int32_t vfn_117(uint32_t a0, void* a1) = 0; // [117] 0x14036b980 SoundEngineGraph::SetSoundPtr80
    virtual int32_t vfn_118(uint32_t a0, uint64_t* a1) = 0; // [118] 0x1403368d0 Engine_GetPlayerUserData
    virtual int32_t vfn_119(uint32_t a0, uint32_t a1, float a2) = 0; // [119] 0x140368850 SoundEngineGraph::SetSoundVirtual10
    virtual int32_t vfn_120(uint32_t a0, uint32_t a1, uint32_t a2) = 0; // [120] 0x140369640 SoundEngineGraph::SetSoundStreamParam4
    virtual int32_t vfn_121(uint32_t a0, float a1, bool a2) = 0; // [121] 0x140367720 SoundEngineGraph::SetSoundParam400
    virtual int32_t vfn_122(uint32_t a0, float a1) = 0; // [122] 0x140359e50 SoundEngineGraph::SetSoundFloat800
    virtual int32_t vfn_123(uint32_t a0) = 0; // [123] 0x140354450 Engine_ResetMemPlayerState
    virtual int32_t vfn_124(uint32_t a0, uint32_t a1) = 0; // [124] 0x1403545e0 Engine_ResetMemPlayerSection
    virtual int32_t vfn_125(uint32_t a0, bool a1) = 0; // [125] 0x14034a030 Engine_ReleasePlayer
    virtual int32_t vfn_126() = 0; // [126] 0x1403483a0 Engine_ReleaseAllPlayers
    virtual int32_t vfn_127(uint32_t a0, uint32_t a1, float a2) = 0; // [127] 0x14036d250 SoundEngineGraph::StopSound
    virtual int32_t vfn_128(uint32_t a0, uint32_t a1, float a2) = 0; // [128] 0x14036de60 SoundEngineGraph::StopByAsset
    virtual int32_t vfn_129(void* a0, uint32_t a1, float a2) = 0; // [129] 0x14036e4c0 SoundEngineGraph::StopByBank
    virtual int32_t vfn_130(uint32_t a0, float a1) = 0; // [130] 0x14036c9c0 SoundEngineGraph::StopAll
    virtual int32_t vfn_131(uint32_t a0, float a1) = 0; // [131] 0x14033e7b0 Engine_PausePlayer
    virtual int32_t vfn_132(uint32_t a0, float a1) = 0; // [132] 0x140355050 Engine_ResumePlayer
    virtual int32_t vfn_133(int32_t a0, uint32_t a1, float a2, float a3) = 0; // [133] 0x140362c30 SoundEngineGraph::SetAllSoundParam02
    virtual int32_t vfn_134(int32_t a0, uint32_t a1, uint32_t a2, float a3, float a4) = 0; // [134] 0x14036a050 SoundEngineGraph::SetAllSoundTrackGain
    virtual int32_t vfn_135(int32_t a0, uint32_t a1, uint32_t a2, const uint32_t* a3, const float* a4, const float* a5) = 0; // [135] 0x14036aed0 SoundEngineGraph::SetAllSoundTrackGains
    virtual int32_t vfn_136(int32_t a0, uint32_t a1, float a2, float a3) = 0; // [136] 0x140366be0 SoundEngineGraph::SetAllSoundParam04
    virtual int32_t vfn_137(int32_t a0, uint32_t a1, float a2, float a3) = 0; // [137] 0x140364740 SoundEngineGraph::SetAllSoundParam08
    virtual int32_t vfn_138(int32_t a0, uint32_t a1, float a2, float a3) = 0; // [138] 0x1403639c0 SoundEngineGraph::SetAllSoundParam10
    virtual int32_t vfn_139(int32_t a0, uint32_t a1, uint32_t a2) = 0; // [139] 0x140365500 SoundEngineGraph::SetAllSoundAsset
    virtual int32_t vfn_140(int32_t a0, uint32_t a1, uint32_t a2) = 0; // [140] 0x1403607f0 SoundEngineGraph::SetAllSoundSub278
    virtual int32_t vfn_141(int32_t a0, uint32_t a1, uint32_t a2, const void* a3) = 0; // [141] 0x140361810 SoundEngineGraph::SetAllSoundSub278Params
    virtual int32_t vfn_142(int32_t a0, uint32_t a1, void* a2) = 0; // [142] 0x14036baf0 SoundEngineGraph::SetAllSoundPtr80
    virtual int32_t vfn_143(int32_t a0, uint32_t a1, uint32_t a2, float a3) = 0; // [143] 0x140368a30 SoundEngineGraph::SetAllSoundVirtual10
    virtual int32_t vfn_144(int32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) = 0; // [144] 0x140369800 SoundEngineGraph::SetAllSoundStreamParam4
    virtual int32_t vfn_145(int32_t a0, uint32_t a1, float a2, bool a3) = 0; // [145] 0x1403678e0 SoundEngineGraph::SetAllSoundParam400
    virtual int32_t vfn_146(int32_t a0, uint32_t a1, uint32_t a2, float a3) = 0; // [146] 0x14036d470 SoundEngineGraph::StopByTag
    virtual int32_t vfn_147(int32_t a0, uint32_t a1, float a2) = 0; // [147] 0x14033e980 Engine_PausePlayersByFilter
    virtual int32_t vfn_148(int32_t a0, uint32_t a1, float a2) = 0; // [148] 0x140355220 Engine_ResumePlayersByFilter
    virtual int32_t vfn_149(uint32_t a0) = 0; // [149] 0x140314200 Engine_HasEffectAsset
    virtual int32_t vfn_150(uint32_t a0, char* a1, uint32_t a2) = 0; // [150] 0x140332240 Engine_GetChainPresetName
    virtual int32_t vfn_151(uint32_t a0, uint32_t* a1, uint32_t a2) = 0; // [151] 0x1403323b0 Engine_GetChainPresetBusIds
    virtual int32_t vfn_152(uint32_t a0, float a1, uint32_t* a2) = 0; // [152] 0x1403107a0 Engine_PlayEffectById
    virtual int32_t vfn_153(const void* a0, bool a1, uint32_t a2, const uint32_t* a3, float a4, uint32_t* a5) = 0; // [153] 0x140310a40 Engine_CreateReverbEffect
    virtual int32_t vfn_154(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4) = 0; // [154] 0x14030f200 Engine_CreateDelayEffect
    virtual int32_t vfn_155(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4) = 0; // [155] 0x14030f760 Engine_CreateDelayModeEffect
    virtual int32_t vfn_156(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4) = 0; // [156] 0x140310ff0 Engine_CreateFilteredDelayEffect
    virtual int32_t vfn_157(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4) = 0; // [157] 0x14030fcc0 Engine_CreateSimpleEffect
    virtual int32_t vfn_158(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4) = 0; // [158] 0x140310230 Engine_CreateEqEffect
    virtual int32_t vfn_159(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4) = 0; // [159] 0x1403124e0 Engine_CreateMatrixEffect
    virtual int32_t vfn_160(uint32_t a0) = 0; // [160] 0x14033e210 Engine_PauseChain
    virtual int32_t vfn_161(uint32_t a0) = 0; // [161] 0x140354ab0 Engine_ResumeChain
    virtual int32_t vfn_162(uint32_t a0, bool* a1) = 0; // [162] 0x140314120 Engine_IsEffectChainPaused
    virtual int32_t vfn_163(uint32_t a0, bool a1) = 0; // [163] 0x14032c980 Engine_FinishChain
    virtual int32_t vfn_164(uint32_t a0) = 0; // [164] 0x140314070 Engine_HasEffectChain
    virtual int32_t vfn_165(uint32_t a0) = 0; // [165] 0x140314460 Engine_HasEffectGroupAsset
    virtual int32_t vfn_166(uint32_t a0, char* a1, uint32_t a2) = 0; // [166] 0x1403345d0 Engine_GetChainGroupName
    virtual int32_t vfn_167(uint32_t a0, float a1, uint32_t* a2) = 0; // [167] 0x140311550 Engine_PlayEffectGroup
    virtual int32_t vfn_168(uint32_t a0) = 0; // [168] 0x14033e580 Engine_PauseChainGroup
    virtual int32_t vfn_169(uint32_t a0) = 0; // [169] 0x140354e20 Engine_ResumeChainGroup
    virtual int32_t vfn_170(uint32_t a0, bool* a1) = 0; // [170] 0x140314380 Engine_IsEffectGroupPaused
    virtual int32_t vfn_171(uint32_t a0, bool a1) = 0; // [171] 0x14032d430 Engine_FinishGroup
    virtual int32_t vfn_172(uint32_t a0) = 0; // [172] 0x1403142d0 Engine_HasEffectGroup
    virtual int32_t vfn_173(uint32_t a0, uint32_t* a1) = 0; // [173] 0x14031e840 Engine_CreateTriggerGroup1
    virtual int32_t vfn_174(uint32_t a0, uint32_t* a1) = 0; // [174] 0x14031ea80 Engine_CreateTriggerGroup2
    virtual int32_t vfn_175(uint32_t a0) = 0; // [175] 0x140326e70 Engine_DestroyVoiceLimitGroup
    virtual int32_t vfn_176(uint32_t a0, float a1, float a2) = 0; // [176] 0x14035bb90 SoundEngineGraph::SetGroupParam02
    virtual int32_t vfn_177(uint32_t a0, uint32_t a1, float a2, float a3) = 0; // [177] 0x14035d350 SoundEngineGraph::SetGroupTrackGain
    virtual int32_t vfn_178(uint32_t a0, uint32_t a1, const uint32_t* a2, const float* a3, const float* a4) = 0; // [178] 0x14035d6d0 SoundEngineGraph::SetGroupTrackGains
    virtual int32_t vfn_179(uint32_t a0, float a1, float a2) = 0; // [179] 0x14035c9b0 SoundEngineGraph::SetGroupParam04
    virtual int32_t vfn_180(uint32_t a0, float a1, float a2) = 0; // [180] 0x14035c0f0 SoundEngineGraph::SetGroupParam08
    virtual int32_t vfn_181(uint32_t a0, float a1, float a2) = 0; // [181] 0x14035be30 SoundEngineGraph::SetGroupParam10
    virtual int32_t vfn_182(uint32_t a0, uint32_t a1) = 0; // [182] 0x14035c3b0 SoundEngineGraph::SetGroupAsset
    virtual int32_t vfn_183(uint32_t a0, uint32_t a1) = 0; // [183] 0x14035ae20 SoundEngineGraph::SetGroupSub278
    virtual int32_t vfn_184(uint32_t a0, uint32_t a1, const void* a2) = 0; // [184] 0x14035b410 SoundEngineGraph::SetGroupSub278Params
    virtual int32_t vfn_185(uint32_t a0, void* a1) = 0; // [185] 0x14035db30 SoundEngineGraph::SetGroupPtr80
    virtual int32_t vfn_186(uint32_t a0, uint32_t a1, float a2) = 0; // [186] 0x14035cea0 SoundEngineGraph::SetGroupVirtual10
    virtual int32_t vfn_187(uint32_t a0, uint32_t a1, uint32_t a2) = 0; // [187] 0x14035d140 SoundEngineGraph::SetGroupStreamParam4
    virtual int32_t vfn_188(uint32_t a0, float a1, bool a2) = 0; // [188] 0x14035cc70 SoundEngineGraph::SetGroupParam400
    virtual int32_t vfn_189(uint32_t a0, uint32_t a1, float a2) = 0; // [189] 0x14036cf70 SoundEngineGraph::StopGroup
    virtual int32_t vfn_190(uint32_t a0, float a1) = 0; // [190] 0x14033e340 Engine_PauseVoiceLimitGroup
    virtual int32_t vfn_191(uint32_t a0, float a1) = 0; // [191] 0x140354be0 Engine_ResumeCategory
    virtual int32_t vfn_192(uint32_t* a0) = 0; // [192] 0x14031de60 Engine_CreateSyncGroup
    virtual int32_t vfn_193(uint32_t a0) = 0; // [193] 0x140326800 Engine_DestroyCategory
    virtual int32_t vfn_194(uint32_t a0) = 0; // [194] 0x140353f00 Engine_ResetCategory
    virtual int32_t vfn_195() = 0; // [195] 0x140353cf0 Engine_ResetAllCategories
    virtual int32_t vfn_196(uint32_t a0, uint32_t* a1, void* a2) = 0; // [196] 0x140328370 Engine_EnumActiveSounds
    virtual int32_t vfn_197(uint32_t a0, uint32_t* a1, uint32_t* a2, float* a3) = 0; // [197] 0x1403279c0 Engine_EnumListeners
    virtual int32_t vfn_198(uint32_t a0, float* a1) = 0; // [198] 0x140336990 Engine_GetEmitter3DSphereRadius
    virtual int32_t vfn_199(uint32_t a0, void* a1) = 0; // [199] 0x140331230 Engine_GetEmitter3DBoxSize
    virtual int32_t vfn_200(uint32_t a0, uint32_t a1, uint32_t* a2, void* a3, uint32_t a4, uint32_t* a5, uint32_t* a6) = 0; // [200] 0x140332c00 Engine_GetEmitter3DLineRange
    virtual int32_t vfn_201(uint32_t a0, uint32_t* a1, void* a2, uint32_t* a3, uint32_t* a4) = 0; // [201] 0x140332e70 Engine_GetEmitter3DLineAll
    virtual int32_t vfn_202(uint32_t a0, uint32_t* a1, uint32_t a2, uint32_t* a3, void* a4, uint32_t a5, uint32_t* a6, uint32_t* a7) = 0; // [202] 0x140333e50 Engine_GetEmitter3DPolygonRange
    virtual int32_t vfn_203(uint32_t a0, uint32_t* a1, uint32_t* a2, void* a3, uint32_t* a4, uint32_t* a5) = 0; // [203] 0x1403340c0 Engine_GetEmitter3DPolygonAll
    virtual int32_t vfn_204(uint32_t a0, uint32_t a1, uint32_t* a2, void* a3, uint32_t* a4) = 0; // [204] 0x1403333e0 Engine_GetEmitter3DPolyPoints
    virtual int32_t vfn_205(uint32_t a0, void* a1, uint32_t* a2, uint32_t* a3, uint32_t a4, uint32_t* a5, uint64_t* a6, float* a7, float* a8) = 0; // [205] 0x140336ba0 Engine_GetEmitter3DTerrain2D
    virtual int32_t vfn_206(uint32_t a0, void* a1, uint32_t* a2, uint32_t* a3, uint32_t* a4, uint32_t a5, uint32_t* a6, uint32_t* a7, float* a8, float* a9) = 0; // [206] 0x140336ea0 Engine_GetEmitter3DTerrain3D
    virtual int32_t vfn_207(uint32_t a0, uint32_t* a1, uint32_t* a2, float* a3, uint8_t* a4) = 0; // [207] 0x140327c10 Engine_EnumEmitters
    virtual int32_t vfn_208(uint32_t a0, void* a1) = 0; // [208] 0x140331360 Engine_GetEmitter3DZoneBoxSize
    virtual int32_t vfn_209(uint32_t a0, uint32_t* a1, uint32_t* a2, void* a3, uint32_t* a4, uint32_t* a5) = 0; // [209] 0x1403342a0 Engine_GetEmitter3DZonePolygon
    virtual int32_t vfn_210(uint32_t a0, uint32_t* a1, uint32_t* a2, float* a3, uint8_t* a4) = 0; // [210] 0x140327fc0 Engine_EnumEffectGroups
    virtual int32_t vfn_211(uint32_t a0, void* a1) = 0; // [211] 0x140331450 Engine_GetEffectGroupBoxSize
    virtual int32_t vfn_212(uint32_t a0, bool a1) = 0; // [212] 0x140368620 SoundEngineGraph::SetTree9A8
    virtual int32_t vfn_213(uint32_t a0, bool a1) = 0; // [213] 0x1403683f0 SoundEngineGraph::SetTree9B8
    virtual int32_t vfn_214(uint32_t a0, bool* a1) = 0; // [214] 0x14033d050 Engine_IsAssetSolo
    virtual int32_t vfn_215(uint32_t a0, bool* a1) = 0; // [215] 0x14033cf60 Engine_IsAssetMuted
    virtual int32_t vfn_216() = 0; // [216] 0x140316ff0 Engine_ClearTree9A8
    virtual int32_t vfn_217() = 0; // [217] 0x140316ec0 Engine_ClearTree9B8
    virtual int32_t vfn_218() = 0; // [218] 0x140313d90 Engine_Mute
    virtual int32_t vfn_219() = 0; // [219] 0x1403278f0 Engine_EndSuspend
    virtual int32_t vfn_220(uint64_t* a0) = 0; // [220] 0x140336b10 Engine_GetOfflineMixSamples
    virtual int32_t vfn_221(int32_t a0) = 0; // [221] 0x14036c840 SoundEngineGraph::StepFrame
    virtual int32_t vfn_222(float a0, uint32_t a1, uint32_t a2) = 0; // [222] 0x14035f630 SoundEngineGraph::SetEngineParams9F4
    virtual int32_t vfn_223(float a0) = 0; // [223] 0x14035f520 SoundEngineGraph::SetEngineFloatA8C
    virtual int32_t vfn_224(float* a0) = 0; // [224] 0x140333b30: sync interval
    virtual int32_t vfn_225(float a0, float a1) = 0; // [225] 0x14035e9e0 SoundEngineGraph::SetEngineFloatsA84
    virtual int32_t vfn_226(uint32_t* a0, uint32_t* a1) = 0; // [226] 0x140333350 Engine_GetSyncValues
    virtual int32_t vfn_227(float a0) = 0; // [227] 0x14035a2a0 SoundEngineGraph::SetEngineFloat3AC
    virtual int32_t vfn_228(uint32_t* a0) = 0; // [228] 0x1403316e0 Engine_Get3DAirAbsorption
    virtual int32_t vfn_229(uint32_t a0, uint32_t* a1, uint32_t* a2, uint32_t* a3) = 0; // [229] 0x140333270 Engine_GetEnvPresetById
    virtual int32_t vfn_230(uint32_t* a0, uint32_t* a1, uint32_t* a2) = 0; // [230] 0x140331790 Engine_GetActiveEnvPreset
    virtual uint32_t vfn_231() = 0; // [231] 0x140334460: RNG seed
    virtual void vfn_232(uint32_t a0) = 0; // [232] 0x1403604b0 SoundEngineGraph::SetEngineU1E8
    virtual int32_t vfn_233(void* a0, void* a1) = 0; // [233] 0x140416260 AudioEngineContext::SetMixerCallback
    virtual ~ISoundEngine() {} // [234] +0x750
};
static_assert(sizeof(ISoundEngine) == 0x08, "ISoundEngine size");

// ============================================================================
// SoundEngineBase (VT 0x1405c6e98 / 0x1405c7798, size 0xAF8)
// ============================================================================

class SoundEngineBase : public ISoundEngine, public IntrusiveNode<SoundEngineBase> {
public:
    CriticalSectionLock m_lock0;                // +0x020
    CriticalSectionLock m_lock1;                // +0x050
    CriticalSectionLock m_lock2;                // +0x080
    CriticalSectionLock m_lock3;                // +0x0b0
    CriticalSectionLock m_lock4;                // +0x0e0
    CriticalSectionLock m_lock5;                // +0x110
    SRWLockObj m_srw0;                          // +0x140
    SRWLockObj m_srw1;                          // +0x148
    SRWLockObj m_srw2;                          // +0x150
    SRWLockObj m_srw3;                          // +0x158
    SRWLockObj m_srw4;                          // +0x160
    SRWLockObj m_srw5;                          // +0x168
    SRWLockObj m_srw6;                          // +0x170
    MixerExtension* m_ext;                      // +0x178
    void* m_meterCb;                            // +0x180
    void* m_f188;                               // +0x188
    void* m_mixer;                              // +0x190
    void* m_f198;                               // +0x198
    void* m_f1a0;                               // +0x1a0
    uint32_t m_f1a8;                            // +0x1a8
    uint32_t m_pad1ac;                          // +0x1ac
    IntrusiveList<EngineSubNode1B0> m_list1b0;  // +0x1b0..+0x1cf
    uint32_t m_f1d0;                            // +0x1d0
    uint32_t m_pad1d4;                          // +0x1d4
    void* m_f1d8;                               // +0x1d8
    uint32_t m_f1e0;                            // +0x1e0
    uint32_t m_pad1e4;                          // +0x1e4
    uint64_t m_f1e8;                            // +0x1e8 (1)
    uint32_t m_f1f0;                            // +0x1f0
    uint32_t m_pad1f4;                          // +0x1f4
    void* m_f1f8;                               // +0x1f8
    uint32_t m_flags;                           // +0x200
    uint32_t m_f204;                            // +0x204
    uint32_t m_f208;                            // +0x208
    volatile uint32_t m_f20c;                          // +0x20c
    volatile uint32_t m_f210;                          // +0x210
    uint32_t m_f214;                            // +0x214
    volatile uint32_t m_f218;                          // +0x218
    uint32_t m_f21c;                            // +0x21c
    uint32_t m_f220;                            // +0x220
    uint16_t m_f224;                            // +0x224
    uint16_t m_pad226;                          // +0x226
    void* m_f228;                               // +0x228
    uint32_t m_f230;                            // +0x230
    uint32_t m_pad234;                          // +0x234
    IAllocator* m_alloc0;                       // +0x238
    IAllocator* m_alloc1;                       // +0x240
    IAllocator* m_alloc2;                       // +0x248
    IAllocator* m_alloc3;                       // +0x250
    void* m_f258;                               // +0x258
    void* m_f260;                               // +0x260
    Ktsl2NamedEvent m_evCbDone;                 // +0x268 (KTSL2HlCbDone)
    ThreadWrapper m_thread0;                    // +0x270..+0x2bf
    Ktsl2NamedEvent m_evUpdate;                 // +0x2c0 (KTSL2HLUpdate)
    Ktsl2NamedEvent m_evBegBlk;                 // +0x2c8 (KTSL2HLBegBLK)
    Ktsl2NamedEvent m_evEndBlk;                 // +0x2d0 (KTSL2HLEndBLK)
    uint8_t m_f2d8;                             // +0x2d8
    uint8_t m_f2d9;                             // +0x2d9
    uint16_t m_pad2da;                          // +0x2da
    uint32_t m_f2dc;                            // +0x2dc
    uint32_t m_f2e0;                            // +0x2e0
    uint32_t m_pad2e4;                          // +0x2e4
    ThreadWrapper m_thread1;                    // +0x2e8..+0x337
    Ktsl2NamedEvent m_evCommit;                 // +0x338 (KTSL2HLCommit)
    uint8_t m_f340;                             // +0x340
    uint8_t m_pad341[3];                        // +0x341
    volatile uint32_t m_f344;                          // +0x344
    uint64_t m_pad348;                          // +0x348
    uint8_t m_muted;                            // +0x350
    uint8_t m_pad351[3];                        // +0x351
    volatile uint32_t m_f354;                          // +0x354
    volatile uint32_t m_f358;                          // +0x358
    uint32_t m_pad35c;                          // +0x35c
    Ktsl2NamedEvent m_evSyncRender;             // +0x360 (KTSL2HLSyncRender)
    void* m_f368;                               // +0x368
    IntrusiveList<EngineSubNode370> m_list370;  // +0x370..+0x38f
    void* m_subObjs390;                         // +0x390
    uint32_t m_subObjCount;                     // +0x398
    float m_f39c;                               // +0x39c (1.0f)
    float m_f3a0;                               // +0x3a0 (1.0f)
    float m_f3a4;                               // +0x3a4 (1.0f)
    float m_f3a8;                               // +0x3a8 (1.0f)
    float m_f3ac;                               // +0x3ac (-1.0f)
    uint32_t m_f3b0;                            // +0x3b0
    SpeakerAngleObj m_subObj3b4;                // +0x3b4..+0x3bf
    void* m_f3c0;                               // +0x3c0
    void* m_f3c8;                               // +0x3c8
    void* m_busTable;                           // +0x3d0
    uint32_t m_busCount;                        // +0x3d8
    uint32_t m_f3dc[16];                        // +0x3dc..+0x41b (8x uint64 zeroed in ctor body)
    uint32_t m_pad41c;                          // +0x41c
    void* m_f420;                               // +0x420
    uint32_t m_f428;                            // +0x428
    uint32_t m_pad42c;                          // +0x42c
    AvlMultiTree<MultiNode1> m_tree430;         // +0x430..+0x43f
    void* m_f440;                               // +0x440
    void* m_f448;                               // +0x448
    void* m_f450;                               // +0x450
    void* m_f458;                               // +0x458
    void* m_f460;                               // +0x460
    uint32_t m_f468;                            // +0x468
    uint32_t m_pad46c;                          // +0x46c
    void* m_f470;                               // +0x470
    uint32_t m_f478;                            // +0x478
    uint32_t m_pad47c;                          // +0x47c
    EngineF480Block m_f480;                     // +0x480..+0x4ff
    Ktsl2NamedEvent m_evSfxFreeCmd;             // +0x500 (SfxFreeCmd)
    Ktsl2NamedEvent m_evSfxSendNot;             // +0x508 (SfxSendNot)
    Ktsl2NamedEvent m_evStrFreeCmd;             // +0x510 (StrFreeCmd)
    Ktsl2NamedEvent m_evStrSendNot;             // +0x518 (StrSendNot)
    Ktsl2NamedEvent m_evFxModDone;              // +0x520 (FxModDone)
    AvlMultiTree<MultiNode3> m_tree528;         // +0x528..+0x537
    AvlMultiTree<MultiNode2> m_tree538;         // +0x538..+0x547
    AvlMultiTree<MultiNode5> m_tree548;         // +0x548..+0x557
    AvlMultiTree<MultiNode4> m_tree558;         // +0x558..+0x567
    AvlMultiTree<MultiNode0> m_tree568;         // +0x568..+0x577
    DerivedIntrusiveList<AliasNode> m_aliases;  // +0x578..+0x597
    AvlMultiTree<MultiNode6> m_tree598;         // +0x598..+0x5a7
    AvlMultiTree<MultiNode9> m_tree5a8;         // +0x5a8..+0x5b7
    AvlMultiTree<MultiNode7> m_tree5b8;         // +0x5b8..+0x5c7
    AvlMultiTree<MultiNode8> m_tree5c8;         // +0x5c8..+0x5d7
    DerivedIntrusiveList<BankRefNode> m_bankRefs[6]; // +0x5d8..+0x697
    AvlTree<SfxSoundInstance> m_sfxTree;        // +0x698..+0x6a7
    IntrusiveList<SfxSoundInstance> m_sfxLists[3]; // +0x6a8..+0x707
    AvlTree<StreamSoundInstance> m_strTree;     // +0x708..+0x717
    IntrusiveList<StreamSoundInstance> m_strLists[3]; // +0x718..+0x777
    AvlTree<MemorySoundInstance> m_memTree;     // +0x778..+0x787
    IntrusiveList<MemorySoundInstance> m_memLists[3]; // +0x788..+0x7e7
    AvlTree<TreeNode2> m_catTree;               // +0x7e8..+0x7f7
    IntrusiveList<TreeNode2> m_catLists[3];     // +0x7f8..+0x857
    AvlTree<TreeNode7> m_grpTree;               // +0x858..+0x867
    IntrusiveList<TreeNode7> m_grpList;         // +0x868..+0x887
    AvlTree<TreeNode1> m_tree888;               // +0x888..+0x897
    AvlTree<Emitter3DBase> m_emitTree;          // +0x898..+0x8a7
    DerivedIntrusiveList<Emitter3DBase> m_emitLists[3]; // +0x8a8..+0x907
    AvlTree<Listener3DBase> m_lisTree;          // +0x908..+0x917
    IntrusiveList<Listener3DBase> m_lisLists[3];// +0x918..+0x977
    AvlTree<TreeNode3> m_tree978;               // +0x978..+0x987
    AvlTree<TreeNode0> m_tree988;               // +0x988..+0x997
    volatile uint32_t m_f998;                          // +0x998
    volatile uint32_t m_f99c;                          // +0x99c
    uint32_t m_f9a0;                            // +0x9a0
    uint32_t m_pad9a4;                          // +0x9a4
    AvlTree<TreeNode6> m_tree9a8;               // +0x9a8..+0x9b7
    AvlTree<TreeNode6> m_tree9b8;               // +0x9b8..+0x9c7
    uint64_t m_f9c8;                            // +0x9c8
    uint64_t m_f9d0;                            // +0x9d0
    uint64_t m_f9d8;                            // +0x9d8
    uint64_t m_f9e0;                            // +0x9e0
    uint64_t m_f9e8;                            // +0x9e8
    uint64_t m_f9f0;                            // +0x9f0
    uint64_t m_pad9f8;                          // +0x9f8
    uint32_t m_fa00;                            // +0xa00
    uint8_t m_pada04[0x80];                     // +0xa04..+0xa83
    uint32_t m_fa84;                            // +0xa84
    uint32_t m_fa88;                            // +0xa88
    uint8_t m_pada8c[0x0c];                     // +0xa8c..+0xa97
    IntrusiveList<PendingStopNode> m_stopLists[3]; // +0xa98..+0xaf7

    SoundEngineBase(const EngineCreateParam* param, void* extMem); // 0x140305690
virtual int32_t vfn_000(); // [0] 0x14033cdc0: is-ready check
    virtual int32_t vfn_001(uint8_t* a0); // [1] 0x140332910 Engine_GetStats
    virtual int32_t vfn_002(void* a0, void* a1); // [2] 0x14036c680 SoundEngineGraph::SetCallback258
    virtual int32_t vfn_003(const void* a0, uint32_t a1); // [3] 0x140354030 Engine_ResetGlobalBank
    virtual int32_t vfn_004(); // [4] 0x140314610 Engine_SyncCommit
    virtual int32_t vfn_005(const void* a0, uint32_t a1, void* a2, void** a3); // [5] 0x14031e230 Engine_CreateStreamReaderMem
    virtual int32_t vfn_006(const void* a0, uint32_t a1, void* a2, void** a3); // [6] 0x14031e070 Engine_CreateStreamReaderCb
    virtual int32_t vfn_007(void* a0); // [7] 0x140326ca0 Engine_DestroyDspEffect
    virtual int32_t vfn_008(uint32_t a0, void** a1, IAllocator* a2); // [8] 0x14030ef10 Engine_CreateMemoryBank2
    virtual int32_t vfn_009(uint32_t a0, void** a1, IAllocator* a2); // [9] 0x14030ecd0 Engine_CreateMemoryBank
    virtual int32_t vfn_010(void* a0); // [10] 0x14032e3f0 Engine_FreeStreamReader
    virtual int32_t vfn_011(void* a0); // [11] 0x140346090 Engine_RegisterLoadedBank
    virtual int32_t vfn_012(const void* a0, uint32_t a1, void** a2, void* a3); // [12] 0x140346240 Engine_LoadBank
    virtual int32_t vfn_013(const void* a0, uint32_t a1, void** a2, void* a3); // [13] 0x140345d60 Engine_LoadPatchBank
    virtual int32_t vfn_014(void* a0); // [14] 0x14036f040 SoundEngineGraph::UnloadBank
    virtual int32_t vfn_015(void* a0, void* a1); // [15] 0x1403481c0 Engine_AttachBankStream
    virtual int32_t vfn_016(void* a0, void** a1); // [16] 0x140374680 SoundEngineGraph::DetachStreamBank
    virtual int32_t vfn_017(const uint8_t* a0, uint32_t a1); // [17] 0x14033d3e0 Engine_RegisterKtsrSubBank
    virtual int32_t vfn_018(); // [18] 0x14033cc60 Engine_UnloadAllBanks
    virtual int32_t vfn_019(uint32_t a0); // [19] 0x14033ca60 Engine_UnloadBankById
    virtual int32_t vfn_020(uint32_t a0, const uint32_t* a1); // [20] 0x140317200 Engine_CommitHandles
    virtual int32_t vfn_021(); // [21] 0x140319380 Engine_Commit
    virtual int32_t vfn_022(uint32_t a0, uint32_t a1, const void* a2); // [22] 0x14035e200 SoundEngineGraph::SetSubObj390Params
    virtual int32_t vfn_023(uint32_t a0, uint32_t a1, uint8_t* a2); // [23] 0x140333050 Engine_GetListener3DParams
    virtual int32_t vfn_024(uint32_t a0, uint32_t a1, const void* a2); // [24] 0x14035dd20 SoundEngineGraph::SetBusParams
    virtual int32_t vfn_025(uint32_t a0, uint32_t a1, uint8_t* a2); // [25] 0x1403327a0 Engine_GetDrcDefaultParams
    virtual int32_t vfn_026(uint32_t a0, uint32_t a1, uint8_t* a2); // [26] 0x140332590 Engine_GetDrcParams
    virtual int32_t vfn_027(uint32_t* a0); // [27] 0x140332520: DRC count
    virtual int32_t vfn_028(uint32_t a0, uint32_t* a1); // [28] 0x140332700 Engine_GetDrcIdByIndex
    virtual int32_t vfn_029(uint32_t a0, float a1, float a2); // [29] 0x14035a9a0 SoundEngineGraph::SetBusFadeTime
    virtual int32_t vfn_030(uint32_t a0, float a1, float a2); // [30] 0x14035abe0 SoundEngineGraph::SetBusFadeRate
    virtual int32_t vfn_031(uint32_t a0, float* a1, float* a2); // [31] 0x140332030 Engine_GetCategoryVolume
    virtual int32_t vfn_032(uint32_t* a0); // [32] 0x140331fc0: category count
    virtual int32_t vfn_033(uint32_t a0, uint32_t* a1); // [33] 0x140332130 Engine_GetCategoryIdByIndex
    virtual int32_t vfn_034(uint32_t* a0); // [34] 0x140320210 Engine_CreatePointSpatialEmitter
    virtual int32_t vfn_035(float a0, uint32_t* a1); // [35] 0x140321e20 Engine_CreateSphereEmitter
    virtual int32_t vfn_036(const float* a0, uint32_t* a1); // [36] 0x14031d260 Engine_CreateBoxEmitter
    virtual int32_t vfn_037(uint32_t a0, const void* a1, uint32_t a2, const void* a3, uint32_t* a4); // [37] 0x14031ef80 Engine_CreatePolyLineEmitter
    virtual int32_t vfn_038(float a0, uint32_t a1, const void* a2, uint32_t a3, const uint32_t* a4, uint32_t* a5); // [38] 0x1403205a0 Engine_CreatePolygonEmitter
    virtual int32_t vfn_039(uint32_t a0, const void* a1, uint32_t a2, uint32_t* a3); // [39] 0x14031fc70 Engine_CreatePointCloudEmitter
    virtual int32_t vfn_040(const void* a0, uint32_t a1, uint32_t a2, uint32_t a3, const void* a4, float a5, uint32_t a6, uint32_t* a7); // [40] 0x140322220 Engine_CreateGrid2DEmitter
    virtual int32_t vfn_041(const void* a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, const void* a5, float a6, uint32_t a7, uint32_t* a8); // [41] 0x140325bd0 Engine_CreateVoxelGridEmitter
    virtual int32_t vfn_042(uint32_t a0); // [42] 0x140326ac0 Engine_DestroyListener
    virtual int32_t vfn_043(uint32_t a0, uint32_t a1, const void* a2); // [43] 0x14035a3b0 SoundEngineGraph::SetSub278Params
    virtual int32_t vfn_044(uint32_t a0, uint32_t a1, uint8_t* a2); // [44] 0x140331ca0 Engine_GetEmitter3DTransform
    virtual int32_t vfn_045(uint32_t a0, uint32_t a1, float* a2); // [45] 0x1403319c0 Engine_GetEmitter3DDistance
    virtual int32_t vfn_046(uint32_t a0, uint32_t* a1); // [46] 0x140331ea0 Engine_GetEmitter3DShapeType
    virtual int32_t vfn_047(uint32_t a0, void* a1, void* a2); // [47] 0x140331880 Engine_GetEmitter3DCalcResult
    virtual int32_t vfn_048(const float* a0, uint32_t a1, uint32_t a2, uint32_t* a3); // [48] 0x14031d700 Engine_CreatePointEmitter
    virtual int32_t vfn_049(float a0, uint32_t a1, const void* a2, uint32_t a3, const uint32_t* a4, uint32_t a5, uint32_t a6, uint32_t* a7); // [49] 0x140321210 Engine_CreatePolygonAmbientEmitter
    virtual int32_t vfn_050(uint32_t a0, uint32_t* a1); // [50] 0x14031ed00 Engine_CreateAmbientEmitter
    virtual int32_t vfn_051(uint32_t a0, uint32_t a1); // [51] 0x140312a50 Engine_AttachEmitterToAmbient
    virtual int32_t vfn_052(uint32_t a0, uint32_t a1); // [52] 0x1403274e0 Engine_DetachEmitter3DChild
    virtual int32_t vfn_053(uint32_t a0); // [53] 0x140327090 Engine_DisableEmitter3D
    virtual int32_t vfn_054(uint32_t a0, uint32_t* a1); // [54] 0x140331540 Engine_GetEmitter3DZoneFlags
    virtual int32_t vfn_055(uint32_t a0, uint32_t a1); // [55] 0x14035a020 SoundEngineGraph::SetEmitterTag
    virtual int32_t vfn_056(uint32_t a0, uint32_t a1, const void* a2); // [56] 0x14035eb60 SoundEngineGraph::SetEmitterParams
    virtual int32_t vfn_057(uint32_t a0, uint32_t a1, uint8_t* a2); // [57] 0x140333960 Engine_GetEmitter3DZoneParams
    virtual int32_t vfn_058(uint32_t a0, float a1); // [58] 0x14030d810 Engine_SetEmitterFadeTime
    virtual int32_t vfn_059(uint32_t a0, float a1); // [59] 0x140337100 Engine_FadeEmitter3D
    virtual int32_t vfn_060(uint32_t a0, uint32_t a1, uint32_t a2, const void* a3); // [60] 0x14035f140 SoundEngineGraph::SetAllEmitterParams
    virtual int32_t vfn_061(uint32_t a0, uint32_t a1, float a2); // [61] 0x14030d9e0 Engine_SetEmitterFadeTimeByTag
    virtual int32_t vfn_062(uint32_t a0, uint32_t a1, float a2); // [62] 0x1403372d0 Engine_FadeEmitter3DByFilter
    virtual int32_t vfn_063(uint32_t a0, float a1, uint32_t a2, uint32_t a3, float a4); // [63] 0x14030db30 Engine_SetEmitterParamByTag
    virtual int32_t vfn_064(uint32_t a0, float a1, uint32_t a2, uint32_t a3, float a4); // [64] 0x140337420 Engine_SetEmitter3DFadeParamByFilter
    virtual int32_t vfn_065(const float* a0, uint32_t a1, uint32_t* a2); // [65] 0x14031dad0 Engine_CreateListener
    virtual int32_t vfn_066(uint32_t a0); // [66] 0x1403271d0 Engine_DisableEffectGroup3D
    virtual int32_t vfn_067(uint32_t a0, uint32_t* a1); // [67] 0x140331610 Engine_GetEffectGroupFlags
    virtual int32_t vfn_068(uint32_t a0, uint32_t a1); // [68] 0x14035a160 SoundEngineGraph::SetListenerTag
    virtual int32_t vfn_069(uint32_t a0, uint32_t a1, const void* a2); // [69] 0x14035fbd0 SoundEngineGraph::SetListenerParams
    virtual int32_t vfn_070(uint32_t a0, uint32_t a1, uint8_t* a2); // [70] 0x140333c90 Engine_GetEffectGroupParams
    virtual int32_t vfn_071(uint32_t a0, float a1); // [71] 0x14030de90 Engine_SetListenerFadeTime
    virtual int32_t vfn_072(uint32_t a0, float a1); // [72] 0x140337780 Engine_FadeEffectGroup
    virtual int32_t vfn_073(uint32_t a0, uint32_t a1, uint32_t a2, const void* a3); // [73] 0x140360110 SoundEngineGraph::SetAllListenerParams
    virtual int32_t vfn_074(uint32_t a0, uint32_t a1, float a2); // [74] 0x14030e060 Engine_SetListenerFadeTimeByTag
    virtual int32_t vfn_075(uint32_t a0, uint32_t a1, float a2); // [75] 0x140337950 Engine_FadeEffectGroupByFilter
    virtual int32_t vfn_076(uint32_t a0, float a1, uint32_t a2, uint32_t a3, float a4); // [76] 0x14030e1b0 Engine_SetListenerParamByTag
    virtual int32_t vfn_077(uint32_t a0, float a1, uint32_t a2, uint32_t a3, float a4); // [77] 0x140337aa0 Engine_SetEffectGroupFadeParamByFilter
    virtual int32_t vfn_078(uint32_t a0, uint32_t a1, bool a2); // [78] 0x140312c00 Engine_LinkEmitterListener
    virtual int32_t vfn_079(uint32_t a0, uint32_t a1); // [79] 0x1403276d0 Engine_DetachEffectGroupFromEmitter
    virtual int32_t vfn_080(uint32_t a0, const float* a1, float* a2, float* a3); // [80] 0x140331060 Engine_CalcEmitterAttenuation
    virtual int32_t vfn_081(const void* a0, const void* a1, float* a2, float* a3); // [81] 0x140331b10 Engine_GetOcclusionBetween
    virtual int32_t vfn_082(uint32_t a0); // [82] 0x140314530 Engine_HasSoundAsset598
    virtual int32_t vfn_083(uint32_t a0, uint32_t a1, void* a2); // [83] 0x140334b00 Engine_GetSoundInfo
    virtual int32_t vfn_084(uint32_t a0, uint32_t* a1); // [84] 0x140335980 Engine_GetSoundSubKeyCount
    virtual int32_t vfn_085(uint32_t a0, uint32_t a1, uint32_t* a2); // [85] 0x140335ab0 Engine_GetSoundSubKeyIndex
    virtual int32_t vfn_086(uint32_t a0, uint32_t a1, void* a2); // [86] 0x140335c80 Engine_GetSoundSubKeyInfo
    virtual int32_t vfn_087(uint32_t a0, uint32_t* a1); // [87] 0x1403351d0 Engine_GetSoundSectionCount
    virtual int32_t vfn_088(uint32_t a0, uint32_t a1, uint32_t* a2); // [88] 0x1403352f0 Engine_GetSoundSectionIndexById
    virtual int32_t vfn_089(uint32_t a0, uint32_t a1, uint32_t* a2); // [89] 0x140335480 Engine_GetSoundSectionInfo
    virtual int32_t vfn_090(uint32_t a0, uint32_t a1, uint32_t* a2, uint32_t a3); // [90] 0x1403357a0 Engine_GetSoundSectionTransitions
    virtual int32_t vfn_091(uint32_t a0, char* a1, uint32_t a2); // [91] 0x140334ff0 Engine_GetSoundName
    virtual int32_t vfn_092(uint32_t a0, uint32_t a1, char* a2, uint32_t a3); // [92] 0x140335f10 Engine_GetSoundSubKeyName
    virtual int32_t vfn_093(uint32_t a0, uint32_t a1, char* a2, uint32_t a3); // [93] 0x1403355e0 Engine_GetSoundSectionName
    virtual int32_t vfn_094(uint32_t a0, uint32_t a1, void* a2, uint32_t a3); // [94] 0x140334d70 Engine_GetSoundUserData
    virtual int32_t vfn_095(const void* a0, uint32_t* a1); // [95] 0x140340ce0 Engine_PlaySound
    virtual int32_t vfn_096(const void* a0, uint32_t* a1); // [96] 0x1403412d0 Engine_PlayCustomStream
    virtual int32_t vfn_097(uint32_t a0); // [97] 0x1403798f0 EngineWaitStub::WaitStreamLoad
    virtual int32_t vfn_098(uint32_t a0, void** a1, bool a2); // [98] 0x1403337a0 Engine_AcquireStreamBlock
    virtual int32_t vfn_099(uint32_t a0, uint32_t a1, bool a2); // [99] 0x14033d270 Engine_PushStreamBlock
    virtual uint32_t vfn_100(const uint32_t* a0, uint32_t a1, uint8_t* a2, int32_t* a3); // [100] 0x140336440 Engine_GetPlayerSnapshotsBatch
    virtual int32_t vfn_101(uint32_t a0, void* a1); // [101] 0x140336330 Engine_GetPlayerSnapshot
    virtual uint32_t vfn_102(const uint32_t* a0, uint32_t a1, uint32_t* a2, int32_t* a3); // [102] 0x140336710 Engine_GetPlayerStatesBatch
    virtual int32_t vfn_103(uint32_t a0, uint32_t* a1); // [103] 0x140336600 Engine_GetPlayerState
    virtual int32_t vfn_104(uint32_t a0, uint32_t* a1); // [104] 0x140336110 Engine_GetPlayerStreamSectionCount
    virtual int32_t vfn_105(uint32_t a0, uint32_t a1, void* a2, void* a3); // [105] 0x1403361e0 Engine_GetPlayerStreamInfo
    virtual int32_t vfn_106(uint32_t a0, float a1, float a2); // [106] 0x1403629f0 SoundEngineGraph::SetSoundParam02
    virtual int32_t vfn_107(uint32_t a0, uint32_t a1, float a2, float a3); // [107] 0x140369b70 SoundEngineGraph::SetSoundTrackGain
    virtual int32_t vfn_108(uint32_t a0, uint32_t a1, const uint32_t* a2, const float* a3, const float* a4); // [108] 0x14036a9f0 SoundEngineGraph::SetSoundTrackGains
    virtual int32_t vfn_109(uint32_t a0, float a1, float a2); // [109] 0x1403669a0 SoundEngineGraph::SetSoundParam04
    virtual int32_t vfn_110(uint32_t a0, float a1, float a2); // [110] 0x140364500 SoundEngineGraph::SetSoundParam08
    virtual int32_t vfn_111(uint32_t a0, float a1, float a2); // [111] 0x140363760 SoundEngineGraph::SetSoundParam10
    virtual int32_t vfn_112(uint32_t a0, uint32_t a1); // [112] 0x140365280 SoundEngineGraph::SetSoundAsset
    virtual int32_t vfn_113(uint32_t a0, uint32_t a1); // [113] 0x140360540 SoundEngineGraph::SetSoundSub278
    virtual int32_t vfn_114(uint32_t a0, uint32_t a1, const void* a2); // [114] 0x140361250 SoundEngineGraph::SetSoundSub278Params
    virtual int32_t vfn_115(uint32_t a0, uint32_t a1, uint8_t* a2); // [115] 0x140334840 Engine_GetPlayerEmitter3DTransform
    virtual int32_t vfn_116(uint32_t a0, uint32_t a1, float* a2); // [116] 0x140334740 Engine_GetPlayerDistance
    virtual int32_t vfn_117(uint32_t a0, void* a1); // [117] 0x14036b980 SoundEngineGraph::SetSoundPtr80
    virtual int32_t vfn_118(uint32_t a0, uint64_t* a1); // [118] 0x1403368d0 Engine_GetPlayerUserData
    virtual int32_t vfn_119(uint32_t a0, uint32_t a1, float a2); // [119] 0x140368850 SoundEngineGraph::SetSoundVirtual10
    virtual int32_t vfn_120(uint32_t a0, uint32_t a1, uint32_t a2); // [120] 0x140369640 SoundEngineGraph::SetSoundStreamParam4
    virtual int32_t vfn_121(uint32_t a0, float a1, bool a2); // [121] 0x140367720 SoundEngineGraph::SetSoundParam400
    virtual int32_t vfn_122(uint32_t a0, float a1); // [122] 0x140359e50 SoundEngineGraph::SetSoundFloat800
    virtual int32_t vfn_123(uint32_t a0); // [123] 0x140354450 Engine_ResetMemPlayerState
    virtual int32_t vfn_124(uint32_t a0, uint32_t a1); // [124] 0x1403545e0 Engine_ResetMemPlayerSection
    virtual int32_t vfn_125(uint32_t a0, bool a1); // [125] 0x14034a030 Engine_ReleasePlayer
    virtual int32_t vfn_126(); // [126] 0x1403483a0 Engine_ReleaseAllPlayers
    virtual int32_t vfn_127(uint32_t a0, uint32_t a1, float a2); // [127] 0x14036d250 SoundEngineGraph::StopSound
    virtual int32_t vfn_128(uint32_t a0, uint32_t a1, float a2); // [128] 0x14036de60 SoundEngineGraph::StopByAsset
    virtual int32_t vfn_129(void* a0, uint32_t a1, float a2); // [129] 0x14036e4c0 SoundEngineGraph::StopByBank
    virtual int32_t vfn_130(uint32_t a0, float a1); // [130] 0x14036c9c0 SoundEngineGraph::StopAll
    virtual int32_t vfn_131(uint32_t a0, float a1); // [131] 0x14033e7b0 Engine_PausePlayer
    virtual int32_t vfn_132(uint32_t a0, float a1); // [132] 0x140355050 Engine_ResumePlayer
    virtual int32_t vfn_133(int32_t a0, uint32_t a1, float a2, float a3); // [133] 0x140362c30 SoundEngineGraph::SetAllSoundParam02
    virtual int32_t vfn_134(int32_t a0, uint32_t a1, uint32_t a2, float a3, float a4); // [134] 0x14036a050 SoundEngineGraph::SetAllSoundTrackGain
    virtual int32_t vfn_135(int32_t a0, uint32_t a1, uint32_t a2, const uint32_t* a3, const float* a4, const float* a5); // [135] 0x14036aed0 SoundEngineGraph::SetAllSoundTrackGains
    virtual int32_t vfn_136(int32_t a0, uint32_t a1, float a2, float a3); // [136] 0x140366be0 SoundEngineGraph::SetAllSoundParam04
    virtual int32_t vfn_137(int32_t a0, uint32_t a1, float a2, float a3); // [137] 0x140364740 SoundEngineGraph::SetAllSoundParam08
    virtual int32_t vfn_138(int32_t a0, uint32_t a1, float a2, float a3); // [138] 0x1403639c0 SoundEngineGraph::SetAllSoundParam10
    virtual int32_t vfn_139(int32_t a0, uint32_t a1, uint32_t a2); // [139] 0x140365500 SoundEngineGraph::SetAllSoundAsset
    virtual int32_t vfn_140(int32_t a0, uint32_t a1, uint32_t a2); // [140] 0x1403607f0 SoundEngineGraph::SetAllSoundSub278
    virtual int32_t vfn_141(int32_t a0, uint32_t a1, uint32_t a2, const void* a3); // [141] 0x140361810 SoundEngineGraph::SetAllSoundSub278Params
    virtual int32_t vfn_142(int32_t a0, uint32_t a1, void* a2); // [142] 0x14036baf0 SoundEngineGraph::SetAllSoundPtr80
    virtual int32_t vfn_143(int32_t a0, uint32_t a1, uint32_t a2, float a3); // [143] 0x140368a30 SoundEngineGraph::SetAllSoundVirtual10
    virtual int32_t vfn_144(int32_t a0, uint32_t a1, uint32_t a2, uint32_t a3); // [144] 0x140369800 SoundEngineGraph::SetAllSoundStreamParam4
    virtual int32_t vfn_145(int32_t a0, uint32_t a1, float a2, bool a3); // [145] 0x1403678e0 SoundEngineGraph::SetAllSoundParam400
    virtual int32_t vfn_146(int32_t a0, uint32_t a1, uint32_t a2, float a3); // [146] 0x14036d470 SoundEngineGraph::StopByTag
    virtual int32_t vfn_147(int32_t a0, uint32_t a1, float a2); // [147] 0x14033e980 Engine_PausePlayersByFilter
    virtual int32_t vfn_148(int32_t a0, uint32_t a1, float a2); // [148] 0x140355220 Engine_ResumePlayersByFilter
    virtual int32_t vfn_149(uint32_t a0); // [149] 0x140314200 Engine_HasEffectAsset
    virtual int32_t vfn_150(uint32_t a0, char* a1, uint32_t a2); // [150] 0x140332240 Engine_GetChainPresetName
    virtual int32_t vfn_151(uint32_t a0, uint32_t* a1, uint32_t a2); // [151] 0x1403323b0 Engine_GetChainPresetBusIds
    virtual int32_t vfn_152(uint32_t a0, float a1, uint32_t* a2); // [152] 0x1403107a0 Engine_PlayEffectById
    virtual int32_t vfn_153(const void* a0, bool a1, uint32_t a2, const uint32_t* a3, float a4, uint32_t* a5); // [153] 0x140310a40 Engine_CreateReverbEffect
    virtual int32_t vfn_154(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4); // [154] 0x14030f200 Engine_CreateDelayEffect
    virtual int32_t vfn_155(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4); // [155] 0x14030f760 Engine_CreateDelayModeEffect
    virtual int32_t vfn_156(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4); // [156] 0x140310ff0 Engine_CreateFilteredDelayEffect
    virtual int32_t vfn_157(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4); // [157] 0x14030fcc0 Engine_CreateSimpleEffect
    virtual int32_t vfn_158(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4); // [158] 0x140310230 Engine_CreateEqEffect
    virtual int32_t vfn_159(const void* a0, uint32_t a1, const uint32_t* a2, float a3, uint32_t* a4); // [159] 0x1403124e0 Engine_CreateMatrixEffect
    virtual int32_t vfn_160(uint32_t a0); // [160] 0x14033e210 Engine_PauseChain
    virtual int32_t vfn_161(uint32_t a0); // [161] 0x140354ab0 Engine_ResumeChain
    virtual int32_t vfn_162(uint32_t a0, bool* a1); // [162] 0x140314120 Engine_IsEffectChainPaused
    virtual int32_t vfn_163(uint32_t a0, bool a1); // [163] 0x14032c980 Engine_FinishChain
    virtual int32_t vfn_164(uint32_t a0); // [164] 0x140314070 Engine_HasEffectChain
    virtual int32_t vfn_165(uint32_t a0); // [165] 0x140314460 Engine_HasEffectGroupAsset
    virtual int32_t vfn_166(uint32_t a0, char* a1, uint32_t a2); // [166] 0x1403345d0 Engine_GetChainGroupName
    virtual int32_t vfn_167(uint32_t a0, float a1, uint32_t* a2); // [167] 0x140311550 Engine_PlayEffectGroup
    virtual int32_t vfn_168(uint32_t a0); // [168] 0x14033e580 Engine_PauseChainGroup
    virtual int32_t vfn_169(uint32_t a0); // [169] 0x140354e20 Engine_ResumeChainGroup
    virtual int32_t vfn_170(uint32_t a0, bool* a1); // [170] 0x140314380 Engine_IsEffectGroupPaused
    virtual int32_t vfn_171(uint32_t a0, bool a1); // [171] 0x14032d430 Engine_FinishGroup
    virtual int32_t vfn_172(uint32_t a0); // [172] 0x1403142d0 Engine_HasEffectGroup
    virtual int32_t vfn_173(uint32_t a0, uint32_t* a1); // [173] 0x14031e840 Engine_CreateTriggerGroup1
    virtual int32_t vfn_174(uint32_t a0, uint32_t* a1); // [174] 0x14031ea80 Engine_CreateTriggerGroup2
    virtual int32_t vfn_175(uint32_t a0); // [175] 0x140326e70 Engine_DestroyVoiceLimitGroup
    virtual int32_t vfn_176(uint32_t a0, float a1, float a2); // [176] 0x14035bb90 SoundEngineGraph::SetGroupParam02
    virtual int32_t vfn_177(uint32_t a0, uint32_t a1, float a2, float a3); // [177] 0x14035d350 SoundEngineGraph::SetGroupTrackGain
    virtual int32_t vfn_178(uint32_t a0, uint32_t a1, const uint32_t* a2, const float* a3, const float* a4); // [178] 0x14035d6d0 SoundEngineGraph::SetGroupTrackGains
    virtual int32_t vfn_179(uint32_t a0, float a1, float a2); // [179] 0x14035c9b0 SoundEngineGraph::SetGroupParam04
    virtual int32_t vfn_180(uint32_t a0, float a1, float a2); // [180] 0x14035c0f0 SoundEngineGraph::SetGroupParam08
    virtual int32_t vfn_181(uint32_t a0, float a1, float a2); // [181] 0x14035be30 SoundEngineGraph::SetGroupParam10
    virtual int32_t vfn_182(uint32_t a0, uint32_t a1); // [182] 0x14035c3b0 SoundEngineGraph::SetGroupAsset
    virtual int32_t vfn_183(uint32_t a0, uint32_t a1); // [183] 0x14035ae20 SoundEngineGraph::SetGroupSub278
    virtual int32_t vfn_184(uint32_t a0, uint32_t a1, const void* a2); // [184] 0x14035b410 SoundEngineGraph::SetGroupSub278Params
    virtual int32_t vfn_185(uint32_t a0, void* a1); // [185] 0x14035db30 SoundEngineGraph::SetGroupPtr80
    virtual int32_t vfn_186(uint32_t a0, uint32_t a1, float a2); // [186] 0x14035cea0 SoundEngineGraph::SetGroupVirtual10
    virtual int32_t vfn_187(uint32_t a0, uint32_t a1, uint32_t a2); // [187] 0x14035d140 SoundEngineGraph::SetGroupStreamParam4
    virtual int32_t vfn_188(uint32_t a0, float a1, bool a2); // [188] 0x14035cc70 SoundEngineGraph::SetGroupParam400
    virtual int32_t vfn_189(uint32_t a0, uint32_t a1, float a2); // [189] 0x14036cf70 SoundEngineGraph::StopGroup
    virtual int32_t vfn_190(uint32_t a0, float a1); // [190] 0x14033e340 Engine_PauseVoiceLimitGroup
    virtual int32_t vfn_191(uint32_t a0, float a1); // [191] 0x140354be0 Engine_ResumeCategory
    virtual int32_t vfn_192(uint32_t* a0); // [192] 0x14031de60 Engine_CreateSyncGroup
    virtual int32_t vfn_193(uint32_t a0); // [193] 0x140326800 Engine_DestroyCategory
    virtual int32_t vfn_194(uint32_t a0); // [194] 0x140353f00 Engine_ResetCategory
    virtual int32_t vfn_195(); // [195] 0x140353cf0 Engine_ResetAllCategories
    virtual int32_t vfn_196(uint32_t a0, uint32_t* a1, void* a2); // [196] 0x140328370 Engine_EnumActiveSounds
    virtual int32_t vfn_197(uint32_t a0, uint32_t* a1, uint32_t* a2, float* a3); // [197] 0x1403279c0 Engine_EnumListeners
    virtual int32_t vfn_198(uint32_t a0, float* a1); // [198] 0x140336990 Engine_GetEmitter3DSphereRadius
    virtual int32_t vfn_199(uint32_t a0, void* a1); // [199] 0x140331230 Engine_GetEmitter3DBoxSize
    virtual int32_t vfn_200(uint32_t a0, uint32_t a1, uint32_t* a2, void* a3, uint32_t a4, uint32_t* a5, uint32_t* a6); // [200] 0x140332c00 Engine_GetEmitter3DLineRange
    virtual int32_t vfn_201(uint32_t a0, uint32_t* a1, void* a2, uint32_t* a3, uint32_t* a4); // [201] 0x140332e70 Engine_GetEmitter3DLineAll
    virtual int32_t vfn_202(uint32_t a0, uint32_t* a1, uint32_t a2, uint32_t* a3, void* a4, uint32_t a5, uint32_t* a6, uint32_t* a7); // [202] 0x140333e50 Engine_GetEmitter3DPolygonRange
    virtual int32_t vfn_203(uint32_t a0, uint32_t* a1, uint32_t* a2, void* a3, uint32_t* a4, uint32_t* a5); // [203] 0x1403340c0 Engine_GetEmitter3DPolygonAll
    virtual int32_t vfn_204(uint32_t a0, uint32_t a1, uint32_t* a2, void* a3, uint32_t* a4); // [204] 0x1403333e0 Engine_GetEmitter3DPolyPoints
    virtual int32_t vfn_205(uint32_t a0, void* a1, uint32_t* a2, uint32_t* a3, uint32_t a4, uint32_t* a5, uint64_t* a6, float* a7, float* a8); // [205] 0x140336ba0 Engine_GetEmitter3DTerrain2D
    virtual int32_t vfn_206(uint32_t a0, void* a1, uint32_t* a2, uint32_t* a3, uint32_t* a4, uint32_t a5, uint32_t* a6, uint32_t* a7, float* a8, float* a9); // [206] 0x140336ea0 Engine_GetEmitter3DTerrain3D
    virtual int32_t vfn_207(uint32_t a0, uint32_t* a1, uint32_t* a2, float* a3, uint8_t* a4); // [207] 0x140327c10 Engine_EnumEmitters
    virtual int32_t vfn_208(uint32_t a0, void* a1); // [208] 0x140331360 Engine_GetEmitter3DZoneBoxSize
    virtual int32_t vfn_209(uint32_t a0, uint32_t* a1, uint32_t* a2, void* a3, uint32_t* a4, uint32_t* a5); // [209] 0x1403342a0 Engine_GetEmitter3DZonePolygon
    virtual int32_t vfn_210(uint32_t a0, uint32_t* a1, uint32_t* a2, float* a3, uint8_t* a4); // [210] 0x140327fc0 Engine_EnumEffectGroups
    virtual int32_t vfn_211(uint32_t a0, void* a1); // [211] 0x140331450 Engine_GetEffectGroupBoxSize
    virtual int32_t vfn_212(uint32_t a0, bool a1); // [212] 0x140368620 SoundEngineGraph::SetTree9A8
    virtual int32_t vfn_213(uint32_t a0, bool a1); // [213] 0x1403683f0 SoundEngineGraph::SetTree9B8
    virtual int32_t vfn_214(uint32_t a0, bool* a1); // [214] 0x14033d050 Engine_IsAssetSolo
    virtual int32_t vfn_215(uint32_t a0, bool* a1); // [215] 0x14033cf60 Engine_IsAssetMuted
    virtual int32_t vfn_216(); // [216] 0x140316ff0 Engine_ClearTree9A8
    virtual int32_t vfn_217(); // [217] 0x140316ec0 Engine_ClearTree9B8
    virtual int32_t vfn_218(); // [218] 0x140313d90 Engine_Mute
    virtual int32_t vfn_219(); // [219] 0x1403278f0 Engine_EndSuspend
    virtual int32_t vfn_220(uint64_t* a0); // [220] 0x140336b10 Engine_GetOfflineMixSamples
    virtual int32_t vfn_221(int32_t a0); // [221] 0x14036c840 SoundEngineGraph::StepFrame
    virtual int32_t vfn_222(float a0, uint32_t a1, uint32_t a2); // [222] 0x14035f630 SoundEngineGraph::SetEngineParams9F4
    virtual int32_t vfn_223(float a0); // [223] 0x14035f520 SoundEngineGraph::SetEngineFloatA8C
    virtual int32_t vfn_224(float* a0); // [224] 0x140333b30: sync interval
    virtual int32_t vfn_225(float a0, float a1); // [225] 0x14035e9e0 SoundEngineGraph::SetEngineFloatsA84
    virtual int32_t vfn_226(uint32_t* a0, uint32_t* a1); // [226] 0x140333350 Engine_GetSyncValues
    virtual int32_t vfn_227(float a0); // [227] 0x14035a2a0 SoundEngineGraph::SetEngineFloat3AC
    virtual int32_t vfn_228(uint32_t* a0); // [228] 0x1403316e0 Engine_Get3DAirAbsorption
    virtual int32_t vfn_229(uint32_t a0, uint32_t* a1, uint32_t* a2, uint32_t* a3); // [229] 0x140333270 Engine_GetEnvPresetById
    virtual int32_t vfn_230(uint32_t* a0, uint32_t* a1, uint32_t* a2); // [230] 0x140331790 Engine_GetActiveEnvPreset
    virtual uint32_t vfn_231(); // [231] 0x140334460: RNG seed
    virtual void vfn_232(uint32_t a0); // [232] 0x1403604b0 SoundEngineGraph::SetEngineU1E8
    virtual ~SoundEngineBase(); // [234] 0x140308b30
    // 5 platform pure virtuals (slots 235..239)
    virtual bool vfn_235(void* a0) = 0; // [235] 0x140415cc0 AudioEngineContext::RegisterListener
    virtual bool vfn_236(void* a0) = 0; // [236] 0x140416350 AudioEngineContext::UnregisterListener
    virtual IUnknown* vfn_237() = 0; // [237] 0x140414450 AudioEngineContext::GetXAudio2Locked
    virtual int32_t vfn_238() = 0; // [238] 0x1404145b0 AudioEngineContext::GetDeviceStatusLocked
    virtual bool vfn_239() = 0; // [239] 0x140414fb0 AudioEngineContext::CheckDeviceResetLocked
};
static_assert(offsetof(SoundEngineBase, m_ext) == 0x178, "SoundEngineBase::m_ext");
static_assert(offsetof(SoundEngineBase, m_evCbDone) == 0x268, "SoundEngineBase::m_evCbDone");
static_assert(offsetof(SoundEngineBase, m_list370) == 0x370, "SoundEngineBase::m_list370");
static_assert(offsetof(SoundEngineBase, m_tree430) == 0x430, "SoundEngineBase::m_tree430");
static_assert(offsetof(SoundEngineBase, m_evSfxFreeCmd) == 0x500, "SoundEngineBase::m_evSfxFreeCmd");
static_assert(offsetof(SoundEngineBase, m_tree528) == 0x528, "SoundEngineBase::m_tree528");
static_assert(offsetof(SoundEngineBase, m_sfxTree) == 0x698, "SoundEngineBase::m_sfxTree");
static_assert(offsetof(SoundEngineBase, m_strTree) == 0x708, "SoundEngineBase::m_strTree");
static_assert(offsetof(SoundEngineBase, m_memTree) == 0x778, "SoundEngineBase::m_memTree");
static_assert(offsetof(SoundEngineBase, m_catTree) == 0x7e8, "SoundEngineBase::m_catTree");
static_assert(offsetof(SoundEngineBase, m_grpTree) == 0x858, "SoundEngineBase::m_grpTree");
static_assert(offsetof(SoundEngineBase, m_emitTree) == 0x898, "SoundEngineBase::m_emitTree");
static_assert(offsetof(SoundEngineBase, m_lisTree) == 0x908, "SoundEngineBase::m_lisTree");
static_assert(offsetof(SoundEngineBase, m_tree9a8) == 0x9a8, "SoundEngineBase::m_tree9a8");
static_assert(offsetof(SoundEngineBase, m_stopLists) == 0xa98, "SoundEngineBase::m_stopLists");
static_assert(sizeof(SoundEngineBase) == 0xaf8, "SoundEngineBase size");

// ============================================================================
// WinSoundEngine (VT 0x1405c7810 / 0x1405c8110, size 0xB30)
// ============================================================================

class WinSoundEngine : public SoundEngineBase {
public:
    CriticalSectionLock m_listenerLock;         // +0xaf8..+0xb27
    void* m_listeners;                          // +0xb28

    WinSoundEngine(const EngineCreateParam* param, void* extMem); // 0x140306550
    virtual ~WinSoundEngine(); // [234] 0x140309110
virtual int32_t vfn_233(void* a0, void* a1); // [233] 0x140416260 AudioEngineContext::SetMixerCallback
    virtual bool vfn_235(void* a0); // [235] 0x140415cc0 AudioEngineContext::RegisterListener
    virtual bool vfn_236(void* a0); // [236] 0x140416350 AudioEngineContext::UnregisterListener
    virtual IUnknown* vfn_237(); // [237] 0x140414450 AudioEngineContext::GetXAudio2Locked
    virtual int32_t vfn_238(); // [238] 0x1404145b0 AudioEngineContext::GetDeviceStatusLocked
    virtual bool vfn_239(); // [239] 0x140414fb0 AudioEngineContext::CheckDeviceResetLocked
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}
};
static_assert(sizeof(WinSoundEngine) == 0xb30, "WinSoundEngine size");

// ============================================================================
// Thread-safe SoundEngineList (VT 0x1405c1180 / 0x1405c1198, size 0x58)
// ============================================================================

class SoundEngineListBase {
public:
    CriticalSectionLock m_lock;             // +0x08
    IntrusiveList<SoundEngineBase> m_list;  // +0x38

    virtual ~SoundEngineListBase();         // 0x140308400
    // FUNCTION: KTSL2 0x140305130
    virtual void OnClear() {}
};
static_assert(sizeof(SoundEngineListBase) == 0x58, "SoundEngineListBase size");

class SoundEngineList : public SoundEngineListBase {
public:
    virtual void OnClear() {}               // 0x1403051d0
};
static_assert(sizeof(SoundEngineList) == 0x58, "SoundEngineList size");

// ============================================================================
// Additional Domain Classes for Constructors 0x140306d00 / 6e30 / 7cc0 / 7d40
// ============================================================================

struct SoundDescHeader {
    uint32_t m_f00;         // +0x00
    uint32_t m_f04;         // +0x04
    uint32_t m_id;          // +0x08
    uint32_t m_flags;       // +0x0c (bit 1 = has sub-entries, bit 2 = muted/disabled)
    uint32_t m_f10;         // +0x10
    uint32_t m_f14;         // +0x14
    uint32_t m_memSubCount; // +0x18
    uint32_t m_f1c;         // +0x1c
    uint32_t m_sfxSubCount; // +0x20
    uint32_t m_sfxTableOff; // +0x24
};

struct SubEntrySlot16 {
    void* m_ptr;            // +0x00
    uint8_t m_active;       // +0x08
    uint8_t m_pad[7];       // +0x09

    SubEntrySlot16(void* p, uint8_t a) : m_ptr(p), m_active(a) {}
    SubEntrySlot16(const uint8_t* desc, uint32_t idx, uint8_t defActive) {
        const uint32_t* offs = reinterpret_cast<const uint32_t*>(desc + *reinterpret_cast<const uint32_t*>(desc + 0x24));
        const uint8_t* entry = desc + offs[idx];
        m_ptr = const_cast<uint8_t*>(entry);
        m_active = (entry[0] & 1) ? 0 : defActive;
    }
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(SubEntrySlot16) == 0x10, "SubEntrySlot16 size");

template <typename T>
class HierarchyNode {
public:
    uint64_t m_f08;         // +0x08
    uint64_t m_f10;         // +0x10
    uint64_t m_f18;         // +0x18
    uint64_t m_f20;         // +0x20

    HierarchyNode() {}
    explicit HierarchyNode(bool) : m_f08(0), m_f10(0), m_f18(0), m_f20(0) {}
    virtual ~HierarchyNode() {}
};

// Ctor 0x140306d00 (VT 0x1405c6078, base VT 0x1405c5ec0, size 0x68, 42 slots)
class SfxAssetNode;
class SfxAssetNodeBase : public HierarchyNode<SfxAssetNode> {
public:
    void* m_key28;          // +0x28
    uint64_t m_f30;         // +0x30
    uint32_t m_f38;         // +0x38
    uint32_t m_pad3c;       // +0x3c

    SfxAssetNodeBase() {}
    explicit SfxAssetNodeBase(void* key28) : HierarchyNode<SfxAssetNode>(true), m_key28(key28), m_f30(0), m_f38(0) {}
    virtual ~SfxAssetNodeBase() {}                                                                                              // [ 0] +0x00
    virtual const void* GetData() const { return NULL; }                                                                        // [ 1] +0x08
    virtual uint32_t vfn_02() const { return 0; }                                                                               // [ 2] +0x10
    virtual bool vfn_03(void* list, uint32_t a2, uint32_t a3) { (void)list; (void)a2; (void)a3; return false; }                 // [ 3] +0x18
    virtual uint32_t vfn_04() const { return 0; }                                                                               // [ 4] +0x20
    virtual uint32_t vfn_05() const { return 0; }                                                                               // [ 5] +0x28
    virtual uint32_t vfn_06() const { return 0; }                                                                               // [ 6] +0x30
    virtual float vfn_07(void* a1);                                                                                             // [ 7] +0x38
    virtual bool vfn_08();                                                                                                      // [ 8] +0x40
    virtual int32_t vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const void* a6);                                // [ 9] +0x48
    virtual int32_t vfn_10(void* a1);                                                                                           // [10] +0x50
    virtual int32_t vfn_11(void* a1, uint32_t a2, uint32_t a3);                                                                 // [11] +0x58
    virtual int32_t vfn_12(void* a1, uint32_t a2, float a3, uint32_t a4);                                                       // [12] +0x60
    virtual int32_t GetState() const { return static_cast<int32_t>(m_f30); }                                                    // [13] +0x68
    virtual float GetField34() const { return *reinterpret_cast<const float*>(reinterpret_cast<const uint8_t*>(&m_f30) + 4); }  // [14] +0x70
    virtual int32_t vfn_15(float a1, float a2);                                                                                 // [15] +0x78
    virtual int32_t vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7) = 0;             // [16] +0x80
    virtual int32_t vfn_17(uint32_t a1, float a2, void* a3, float a4);                                                          // [17] +0x88
    virtual int32_t vfn_18();                                                                                                   // [18] +0x90
    virtual int32_t vfn_19(void* a1, float a2);                                                                                 // [19] +0x98
    virtual int32_t vfn_20(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2);  // [20] +0xa0
    virtual int32_t vfn_21(uint32_t a1, void* a2, float a3, float a4, float a5, void* a6, float a7, float* out1, float* out2);  // [21] +0xa8
    virtual int32_t vfn_22(uint32_t a1, void* a2, void* a3, float a4, float a5, uint32_t a6, bool a7, bool a8);                 // [22] +0xb0
    virtual int32_t vfn_23(uint32_t a1, void* a2, void* a3, void* a4, void* a5, uint32_t a6, void* a7, float a8, void* a9, uint32_t a10, bool a11, uint32_t a12, uint32_t a13); // [23] +0xb8
    virtual int32_t vfn_24(float a1);                                                                                           // [24] +0xc0
    virtual int32_t vfn_25(void* a1, void* a2, uint32_t a3, float a4, bool a5, float a6);                                       // [25] +0xc8
    virtual int32_t vfn_26(float a1, float a2);                                                                                 // [26] +0xd0
    virtual int32_t vfn_27(float a1, float a2, bool a3);                                                                        // [27] +0xd8
    virtual void vfn_28(uint32_t a1, void* a2);                                                                                 // [28] +0xe0
    virtual void vfn_29(uint32_t a1, float a2, float a3, float a4);                                                             // [29] +0xe8
    virtual void vfn_30(float a1);                                                                                              // [30] +0xf0
    virtual int32_t vfn_31(void* a1) { (void)a1; return -39; }                                                                  // [31] +0xf8
    virtual int32_t vfn_32(uint32_t a1, void* a2, void* a3, uint32_t a4, uint32_t a5, bool a6) { (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; return -28; } // [32] +0x100
    virtual int32_t vfn_33(uint32_t a1, void* a2, void* a3, bool a4) { (void)a1; (void)a2; (void)a3; (void)a4; return -28; }    // [33] +0x108
    virtual bool vfn_34(uintptr_t start, uintptr_t end) { (void)start; (void)end; return true; }                                // [34] +0x110
    virtual int32_t vfn_35();                                                                                                   // [35] +0x118
    virtual RefCountedAsset* vfn_36() { return NULL; }                                                                          // [36] +0x120
    virtual void vfn_37(uint32_t a1, float a2);                                                                                 // [37] +0x128
    virtual int32_t vfn_38(uint32_t a1);                                                                                        // [38] +0x130
    virtual bool vfn_39(float* out1, uint32_t* out2);                                                                           // [39] +0x138
    virtual bool vfn_40(uint32_t* out1);                                                                                        // [40] +0x140
    virtual void vfn_41(bool a1);                                                                                               // [41] +0x148

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*) {}
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(SfxAssetNodeBase) == 0x40, "SfxAssetNodeBase size");

class SfxAssetNode : public SfxAssetNodeBase {
public:
    const SoundDescHeader* m_desc; // +0x40
    uint64_t m_f48;         // +0x48 (1)
    uint32_t m_f50;         // +0x50
    uint8_t m_f54;          // +0x54
    uint8_t m_pad55[3];     // +0x55
    uint32_t m_subCount;    // +0x58
    uint32_t m_pad5c;       // +0x5c
    SubEntrySlot16* m_subs; // +0x60

    SfxAssetNode(void* key28, const SoundDescHeader* desc, void* extraMem); // 0x140306d00
    virtual ~SfxAssetNode() {}
    virtual const void* GetData() const { return m_desc; }                                                                      // [ 1] +0x08 (0x140336de0)
    virtual int32_t vfn_09(uint32_t a1, void* a2, void* a3, float a4, void* a5, const void* a6);                                // [ 9] +0x48 (0x140397750)
    virtual int32_t vfn_10(void* a1);                                                                                           // [10] +0x50 (0x1403a7380)
    virtual int32_t vfn_12(void* a1, uint32_t a2, float a3, uint32_t a4);                                                       // [12] +0x60 (0x1403af9a0)
    virtual int32_t vfn_15(float a1, float a2);                                                                                 // [15] +0x78 (0x1403aea80)
    virtual int32_t vfn_16(uint32_t a1, uint32_t a2, uint32_t a3, void* a4, float a5, bool* outFlag, void* a7);                 // [16] +0x80 (0x1403b1420)
    virtual int32_t vfn_17(uint32_t a1, float a2, void* a3, float a4);                                                          // [17] +0x88 (0x1403a98f0)
    virtual int32_t vfn_18();                                                                                                   // [18] +0x90 (0x1403a94f0)
    virtual int32_t vfn_19(void* a1, float a2);                                                                                 // [19] +0x98 (0x1403a4b10)
    virtual void vfn_37(uint32_t a1, float a2);                                                                                 // [37] +0x128 (0x1403ad520)
};
static_assert(sizeof(SfxAssetNode) == 0x68, "SfxAssetNode size");

struct ZeroBlock24 {
    uint32_t m_v[6];
    ZeroBlock24() {
        for (int i = 0; i < 6; ++i) m_v[i] = 0;
    }
};
static_assert(sizeof(ZeroBlock24) == 0x18, "ZeroBlock24 size");

struct StreamPlaySlotEntry {
    uint32_t m_u00;
    uint32_t m_arr[8];
};
static_assert(sizeof(StreamPlaySlotEntry) == 0x24, "StreamPlaySlotEntry size");

// Ctor 0x140306e30 (VT 0x1405c59a8, size 0x188)
class StreamPlaySlot : public IntrusiveNode<StreamPlaySlot> {
public:
    uint32_t m_id;                  // +0x18
    uint32_t m_pad1c;               // +0x1c
    void* m_owner;                  // +0x20
    uint64_t m_f28;                 // +0x28
    uint32_t m_f30;                 // +0x30
    ZeroBlock24 m_arr34;            // +0x34..+0x4b
    float m_f4c;                    // +0x4c (1.0f)
    float m_f50;                    // +0x50 (1.0f)
    uint32_t m_f54;                 // +0x54
    uint64_t m_f58;                 // +0x58
    uint32_t m_f60;                 // +0x60
    StreamPlaySlotEntry m_slots[8]; // +0x64..+0x183
    uint32_t m_pad184;              // +0x184

    StreamPlaySlot(uint32_t id, void* owner); // 0x140306e30
    virtual ~StreamPlaySlot() {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*) {}
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(StreamPlaySlot) == 0x188, "StreamPlaySlot size");

// 0x140307cc0 (VT 0x1405c6440, size 0x50) is the constructor of ktsl2_dsp_effects' EffectNodeRoot, which
// ktsl2_engine_core.cpp builds through a constructor stub

// Ctor 0x140307d40 (VT 0x1405c5a10, size 0x330; embedded BlowfishFileStream VT 0x1405c59b8, size 0x38)
typedef BlowfishFileStream StreamDecodeInner;
static_assert(sizeof(StreamDecodeInner) == 0x38, "StreamDecodeInner size");

struct StreamBufSlot72 {
    uint8_t m_pad00[0x38];  // +0x00..+0x37
    uint8_t* m_ptr;         // +0x38
    uint32_t m_size;        // +0x40
    uint8_t m_flag;         // +0x44
    uint8_t m_pad45[3];     // +0x45

    StreamBufSlot72(uint8_t* ptr, uint32_t size) : m_ptr(ptr), m_size(size), m_flag(0) {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
};
static_assert(sizeof(StreamBufSlot72) == 0x48, "StreamBufSlot72 size");

class StreamDecodeObj : public IntrusiveNode<StreamDecodeObj> {
public:
    void* m_f18;            // +0x18
    uint32_t m_f20;         // +0x20
    uint32_t m_pad24;       // +0x24
    void* m_f28;            // +0x28
    uint32_t m_f30;         // +0x30
    uint32_t m_f34;         // +0x34
    uint64_t m_f38;         // +0x38
    uint32_t m_f40;         // +0x40
    uint16_t m_f44;         // +0x44
    uint8_t m_f46;          // +0x46
    uint8_t m_pad47;        // +0x47
    uint64_t m_f48;         // +0x48
    uint32_t m_f50;         // +0x50
    uint32_t m_pad54;       // +0x54
    void* m_f58;            // +0x58
    void* m_f60;            // +0x60
    uint32_t m_f68;         // +0x68
    uint32_t m_pad6c;       // +0x6c
    uint64_t m_f70;         // +0x70
    uint8_t m_f78;          // +0x78
    uint8_t m_pad79[7];     // +0x79
    StreamDecodeInner m_inner; // +0x80..+0xb7
    VoiceChannelState m_chState; // +0xb8..+0x22f
    StreamBufSlot72* m_bufs;// +0x230
    uint8_t m_rawBufSlots[0xe0]; // +0x238..+0x317 (3 * 0x48 = 0xd8 + align)
    uint32_t m_f318;        // +0x318
    uint32_t m_bufCount;    // +0x31c (3)
    uint64_t m_f320;        // +0x320
    uint32_t m_f328;        // +0x328
    uint8_t m_f32c;         // +0x32c
    uint8_t m_pad32d[3];    // +0x32d

    StreamDecodeObj(void* a2, uint32_t a3, void* a4, uint32_t a5, uint32_t a6,
        void* a7, void* a8, uint32_t a9, uint8_t* bufMem, uint32_t bufTotalSize); // 0x140307d40
    virtual ~StreamDecodeObj() {}
    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}
};
static_assert(offsetof(StreamDecodeObj, m_inner) == 0x80, "StreamDecodeObj::m_inner");
static_assert(offsetof(StreamDecodeObj, m_chState) == 0xb8, "StreamDecodeObj::m_chState");
static_assert(offsetof(StreamDecodeObj, m_bufs) == 0x230, "StreamDecodeObj::m_bufs");
static_assert(offsetof(StreamDecodeObj, m_f318) == 0x318, "StreamDecodeObj::m_f318");
static_assert(sizeof(StreamDecodeObj) == 0x330, "StreamDecodeObj size");

// MixerParam1005 (Init 0x140309c80 / 0x140309cd0, size 0x28)
struct MixerParam1005 {
    uint32_t m_id;          // +0x00 (0x1005)
    uint32_t m_size;        // +0x04 (0x28)
    void* m_next;           // +0x08 (0)
    uint32_t m_f10;         // +0x10 (0)
    uint32_t m_f14;         // +0x14 (0xffff)
    Zero16 m_sub;           // +0x18..+0x27 (0)

    void Init(); // 0x140309c80
    void Init2(); // 0x140309cd0
};
static_assert(sizeof(MixerParam1005) == 0x28, "MixerParam1005 size");

} // namespace ktsl2
