#include "ktsl2_engine_graph.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include <intrin.h>

namespace ktsl2 {

// GLOBAL: KTSL2 0x14068b7b0
static AllocatorList g_AllocatorList;


// AVL tree rotations (0x140355cb0..0x140359db0): AvlTreeBase / AvlMultiTreeBase members, in
// ktsl2_engine_core.cpp beside the Balance functions that call them

// ============================================================================
// SoundEngine graph / parameter setters (0x140359e50..0x140378b95)
// ============================================================================

struct DirectSRWWriteLock {
    SRWLOCK* m_lock;
    explicit DirectSRWWriteLock(SRWLOCK& lock) : m_lock(&lock) {
        SRWLock_LockExclusive(m_lock);
    }
    ~DirectSRWWriteLock() {
        SRWLock_UnlockExclusive(m_lock);
    }
};

struct DirectLockGuard {
    ILock* m_lock;
    explicit DirectLockGuard(ILock& lock) : m_lock(&lock) {
        m_lock->Lock();
    }
    ~DirectLockGuard() {
        m_lock->Unlock();
    }
};

struct ScopedSRWWriteLockGraph {
    bool m_locked;
    SRWLOCK* m_lock;

    explicit ScopedSRWWriteLockGraph(SRWLOCK& lock) : m_locked(true), m_lock(&lock) {
        SRWLock_LockExclusive(m_lock);
    }
    ~ScopedSRWWriteLockGraph() {
        if (m_locked) {
            SRWLock_UnlockExclusive(m_lock);
        }
    }
    void Unlock() {
        if (m_locked) {
            SRWLock_UnlockExclusive(m_lock);
            m_locked = false;
        }
    }
};

struct RawLockGuard {
    bool m_pad;
    ILock* m_lock;

    void Unlock();
};

// FUNCTION: KTSL2 0x140360490
void RawLockGuard::Unlock() {
    m_lock->Unlock();
}

// FUNCTION: KTSL2 0x1403604a0
int32_t GraphUnsupported_Neg26() {
    return -26;
}

static __forceinline bool IsNaNF(float v) {
    union {
        float f;
        uint32_t u;
    } t;
    t.f = v;
    return (t.u & 0x7fffffffu) > 0x7f800000u;
}

struct GraphSpatialParam;
struct GraphBusParam;
struct GraphSub278Param;
struct GraphEmitterParam;
struct GraphListenerParam;

struct GraphStatEntry {
    uint32_t hash;
    union {
        uint32_t value;
        float fvalue;
    };
};

struct GraphSoundInfo {
    uint32_t u00;
    uint32_t u04;
    uint32_t u08;
    uint32_t u0c;
    uint32_t u10;
    uint32_t u14;
};

struct GraphResInfo {
    uint32_t u00;
    uint32_t u04;
};

struct IMeterCb {
    virtual void OnStat(uint32_t count, const GraphStatEntry* entries) = 0; // +0x000
    virtual void OnV008() = 0; // +0x008
    virtual void _pad_010() = 0;
    virtual void OnV018(const void* a, int32_t res) = 0; // +0x018
    virtual void _pad_020() = 0;
    virtual void _pad_028() = 0;
    virtual void OnChainBusEvent(uint32_t busId, uint32_t key, uint32_t param10, bool finished) = 0; // +0x030
    virtual void OnFadeStep(uint32_t id, float val58, float val60) = 0; // +0x038
    virtual void _pad_040() = 0;
    virtual void OnUnregisterSoundInfo(const GraphSoundInfo* info, bool flag8) = 0; // +0x048
    virtual void _pad_050() = 0;
    virtual void OnUnregisterResInfo(const GraphResInfo* info, bool flag8) = 0; // +0x058
    virtual void _pad_060() = 0;
    virtual void OnV068(uint32_t key, uint32_t type, uint32_t reason) = 0; // +0x068
    virtual void _pad_070() = 0;
    virtual void _pad_078() = 0;
    virtual void OnDeleteSub278(uint32_t key) = 0; // +0x080
    virtual void _pad_088() = 0;
    virtual void OnV090(uint32_t handle) = 0; // +0x090
    virtual void _pad_098() = 0;
    virtual void _pad_0a0() = 0;
    virtual void _pad_0a8() = 0;
    virtual void _pad_0b0() = 0;
    virtual void _pad_0b8() = 0;
    virtual void _pad_0c0() = 0;
    virtual void _pad_0c8() = 0;
    virtual void _pad_0d0() = 0;
    virtual void _pad_0d8() = 0;
    virtual void _pad_0e0() = 0;
    virtual void _pad_0e8() = 0;
    virtual void _pad_0f0() = 0;
    virtual void _pad_0f8() = 0;
    virtual void _pad_100() = 0;
    virtual void OnUnloadBank(const void* bank, int32_t res) = 0; // +0x108
    virtual void _pad_110() = 0;
    virtual void OnDetachBankStream(const void* bank, const void* streamObj, int32_t res) = 0; // +0x118
    virtual void _pad_120() = 0;
    virtual void _pad_128() = 0;
    virtual void _pad_130() = 0;
    virtual void _pad_138() = 0;
    virtual void _pad_140() = 0;
    virtual void OnSetSubObj390Params(uint32_t idx, uint32_t mask, const GraphSpatialParam* p, int32_t res) = 0; // +0x148
    virtual void OnSetBusParams(uint32_t id, uint32_t mask, const GraphBusParam* p, int32_t res) = 0; // +0x150
    virtual void OnSetBusFadeTime(uint32_t id, float target, float time, int32_t res) = 0; // +0x158
    virtual void OnSetBusFadeRate(uint32_t id, float target, float rate, int32_t res) = 0; // +0x160
    virtual void _pad_168() = 0;
    virtual void _pad_170() = 0;
    virtual void _pad_178() = 0;
    virtual void _pad_180() = 0;
    virtual void _pad_188() = 0;
    virtual void _pad_190() = 0;
    virtual void _pad_198() = 0;
    virtual void _pad_1a0() = 0;
    virtual void _pad_1a8() = 0;
    virtual void OnSetSub278Params(uint32_t id, uint32_t mask, const GraphSub278Param* p, int32_t res) = 0; // +0x1b0
    virtual void _pad_1b8() = 0;
    virtual void _pad_1c0() = 0;
    virtual void _pad_1c8() = 0;
    virtual void _pad_1d0() = 0;
    virtual void _pad_1d8() = 0;
    virtual void _pad_1e0() = 0;
    virtual void OnSetEmitterTag(uint32_t id, uint32_t val, int32_t res) = 0; // +0x1e8
    virtual void OnSetEmitterParams(uint32_t id, uint32_t mask, const GraphEmitterParam* p, int32_t res) = 0; // +0x1f0
    virtual void _pad_1f8() = 0;
    virtual void _pad_200() = 0;
    virtual void OnSetAllEmitterParams(int32_t op, uint32_t tag, uint32_t mask, const GraphEmitterParam* p, int32_t res) = 0; // +0x208
    virtual void _pad_210() = 0;
    virtual void _pad_218() = 0;
    virtual void _pad_220() = 0;
    virtual void _pad_228() = 0;
    virtual void _pad_230() = 0;
    virtual void _pad_238() = 0;
    virtual void OnSetListenerTag(uint32_t id, uint32_t val, int32_t res) = 0; // +0x240
    virtual void OnSetListenerParams(uint32_t id, uint32_t mask, const GraphListenerParam* p, int32_t res) = 0; // +0x248
    virtual void _pad_250() = 0;
    virtual void _pad_258() = 0;
    virtual void OnSetAllListenerParams(int32_t op, uint32_t tag, uint32_t mask, const GraphListenerParam* p, int32_t res) = 0; // +0x260
    virtual void _pad_268() = 0;
    virtual void _pad_270() = 0;
    virtual void _pad_278() = 0;
    virtual void _pad_280() = 0;
    virtual void _pad_288() = 0;
    virtual void _pad_290() = 0;
    virtual void _pad_298() = 0;
    virtual void _pad_2a0() = 0;
    virtual void _pad_2a8() = 0;
    virtual void _pad_2b0() = 0;
    virtual void OnSetSoundParam02(uint32_t handle, float a, float b, int32_t res) = 0; // +0x2b8
    virtual void OnSetSoundTrackGain(uint32_t handle, uint32_t idx, float val, float time, int32_t res) = 0; // +0x2c0
    virtual void OnSetSoundTrackGains(uint32_t handle, uint32_t cnt, const uint32_t* idxs, const float* vals, const float* times, int32_t res) = 0; // +0x2c8
    virtual void OnSetSoundParam04(uint32_t handle, float a, float b, int32_t res) = 0; // +0x2d0
    virtual void OnSetSoundParam08(uint32_t handle, float a, float b, int32_t res) = 0; // +0x2d8
    virtual void OnSetSoundParam10(uint32_t handle, float b, float a, int32_t res) = 0; // +0x2e0
    virtual void OnSetSoundAsset(uint32_t handle, uint32_t assetId, int32_t res) = 0; // +0x2e8
    virtual void OnSetSoundSub278(uint32_t handle, uint32_t subHandle, int32_t res) = 0; // +0x2f0
    virtual void OnSetSoundSub278Params(uint32_t handle, uint32_t mask, const GraphSub278Param* p, int32_t res) = 0; // +0x2f8
    virtual void OnSetSoundPtr80(uint32_t handle, void* ptr, int32_t res) = 0; // +0x300
    virtual void OnSetSoundVirtual10(uint32_t handle, uint32_t idx, float val, int32_t res) = 0; // +0x308
    virtual void OnSetSoundStreamParam4(uint32_t handle, uint32_t a, uint32_t b, int32_t res) = 0; // +0x310
    virtual void OnSetSoundParam400(uint32_t handle, float val, bool flag, int32_t res) = 0; // +0x318
    virtual void OnSetSoundFloat800(uint32_t handle, float val, int32_t res) = 0; // +0x320
    virtual void _pad_328() = 0;
    virtual void _pad_330() = 0;
    virtual void _pad_338() = 0;
    virtual void _pad_340() = 0;
    virtual void OnStopSound(uint32_t handle, uint32_t mode, float fade, int32_t res) = 0; // +0x348
    virtual void OnStopByAsset(uint32_t id, uint32_t mode, float fade, int32_t res) = 0; // +0x350
    virtual void OnStopByBank(const void* bank, uint32_t mode, float fade, int32_t res) = 0; // +0x358
    virtual void OnStopAll(uint32_t mode, float fade, int32_t res) = 0; // +0x360
    virtual void _pad_368() = 0;
    virtual void _pad_370() = 0;
    virtual void OnSetAllSoundParam02(int32_t op, uint32_t tag, float a, float b, int32_t res) = 0; // +0x378
    virtual void OnSetAllSoundTrackGain(int32_t op, uint32_t tag, uint32_t idx, float val, float time, int32_t res) = 0; // +0x380
    virtual void OnSetAllSoundTrackGains(int32_t op, uint32_t tag, uint32_t cnt, const uint32_t* idxs, const float* vals, const float* times, int32_t res) = 0; // +0x388
    virtual void OnSetAllSoundParam04(int32_t op, uint32_t tag, float a, float b, int32_t res) = 0; // +0x390
    virtual void OnSetAllSoundParam08_10(int32_t op, uint32_t tag, float a, float b, int32_t res) = 0; // +0x398
    virtual void _pad_3a0() = 0;
    virtual void OnSetAllSoundAsset(int32_t op, uint32_t tag, uint32_t assetId, int32_t res) = 0; // +0x3a8
    virtual void OnSetAllSoundSub278(int32_t op, uint32_t tag, uint32_t subHandle, int32_t res) = 0; // +0x3b0
    virtual void OnSetAllSoundSub278Params(int32_t op, uint32_t tag, uint32_t mask, const GraphSub278Param* p, int32_t res) = 0; // +0x3b8
    virtual void OnSetAllSoundPtr80(int32_t op, uint32_t tag, void* ptr, int32_t res) = 0; // +0x3c0
    virtual void OnSetAllSoundVirtual10(int32_t op, uint32_t tag, uint32_t idx, float val, int32_t res) = 0; // +0x3c8
    virtual void OnSetAllSoundStreamParam4(int32_t op, uint32_t tag, uint32_t a, uint32_t b, int32_t res) = 0; // +0x3d0
    virtual void OnSetAllSoundParam400(int32_t op, uint32_t tag, float val, bool flag, int32_t res) = 0; // +0x3d8
    virtual void OnStopByTag(int32_t op, uint32_t tag, uint32_t mode, float fade, int32_t res) = 0; // +0x3e0
    virtual void _pad_3e8() = 0;
    virtual void _pad_3f0() = 0;
    virtual void _pad_3f8() = 0;
    virtual void _pad_400() = 0;
    virtual void _pad_408() = 0;
    virtual void _pad_410() = 0;
    virtual void _pad_418() = 0;
    virtual void _pad_420() = 0;
    virtual void _pad_428() = 0;
    virtual void _pad_430() = 0;
    virtual void _pad_438() = 0;
    virtual void _pad_440() = 0;
    virtual void _pad_448() = 0;
    virtual void _pad_450() = 0;
    virtual void _pad_458() = 0;
    virtual void _pad_460() = 0;
    virtual void _pad_468() = 0;
    virtual void _pad_470() = 0;
    virtual void _pad_478() = 0;
    virtual void _pad_480() = 0;
    virtual void OnSetGroupParam02(uint32_t h, float a, float b, int32_t res) = 0; // +0x488
    virtual void OnSetGroupTrackGain(uint32_t h, uint32_t idx, float v, float t, int32_t res) = 0; // +0x490
    virtual void OnSetGroupTrackGains(uint32_t h, uint32_t cnt, const uint32_t* idxs, const float* vals, const float* times, int32_t res) = 0; // +0x498
    virtual void OnSetGroupParam04(uint32_t h, float a, float b, int32_t res) = 0; // +0x4a0
    virtual void OnSetGroupParam08(uint32_t h, float a, float b, int32_t res) = 0; // +0x4a8
    virtual void OnSetGroupParam10(uint32_t h, float a, float b, int32_t res) = 0; // +0x4b0
    virtual void OnSetGroupAsset(uint32_t h, uint32_t id, int32_t res) = 0; // +0x4b8
    virtual void OnSetGroupSub278(uint32_t h, uint32_t sub, int32_t res) = 0; // +0x4c0
    virtual void OnSetGroupSub278Params(uint32_t h, uint32_t mask, const GraphSub278Param* p, int32_t res) = 0; // +0x4c8
    virtual void OnSetGroupPtr80(uint32_t h, void* ptr, int32_t res) = 0; // +0x4d0
    virtual void OnSetGroupVirtual10(uint32_t h, uint32_t idx, float val, int32_t res) = 0; // +0x4d8
    virtual void OnSetGroupStreamParam4(uint32_t h, uint32_t a, uint32_t b, int32_t res) = 0; // +0x4e0
    virtual void OnSetGroupParam400(uint32_t h, float val, bool flag, int32_t res) = 0; // +0x4e8
    virtual void OnStopGroup(uint32_t h, uint32_t mode, float fade, int32_t res) = 0; // +0x4f0
    virtual void _pad_4f8() = 0;
    virtual void _pad_500() = 0;
    virtual void _pad_508() = 0;
    virtual void _pad_510() = 0;
    virtual void _pad_518() = 0;
    virtual void _pad_520() = 0;
    virtual void OnSetTree9A8(uint32_t key, bool enable, int32_t res) = 0; // +0x528
    virtual void OnSetTree9B8(uint32_t key, bool enable, int32_t res) = 0; // +0x530
    virtual void _pad_538() = 0;
    virtual void _pad_540() = 0;
    virtual void OnSetEngineParams9F4(float a, uint32_t b, uint32_t c, int32_t res) = 0; // +0x548
    virtual void OnSetEngineFloatA8C(float val, int32_t res) = 0; // +0x550
    virtual void OnSetEngineFloatsA84(float a, float b, int32_t res) = 0; // +0x558
    virtual void OnSetEngineFloat3AC(float val, int32_t res) = 0; // +0x560
    virtual void OnSetEngineU1E8(uint32_t val) = 0; // +0x568
};


struct GraphAvlNode {
    void* m_vtable;         // +0x00
    GraphAvlNode* m_parent; // +0x08
    GraphAvlNode* m_left;   // +0x10
    GraphAvlNode* m_right;  // +0x18
    uint32_t m_height;      // +0x20
    uint32_t m_pad24;       // +0x24
    uint32_t m_key;         // +0x28
};

struct GraphMultiNode {
    virtual ~GraphMultiNode() = 0; // +0x00
    GraphMultiNode* m_parent;   // +0x08
    GraphMultiNode* m_left;     // +0x10
    GraphMultiNode* m_right;    // +0x18
    uint32_t m_height;          // +0x20
    uint32_t m_pad24;           // +0x24
    GraphMultiNode* m_dupNext;  // +0x28
    uint32_t m_key;             // +0x30
    uint32_t m_pad34;           // +0x34
    void* m_data38;             // +0x38
    volatile long m_ref40;      // +0x40
    uint32_t m_pad44;           // +0x44
    uint8_t m_flag48;           // +0x48
    uint8_t pad_49[0x0f];       // +0x49
    uint8_t m_busIdx58[1];      // +0x58
};
static_assert(offsetof(GraphMultiNode, m_key) == 0x30, "GraphMultiNode::m_key");
static_assert(offsetof(GraphMultiNode, m_data38) == 0x38, "GraphMultiNode::m_data38");
static_assert(offsetof(GraphMultiNode, m_ref40) == 0x40, "GraphMultiNode::m_ref40");
static_assert(offsetof(GraphMultiNode, m_flag48) == 0x48, "GraphMultiNode::m_flag48");
static_assert(offsetof(GraphMultiNode, m_busIdx58) == 0x58, "GraphMultiNode::m_busIdx58");

struct GraphRawListNode {
    virtual ~GraphRawListNode() = 0; // +0x00
    GraphRawListNode* m_prev;   // +0x08
    GraphRawListNode* m_next;   // +0x10
};

struct GraphRawList {
    GraphRawListNode* m_head;
    GraphRawListNode* m_tail;
    uint32_t m_count;

    GraphRawList() : m_head(NULL), m_tail(NULL), m_count(0) {}
    virtual ~GraphRawList() {}

    void PushBackRaw(GraphRawListNode* n) {
        if (n->m_prev != NULL || n->m_next != NULL) return;
        if (m_tail != NULL) {
            n->m_prev = m_tail;
            m_tail->m_next = n;
            m_tail = n;
        } else {
            m_head = n;
            m_tail = n;
        }
        ++m_count;
    }

    GraphRawListNode* PopFrontRaw() {
        if (m_head == NULL) return NULL;
        GraphRawListNode* n = m_head;
        --m_count;
        m_head = n->m_next;
        if (m_head != NULL) {
            m_head->m_prev = NULL;
        } else {
            m_tail = NULL;
        }
        n->m_next = NULL;
        n->m_prev = NULL;
        return n;
    }
};

struct GraphSfxSlotNode {
    void* m_vtable;             // +0x00
    GraphSfxSlotNode* m_prev;   // +0x08
    GraphSfxSlotNode* m_next;   // +0x10
    uint32_t m_idx18;           // +0x18
    uint8_t pad_1c[0x0c];       // +0x1c
    uintptr_t m_memPtr28;       // +0x28
    uint8_t m_b30;              // +0x30
};
static_assert(offsetof(GraphSfxSlotNode, m_idx18) == 0x18, "GraphSfxSlotNode::m_idx18");
static_assert(offsetof(GraphSfxSlotNode, m_memPtr28) == 0x28, "GraphSfxSlotNode::m_memPtr28");
static_assert(offsetof(GraphSfxSlotNode, m_b30) == 0x30, "GraphSfxSlotNode::m_b30");

struct GraphSfxSlotList {
    GraphSfxSlotNode* m_head;
    GraphSfxSlotNode* m_tail;
    uint32_t m_count;

    GraphSfxSlotList() : m_head(NULL), m_tail(NULL), m_count(0) {}
    virtual ~GraphSfxSlotList() {}

    void PushBackRaw(GraphSfxSlotNode* n) {
        if (n->m_prev != NULL || n->m_next != NULL) return;
        if (m_tail != NULL) {
            n->m_prev = m_tail;
            m_tail->m_next = n;
            m_tail = n;
        } else {
            m_head = n;
            m_tail = n;
        }
        ++m_count;
    }

    GraphSfxSlotNode* PopFrontRaw() {
        if (m_head == NULL) return NULL;
        GraphSfxSlotNode* n = m_head;
        --m_count;
        m_head = n->m_next;
        if (m_head != NULL) {
            m_head->m_prev = NULL;
        } else {
            m_tail = NULL;
        }
        n->m_next = NULL;
        n->m_prev = NULL;
        return n;
    }
};

struct GraphChainItem {
    virtual void _ci_00() = 0; virtual void _ci_08() = 0; virtual void _ci_10() = 0; virtual void _ci_18() = 0;
    virtual void _ci_20() = 0; virtual void _ci_28() = 0; virtual void _ci_30() = 0; virtual void _ci_38() = 0;
    virtual void _ci_40() = 0; virtual void _ci_48() = 0; virtual void _ci_50() = 0; virtual void _ci_58() = 0;
    virtual bool V60() = 0;     // +0x60
    GraphChainItem* m_prev;     // +0x08
    GraphChainItem* m_next;     // +0x10
    uint64_t pad_18;            // +0x18
    uint32_t m_busSlot20;       // +0x20
};
static_assert(offsetof(GraphChainItem, m_busSlot20) == 0x20, "GraphChainItem::m_busSlot20");

struct GraphChainNode {
    void* m_vtable;             // +0x00
    uint8_t pad_08[0x20];       // +0x08
    uint32_t m_key;             // +0x28
    uint8_t pad_2c[0x0c];       // +0x2c
    GraphChainNode* m_prev;     // +0x38
    GraphChainNode* m_next;     // +0x40
    GraphMultiNode* m_bank48;   // +0x48
    uint32_t m_groupHandle50;   // +0x50
    int32_t m_state54;          // +0x54
    uint8_t pad_58[0x10];       // +0x58
    GraphChainItem* m_items68;  // +0x68
};
static_assert(offsetof(GraphChainNode, m_bank48) == 0x48, "GraphChainNode::m_bank48");
static_assert(offsetof(GraphChainNode, m_groupHandle50) == 0x50, "GraphChainNode::m_groupHandle50");
static_assert(offsetof(GraphChainNode, m_items68) == 0x68, "GraphChainNode::m_items68");

struct GraphChainRefItem {
    void* m_vtable;               // +0x00
    GraphChainRefItem* m_prev;    // +0x08
    GraphChainRefItem* m_next;    // +0x10
    GraphChainNode* m_chain18;    // +0x18
};

struct GraphChainGroup {
    virtual ~GraphChainGroup() = 0; // +0x00
    GraphChainGroup* m_parent;    // +0x08
    GraphChainGroup* m_left;      // +0x10
    GraphChainGroup* m_right;     // +0x18
    uint32_t m_height;            // +0x20
    uint32_t m_pad24;             // +0x24
    uint32_t m_key;               // +0x28
    uint32_t m_pad2c;             // +0x2c
    void* m_listVtbl;             // +0x30
    GraphChainGroup* m_prev;      // +0x38
    GraphChainGroup* m_next;      // +0x40
    GraphMultiNode* m_bank48;     // +0x48
    uint8_t pad_50[0x08];         // +0x50
    void* m_refListVtbl58;        // +0x58
    GraphChainRefItem* m_refHead60; // +0x60
    GraphChainRefItem* m_refTail68; // +0x68
    uint32_t m_refCount70;        // +0x70
    uint32_t pad_74;              // +0x74
    void* m_doneRefVtbl78;        // +0x78
    GraphChainRefItem* m_doneHead80; // +0x80
    GraphChainRefItem* m_doneTail88; // +0x88
    uint32_t m_doneCount90;       // +0x90
};
static_assert(offsetof(GraphChainGroup, m_bank48) == 0x48, "GraphChainGroup::m_bank48");
static_assert(offsetof(GraphChainGroup, m_refHead60) == 0x60, "GraphChainGroup::m_refHead60");
static_assert(offsetof(GraphChainGroup, m_doneHead80) == 0x80, "GraphChainGroup::m_doneHead80");

struct GraphChainList {
    GraphChainNode* m_head;
    GraphChainNode* m_tail;
    uint32_t m_count;

    GraphChainList() : m_head(NULL), m_tail(NULL), m_count(0) {}
    virtual ~GraphChainList() {}

    void PushBackRaw(GraphChainNode* n) {
        if (n->m_prev != NULL || n->m_next != NULL) return;
        if (m_tail != NULL) {
            n->m_prev = m_tail;
            m_tail->m_next = n;
            m_tail = n;
        } else {
            m_head = n;
            m_tail = n;
        }
        ++m_count;
    }

    GraphChainNode* PopFrontRaw() {
        if (m_head == NULL) return NULL;
        GraphChainNode* n = m_head;
        --m_count;
        m_head = n->m_next;
        if (m_head != NULL) {
            m_head->m_prev = NULL;
        } else {
            m_tail = NULL;
        }
        n->m_next = NULL;
        n->m_prev = NULL;
        return n;
    }
};

struct GraphChainGroupList {
    GraphChainGroup* m_head;
    GraphChainGroup* m_tail;
    uint32_t m_count;

    GraphChainGroupList() : m_head(NULL), m_tail(NULL), m_count(0) {}
    virtual ~GraphChainGroupList() {}

    void PushBackRaw(GraphChainGroup* n) {
        if (n->m_prev != NULL || n->m_next != NULL) return;
        if (m_tail != NULL) {
            n->m_prev = m_tail;
            m_tail->m_next = n;
            m_tail = n;
        } else {
            m_head = n;
            m_tail = n;
        }
        ++m_count;
    }

    GraphChainGroup* PopFrontRaw() {
        if (m_head == NULL) return NULL;
        GraphChainGroup* n = m_head;
        --m_count;
        m_head = n->m_next;
        if (m_head != NULL) {
            m_head->m_prev = NULL;
        } else {
            m_tail = NULL;
        }
        n->m_next = NULL;
        n->m_prev = NULL;
        return n;
    }
};

struct GraphCmdNode {
    void* m_vtable;             // +0x00
    GraphCmdNode* m_prev;       // +0x08
    GraphCmdNode* m_next;       // +0x10
    int32_t m_type18;           // +0x18
    uint32_t pad_1c;            // +0x1c
    uint32_t m_listenerIdx20;   // +0x20
    float m_radius24;           // +0x24
    uint32_t m_val28;           // +0x28
    uint32_t m_count2c;         // +0x2c
    uint32_t* m_ids30;          // +0x30
};
static_assert(offsetof(GraphCmdNode, m_ids30) == 0x30, "GraphCmdNode::m_ids30");

struct GraphCmdList {
    GraphCmdNode* m_head;
    GraphCmdNode* m_tail;
    uint32_t m_count;

    GraphCmdList() : m_head(NULL), m_tail(NULL), m_count(0) {}
    virtual ~GraphCmdList() {}

    void PushBackRaw(GraphCmdNode* n) {
        if (n->m_prev != NULL || n->m_next != NULL) return;
        if (m_tail != NULL) {
            n->m_prev = m_tail;
            m_tail->m_next = n;
            m_tail = n;
        } else {
            m_head = n;
            m_tail = n;
        }
        ++m_count;
    }

    GraphCmdNode* PopFrontRaw() {
        if (m_head == NULL) return NULL;
        GraphCmdNode* n = m_head;
        --m_count;
        m_head = n->m_next;
        if (m_head != NULL) {
            m_head->m_prev = NULL;
        } else {
            m_tail = NULL;
        }
        n->m_next = NULL;
        n->m_prev = NULL;
        return n;
    }
};

struct GraphFadeCtrl {
    uint8_t pad_00[0x30];
    uint32_t m_id30;            // +0x30
    uint8_t pad_34[0x24];
    float m_f58;                // +0x58
    float m_pad5c;              // +0x5c
    float m_f60;                // +0x60
    uint8_t pad_64[0x3c];
};
static_assert(sizeof(GraphFadeCtrl) == 0xa0, "GraphFadeCtrl size");

struct GraphDuckerEnv {
    uint8_t pad_00[0x20];
};
static_assert(sizeof(GraphDuckerEnv) == 0x20, "GraphDuckerEnv size");

struct GraphSoundNode {
    virtual void _sn_00() = 0;
    virtual void _sn_08() = 0;
    virtual int32_t CheckTrigger() = 0; // +0x10
    GraphSoundNode* m_parent;   // +0x08
    GraphSoundNode* m_child;    // +0x10
    uint64_t pad_18;            // +0x18
    GraphSoundNode* m_sibling;  // +0x20
};

struct GraphStreamNode {
    virtual void _stn_00() = 0;
    virtual void _stn_08() = 0;
    virtual int32_t CheckTrigger(uint32_t* outFlag) = 0; // +0x10
    GraphStreamNode* m_parent;  // +0x08
    GraphStreamNode* m_child;   // +0x10
    uint64_t pad_18;            // +0x18
    GraphStreamNode* m_sibling; // +0x20
};

static __forceinline bool FindInMultiTree(GraphMultiNode* root, uint32_t key, void* dataPtr) {
    GraphMultiNode* n = root;
    while (n != NULL) {
        if (n->m_key == key) {
            while (n != NULL) {
                if (n->m_data38 == dataPtr) return true;
                n = n->m_dupNext;
            }
            return false;
        }
        n = (key < n->m_key) ? n->m_left : n->m_right;
    }
    return false;
}

struct GraphListLink {
    void* m_obj;            // +0x00
    uint8_t pad_08[0x10];   // +0x08
    GraphListLink* m_next;  // +0x18
};

struct GraphGroupNode {
    void* m_vtable;             // +0x00
    GraphGroupNode* m_parent;   // +0x08
    GraphGroupNode* m_left;     // +0x10
    GraphGroupNode* m_right;    // +0x18
    uint32_t m_height;          // +0x20
    uint32_t m_pad24;           // +0x24
    uint32_t m_key;             // +0x28
    uint32_t m_pad2c;           // +0x2c
    uint32_t m_bankKey;         // +0x30
    uint32_t m_pad34;           // +0x34
    uint64_t m_pad38;           // +0x38
    GraphListLink* m_listHead;  // +0x40
};

struct GraphBankGroupEntry {
    uint8_t pad_00[0x50];
    GraphListLink* m_listHead;  // +0x50
};

struct GraphSub278Node;

struct GraphSub278Base {
    virtual ~GraphSub278Base() = 0; // +0x00
    virtual void _spad_08() = 0;
    virtual bool V10(uint32_t mask) = 0; // +0x10
    virtual void _spad_18() = 0;
    virtual void _spad_20() = 0;
    virtual void _spad_28() = 0;
    virtual void _spad_30() = 0;
    virtual void _spad_38() = 0;
    virtual void _spad_40() = 0;
    virtual void V48() = 0;     // +0x48
    virtual void _spad_50() = 0;
    virtual void _spad_58() = 0;
    virtual void _spad_60() = 0;
    virtual void _spad_68() = 0;
    virtual void _spad_70() = 0;
    virtual void _spad_78() = 0;
    virtual void _spad_80() = 0;
    virtual void _spad_88() = 0;
    virtual void _spad_90() = 0;
    virtual void _spad_98() = 0;
    virtual void _spad_a0() = 0;
    virtual void _spad_a8() = 0;
    virtual void _spad_b0() = 0;
    virtual void _spad_b8() = 0;
    virtual void _spad_c0() = 0;
    virtual void _spad_c8() = 0;
    virtual void VD0(uint32_t a, uint32_t b) = 0; // +0xd0
    virtual void _spad_d8() = 0;
    virtual void _spad_e0() = 0;
    virtual void CallE8() = 0;  // +0xe8
    virtual bool IsAlive() = 0; // +0xf0
    GraphSub278Node* m_parent;  // +0x08
    GraphSub278Node* m_left;    // +0x10
    GraphSub278Node* m_right;   // +0x18
    uint32_t m_height;          // +0x20
    uint32_t m_pad24;           // +0x24
    uint32_t m_key;             // +0x28
    uint32_t m_pad2c;           // +0x2c
    void* m_listVtable;         // +0x30
    GraphSub278Node* m_prev;    // +0x38
    GraphSub278Node* m_next;    // +0x40
    uint8_t pad_48[0x08];       // +0x48
    volatile long m_ref50;      // +0x50
    uint32_t m_dirtyFlags;      // +0x54
    uint8_t pad_58[0x08];       // +0x58
};
static_assert(sizeof(GraphSub278Base) == 0x60, "GraphSub278Base size");

struct GraphSub278Node : GraphSub278Base {
    __m128 m_vec60;             // +0x60
    __m128 m_vec70;             // +0x70
    __m128 m_vec80;             // +0x80
    __m128 m_vec90;             // +0x90
    float m_valA0;              // +0xa0
    uint8_t pad_a4[0x18];       // +0xa4
    float m_valBC;              // +0xbc
};
static_assert(offsetof(GraphSub278Node, m_parent) == 0x08, "GraphSub278Node::m_parent");
static_assert(offsetof(GraphSub278Node, m_vec60) == 0x60, "GraphSub278Node::m_vec60");
static_assert(offsetof(GraphSub278Node, m_valBC) == 0xbc, "GraphSub278Node::m_valBC");

struct GraphSub278List {
    GraphSub278Node* m_head;
    GraphSub278Node* m_tail;
    uint32_t m_count;

    GraphSub278List() : m_head(NULL), m_tail(NULL), m_count(0) {}
    virtual ~GraphSub278List() {}

    void PushBackRaw(GraphSub278Node* item) {
        if (item->m_prev != NULL || item->m_next != NULL) return;
        if (m_tail != NULL) {
            item->m_prev = m_tail;
            m_tail->m_next = item;
            m_tail = item;
        } else {
            m_head = item;
            m_tail = item;
        }
        ++m_count;
    }

    GraphSub278Node* PopFrontRaw() {
        if (m_head == NULL) return NULL;
        GraphSub278Node* item = m_head;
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
};

struct GraphTempAssetTreeRoot {
    GraphMultiNode* m_root;
    GraphTempAssetTreeRoot() : m_root(NULL) {}
};

struct GraphTempAssetTree : public GraphTempAssetTreeRoot {
    virtual void _vfn0() {}
};

struct GraphEmitterNode {
    void* m_vtable;             // +0x00
    GraphEmitterNode* m_parent; // +0x08
    GraphEmitterNode* m_left;   // +0x10
    GraphEmitterNode* m_right;  // +0x18
    uint32_t m_height;          // +0x20
    uint32_t m_pad24;           // +0x24
    uint32_t m_key;             // +0x28
    uint32_t m_pad2c;           // +0x2c
    void* m_listVtbl;           // +0x30
    GraphEmitterNode* m_prev;   // +0x38
    GraphEmitterNode* m_next;   // +0x40
    uint32_t m_pad48;           // +0x48
    uint32_t m_tag4c;           // +0x4c
    uint32_t m_dirty50;         // +0x50
    uint32_t m_pad54;           // +0x54
    uint32_t m_val58;           // +0x58
    float m_val5c;              // +0x5c
    float m_val60;              // +0x60
    float m_val64;              // +0x64
    uint8_t pad_68[0x08];       // +0x68
    __m128 m_vec70;             // +0x70
    __m128 m_vec80;             // +0x80
    __m128 m_vec90;             // +0x90
    uint8_t pad_a0[0x10];       // +0xa0
    uint32_t m_cmdFlagsB0;      // +0xb0
    uint32_t m_cmdValB4;        // +0xb4
    uint8_t pad_b8[0xc8];       // +0xb8
    uint8_t m_active180;        // +0x180
    uint8_t m_b181;             // +0x181
    uint8_t pad_182[0x0e];      // +0x182
    void* m_p190;               // +0x190

    void V10() { ((void (*)(GraphEmitterNode*))((void**)m_vtable)[2])(this); }
    bool V18() { return ((bool (*)(GraphEmitterNode*))((void**)m_vtable)[3])(this); }
    void V20(uint32_t s) { ((void (*)(GraphEmitterNode*, uint32_t))((void**)m_vtable)[4])(this, s); }
    bool V58(__m128* p, float* r) { return ((bool (*)(GraphEmitterNode*, __m128*, float*))((void**)m_vtable)[11])(this, p, r); }
    float V60() { return ((float (*)(GraphEmitterNode*))((void**)m_vtable)[12])(this); }
};
static_assert(offsetof(GraphEmitterNode, m_tag4c) == 0x4c, "GraphEmitterNode::m_tag4c");
static_assert(offsetof(GraphEmitterNode, m_cmdFlagsB0) == 0xb0, "GraphEmitterNode::m_cmdFlagsB0");
static_assert(offsetof(GraphEmitterNode, m_active180) == 0x180, "GraphEmitterNode::m_active180");
static_assert(offsetof(GraphEmitterNode, m_p190) == 0x190, "GraphEmitterNode::m_p190");

struct GraphListenerNode {
    void* m_vtable;              // +0x00
    GraphListenerNode* m_parent; // +0x08
    GraphListenerNode* m_left;   // +0x10
    GraphListenerNode* m_right;  // +0x18
    uint32_t m_height;           // +0x20
    uint32_t m_pad24;            // +0x24
    uint32_t m_key;              // +0x28
    uint32_t m_pad2c;            // +0x2c
    void* m_listVtbl;            // +0x30
    GraphListenerNode* m_prev;   // +0x38
    GraphListenerNode* m_next;   // +0x40
    uint32_t m_pad48;            // +0x48
    uint32_t m_tag4c;            // +0x4c
    uint8_t pad_50[0x10];        // +0x50
    uint32_t m_dirty60;          // +0x60
    uint32_t m_pad64;            // +0x64
    float m_val68;               // +0x68
    float m_val6c;               // +0x6c
    __m128 m_vec70;              // +0x70
    __m128 m_vec80;              // +0x80
    __m128 m_vec90;              // +0x90
    uint32_t m_cmdFlagsA0;       // +0xa0
    uint32_t m_cmdValA4;         // +0xa4
    uint8_t pad_a8[0x98];        // +0xa8
    uint8_t m_active140;         // +0x140
    uint8_t m_b141;              // +0x141

    void V10() { ((void (*)(GraphListenerNode*))((void**)m_vtable)[2])(this); }
    bool V18() { return ((bool (*)(GraphListenerNode*))((void**)m_vtable)[3])(this); }
    void V20(uint32_t s) { ((void (*)(GraphListenerNode*, uint32_t))((void**)m_vtable)[4])(this, s); }
    bool V28(__m128* p, float* r) { return ((bool (*)(GraphListenerNode*, __m128*, float*))((void**)m_vtable)[5])(this, p, r); }
    float V30() { return ((float (*)(GraphListenerNode*))((void**)m_vtable)[6])(this); }
};
static_assert(offsetof(GraphListenerNode, m_tag4c) == 0x4c, "GraphListenerNode::m_tag4c");
static_assert(offsetof(GraphListenerNode, m_cmdFlagsA0) == 0xa0, "GraphListenerNode::m_cmdFlagsA0");
static_assert(offsetof(GraphListenerNode, m_active140) == 0x140, "GraphListenerNode::m_active140");

struct IGraphStreamObj {
    virtual void _s_00() = 0;
    virtual void _s_08() = 0;
    virtual void V10() = 0;     // +0x10
};

struct GraphBankObj {
    void* m_vtable;             // +0x00
    uint8_t pad_08[0x10];       // +0x08
    GraphBankObj* m_next;       // +0x18
    CriticalSectionLock m_lock20; // +0x20..+0x4f
    uint8_t pad_50[0x10];       // +0x50..+0x5f
    uintptr_t m_mem60;          // +0x60
    uint32_t m_memSize68;       // +0x68
    uint32_t pad_6c;            // +0x6c
    void* m_buf70;              // +0x70
    uint32_t m_bufSize78;       // +0x78
    uint32_t m_flags7c;         // +0x7c
    uint8_t pad_80[0x08];       // +0x80..+0x87
    IGraphStreamObj* m_streamObj88; // +0x88
};
static_assert(offsetof(GraphBankObj, m_lock20) == 0x20, "GraphBankObj::m_lock20");
static_assert(offsetof(GraphBankObj, m_mem60) == 0x60, "GraphBankObj::m_mem60");
static_assert(offsetof(GraphBankObj, m_buf70) == 0x70, "GraphBankObj::m_buf70");
static_assert(offsetof(GraphBankObj, m_flags7c) == 0x7c, "GraphBankObj::m_flags7c");
static_assert(offsetof(GraphBankObj, m_streamObj88) == 0x88, "GraphBankObj::m_streamObj88");

struct GraphTreeD0Node {
    virtual void _d0_00() = 0; virtual void _d0_08() = 0; virtual void _d0_10() = 0; virtual void _d0_18() = 0;
    virtual void _d0_20() = 0; virtual void _d0_28() = 0; virtual void _d0_30() = 0; virtual void _d0_38() = 0;
    virtual void _d0_40() = 0; virtual void _d0_48() = 0; virtual void _d0_50() = 0; virtual void _d0_58() = 0;
    virtual void _d0_60() = 0; virtual void _d0_68() = 0; virtual void _d0_70() = 0; virtual void _d0_78() = 0;
    virtual void _d0_80() = 0; virtual void _d0_88() = 0; virtual void _d0_90() = 0; virtual void _d0_98() = 0;
    virtual void _d0_a0() = 0; virtual void _d0_a8() = 0; virtual void _d0_b0() = 0; virtual void _d0_b8() = 0;
    virtual void _d0_c0() = 0; virtual void _d0_c8() = 0;
    virtual void VD0(uint32_t a, uint32_t b) = 0; // +0xd0
    GraphTreeD0Node* m_parent;  // +0x08
    GraphTreeD0Node* m_left;    // +0x10
    GraphTreeD0Node* m_right;   // +0x18
};

struct GraphSlotPool;
struct GraphSlotNode {
    void* m_vtable;             // +0x00
    GraphSlotNode* m_prev;      // +0x08
    GraphSlotNode* m_next;      // +0x10
    GraphSlotPool* m_pool18;    // +0x18
    uint32_t m_idx20;           // +0x20
    uint8_t pad_24[0x14];       // +0x24
    uintptr_t m_memPtr38;       // +0x38
    uint8_t m_b40;              // +0x40
    uint8_t m_b41;              // +0x41
    uint8_t pad_42[0x2e];       // +0x42
    void* m_p70;                // +0x70
};
static_assert(offsetof(GraphSlotNode, m_memPtr38) == 0x38, "GraphSlotNode::m_memPtr38");
static_assert(offsetof(GraphSlotNode, m_p70) == 0x70, "GraphSlotNode::m_p70");

struct GraphSlotPool {
    uint8_t pad_00[0x20];
    GraphSlotNode* m_head;      // +0x20
    GraphSlotNode* m_tail;      // +0x28
    uint32_t m_count;           // +0x30
    uint8_t pad_34[0x24];       // +0x34..+0x57

    void PushBackRaw(GraphSlotNode* node) {
        if (node->m_prev != NULL || node->m_next != NULL) return;
        if (m_tail != NULL) {
            node->m_prev = m_tail;
            m_tail->m_next = node;
            m_tail = node;
        } else {
            m_head = node;
            m_tail = node;
        }
        ++m_count;
    }
};
static_assert(sizeof(GraphSlotPool) == 0x58, "GraphSlotPool size");

struct GraphSlotList {
    GraphSlotNode* m_head;
    GraphSlotNode* m_tail;
    uint32_t m_count;

    GraphSlotList() : m_head(NULL), m_tail(NULL), m_count(0) {}
    virtual ~GraphSlotList() {}

    GraphSlotNode* PopFrontRaw() {
        if (m_head == NULL) return NULL;
        GraphSlotNode* item = m_head;
        --m_count;
        m_head = item->m_next;
        if (m_head != NULL) {
            m_head->m_prev = NULL;
        } else {
            m_tail = NULL;
        }
        item->m_next = NULL;
        item->m_prev = NULL;
        return item;
    }
};

struct OwnerRampLinear {
    float m_cur;                // +0x08
    float m_start;              // +0x0c
    float m_target;             // +0x10
    uint32_t m_elapsed;         // +0x14
    uint32_t m_dur;             // +0x18

    virtual ~OwnerRampLinear() {}
    virtual float Step(uint32_t delta); // 0x1403755a0
};

struct GraphBankRef {
    uint8_t pad_00[0x30];
    uint32_t m_key30;           // +0x30
    uint32_t pad_34;            // +0x34
    void* m_data38;             // +0x38
    uint8_t pad_40[0x08];       // +0x40
    GraphBankObj* m_owner48;    // +0x48
};
static_assert(offsetof(GraphBankRef, m_key30) == 0x30, "GraphBankRef::m_key30");
static_assert(offsetof(GraphBankRef, m_data38) == 0x38, "GraphBankRef::m_data38");
static_assert(offsetof(GraphBankRef, m_owner48) == 0x48, "GraphBankRef::m_owner48");

struct GraphTree48Node {
    virtual void _t48_00() = 0;
    virtual void _t48_08() = 0;
    virtual void _t48_10() = 0;
    virtual void _t48_18() = 0;
    virtual void _t48_20() = 0;
    virtual void _t48_28() = 0;
    virtual void _t48_30() = 0;
    virtual void _t48_38() = 0;
    virtual void _t48_40() = 0;
    virtual void V48() = 0;     // +0x48
    GraphTree48Node* m_parent;  // +0x08
    GraphTree48Node* m_left;    // +0x10
    GraphTree48Node* m_right;   // +0x18
};

struct GraphSub278Tree {
    void* m_vtbl;
    GraphSub278Node* m_root;
    __declspec(noinline) void CallV48(GraphTree48Node* node);
    __declspec(noinline) void CallVD0(GraphTreeD0Node* node, uint32_t a, uint32_t b);
};

struct IGraphExt190 {
    virtual void _e_00() = 0;
    virtual void _e_08() = 0;
    virtual void _e_10() = 0;
    virtual void _e_18() = 0;
    virtual void _e_20() = 0;
    virtual void Signal28() = 0; // +0x28
};

union GraphSoundFlags {
    uint32_t raw;
    uint8_t byte0;
    bool IsActive() const { return (byte0 & 1) != 0; }
    bool IsBit11() const { return ((uint8_t)(raw >> 11) & 1) != 0; }
    bool IsBit13() const { return ((uint8_t)(raw >> 13) & 1) != 0; }
};
static_assert(sizeof(GraphSoundFlags) == 4, "GraphSoundFlags size");

struct GraphSoundObj {
    virtual ~GraphSoundObj() = 0;                            // +0x00
    virtual void UpdateSnapshot() = 0;                       // +0x08
    virtual void SetVirtual10(uint32_t idx, float val) = 0;  // +0x10
    uint32_t m_type;            // +0x08
    uint32_t pad_0c;            // +0x0c
    GraphSoundObj* m_parent10;  // +0x10
    int32_t m_state18;          // +0x18
    GraphSoundFlags m_flags1c;  // +0x1c
    uint32_t m_tag20;           // +0x20
    uint32_t pad_24;            // +0x24
    GraphBankRef* m_bankRef28;  // +0x28
    uint8_t pad_30[0x20];       // +0x30
    void* m_limitGroup50;       // +0x50
    uint8_t pad_58[0x18];       // +0x58
    void* m_limitNode70;        // +0x70
    uint8_t pad_78[0x18];       // +0x78
    void* m_catNode90;          // +0x90
    uint8_t pad_98[0x40];       // +0x98
    uint8_t m_assetHolder[0x38];// +0xd8
    GraphSub278Node* m_sub278;  // +0x110
    uint8_t pad_118[0x1d4];     // +0x118
    uint32_t m_stopReason2ec;   // +0x2ec
};
static_assert(offsetof(GraphSoundObj, m_flags1c) == 0x1c, "GraphSoundObj::m_flags1c");
static_assert(offsetof(GraphSoundObj, m_tag20) == 0x20, "GraphSoundObj::m_tag20");
static_assert(offsetof(GraphSoundObj, m_bankRef28) == 0x28, "GraphSoundObj::m_bankRef28");
static_assert(offsetof(GraphSoundObj, m_limitGroup50) == 0x50, "GraphSoundObj::m_limitGroup50");
static_assert(offsetof(GraphSoundObj, m_limitNode70) == 0x70, "GraphSoundObj::m_limitNode70");
static_assert(offsetof(GraphSoundObj, m_catNode90) == 0x90, "GraphSoundObj::m_catNode90");
static_assert(offsetof(GraphSoundObj, m_assetHolder) == 0xd8, "GraphSoundObj::m_assetHolder");
static_assert(offsetof(GraphSoundObj, m_sub278) == 0x110, "GraphSoundObj::m_sub278");
static_assert(offsetof(GraphSoundObj, m_stopReason2ec) == 0x2ec, "GraphSoundObj::m_stopReason2ec");

struct GraphSoundInstance {
    void* m_vtable;               // +0x00
    GraphSoundInstance* m_parent; // +0x08
    GraphSoundInstance* m_left;   // +0x10
    GraphSoundInstance* m_right;  // +0x18
    uint32_t m_height;            // +0x20
    uint32_t m_pad24;             // +0x24
    uint32_t m_key;               // +0x28
    uint32_t m_pad2c;             // +0x2c
    void* m_listVtable;           // +0x30
    GraphSoundInstance* m_prev;   // +0x38
    GraphSoundInstance* m_next;   // +0x40
    void* m_playerVtable;         // +0x48
    uint32_t m_type;              // +0x50
    uint32_t pad_54;              // +0x54
    GraphSoundObj* m_parent58;    // +0x58
    int32_t m_state60;            // +0x60
    GraphSoundFlags m_flags64;    // +0x64
    uint32_t m_tag68;             // +0x68
    uint32_t pad_6c;              // +0x6c
    GraphBankRef* m_bankRef70;    // +0x70
    uint8_t pad_78[0x60];         // +0x78
    void* m_catNodeD8;            // +0xd8
    uint8_t pad_e0[0x40];         // +0xe0
    uint8_t m_assetHolder[0x38];  // +0x120
    GraphSub278Node* m_sub278;    // +0x158
    uint8_t pad_160[0x1d4];       // +0x160
    uint32_t m_stopReason334;     // +0x334
    uint8_t pad_338[0x10];        // +0x338
    GraphSoundNode* m_sfxRoot348; // +0x348
    uint8_t pad_350[0x180];       // +0x350
    GraphStreamNode* m_strRoot4d0;// +0x4d0

    GraphSoundObj* AsPlayer() { return (GraphSoundObj*)&m_playerVtable; }
};
static_assert(offsetof(GraphSoundInstance, m_next) == 0x40, "GraphSoundInstance::m_next");
static_assert(offsetof(GraphSoundInstance, m_parent58) == 0x58, "GraphSoundInstance::m_parent58");
static_assert(offsetof(GraphSoundInstance, m_state60) == 0x60, "GraphSoundInstance::m_state60");
static_assert(offsetof(GraphSoundInstance, m_flags64) == 0x64, "GraphSoundInstance::m_flags64");
static_assert(offsetof(GraphSoundInstance, m_tag68) == 0x68, "GraphSoundInstance::m_tag68");
static_assert(offsetof(GraphSoundInstance, m_bankRef70) == 0x70, "GraphSoundInstance::m_bankRef70");
static_assert(offsetof(GraphSoundInstance, m_catNodeD8) == 0xd8, "GraphSoundInstance::m_catNodeD8");
static_assert(offsetof(GraphSoundInstance, m_assetHolder) == 0x120, "GraphSoundInstance::m_assetHolder");
static_assert(offsetof(GraphSoundInstance, m_sub278) == 0x158, "GraphSoundInstance::m_sub278");
static_assert(offsetof(GraphSoundInstance, m_stopReason334) == 0x334, "GraphSoundInstance::m_stopReason334");
static_assert(offsetof(GraphSoundInstance, m_sfxRoot348) == 0x348, "GraphSoundInstance::m_sfxRoot348");
static_assert(offsetof(GraphSoundInstance, m_strRoot4d0) == 0x4d0, "GraphSoundInstance::m_strRoot4d0");

struct GraphSoundInstList {
    GraphSoundInstance* m_head;
    GraphSoundInstance* m_tail;
    uint32_t m_count;

    GraphSoundInstList() : m_head(NULL), m_tail(NULL), m_count(0) {}
    virtual ~GraphSoundInstList() {}

    void PushBackRaw(GraphSoundInstance* item) {
        if (item->m_prev != NULL || item->m_next != NULL) return;
        if (m_tail != NULL) {
            item->m_prev = m_tail;
            m_tail->m_next = item;
            m_tail = item;
        } else {
            m_head = item;
            m_tail = item;
        }
        ++m_count;
    }

    GraphSoundInstance* PopFrontRaw() {
        if (m_head == NULL) return NULL;
        GraphSoundInstance* item = m_head;
        --m_count;
        m_head = item->m_next;
        if (m_head != NULL) {
            m_head->m_prev = NULL;
        } else {
            m_tail = NULL;
        }
        item->m_next = NULL;
        item->m_prev = NULL;
        return item;
    }

    void RemoveRaw(GraphSoundInstance* item) {
        --m_count;
        if (m_head == item) {
            m_head = item->m_next;
            if (m_tail == item) {
                m_tail = NULL;
            } else {
                m_head->m_prev = NULL;
            }
        } else if (m_tail == item) {
            m_tail = item->m_prev;
            m_tail->m_next = NULL;
        } else {
            item->m_prev->m_next = item->m_next;
            item->m_next->m_prev = item->m_prev;
        }
        item->m_next = NULL;
        item->m_prev = NULL;
    }
};

struct GraphTreeNode6;
struct GraphTreeNode6Base {
    GraphTreeNode6* m_parent;   // +0x08
    GraphTreeNode6* m_left;     // +0x10
    GraphTreeNode6* m_right;    // +0x18
    uint32_t m_height;          // +0x20
    uint32_t m_pad24;           // +0x24

    GraphTreeNode6Base()
        : m_parent(NULL), m_left(NULL), m_right(NULL), m_height(0) {}
    virtual ~GraphTreeNode6Base() {}
};
struct GraphTreeNode6 : GraphTreeNode6Base {
    uint32_t m_key;             // +0x28
    uint32_t m_pad2c;           // +0x2c

    explicit GraphTreeNode6(uint32_t key)
        : GraphTreeNode6Base(), m_key(key) {}
    virtual ~GraphTreeNode6() {}
};
static_assert(sizeof(GraphTreeNode6) == 0x30, "GraphTreeNode6 size");
static_assert(offsetof(GraphTreeNode6, m_key) == 0x28, "GraphTreeNode6::m_key");

static __forceinline GraphTreeNode6* FindTreeNode6(GraphTreeNode6* cur, uint32_t key) {
    while (cur != NULL) {
        if (cur->m_key == key) return cur;
        if (key < cur->m_key) cur = cur->m_left;
        else cur = cur->m_right;
    }
    return NULL;
}

static __forceinline bool MatchTag(const uint32_t& tag, int32_t op, uint32_t mask) {
    switch (op) {
    case 0: return (tag & mask) != 0;
    case 1: return (mask & tag) == mask;
    case 2: return (~tag & mask) != 0;
    case 3: return (~tag & mask) == mask;
    case 4: return tag == mask;
    case 5: return tag != mask;
    default: return false;
    }
}

static __forceinline bool MatchTagAnd(const uint32_t& tag, int32_t op, uint32_t mask) {
    switch (op) {
    case 0: return (tag & mask) != 0;
    case 1: { uint32_t v = tag; v &= mask; return v == mask; }
    case 2: return (~tag & mask) != 0;
    case 3: return (~tag & mask) == mask;
    case 4: return tag == mask;
    case 5: return tag != mask;
    default: return false;
    }
}

static __forceinline bool MatchObjTag(const GraphSoundObj* obj, int32_t op, uint32_t mask) {
    switch (op) {
    case 0: return (obj->m_tag20 & mask) != 0;
    case 1: { uint32_t v = obj->m_tag20; v &= mask; return v == mask; }
    case 2: return (~obj->m_tag20 & mask) != 0;
    case 3: return (~obj->m_tag20 & mask) == mask;
    case 4: return obj->m_tag20 == mask;
    case 5: return obj->m_tag20 != mask;
    default: return false;
    }
}

struct GraphBusParam {
    float f00;
    float f04;
    float f08;
    float f0c;
    float f10;
    float f14;
    float f18;
    uint32_t u1c;
};

struct GraphBusEntry {
    float m_f00;        // +0x00
    float m_f04;        // +0x04
    uint8_t pad_08[0x0c];
    uint32_t m_u14;     // +0x14
    uint32_t m_id;      // +0x18
    uint8_t pad_1c[0x20];
    float m_f3c;        // +0x3c
    float m_f40;        // +0x40
    float m_f44;        // +0x44
    float m_f48;        // +0x48
    float m_f4c;        // +0x4c
    float m_f50;        // +0x50
    float m_f54;        // +0x54
    uint32_t m_u58;     // +0x58
    uint8_t m_params5c[0x20]; // +0x5c
    float m_f7c;        // +0x7c (also start of m_active7c[0x20])
    uint8_t m_active80[0x1c]; // +0x80
    uint8_t m_dirty;    // +0x9c
    uint8_t m_dirty9d;  // +0x9d
    uint8_t pad_9e[0x0a];
};
static_assert(sizeof(GraphBusEntry) == 0xa8, "GraphBusEntry size");
static_assert(offsetof(GraphBusEntry, m_u14) == 0x14, "GraphBusEntry::m_u14");
static_assert(offsetof(GraphBusEntry, m_f7c) == 0x7c, "GraphBusEntry::m_f7c");
static_assert(offsetof(GraphBusEntry, m_dirty9d) == 0x9d, "GraphBusEntry::m_dirty9d");

struct GraphSpatialParam {
    float v0[3]; float p0;  // +0x00
    float v1[3]; float p1;  // +0x10
    float v2[3]; float p2;  // +0x20
    float v3[3]; float p3;  // +0x30
    float v4[3]; float p4;  // +0x40
    float f50;              // +0x50
    float f54;              // +0x54
    float f58;              // +0x58
    uint32_t u5c;           // +0x5c
    float f60;              // +0x60
    float f64;              // +0x64
};

struct GraphSubObj390 {
    __m128 m_vec00;     // +0x00
    __m128 m_vec10;     // +0x10
    __m128 m_vec20;     // +0x20
    __m128 m_vec30;     // +0x30
    __m128 m_vec40;     // +0x40
    float m_f50;        // +0x50
    float m_f54;        // +0x54
    float m_f58;        // +0x58
    float m_f5c;        // +0x5c
    uint32_t m_u60;     // +0x60
    float m_f64;        // +0x64
    uint8_t pad_68[0x78];
    __m128 m_posE0;     // +0xe0
    uint8_t pad_f0[0x88];
    uint32_t m_busId178;// +0x178
    uint32_t pad_17c;   // +0x17c
};
static_assert(sizeof(GraphSubObj390) == 0x180, "GraphSubObj390 size");
static_assert(offsetof(GraphSubObj390, m_posE0) == 0xe0, "GraphSubObj390::m_posE0");
static_assert(offsetof(GraphSubObj390, m_busId178) == 0x178, "GraphSubObj390::m_busId178");

struct GraphEmitterParam {
    uint32_t u00;       // +0x00
    float f04;          // +0x04
    float f08;          // +0x08
    float f0c;          // +0x0c
    float v10[3]; float p1c; // +0x10
    float v20[3]; float p2c; // +0x20
    float v30[3]; float p3c; // +0x30
};

struct GraphListenerParam {
    float f00;          // +0x00
    float f04;          // +0x04
    uint64_t pad08;     // +0x08
    float v10[3]; float p1c; // +0x10
    float v20[3]; float p2c; // +0x20
    float v30[3]; float p3c; // +0x30
};

struct GraphSub278Param {
    float v0[3]; float p0; // +0x00
    float v1[3]; float p1; // +0x10
    float v2[3]; float p2; // +0x20
    float v3[3]; float p3; // +0x30
    float f40;             // +0x40
};

// Canonical cross-TU forward declarations & __forceinline shims (144 GraphExt_* bindings)
struct AliasNode;
struct ApplyVfn10Node;
struct AssetBankMap;
struct AssetFreeList;
class CategoryChildNode;
struct CategoryStateEntry;
struct ChainProcessOut;
struct CompressorBusInfo;
struct DuckingStateEntry;
struct EffAssetBankMap;
struct EffAssetFreeList;
class EffectNodeBase;
class Emitter3DBase;
class EngineSubNode1B0;
struct EnvBudget;
struct FadeOutput;
struct IAlloc6b;
class Listener3DBase;
struct ListenerData;
class MemorySoundInstance;
struct MeterCallback;
struct MultiNode0;
struct MultiNode2;
struct MultiNode3;
struct MultiNode4;
struct MultiNode5;
struct MultiNode6;
struct MultiNode7;
struct MultiNode9;
struct RefCountedAsset;
class SfxSoundInstance;
class SoundEngineBase;
struct SoundInstanceBase;
class SoundNodeBase;
struct SoundOwnerSub278;
struct StreamCmdPacket;
class StreamSoundInstance;
struct TagObj20;
struct TempList7b;
class TreeNode1;
class TreeNode2;
class TreeNode6;
class TreeNode7;
struct VoiceCmdPacket;
struct AssetHolder58;
struct AudioListenerData;
struct CategoryTreeNode;
struct DuckerEnvelope;
struct EffectOwner;
struct FadeController;
struct MixerExtension;
class Emitter3DAmbient;
struct SeqOwner;
struct SoundCategory;
struct SoundChain;
struct SoundOwner;
struct SoundPlayerImpl;
struct StreamDecoderSlot;
struct ThreadWrapper;
struct VoiceBudgetTracker;
struct VoiceCmdState;
struct VoiceLimitGroup;
struct VoiceLimitNode;

template <typename T>
struct AvlMultiTreeBase {
    T* FindWithAlias(unsigned int, class IntrusiveList<struct AliasNode>*);
    T* RemoveByKeyAndVal(unsigned int, void*);
    bool RemoveByPtr(T*) throw();
    static void ClearSubtree(T*);
    void Insert(T*, bool) throw();
    void RemoveNode(T*, T*, T*) throw();
};
template <typename T>
struct AvlTreeBase {
    void Insert(T*) throw();
    void Remove(T*) throw();
};

struct AssetHolder58 {
    bool Set400(float, bool);
    struct RefCountedAsset* SetAsset(struct RefCountedAsset*);
    struct SoundOwnerSub278* SetSub278(struct SoundOwnerSub278*);
    void Set01(unsigned int, float);
    void Set02(float, float);
    void Set04(float, float);
    void Set08(float, float);
    void Set10(float, float);
    void Set80(void*);
    void Set800(float);
};
struct AudioListenerData {
    bool UpdateState();
};
struct CategoryTreeNode {
    void UpdateVolumes(unsigned int, struct CategoryStateEntry const*, unsigned int, struct DuckingStateEntry const*, unsigned int);
};
struct DuckerEnvelope {
    bool Update(unsigned int, unsigned int);
};
struct EffectOwner {
    bool CheckMemorySafe(unsigned __int64, unsigned __int64) const;
    int CommitAudioParams(unsigned int, struct RefCountedAsset**, struct SoundOwnerSub278**, unsigned int, bool, bool);
    int DispatchVfn10All(void*, unsigned int, unsigned int);
    int DispatchVfn10Node(class EffectNodeBase*, void*, unsigned int, unsigned int);
    int ReleaseAssets();
    int ReleaseUnusedBanks(struct EffAssetBankMap*, struct EffAssetFreeList*);
    int StopAll(void*, bool);
    int Update(unsigned int, struct ListenerData const*, struct EnvBudget*, void*, unsigned int, unsigned int, float, void*);
    unsigned int GetAssetId();
    void SetTrackGain(unsigned int, float, float);
    void SetTrackGains(unsigned int, unsigned int const*, float const*, float const*);
};
struct FadeController {
    bool Step(struct FadeOutput*, unsigned int);
    int StartFadeRate(float, float, unsigned int);
    int StartFadeTime(float, float, unsigned int);
    void ApplyCommand(unsigned int);
};
struct MixerExtension {
    int PostMix(struct MeterCallback*);
};
class Emitter3DAmbient {  // ktsl2_dsp_mixer.h's obstruction group
public:
    int MoveNodeToListB(class Emitter3DBase*);
    int RemoveChild(class Emitter3DBase*);
};
struct SeqOwner {
    int CheckDone();
    int CheckFadeOutDone();
    int CommitAudioParams(unsigned int, struct RefCountedAsset**, struct SoundOwnerSub278**);
    int ReleaseAssets();
    int ReleaseUnusedBanks(struct EffAssetBankMap*, struct EffAssetFreeList*);
    int StopAll(void*, void*, bool);
    int Update(void*, unsigned int, unsigned int, unsigned int);
    unsigned int GetAssetId() const;
    void SetSeqPair(unsigned int, unsigned int);
    void SetTrackGain(unsigned int, float, float);
    void SetTrackGains(unsigned int, unsigned int const*, float const*, float const*);
};
struct SoundCategory {
    bool CheckTriggerLimit(struct SoundInstanceBase*, unsigned int, void*, struct SoundInstanceBase**);
    bool RemoveInstance(struct SoundInstanceBase*);
};
struct SoundChain {
    int GetUserData(void**);
    int PostMixAll();
    int ProcessAll(unsigned int, struct ChainProcessOut*, unsigned int, unsigned int*);
    int StopAll(bool);
};
struct SoundOwner {
    bool CheckMemorySafe(unsigned __int64, unsigned __int64) const;
    int CommitAudioParams(unsigned int, struct RefCountedAsset**, struct SoundOwnerSub278**, unsigned int, bool, bool);
    int DispatchVfn11All(void*, unsigned int, unsigned int);
    int DispatchVfn11Node(class SoundNodeBase*, void*, unsigned int, unsigned int);
    int ReleaseAssets();
    int ReleaseUnusedBanks(struct AssetBankMap*, struct AssetFreeList*);
    int StopAll(void*, bool);
    int Update(unsigned int, struct ListenerData const*, struct EnvBudget*, void*, unsigned int, unsigned int, float, float, void*, struct AssetBankMap*);
    unsigned int GetAssetId() const;
};
struct SoundPlayerImpl {
    int SetStopFlag2E8(unsigned int);
};
struct StreamDecoderSlot {
    void RequestStop(struct StreamCmdPacket*);
};
struct ThreadWrapper {
    bool IsValid() const;
};
struct VoiceBudgetTracker {
    void Update(bool, unsigned int, unsigned int);
};
struct VoiceCmdState {
    void RequestStop(struct VoiceCmdPacket*);
};
struct VoiceLimitGroup {
    bool RemoveInstance(struct SoundInstanceBase*);
    void EnforceLimit(void*, void*, void*);
};
struct VoiceLimitNode {
    bool Remove(struct SoundPlayerImpl*);
    void EnforceLimit(void*, void*, struct CompressorBusInfo**);
};

extern bool EmitterPool_MoveToFreeByPtr18(unsigned char*, void*); // 0x140350230 (ktsl2_engine_core)
extern bool Engine_ApplyTreeVfn10(class SoundEngineBase*, struct ApplyVfn10Node*, unsigned int); // 0x14030f150 (ktsl2_engine_core)
extern bool Engine_ConsumeSfxReports(unsigned char*, unsigned int*); // 0x140343e50 (ktsl2_engine_core)
extern bool Engine_ConsumeStreamReports(unsigned char*, unsigned int*); // 0x140345610 (ktsl2_engine_core)
extern void Engine_DestroyChainGroup(unsigned char*, unsigned char*); // 0x140349c70 (ktsl2_engine_core)
extern void Engine_DestroyEmitter3D(unsigned char*, unsigned char*); // 0x1403496e0 (ktsl2_engine_core)
extern void Engine_DestroyMemPlayer(unsigned char*, unsigned char*, struct TempList7b*); // 0x14034ae00 (ktsl2_engine_core)
extern void Engine_DestroyMultiNode3(unsigned char*, unsigned char*); // 0x140349ae0 (ktsl2_engine_core)
extern void Engine_DestroySfxPlayer(unsigned char*, unsigned char*, struct TempList7b*); // 0x140349d30 (ktsl2_engine_core)
extern void Engine_DestroySoundChain(unsigned char*, unsigned char*); // 0x140349770 (ktsl2_engine_core)
extern void Engine_DestroyStreamPlayer(unsigned char*, unsigned char*, struct TempList7b*); // 0x14034b100 (ktsl2_engine_core)
extern void Engine_DetachGroupFromChain(class SoundEngineBase*, class TreeNode2*); // 0x140327480 (ktsl2_engine_core)
extern void* Engine_FindPlayerByHandle(class SoundEngineBase*, unsigned int); // 0x14032c7a0 (ktsl2_engine_core)
extern bool Engine_GroupHasActiveChains(unsigned char*, unsigned char*); // 0x14033ce30 (ktsl2_engine_core)
extern int Engine_Pool0_Free(unsigned char*, void*); // 0x140354970 (ktsl2_engine_core)
extern void* Engine_Pool1_Alloc(unsigned char*, unsigned int, unsigned int, bool, void*); // 0x14033d990 (ktsl2_engine_core)
extern int Engine_Pool1_Free(unsigned char*, void*); // 0x14033db50 (ktsl2_engine_core)
extern void Engine_ProcessMemoryVoices(class SoundEngineBase*, void*, void*, void*, unsigned int, unsigned int, unsigned int*); // 0x14032e650 (ktsl2_engine_core)
extern void Engine_ProcessStreamVoices(class SoundEngineBase*, void*, void*, unsigned int, unsigned int, unsigned int*); // 0x14032fe30 (ktsl2_engine_core)
extern void Engine_UnlinkVoiceLimit(class SoundEngineBase*, void*); // 0x140327690 (ktsl2_engine_core)
extern unsigned int GetKtsrEntryType(unsigned char const*); // 0x1404179c0 (ktsl2_platform_audio)
extern unsigned char* IntrusiveList_PopByPtr18_A(unsigned char*, void*); // 0x140350000 (ktsl2_engine_core)
extern unsigned char* IntrusiveList_PopByPtr18_B(unsigned char*, void*); // 0x1403500c0 (ktsl2_engine_core)
extern unsigned int Ktsr_ValidatePlatformId(unsigned char const*); // 0x140333ba0 (ktsl2_engine_core)
extern bool ListPushBack_03(class IntrusiveList<class CategoryChildNode>*, class CategoryChildNode*); // 0x14030e930 (ktsl2_engine_core)
extern bool ListPushBack_07(class IntrusiveList<class Listener3DBase>*, class Listener3DBase*); // 0x14030eab0 (ktsl2_engine_core)
extern bool ListPushBack_09(class IntrusiveList<class SfxSoundInstance>*, class SfxSoundInstance*); // 0x14030eb70 (ktsl2_engine_core)
extern bool ListPushBack_10(class IntrusiveList<class StreamSoundInstance>*, class StreamSoundInstance*); // 0x14030ebd0 (ktsl2_engine_core)
extern bool ListRemove_00(class IntrusiveList<class TreeNode2>*, class TreeNode2*); // 0x14034d8a0 (ktsl2_engine_core)
extern bool ListRemove_01(class IntrusiveList<class EngineSubNode1B0>*, class EngineSubNode1B0*); // 0x14034d940 (ktsl2_engine_core)
extern bool ListRemove_04(class IntrusiveList<class Emitter3DBase>*, class Emitter3DBase*); // 0x14034db20 (ktsl2_engine_core)
extern bool ListRemove_05(class IntrusiveList<class Listener3DBase>*, class Listener3DBase*); // 0x14034dbc0 (ktsl2_engine_core)
extern bool ListRemove_06(class IntrusiveList<class SfxSoundInstance>*, class SfxSoundInstance*); // 0x14034dc60 (ktsl2_engine_core)
extern bool ListRemove_07(class IntrusiveList<class StreamSoundInstance>*, class StreamSoundInstance*); // 0x14034dd00 (ktsl2_engine_core)
extern bool MatchEmitterTag(class Emitter3DBase const*, int, unsigned int); // 0x140313e90 (ktsl2_engine_core)
extern bool MatchListenerTag(class Listener3DBase const*, int, unsigned int); // 0x140313f30 (ktsl2_engine_core)
extern bool MatchPlayerTag(struct TagObj20 const*, int, unsigned int); // 0x140313fd0 (ktsl2_engine_core)
extern int Pool2_Free(class SoundEngineBase*, void*); // 0x140326640 (ktsl2_engine_core)
extern void ReportAllocStats_A(void*, struct IAlloc6b*); // 0x14033dcd0 (ktsl2_engine_core)
extern void ReportAllocStats_B(void*, struct IAlloc6b*); // 0x14033de30 (ktsl2_engine_core)
extern void ReportAllocStats_C(void*, struct IAlloc6b*); // 0x14033e150 (ktsl2_engine_core)
extern void VoiceLimitGroupTree_EnforceAll(unsigned char*, void*, void*, void*); // 0x1403459c0 (ktsl2_engine_core)
extern void VoiceLimitNodeTree_EnforceAll(unsigned char*, void*, void*, void*); // 0x140345a50 (ktsl2_engine_core)

static __forceinline GraphSoundObj* GraphExt_FindSound(void* engine, uint32_t handle) { return reinterpret_cast<GraphSoundObj*>(Engine_FindPlayerByHandle(reinterpret_cast<SoundEngineBase*>(engine), static_cast<unsigned int>(handle))); } // 0x14032c7a0 (ktsl2_engine_core)
static __forceinline GraphBankGroupEntry* GraphExt_FindGroupBank(void* tree558, uint32_t key, void* refList) { return reinterpret_cast<GraphBankGroupEntry*>((reinterpret_cast<AvlMultiTreeBase<MultiNode4>*>(tree558))->FindWithAlias(static_cast<unsigned int>(key), reinterpret_cast<IntrusiveList<AliasNode>*>(refList))); } // 0x14032c110 (ktsl2_engine_core)
static __forceinline GraphMultiNode* GraphExt_FindAssetBank(void* tree528, uint32_t key, void* refList) { return reinterpret_cast<GraphMultiNode*>((reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(tree528))->FindWithAlias(static_cast<unsigned int>(key), reinterpret_cast<IntrusiveList<AliasNode>*>(refList))); } // 0x14032c050 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveSub278FromTree(void* tree888, GraphSub278Node* node) { (reinterpret_cast<AvlTreeBase<TreeNode1>*>(tree888))->Remove(reinterpret_cast<TreeNode1*>(node)); } // 0x14034b6e0 (ktsl2_engine_core)
static __forceinline void GraphExt_FreeWithCb(void* engine, void* ptr) { (void)Engine_Pool1_Free(reinterpret_cast<unsigned char*>(engine), ptr); } // 0x14033db50 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveAssetFromTree(void* tree528, GraphMultiNode* node) { (void)(reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(tree528))->RemoveByPtr(reinterpret_cast<MultiNode3*>(node)); } // 0x14034d4c0 (ktsl2_engine_core)
static __forceinline void GraphExt_InsertTempAsset(GraphTempAssetTree* tree, GraphMultiNode* node, bool flag) { (reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(tree))->Insert(reinterpret_cast<MultiNode3*>(node), flag); } // 0x14033b8c0 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveTempAsset(GraphTempAssetTree* tree, GraphMultiNode* parent, GraphMultiNode* node, GraphMultiNode* dup) { (reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(tree))->RemoveNode(reinterpret_cast<MultiNode3*>(parent), reinterpret_cast<MultiNode3*>(node), reinterpret_cast<MultiNode3*>(dup)); } // 0x14034e7f0 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveAssetFromTreeInline(void* tree528, GraphMultiNode* node) {
    GraphTempAssetTree* t = (GraphTempAssetTree*)tree528;
    uint32_t key = node->m_key;
    GraphMultiNode* parent = NULL;
    GraphMultiNode* cur = t->m_root;
    while (cur != NULL) {
        if (cur->m_key == key) {
            GraphMultiNode* dup = cur;
            while (dup != NULL) {
                if (dup == node) {
                    GraphExt_RemoveTempAsset(t, parent, cur, dup);
                    return;
                }
                dup = dup->m_dupNext;
            }
            return;
        }
        parent = cur;
        if (key < cur->m_key) cur = cur->m_left;
        else cur = cur->m_right;
    }
}
struct GraphAliasTable {
    uint8_t pad_00[0x0c];
    uint32_t count;     // +0x0c
    uint32_t tableOff;  // +0x10
};
struct GraphAliasEntry {
    uint32_t srcId;
    uint32_t dstId;
};
struct GraphAliasLink {
    void* m_vtable;             // +0x00
    GraphAliasLink* m_prev;     // +0x08
    GraphAliasLink* m_next;     // +0x10
    GraphAliasTable* m_data;    // +0x18
};
// Inline expansion of AvlMultiTreeBase<MultiNode3>::FindWithAlias (0x14032c050) as the original inlines it at some sites.
static __forceinline GraphMultiNode* GraphExt_FindAssetBankInline(void* tree528, uint32_t key, void* refList) {
    GraphMultiNode* root = *reinterpret_cast<GraphMultiNode**>(reinterpret_cast<uint8_t*>(tree528) + 8);
    GraphMultiNode* cur = root;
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
    GraphAliasLink* an = *reinterpret_cast<GraphAliasLink**>(reinterpret_cast<uint8_t*>(refList) + 8);
    while (an != NULL) {
        GraphAliasTable* tbl = an->m_data;
        uint32_t i = 0;
        GraphAliasEntry* entries = (GraphAliasEntry*)((uint8_t*)tbl + tbl->tableOff);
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
static __forceinline void GraphExt_ReleaseAsset(void* engine, GraphMultiNode* node) { Engine_DestroyMultiNode3(reinterpret_cast<unsigned char*>(engine), reinterpret_cast<unsigned char*>(node)); } // 0x140349ae0 (ktsl2_engine_core)
static __forceinline bool GraphExt_CheckEmitterMatch(GraphEmitterNode* node, uint32_t a, uint32_t b) { return MatchEmitterTag(reinterpret_cast<Emitter3DBase const*>(node), static_cast<int>(a), static_cast<unsigned int>(b)); } // 0x140313e90 (ktsl2_engine_core)
static __forceinline bool GraphExt_CheckListenerMatch(GraphListenerNode* node, uint32_t a, uint32_t b) { return MatchListenerTag(reinterpret_cast<Listener3DBase const*>(node), static_cast<int>(a), static_cast<unsigned int>(b)); } // 0x140313f30 (ktsl2_engine_core)
static __forceinline bool GraphExt_CheckSoundTagMatch(void* player, uint32_t op, uint32_t mask) { return MatchPlayerTag(reinterpret_cast<TagObj20 const*>(player), static_cast<int>(op), static_cast<unsigned int>(mask)); } // 0x140313fd0 (ktsl2_engine_core)
static __forceinline void GraphExt_ReleaseSub278(void* engine, GraphSub278Node* node) { Engine_DestroyEmitter3D(reinterpret_cast<unsigned char*>(engine), reinterpret_cast<unsigned char*>(node)); } // 0x1403496e0 (ktsl2_engine_core)
static __forceinline void* GraphExt_AllocWithCb1(void* engine, uint32_t size, uint32_t align, bool flag, int32_t* err) { return Engine_Pool1_Alloc(reinterpret_cast<unsigned char*>(engine), static_cast<unsigned int>(size), static_cast<unsigned int>(align), flag, reinterpret_cast<void*>(err)); } // 0x14033d990 (ktsl2_engine_core)
static __forceinline void GraphExt_InsertTreeNode6(void* tree, GraphTreeNode6* node) { (reinterpret_cast<AvlTreeBase<TreeNode6>*>(tree))->Insert(reinterpret_cast<TreeNode6*>(node)); } // 0x14033ab70 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveTreeNode6(void* tree, GraphTreeNode6* node) { (reinterpret_cast<AvlTreeBase<TreeNode6>*>(tree))->Remove(reinterpret_cast<TreeNode6*>(node)); } // 0x14034c540 (ktsl2_engine_core)
static __forceinline void GraphExt_FreeWithCb3(void* engine, void* ptr) { (void)Pool2_Free(reinterpret_cast<SoundEngineBase*>(engine), ptr); } // 0x140326640 (ktsl2_engine_core)
static __forceinline void GraphExt_FreeWithCb2(void* engine, void* ptr) { (void)Engine_Pool0_Free(reinterpret_cast<unsigned char*>(engine), ptr); } // 0x140354970 (ktsl2_engine_core)
static __forceinline void GraphExt_AssetHolder_Set800(void* holder, float val) { (reinterpret_cast<AssetHolder58*>(holder))->Set800(val); } // 0x140393d30 (ktsl2_bank_playback)
static __forceinline GraphSub278Node* GraphExt_AssetHolder_SetSub278(void* holder, GraphSub278Node* s) { return reinterpret_cast<GraphSub278Node*>((reinterpret_cast<AssetHolder58*>(holder))->SetSub278(reinterpret_cast<SoundOwnerSub278*>(s))); } // 0x140393d80 (ktsl2_bank_playback)
static __forceinline void GraphExt_AssetHolder_Set02(void* holder, float a, float b) { (reinterpret_cast<AssetHolder58*>(holder))->Set02(a, b); } // 0x140393e40 (ktsl2_bank_playback)
static __forceinline void GraphExt_AssetHolder_Set10(void* holder, float a, float b) { (reinterpret_cast<AssetHolder58*>(holder))->Set10(a, b); } // 0x140393f60 (ktsl2_bank_playback)
static __forceinline void GraphExt_AssetHolder_Set08(void* holder, float a, float b) { (reinterpret_cast<AssetHolder58*>(holder))->Set08(a, b); } // 0x140393ff0 (ktsl2_bank_playback)
static __forceinline GraphMultiNode* GraphExt_AssetHolder_SetAsset(void* holder, GraphMultiNode* a) { return reinterpret_cast<GraphMultiNode*>((reinterpret_cast<AssetHolder58*>(holder))->SetAsset(reinterpret_cast<RefCountedAsset*>(a))); } // 0x140394060 (ktsl2_bank_playback)
static __forceinline void GraphExt_AssetHolder_Set04(void* holder, float a, float b) { (reinterpret_cast<AssetHolder58*>(holder))->Set04(a, b); } // 0x140394120 (ktsl2_bank_playback)
static __forceinline bool GraphExt_AssetHolder_Set400(void* holder, float a, bool b) { return (reinterpret_cast<AssetHolder58*>(holder))->Set400(a, b); } // 0x140394190 (ktsl2_bank_playback)
static __forceinline void GraphExt_AssetHolder_Set80(void* holder, void* p) { (reinterpret_cast<AssetHolder58*>(holder))->Set80(p); } // 0x1403941e0 (ktsl2_bank_playback)
static __forceinline int32_t GraphExt_Fade_StartTime(void* node, float target, float time, uint32_t zero) { return static_cast<int32_t>((reinterpret_cast<FadeController*>(node))->StartFadeTime(target, time, static_cast<unsigned int>(zero))); } // 0x140411e10 (ktsl2_platform_audio)
static __forceinline int32_t GraphExt_Fade_StartRate(void* node, float target, float rate, uint32_t zero) { return static_cast<int32_t>((reinterpret_cast<FadeController*>(node))->StartFadeRate(target, rate, static_cast<unsigned int>(zero))); } // 0x140411e80 (ktsl2_platform_audio)
static __forceinline void GraphExt_Stream_SetParam4(void* obj, uint32_t a, uint32_t b) { (reinterpret_cast<SeqOwner*>(obj))->SetSeqPair(static_cast<unsigned int>(a), static_cast<unsigned int>(b)); } // 0x1403d6f40 (ktsl2_dsp_effects)
static __forceinline void GraphExt_Stream_SetTrackGain(void* obj, uint32_t idx, float v, float t) { (reinterpret_cast<SeqOwner*>(obj))->SetTrackGain(static_cast<unsigned int>(idx), v, t); } // 0x1403d6f60 (ktsl2_dsp_effects)
static __forceinline void GraphExt_Mem_SetTrackGain(void* obj, uint32_t idx, float v, float t) { (reinterpret_cast<EffectOwner*>(obj))->SetTrackGain(static_cast<unsigned int>(idx), v, t); } // 0x1403cda20 (ktsl2_dsp_effects)
static __forceinline void GraphExt_Stream_SetTrackGains(void* obj, uint32_t cnt, const uint32_t* idxs, const float* vals, const float* times) { (reinterpret_cast<SeqOwner*>(obj))->SetTrackGains(static_cast<unsigned int>(cnt), reinterpret_cast<unsigned int const*>(idxs), reinterpret_cast<float const*>(vals), reinterpret_cast<float const*>(times)); } // 0x1403d6f70 (ktsl2_dsp_effects)
static __forceinline void GraphExt_Mem_SetTrackGains(void* obj, uint32_t cnt, const uint32_t* idxs, const float* vals, const float* times) { (reinterpret_cast<EffectOwner*>(obj))->SetTrackGains(static_cast<unsigned int>(cnt), reinterpret_cast<unsigned int const*>(idxs), reinterpret_cast<float const*>(vals), reinterpret_cast<float const*>(times)); } // 0x1403cda30 (ktsl2_dsp_effects)
static __forceinline bool GraphExt_ThreadIsValid(const void* thread) { return (reinterpret_cast<const ThreadWrapper*>(thread))->IsValid(); } // 0x1403825a0 (ktsl2_bank_playback)
static __forceinline void GraphExt_AssetHolder_Set01(void* holder, uint32_t mode, float fade) { (reinterpret_cast<AssetHolder58*>(holder))->Set01(static_cast<unsigned int>(mode), fade); } // 0x140394210 (ktsl2_bank_playback)
static __forceinline bool GraphExt_VoiceLimitNode_Remove(void* limitNode, GraphSoundObj* player) { return (reinterpret_cast<VoiceLimitNode*>(limitNode))->Remove(reinterpret_cast<SoundPlayerImpl*>(player)); } // 0x1403927b0 (ktsl2_bank_playback)
static __forceinline bool GraphExt_VoiceLimitGroup_Remove(void* limitGroup, GraphSoundObj* player) { return (reinterpret_cast<VoiceLimitGroup*>(limitGroup))->RemoveInstance(reinterpret_cast<SoundInstanceBase*>(player)); } // 0x140411610 (ktsl2_platform_audio)
static __forceinline bool GraphExt_SoundCategory_Remove(void* catNode, GraphSoundObj* player) { return (reinterpret_cast<SoundCategory*>(catNode))->RemoveInstance(reinterpret_cast<SoundInstanceBase*>(player)); } // 0x140411990 (ktsl2_platform_audio)
static __forceinline void GraphExt_RemoveSoundLimits(void* engine, GraphSoundObj* player) { Engine_UnlinkVoiceLimit(reinterpret_cast<SoundEngineBase*>(engine), reinterpret_cast<void*>(player)); } // 0x140327690 (ktsl2_engine_core)
static __forceinline uint32_t GraphExt_SoundOwner_GetAssetId(const void* inst) { return static_cast<uint32_t>((reinterpret_cast<const SoundOwner*>(inst))->GetAssetId()); } // 0x1403a6810 (ktsl2_dsp_filters)
static __forceinline uint32_t GraphExt_EffectOwner_GetAssetId(const void* inst) { return static_cast<uint32_t>((reinterpret_cast<EffectOwner*>(const_cast<void*>(reinterpret_cast<const void*>(inst))))->GetAssetId()); } // 0x1403c5af0 (ktsl2_dsp_effects)
static __forceinline uint32_t GraphExt_MemOwner_GetAssetId(const void* inst) { return static_cast<uint32_t>((reinterpret_cast<const SeqOwner*>(inst))->GetAssetId()); } // 0x1403d5830 (ktsl2_dsp_effects)
static __forceinline void GraphExt_RemoveStrList0(void* listVtbl, GraphSoundInstance* inst) { (void)ListRemove_07(reinterpret_cast<IntrusiveList<StreamSoundInstance>*>(listVtbl), reinterpret_cast<StreamSoundInstance*>(inst)); } // 0x14034dd00 (ktsl2_engine_core)
static __forceinline int32_t GraphExt_EffectOwner_StopAll(void* inst, GraphSlotList* slots, bool imm) { return static_cast<int32_t>((reinterpret_cast<EffectOwner*>(inst))->StopAll(reinterpret_cast<void*>(slots), imm)); } // 0x1403c6150 (ktsl2_dsp_effects)
static __forceinline void GraphExt_EffectOwner_ReleaseUnusedBanks(void* inst, void* tree528, GraphTempAssetTree* out) { (void)(reinterpret_cast<EffectOwner*>(inst))->ReleaseUnusedBanks(reinterpret_cast<EffAssetBankMap*>(tree528), reinterpret_cast<EffAssetFreeList*>(out)); } // 0x1403c68d0 (ktsl2_dsp_effects)
static __forceinline void GraphExt_EffectOwner_ReleaseAssets(void* inst) { (void)(reinterpret_cast<EffectOwner*>(inst))->ReleaseAssets(); } // 0x1403c6630 (ktsl2_dsp_effects)
static __forceinline void GraphExt_StreamSlot_RequestStop(GraphSlotNode* slot, void* pkt) { (reinterpret_cast<StreamDecoderSlot*>(slot))->RequestStop(reinterpret_cast<StreamCmdPacket*>(pkt)); } // 0x140391530 (ktsl2_bank_playback)
static __forceinline void GraphExt_RemoveStrTree(void* treeVtbl, GraphSoundInstance* inst) { (reinterpret_cast<AvlTreeBase<StreamSoundInstance>*>(treeVtbl))->Remove(reinterpret_cast<StreamSoundInstance*>(inst)); } // 0x14034d0c0 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyStreamInst(void* engine, GraphSoundInstance* inst, GraphSub278List* outSub) { Engine_DestroyStreamPlayer(reinterpret_cast<unsigned char*>(engine), reinterpret_cast<unsigned char*>(inst), reinterpret_cast<TempList7b*>(outSub)); } // 0x14034b100 (ktsl2_engine_core)
static __forceinline bool GraphExt_EffectOwner_CheckMemRange(void* inst, uintptr_t start, uintptr_t end) { return (reinterpret_cast<const EffectOwner*>(inst))->CheckMemorySafe(static_cast<unsigned __int64>(start), static_cast<unsigned __int64>(end)); } // 0x1403c6b60 (ktsl2_dsp_effects)
static __forceinline bool GraphExt_StepWorkersStream(void* engine, uint32_t* outCount) { return Engine_ConsumeStreamReports(reinterpret_cast<unsigned char*>(engine), reinterpret_cast<unsigned int*>(outCount)); } // 0x140345610 (ktsl2_engine_core)
static __forceinline uint32_t GraphExt_GetKtsrHeaderVersion(const void* data) { return static_cast<uint32_t>(Ktsr_ValidatePlatformId(reinterpret_cast<unsigned char const*>(data))); } // 0x140333ba0 (ktsl2_engine_core)
static __forceinline uint32_t GraphExt_GetKtsrEntryType(const uint8_t* entry) { return static_cast<uint32_t>(GetKtsrEntryType(reinterpret_cast<unsigned char const*>(entry))); } // 0x1404179c0 (ktsl2_platform_audio)
static __forceinline GraphMultiNode* GraphExt_RemoveTree548(void* tree, uint32_t key, const void* ptr) { return reinterpret_cast<GraphMultiNode*>((reinterpret_cast<AvlMultiTreeBase<MultiNode5>*>(tree))->RemoveByKeyAndVal(static_cast<unsigned int>(key), reinterpret_cast<void*>(const_cast<void*>(reinterpret_cast<const void*>(ptr))))); } // 0x14034d660 (ktsl2_engine_core)
static __forceinline void GraphExt_InsertTempTree548(GraphTempAssetTree* tree, GraphMultiNode* n, bool f) { (reinterpret_cast<AvlMultiTreeBase<MultiNode5>*>(tree))->Insert(reinterpret_cast<MultiNode5*>(n), f); } // 0x14033bd40 (ktsl2_engine_core)
static __forceinline GraphRawListNode* GraphExt_RemoveBankRefList(void* list, const void* ptr) { return reinterpret_cast<GraphRawListNode*>(IntrusiveList_PopByPtr18_A(reinterpret_cast<unsigned char*>(list), reinterpret_cast<void*>(const_cast<void*>(reinterpret_cast<const void*>(ptr))))); } // 0x140350000 (ktsl2_engine_core)
static __forceinline GraphMultiNode* GraphExt_RemoveTree568(void* tree, uint32_t key, const void* ptr) { return reinterpret_cast<GraphMultiNode*>((reinterpret_cast<AvlMultiTreeBase<MultiNode0>*>(tree))->RemoveByKeyAndVal(static_cast<unsigned int>(key), reinterpret_cast<void*>(const_cast<void*>(reinterpret_cast<const void*>(ptr))))); } // 0x14034d3a0 (ktsl2_engine_core)
static __forceinline void GraphExt_InsertTempTree568(GraphTempAssetTree* tree, GraphMultiNode* n, bool f) { (reinterpret_cast<AvlMultiTreeBase<MultiNode0>*>(tree))->Insert(reinterpret_cast<MultiNode0*>(n), f); } // 0x14033b200 (ktsl2_engine_core)
static __forceinline GraphMultiNode* GraphExt_RemoveTree558(void* tree, uint32_t key, const void* ptr) { return reinterpret_cast<GraphMultiNode*>((reinterpret_cast<AvlMultiTreeBase<MultiNode4>*>(tree))->RemoveByKeyAndVal(static_cast<unsigned int>(key), reinterpret_cast<void*>(const_cast<void*>(reinterpret_cast<const void*>(ptr))))); } // 0x14034d5d0 (ktsl2_engine_core)
static __forceinline void GraphExt_InsertTempTree558(GraphTempAssetTree* tree, GraphMultiNode* n, bool f) { (reinterpret_cast<AvlMultiTreeBase<MultiNode4>*>(tree))->Insert(reinterpret_cast<MultiNode4*>(n), f); } // 0x14033bb00 (ktsl2_engine_core)
static __forceinline GraphMultiNode* GraphExt_RemoveTree528(void* tree, uint32_t key, const void* ptr) { return reinterpret_cast<GraphMultiNode*>((reinterpret_cast<AvlMultiTreeBase<MultiNode3>*>(tree))->RemoveByKeyAndVal(static_cast<unsigned int>(key), reinterpret_cast<void*>(const_cast<void*>(reinterpret_cast<const void*>(ptr))))); } // 0x14034d540 (ktsl2_engine_core)
static __forceinline GraphRawListNode* GraphExt_RemoveList578(void* list, const void* ptr) { return reinterpret_cast<GraphRawListNode*>(IntrusiveList_PopByPtr18_B(reinterpret_cast<unsigned char*>(list), reinterpret_cast<void*>(const_cast<void*>(reinterpret_cast<const void*>(ptr))))); } // 0x1403500c0 (ktsl2_engine_core)
static __forceinline GraphMultiNode* GraphExt_RemoveTree538(void* tree, uint32_t key, const void* ptr) { return reinterpret_cast<GraphMultiNode*>((reinterpret_cast<AvlMultiTreeBase<MultiNode2>*>(tree))->RemoveByKeyAndVal(static_cast<unsigned int>(key), reinterpret_cast<void*>(const_cast<void*>(reinterpret_cast<const void*>(ptr))))); } // 0x14034d430 (ktsl2_engine_core)
static __forceinline void GraphExt_InsertTempTree538(GraphTempAssetTree* tree, GraphMultiNode* n, bool f) { (reinterpret_cast<AvlMultiTreeBase<MultiNode2>*>(tree))->Insert(reinterpret_cast<MultiNode2*>(n), f); } // 0x14033b680 (ktsl2_engine_core)
static __forceinline GraphMultiNode* GraphExt_RemoveTree598(void* tree, uint32_t key, const void* ptr) { return reinterpret_cast<GraphMultiNode*>((reinterpret_cast<AvlMultiTreeBase<MultiNode6>*>(tree))->RemoveByKeyAndVal(static_cast<unsigned int>(key), reinterpret_cast<void*>(const_cast<void*>(reinterpret_cast<const void*>(ptr))))); } // 0x14034d6f0 (ktsl2_engine_core)
static __forceinline void GraphExt_InsertTempTree598(GraphTempAssetTree* tree, GraphMultiNode* n, bool f) { (reinterpret_cast<AvlMultiTreeBase<MultiNode6>*>(tree))->Insert(reinterpret_cast<MultiNode6*>(n), f); } // 0x14033bf80 (ktsl2_engine_core)
static __forceinline GraphMultiNode* GraphExt_RemoveTree5b8(void* tree, uint32_t key, const void* ptr) { return reinterpret_cast<GraphMultiNode*>((reinterpret_cast<AvlMultiTreeBase<MultiNode7>*>(tree))->RemoveByKeyAndVal(static_cast<unsigned int>(key), reinterpret_cast<void*>(const_cast<void*>(reinterpret_cast<const void*>(ptr))))); } // 0x14034d780 (ktsl2_engine_core)
static __forceinline void GraphExt_InsertTempTree5b8(GraphTempAssetTree* tree, GraphMultiNode* n, bool f) { (reinterpret_cast<AvlMultiTreeBase<MultiNode7>*>(tree))->Insert(reinterpret_cast<MultiNode7*>(n), f); } // 0x14033c1c0 (ktsl2_engine_core)
static __forceinline GraphMultiNode* GraphExt_RemoveTree5a8(void* tree, uint32_t key, const void* ptr) { return reinterpret_cast<GraphMultiNode*>((reinterpret_cast<AvlMultiTreeBase<MultiNode9>*>(tree))->RemoveByKeyAndVal(static_cast<unsigned int>(key), reinterpret_cast<void*>(const_cast<void*>(reinterpret_cast<const void*>(ptr))))); } // 0x14034d810 (ktsl2_engine_core)
static __forceinline void GraphExt_InsertTempTree5a8(GraphTempAssetTree* tree, GraphMultiNode* n, bool f) { (reinterpret_cast<AvlMultiTreeBase<MultiNode9>*>(tree))->Insert(reinterpret_cast<MultiNode9*>(n), f); } // 0x14033c640 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveChainGroupList(void* list, GraphChainGroup* grp) { (void)ListRemove_04(reinterpret_cast<IntrusiveList<Emitter3DBase>*>(list), reinterpret_cast<Emitter3DBase*>(grp)); } // 0x14034db20 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveChainList0(void* list, GraphChainNode* ch) { (void)ListRemove_00(reinterpret_cast<IntrusiveList<TreeNode2>*>(list), reinterpret_cast<TreeNode2*>(ch)); } // 0x14034d8a0 (ktsl2_engine_core)
static __forceinline int32_t GraphExt_SoundChain_StopAll(GraphChainNode* ch, bool imm) { return static_cast<int32_t>((reinterpret_cast<SoundChain*>(ch))->StopAll(imm)); } // 0x140410b90 (ktsl2_platform_audio)
static __forceinline void GraphExt_ChainGroup_UnlinkChain(GraphChainGroup* grp, GraphChainNode* ch) { (void)EmitterPool_MoveToFreeByPtr18(reinterpret_cast<unsigned char*>(grp), reinterpret_cast<void*>(ch)); } // 0x140350230 (ktsl2_engine_core)
static __forceinline void GraphExt_ChainGroup_RemoveRef(void* refList, GraphChainRefItem* ref) { (void)ListRemove_01(reinterpret_cast<IntrusiveList<EngineSubNode1B0>*>(refList), reinterpret_cast<EngineSubNode1B0*>(ref)); } // 0x14034d940 (ktsl2_engine_core)
static __forceinline bool GraphExt_CheckChainGroupActive(void* engine, GraphChainGroup* grp) { return Engine_GroupHasActiveChains(reinterpret_cast<unsigned char*>(engine), reinterpret_cast<unsigned char*>(grp)); } // 0x14033ce30 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyChainNode(void* engine, GraphChainNode* ch) { Engine_DestroySoundChain(reinterpret_cast<unsigned char*>(engine), reinterpret_cast<unsigned char*>(ch)); } // 0x140349770 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveChainGroupTree(void* tree, GraphChainGroup* grp) { (reinterpret_cast<AvlTreeBase<TreeNode7>*>(tree))->Remove(reinterpret_cast<TreeNode7*>(grp)); } // 0x14034c820 (ktsl2_engine_core)
static __forceinline int32_t GraphExt_SoundChain_GetUserData(GraphChainGroup* grp, void** outUser) { return static_cast<int32_t>((reinterpret_cast<SoundChain*>(grp))->GetUserData(outUser)); } // 0x140411130 (ktsl2_platform_audio)
static __forceinline void GraphExt_DestroyChainGroup(void* engine, GraphChainGroup* grp) { Engine_DestroyChainGroup(reinterpret_cast<unsigned char*>(engine), reinterpret_cast<unsigned char*>(grp)); } // 0x140349c70 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveChainHelper1(void* engine, GraphChainNode* ch) { Engine_DetachGroupFromChain(reinterpret_cast<SoundEngineBase*>(engine), reinterpret_cast<TreeNode2*>(ch)); } // 0x140327480 (ktsl2_engine_core)
static __forceinline void GraphExt_PushDoneRef(void* list, GraphChainRefItem* ref) { (void)ListPushBack_03(reinterpret_cast<IntrusiveList<CategoryChildNode>*>(list), reinterpret_cast<CategoryChildNode*>(ref)); } // 0x14030e930 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyTree528(GraphMultiNode* root) { AvlMultiTreeBase<MultiNode3>::ClearSubtree(reinterpret_cast<MultiNode3*>(root)); } // 0x140349160 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyTree538(GraphMultiNode* root) { AvlMultiTreeBase<MultiNode2>::ClearSubtree(reinterpret_cast<MultiNode2*>(root)); } // 0x1403490a0 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyTree558(GraphMultiNode* root) { AvlMultiTreeBase<MultiNode4>::ClearSubtree(reinterpret_cast<MultiNode4*>(root)); } // 0x140349220 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyTree548(GraphMultiNode* root) { AvlMultiTreeBase<MultiNode5>::ClearSubtree(reinterpret_cast<MultiNode5*>(root)); } // 0x1403492e0 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyTree568(GraphMultiNode* root) { AvlMultiTreeBase<MultiNode0>::ClearSubtree(reinterpret_cast<MultiNode0*>(root)); } // 0x140348fe0 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyTree598(GraphMultiNode* root) { AvlMultiTreeBase<MultiNode6>::ClearSubtree(reinterpret_cast<MultiNode6*>(root)); } // 0x1403493a0 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyTree5a8(GraphMultiNode* root) { AvlMultiTreeBase<MultiNode9>::ClearSubtree(reinterpret_cast<MultiNode9*>(root)); } // 0x140349620 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyTree5b8(GraphMultiNode* root) { AvlMultiTreeBase<MultiNode7>::ClearSubtree(reinterpret_cast<MultiNode7*>(root)); } // 0x140349460 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveSfxList0(void* list, GraphSoundInstance* inst) { (void)ListRemove_05(reinterpret_cast<IntrusiveList<Listener3DBase>*>(list), reinterpret_cast<Listener3DBase*>(inst)); } // 0x14034dbc0 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveMemList0(void* list, GraphSoundInstance* inst) { (void)ListRemove_06(reinterpret_cast<IntrusiveList<SfxSoundInstance>*>(list), reinterpret_cast<SfxSoundInstance*>(inst)); } // 0x14034dc60 (ktsl2_engine_core)
static __forceinline void GraphExt_PushSfxDone(void* list, GraphSoundInstance* inst) { (void)ListPushBack_07(reinterpret_cast<IntrusiveList<Listener3DBase>*>(list), reinterpret_cast<Listener3DBase*>(inst)); } // 0x14030eab0 (ktsl2_engine_core)
static __forceinline void GraphExt_PushStrDone(void* list, GraphSoundInstance* inst) { (void)ListPushBack_10(reinterpret_cast<IntrusiveList<StreamSoundInstance>*>(list), reinterpret_cast<StreamSoundInstance*>(inst)); } // 0x14030ebd0 (ktsl2_engine_core)
static __forceinline void GraphExt_PushMemDone(void* list, GraphSoundInstance* inst) { (void)ListPushBack_09(reinterpret_cast<IntrusiveList<SfxSoundInstance>*>(list), reinterpret_cast<SfxSoundInstance*>(inst)); } // 0x14030eb70 (ktsl2_engine_core)
static __forceinline int32_t GraphExt_SoundOwner_StopAll(void* inst, GraphSfxSlotList* slots, bool imm) { return static_cast<int32_t>((reinterpret_cast<SoundOwner*>(inst))->StopAll(reinterpret_cast<void*>(slots), imm)); } // 0x1403a7140 (ktsl2_dsp_filters)
static __forceinline void GraphExt_SoundOwner_ReleaseUnusedBanks(void* inst, void* tree528, GraphTempAssetTree* out) { (void)(reinterpret_cast<SoundOwner*>(inst))->ReleaseUnusedBanks(reinterpret_cast<AssetBankMap*>(tree528), reinterpret_cast<AssetFreeList*>(out)); } // 0x1403a77c0 (ktsl2_dsp_filters)
static __forceinline void GraphExt_SoundOwner_ReleaseAssets(void* inst) { (void)(reinterpret_cast<SoundOwner*>(inst))->ReleaseAssets(); } // 0x1403a7590 (ktsl2_dsp_filters)
static __forceinline bool GraphExt_SoundOwner_CheckMemorySafe(void* inst, uintptr_t start, uintptr_t end) { return (reinterpret_cast<const SoundOwner*>(inst))->CheckMemorySafe(static_cast<unsigned __int64>(start), static_cast<unsigned __int64>(end)); } // 0x1403a79f0 (ktsl2_dsp_filters)
static __forceinline void GraphExt_MemOwner_StopAll(void* inst) { (void)(reinterpret_cast<SeqOwner*>(inst))->CheckFadeOutDone(); } // 0x1403d5e50 (ktsl2_dsp_effects)
static __forceinline void GraphExt_MemOwner_ReleaseUnusedBanks(void* inst, void* tree528, GraphTempAssetTree* out) { (void)(reinterpret_cast<SeqOwner*>(inst))->ReleaseUnusedBanks(reinterpret_cast<EffAssetBankMap*>(tree528), reinterpret_cast<EffAssetFreeList*>(out)); } // 0x1403d6170 (ktsl2_dsp_effects)
static __forceinline void GraphExt_MemOwner_ReleaseAssets(void* inst) { (void)(reinterpret_cast<SeqOwner*>(inst))->ReleaseAssets(); } // 0x1403d6080 (ktsl2_dsp_effects)
static __forceinline void GraphExt_SfxSlot_RequestStop(GraphSfxSlotNode* slot, void* pkt) { (reinterpret_cast<VoiceCmdState*>(slot))->RequestStop(reinterpret_cast<VoiceCmdPacket*>(pkt)); } // 0x140388440 (ktsl2_bank_playback)
static __forceinline void GraphExt_RemoveSfxTree(void* tree, GraphSoundInstance* inst) { (reinterpret_cast<AvlTreeBase<SfxSoundInstance>*>(tree))->Remove(reinterpret_cast<SfxSoundInstance*>(inst)); } // 0x14034cb00 (ktsl2_engine_core)
static __forceinline void GraphExt_RemoveMemTree(void* tree, GraphSoundInstance* inst) { (reinterpret_cast<AvlTreeBase<MemorySoundInstance>*>(tree))->Remove(reinterpret_cast<MemorySoundInstance*>(inst)); } // 0x14034cde0 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroySfxInst(void* engine, GraphSoundInstance* inst, GraphSub278List* outSub) { Engine_DestroySfxPlayer(reinterpret_cast<unsigned char*>(engine), reinterpret_cast<unsigned char*>(inst), reinterpret_cast<TempList7b*>(outSub)); } // 0x140349d30 (ktsl2_engine_core)
static __forceinline void GraphExt_DestroyMemInst(void* engine, GraphSoundInstance* inst, GraphSub278List* outSub) { Engine_DestroyMemPlayer(reinterpret_cast<unsigned char*>(engine), reinterpret_cast<unsigned char*>(inst), reinterpret_cast<TempList7b*>(outSub)); } // 0x14034ae00 (ktsl2_engine_core)
static __forceinline bool GraphExt_StepWorkersSfx(void* engine, uint32_t* outCount) { return Engine_ConsumeSfxReports(reinterpret_cast<unsigned char*>(engine), reinterpret_cast<unsigned int*>(outCount)); } // 0x140343e50 (ktsl2_engine_core)
static __forceinline int32_t GraphExt_MixerExt_PostMix(void* ext, IMeterCb* cb) { return static_cast<int32_t>((reinterpret_cast<MixerExtension*>(ext))->PostMix(reinterpret_cast<MeterCallback*>(cb))); } // 0x140415a50 (ktsl2_platform_audio)
static __forceinline void GraphExt_Emitter_Unlink190(void* p190, GraphEmitterNode* em) { (void)(reinterpret_cast<Emitter3DAmbient*>(p190))->RemoveChild(reinterpret_cast<Emitter3DBase*>(em)); } // 0x140404650 (ktsl2_dsp_mixer)
static __forceinline void GraphExt_Emitter_Link190(void* p190, GraphEmitterNode* em) { (void)(reinterpret_cast<Emitter3DAmbient*>(p190))->MoveNodeToListB(reinterpret_cast<Emitter3DBase*>(em)); } // 0x14040e950 (ktsl2_dsp_mixer)
static __forceinline bool GraphExt_ListenerData_UpdateState(GraphSubObj390* obj) { return (reinterpret_cast<AudioListenerData*>(obj))->UpdateState(); } // 0x1403da8a0 (ktsl2_dsp_effects)
static __forceinline bool GraphExt_Tree888_UpdateSubtree(void* tree888, GraphSub278Node* n, uint32_t mask) { return Engine_ApplyTreeVfn10(reinterpret_cast<SoundEngineBase*>(tree888), reinterpret_cast<ApplyVfn10Node*>(n), static_cast<unsigned int>(mask)); } // 0x14030f150 (ktsl2_engine_core)
static __forceinline void GraphExt_FadeCtrl_ApplyCommand(GraphFadeCtrl* fc, uint32_t sampleRate) { (reinterpret_cast<FadeController*>(fc))->ApplyCommand(static_cast<unsigned int>(sampleRate)); } // 0x140411a00 (ktsl2_platform_audio)
static __forceinline void GraphExt_MemOwner_CommitParams(void* inst, uint32_t sr, GraphMultiNode** outAsset, GraphSub278Node** outSub) { (void)(reinterpret_cast<SeqOwner*>(inst))->CommitAudioParams(static_cast<unsigned int>(sr), reinterpret_cast<RefCountedAsset**>(outAsset), reinterpret_cast<SoundOwnerSub278**>(outSub)); } // 0x1403d4a00 (ktsl2_dsp_effects)
static __forceinline void GraphExt_SoundOwner_CommitParams(void* inst, uint32_t sr, GraphMultiNode** outAsset, GraphSub278Node** outSub, uint32_t mask, bool b1, bool b2) { (void)(reinterpret_cast<SoundOwner*>(inst))->CommitAudioParams(static_cast<unsigned int>(sr), reinterpret_cast<RefCountedAsset**>(outAsset), reinterpret_cast<SoundOwnerSub278**>(outSub), static_cast<unsigned int>(mask), b1, b2); } // 0x140399e00 (ktsl2_dsp_filters)
static __forceinline void GraphExt_EffectOwner_CommitParams(void* inst, uint32_t sr, GraphMultiNode** outAsset, GraphSub278Node** outSub, uint32_t mask, bool b1, bool b2) { (void)(reinterpret_cast<EffectOwner*>(inst))->CommitAudioParams(static_cast<unsigned int>(sr), reinterpret_cast<RefCountedAsset**>(outAsset), reinterpret_cast<SoundOwnerSub278**>(outSub), static_cast<unsigned int>(mask), b1, b2); } // 0x1403b8230 (ktsl2_dsp_effects)
static __forceinline int32_t GraphExt_SoundChain_PostMixAll(GraphChainNode* ch) { return static_cast<int32_t>((reinterpret_cast<SoundChain*>(ch))->PostMixAll()); } // 0x140410df0 (ktsl2_platform_audio)
static __forceinline int32_t GraphExt_MemOwner_CheckDone(void* inst) { return static_cast<int32_t>((reinterpret_cast<SeqOwner*>(inst))->CheckDone()); } // 0x1403d4ff0 (ktsl2_dsp_effects)
static __forceinline bool GraphExt_FadeCtrl_Step(GraphFadeCtrl* fc, void* outEntry, uint32_t samples) { return (reinterpret_cast<FadeController*>(fc))->Step(reinterpret_cast<FadeOutput*>(outEntry), static_cast<unsigned int>(samples)); } // 0x140411ef0 (ktsl2_platform_audio)
static __forceinline bool GraphExt_Ducker_Update(GraphDuckerEnv* d, uint32_t mask, uint32_t samples) { return (reinterpret_cast<DuckerEnvelope*>(d))->Update(static_cast<unsigned int>(mask), static_cast<unsigned int>(samples)); } // 0x140411fb0 (ktsl2_platform_audio)
static __forceinline void GraphExt_CatTree_UpdateVolumes(GraphMultiNode* root, uint32_t fadeMask, GraphFadeCtrl* fades, uint32_t fadeCnt, GraphDuckerEnv* duckers, uint32_t duckerCnt) { (reinterpret_cast<CategoryTreeNode*>(root))->UpdateVolumes(static_cast<unsigned int>(fadeMask), reinterpret_cast<CategoryStateEntry const*>(fades), static_cast<unsigned int>(fadeCnt), reinterpret_cast<DuckingStateEntry const*>(duckers), static_cast<unsigned int>(duckerCnt)); } // 0x140391b30 (ktsl2_bank_playback)
static __forceinline void GraphExt_LoadMon_Update(void* mon, bool overloaded, uint32_t p1, uint32_t p2) { (reinterpret_cast<VoiceBudgetTracker*>(mon))->Update(overloaded, static_cast<unsigned int>(p1), static_cast<unsigned int>(p2)); } // 0x14040eac0 (ktsl2_dsp_mixer)
static __forceinline int32_t GraphExt_SoundOwner_Update(void* inst, uint32_t sr, GraphSubObj390* subObjs, void* mon, void* emitList, uint32_t totalSamples, uint32_t deltaSamples, float f3ac, float f3b0Sq, GraphSfxSlotList* slots, void* p5c8) { return static_cast<int32_t>((reinterpret_cast<SoundOwner*>(inst))->Update(static_cast<unsigned int>(sr), reinterpret_cast<ListenerData const*>(subObjs), reinterpret_cast<EnvBudget*>(mon), emitList, static_cast<unsigned int>(totalSamples), static_cast<unsigned int>(deltaSamples), f3ac, f3b0Sq, reinterpret_cast<void*>(slots), reinterpret_cast<AssetBankMap*>(p5c8))); } // 0x1403a8500 (ktsl2_dsp_filters)
static __forceinline int32_t GraphExt_EffectOwner_Update(void* inst, uint32_t sr, GraphSubObj390* subObjs, void* mon, void* emitList, uint32_t totalSamples, uint32_t deltaSamples, float f3ac, GraphSlotList* slots) { return static_cast<int32_t>((reinterpret_cast<EffectOwner*>(inst))->Update(static_cast<unsigned int>(sr), reinterpret_cast<ListenerData const*>(subObjs), reinterpret_cast<EnvBudget*>(mon), emitList, static_cast<unsigned int>(totalSamples), static_cast<unsigned int>(deltaSamples), f3ac, reinterpret_cast<void*>(slots))); } // 0x1403c77a0 (ktsl2_dsp_effects)
static __forceinline void GraphExt_VoiceLimitNode_Enforce(void* node, GraphSfxSlotList* sfxSlots, GraphSlotList* strSlots, GraphBusEntry** buses) { (reinterpret_cast<VoiceLimitNode*>(node))->EnforceLimit(reinterpret_cast<void*>(sfxSlots), reinterpret_cast<void*>(strSlots), reinterpret_cast<CompressorBusInfo**>(buses)); } // 0x1403923d0 (ktsl2_bank_playback)
static __forceinline void GraphExt_VoiceLimitNode_EnforceSubtree(void* node, GraphSfxSlotList* sfxSlots, GraphSlotList* strSlots, GraphBusEntry** buses) { VoiceLimitNodeTree_EnforceAll(reinterpret_cast<unsigned char*>(node), reinterpret_cast<void*>(sfxSlots), reinterpret_cast<void*>(strSlots), reinterpret_cast<void*>(buses)); } // 0x140345a50 (ktsl2_engine_core)
static __forceinline void GraphExt_VoiceLimitGroup_Enforce(GraphGroupNode* node, GraphSfxSlotList* sfxSlots, GraphSlotList* strSlots, GraphBusEntry** buses) { (reinterpret_cast<VoiceLimitGroup*>(node))->EnforceLimit(reinterpret_cast<void*>(sfxSlots), reinterpret_cast<void*>(strSlots), reinterpret_cast<void*>(buses)); } // 0x140411230 (ktsl2_platform_audio)
static __forceinline void GraphExt_VoiceLimitGroup_EnforceSubtree(GraphGroupNode* node, GraphSfxSlotList* sfxSlots, GraphSlotList* strSlots, GraphBusEntry** buses) { VoiceLimitGroupTree_EnforceAll(reinterpret_cast<unsigned char*>(node), reinterpret_cast<void*>(sfxSlots), reinterpret_cast<void*>(strSlots), reinterpret_cast<void*>(buses)); } // 0x1403459c0 (ktsl2_engine_core)
static __forceinline bool GraphExt_SoundCategory_CheckTriggerLimit(void* cat, GraphSoundObj* cand, uint32_t tick, GraphBusEntry** buses, GraphSoundObj** outVictim) { return (reinterpret_cast<SoundCategory*>(cat))->CheckTriggerLimit(reinterpret_cast<SoundInstanceBase*>(cand), static_cast<unsigned int>(tick), reinterpret_cast<void*>(buses), reinterpret_cast<SoundInstanceBase**>(outVictim)); } // 0x1404116f0 (ktsl2_platform_audio)
static __forceinline int32_t GraphExt_SoundOwner_DispatchVfn11Node(void* inst, GraphSoundNode* node, GraphSfxSlotList* slots, uint32_t totalSamples, uint32_t tick) { return static_cast<int32_t>((reinterpret_cast<SoundOwner*>(inst))->DispatchVfn11Node(reinterpret_cast<SoundNodeBase*>(node), reinterpret_cast<void*>(slots), static_cast<unsigned int>(totalSamples), static_cast<unsigned int>(tick))); } // 0x1403afe20 (ktsl2_dsp_filters)
static __forceinline int32_t GraphExt_EffectOwner_DispatchVfn11Node(void* inst, GraphStreamNode* node, GraphSlotList* slots, uint32_t totalSamples, uint32_t tick) { return static_cast<int32_t>((reinterpret_cast<EffectOwner*>(inst))->DispatchVfn10Node(reinterpret_cast<EffectNodeBase*>(node), reinterpret_cast<void*>(slots), static_cast<unsigned int>(totalSamples), static_cast<unsigned int>(tick))); } // 0x1403d0920 (ktsl2_dsp_effects)
static __forceinline int32_t GraphExt_EffectOwner_DispatchVfn11All(void* inst, GraphSlotList* slots, uint32_t totalSamples, uint32_t tick) { return static_cast<int32_t>((reinterpret_cast<EffectOwner*>(inst))->DispatchVfn10All(reinterpret_cast<void*>(slots), static_cast<unsigned int>(totalSamples), static_cast<unsigned int>(tick))); } // 0x1403d0870 (ktsl2_dsp_effects)
static __forceinline int32_t GraphExt_SoundOwner_DispatchVfn11All(void* inst, GraphSfxSlotList* slots, uint32_t totalSamples, uint32_t tick) { return static_cast<int32_t>((reinterpret_cast<SoundOwner*>(inst))->DispatchVfn11All(reinterpret_cast<void*>(slots), static_cast<unsigned int>(totalSamples), static_cast<unsigned int>(tick))); } // 0x1403afd70 (ktsl2_dsp_filters)
static __forceinline int32_t GraphExt_MemOwner_StopWithSlots(void* inst, GraphSfxSlotList* sfxSlots, GraphSlotList* strSlots, bool imm) { return static_cast<int32_t>((reinterpret_cast<SeqOwner*>(inst))->StopAll(reinterpret_cast<void*>(sfxSlots), reinterpret_cast<void*>(strSlots), imm)); } // 0x1403d5a90 (ktsl2_dsp_effects)
static __forceinline int32_t GraphExt_SoundPlayer_SetStopFlag2E8(GraphSoundObj* player, uint32_t tick) { return static_cast<int32_t>((reinterpret_cast<SoundPlayerImpl*>(player))->SetStopFlag2E8(static_cast<unsigned int>(tick))); } // 0x140393d50 (ktsl2_bank_playback)
static __forceinline void GraphExt_FlushSfxPackets(void* engine, void* pktBuf, GraphSfxSlotList* slots, GraphBusEntry** buses, uint32_t totalSamples, uint32_t deltaSamples, uint32_t* outCount) { Engine_ProcessMemoryVoices(reinterpret_cast<SoundEngineBase*>(engine), pktBuf, reinterpret_cast<void*>(slots), reinterpret_cast<void*>(buses), static_cast<unsigned int>(totalSamples), static_cast<unsigned int>(deltaSamples), reinterpret_cast<unsigned int*>(outCount)); } // 0x14032e650 (ktsl2_engine_core)
static __forceinline void GraphExt_FlushStrPackets(void* engine, void* pktBuf, GraphSlotList* slots, uint32_t totalSamples, uint32_t deltaSamples, uint32_t* outCount) { Engine_ProcessStreamVoices(reinterpret_cast<SoundEngineBase*>(engine), pktBuf, reinterpret_cast<void*>(slots), static_cast<unsigned int>(totalSamples), static_cast<unsigned int>(deltaSamples), reinterpret_cast<unsigned int*>(outCount)); } // 0x14032fe30 (ktsl2_engine_core)
static __forceinline int32_t GraphExt_MemOwner_Update(void* inst, void* engine, uint32_t sr, uint32_t deltaSamples, uint32_t blockSize) { return static_cast<int32_t>((reinterpret_cast<SeqOwner*>(inst))->Update(engine, static_cast<unsigned int>(sr), static_cast<unsigned int>(deltaSamples), static_cast<unsigned int>(blockSize))); } // 0x1403d71c0 (ktsl2_dsp_effects)
static __forceinline int32_t GraphExt_SoundChain_ProcessAll(GraphChainNode* ch, uint32_t samples, void* outBuf, uint32_t maxCnt, uint32_t* outWritten) { return static_cast<int32_t>((reinterpret_cast<SoundChain*>(ch))->ProcessAll(static_cast<unsigned int>(samples), reinterpret_cast<ChainProcessOut*>(outBuf), static_cast<unsigned int>(maxCnt), reinterpret_cast<unsigned int*>(outWritten))); } // 0x140411040 (ktsl2_platform_audio)

static __forceinline void GraphExt_NotifyAlloc0(void* engine) {
    ReportAllocStats_C(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(engine) + 0x180),
        *reinterpret_cast<IAlloc6b**>(reinterpret_cast<uint8_t*>(engine) + 0x238));
} // 0x14033e150 (ktsl2_engine_core)
static __forceinline void GraphExt_NotifyAlloc3(void* engine) {
    ReportAllocStats_A(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(engine) + 0x180),
        *reinterpret_cast<IAlloc6b**>(reinterpret_cast<uint8_t*>(engine) + 0x250));
} // 0x14033dcd0 (ktsl2_engine_core)
static __forceinline void GraphExt_NotifyAlloc2(void* engine) {
    ReportAllocStats_B(
        *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(engine) + 0x180),
        *reinterpret_cast<IAlloc6b**>(reinterpret_cast<uint8_t*>(engine) + 0x248));
} // 0x14033de30 (ktsl2_engine_core)


#define GVTBL_P4(n) virtual void _gp_##n##_0()=0; virtual void _gp_##n##_1()=0; virtual void _gp_##n##_2()=0; virtual void _gp_##n##_3()=0;
#define GVTBL_P16(n) GVTBL_P4(n##_0) GVTBL_P4(n##_1) GVTBL_P4(n##_2) GVTBL_P4(n##_3)
#define GVTBL_P64(n) GVTBL_P16(n##_0) GVTBL_P16(n##_1) GVTBL_P16(n##_2) GVTBL_P16(n##_3)

struct SoundEngineGraph {
    GVTBL_P64(a) GVTBL_P64(b) GVTBL_P64(c)
    GVTBL_P16(d0) GVTBL_P16(d1)
    GVTBL_P4(e0) GVTBL_P4(e1) GVTBL_P4(e2)
    virtual void _gp_f0() = 0;
    virtual void _gp_f1() = 0;
    virtual int32_t V770() = 0;         // slot 238 (+0x770)

    uint8_t pad_08[0x18];
    CriticalSectionLock m_lock0;        // +0x20
    CriticalSectionLock m_lock1;        // +0x50
    CriticalSectionLock m_lock2;        // +0x80
    CriticalSectionLock m_lock3;        // +0xb0
    CriticalSectionLock m_lock4;        // +0xe0
    uint8_t pad_110[0x30];
    SRWLOCK m_srw0;                     // +0x140
    SRWLOCK m_srw1;                     // +0x148
    SRWLOCK m_srw2;                     // +0x150
    SRWLOCK m_srw3;                     // +0x158
    SRWLOCK m_srw4;                     // +0x160
    SRWLOCK m_srw5;                     // +0x168
    SRWLOCK m_srw6;                     // +0x170
    void* m_ext;                        // +0x178
    IMeterCb* m_meterCb;                // +0x180
    uint64_t pad_188;                   // +0x188
    IGraphExt190* m_ext190;             // +0x190
    uint8_t pad_198[0x10];
    uint32_t m_sfxPktCount1a8;          // +0x1a8
    uint32_t pad_1ac;                   // +0x1ac
    void* m_sfxSlotVtbl1b0;             // +0x1b0
    GraphSfxSlotNode* m_sfxSlotHead1b8; // +0x1b8
    GraphSfxSlotNode* m_sfxSlotTail1c0; // +0x1c0
    uint32_t m_sfxSlotCount1c8;         // +0x1c8
    uint32_t pad_1cc;                   // +0x1cc
    uint32_t m_streamPktCount1d0;       // +0x1d0
    uint32_t pad_1d4;                   // +0x1d4
    GraphSlotPool* m_poolArr1d8;        // +0x1d8
    uint32_t m_poolCount1e0;            // +0x1e0
    uint32_t pad_1e4;                   // +0x1e4
    uint64_t m_f1e8;                    // +0x1e8
    uint8_t pad_1f0[0x10];
    uint32_t m_u200;                    // +0x200
    uint32_t m_blockSize204;            // +0x204
    uint32_t m_sampleRate208;           // +0x208
    volatile long m_i20c;               // +0x20c
    volatile long m_i210;               // +0x210
    volatile long m_i214;               // +0x214
    uint32_t m_u218;                    // +0x218
    uint32_t pad_21c;                   // +0x21c
    uint32_t m_u220;                    // +0x220
    uint8_t pad_224[0x14];
    IAllocator* m_alloc0;               // +0x238
    IAllocator* m_alloc1;               // +0x240
    IAllocator* m_alloc2;               // +0x248
    IAllocator* m_alloc3;               // +0x250
    void* m_cb258;                      // +0x258
    void* m_cbUser260;                  // +0x260
    HANDLE m_event268;                  // +0x268
    uint8_t m_thread270[0x50];          // +0x270
    HANDLE m_event2c0;                  // +0x2c0
    HANDLE m_event2c8;                  // +0x2c8
    HANDLE m_event2d0;                  // +0x2d0
    uint8_t m_b2d8;                     // +0x2d8
    uint8_t m_b2d9;                     // +0x2d9
    uint8_t pad_2da[2];
    uint32_t m_u2dc;                    // +0x2dc
    uint8_t pad_2e0[0x70];
    uint8_t m_b350;                     // +0x350
    uint8_t pad_351[3];
    volatile long m_i354;               // +0x354
    int32_t m_i358;                     // +0x358
    uint32_t pad_35c;
    HANDLE m_event360;                  // +0x360
    uint8_t pad_368[0x10];
    GraphBankObj* m_bankList378;        // +0x378
    uint8_t pad_380[0x10];
    GraphSubObj390* m_subObjs390;       // +0x390
    uint32_t m_subObjCount398;          // +0x398
    uint8_t pad_39c[0x10];
    float m_f3ac;                       // +0x3ac
    float m_f3b0;                       // +0x3b0
    uint8_t pad_3b4[0x1c];
    uint64_t* m_busIdArr3d0;            // +0x3d0 (stride 16B)
    uint32_t m_busCount3d8;             // +0x3d8
    uint32_t m_busActiveIds3dc[16];     // +0x3dc
    uint32_t pad_41c;                   // +0x41c
    GraphFadeCtrl* m_fadeArr420;        // +0x420
    uint32_t m_fadeCount428;            // +0x428
    uint32_t pad_42c;                   // +0x42c
    void* m_tree430Vtbl;                // +0x430
    GraphMultiNode* m_tree430Root;      // +0x438
    uint64_t pad_440;                   // +0x440
    void* volatile m_fadeBuf448;        // +0x448
    void* volatile m_fadeReady450;      // +0x450
    GraphDuckerEnv* m_duckerArr458;     // +0x458
    uint32_t m_duckerCount460;          // +0x460
    uint32_t pad_464;                   // +0x464
    uint32_t m_duckerMask468;           // +0x468
    uint32_t pad_46c;                   // +0x46c
    GraphBusEntry* m_busArr470;         // +0x470
    uint32_t m_busCount478;             // +0x478
    uint8_t pad_47c[0x14];
    void* volatile m_sfxPktBuf490;      // +0x490
    void* volatile m_sfxPktReady498;    // +0x498
    uint8_t pad_4a0[0x20];
    void* volatile m_strPktBuf4c0;      // +0x4c0
    void* volatile m_strPktReady4c8;    // +0x4c8
    uint8_t pad_4d0[0x20];
    void* volatile m_chainBuf4f0;       // +0x4f0
    void* volatile m_chainReady4f8;     // +0x4f8
    HANDLE m_event500;                  // +0x500
    HANDLE m_event508;                  // +0x508
    HANDLE m_event510;                  // +0x510
    HANDLE m_event518;                  // +0x518
    HANDLE m_event520;                  // +0x520
    void* m_tree528[1];                 // +0x528
    GraphMultiNode* m_tree528Root;      // +0x530
    uint8_t m_tree538[0x10];            // +0x538
    uint8_t m_tree548[0x10];            // +0x548
    void* m_tree558[1];                 // +0x558
    void* m_tree558Root;                // +0x560
    uint8_t m_tree568[0x10];            // +0x568
    uint8_t m_list578[0x20];            // +0x578
    uint8_t m_tree598[0x10];            // +0x598
    uint8_t m_tree5a8[0x10];            // +0x5a8
    uint8_t m_tree5b8[0x10];            // +0x5b8
    uint8_t m_data5c8[0x10];            // +0x5c8
    uint8_t m_bankRefs5d8[0x20];        // +0x5d8
    uint8_t m_bankRefs5f8[0x20];        // +0x5f8
    uint8_t m_bankRefs618[0x20];        // +0x618
    uint8_t m_bankRefs638[0x20];        // +0x638
    uint8_t m_bankRefs658[0x20];        // +0x658
    uint8_t m_bankRefs678[0x20];        // +0x678
    void* m_sfxTreeVtbl;                // +0x698
    GraphSoundInstance* m_sfxTree;      // +0x6a0
    void* m_sfxList0Vtbl;               // +0x6a8
    GraphSoundInstance* m_sfxList0;     // +0x6b0
    GraphSoundInstance* m_sfxList0Tail; // +0x6b8
    uint32_t m_sfxList0Count;           // +0x6c0
    uint32_t pad_6c4;                   // +0x6c4
    void* m_sfxList1Vtbl;               // +0x6c8
    GraphSoundInstance* m_sfxList1;     // +0x6d0
    GraphSoundInstance* m_sfxList1Tail; // +0x6d8
    uint32_t m_sfxList1Count;           // +0x6e0
    uint32_t pad_6e4;                   // +0x6e4
    void* m_sfxDoneVtbl;                // +0x6e8
    GraphSoundInstance* m_sfxDoneHead;  // +0x6f0
    GraphSoundInstance* m_sfxDoneTail;  // +0x6f8
    uint32_t m_sfxDoneCount;            // +0x700
    uint32_t pad_704;                   // +0x704
    void* m_strTreeVtbl;                // +0x708
    GraphSoundInstance* m_strTree;      // +0x710
    void* m_strList0Vtbl;               // +0x718
    GraphSoundInstance* m_strList0;     // +0x720
    GraphSoundInstance* m_strList0Tail; // +0x728
    uint32_t m_strList0Count;           // +0x730
    uint32_t pad_734;                   // +0x734
    void* m_strList1Vtbl;               // +0x738
    GraphSoundInstance* m_strList1;     // +0x740
    GraphSoundInstance* m_strList1Tail; // +0x748
    uint32_t m_strList1Count;           // +0x750
    uint32_t pad_754;                   // +0x754
    void* m_strDoneVtbl;                // +0x758
    GraphSoundInstance* m_strDoneHead;  // +0x760
    GraphSoundInstance* m_strDoneTail;  // +0x768
    uint32_t m_strDoneCount;            // +0x770
    uint32_t pad_774;                   // +0x774
    void* m_memTreeVtbl;                // +0x778
    GraphSoundInstance* m_memTree;      // +0x780
    void* m_memList0Vtbl;               // +0x788
    GraphSoundInstance* m_memList0;     // +0x790
    GraphSoundInstance* m_memList0Tail; // +0x798
    uint32_t m_memList0Count;           // +0x7a0
    uint32_t pad_7a4;                   // +0x7a4
    void* m_memList1Vtbl;               // +0x7a8
    GraphSoundInstance* m_memList1;     // +0x7b0
    GraphSoundInstance* m_memList1Tail; // +0x7b8
    uint32_t m_memList1Count;           // +0x7c0
    uint32_t pad_7c4;                   // +0x7c4
    void* m_memDoneVtbl;                // +0x7c8
    GraphSoundInstance* m_memDoneHead;  // +0x7d0
    GraphSoundInstance* m_memDoneTail;  // +0x7d8
    uint32_t m_memDoneCount;            // +0x7e0
    uint8_t pad_7e4[0x14];              // +0x7e4
    void* m_chainList0Vtbl;             // +0x7f8
    GraphChainNode* m_chainList0Head;   // +0x800
    GraphChainNode* m_chainList0Tail;   // +0x808
    uint32_t m_chainList0Count;         // +0x810
    uint32_t pad_814;                   // +0x814
    void* m_chainList1Vtbl;             // +0x818
    GraphChainNode* m_chainList1Head;   // +0x820
    GraphChainNode* m_chainList1Tail;   // +0x828
    uint32_t m_chainList1Count;         // +0x830
    uint32_t pad_834;                   // +0x834
    void* m_chainList2Vtbl;             // +0x838
    GraphChainNode* m_chainList2Head;   // +0x840
    GraphChainNode* m_chainList2Tail;   // +0x848
    uint32_t m_chainList2Count;         // +0x850
    uint32_t pad_854;                   // +0x854
    void* m_chainGrpTreeVtbl;           // +0x858
    GraphChainGroup* m_chainGrpTreeRoot;// +0x860
    void* m_chainGrpListVtbl;           // +0x868
    GraphChainGroup* m_chainGrpHead;    // +0x870
    GraphChainGroup* m_chainGrpTail;    // +0x878
    uint32_t m_chainGrpCount;           // +0x880
    uint32_t pad_884;                   // +0x884
    void* m_tree888Vtbl;                // +0x888
    GraphSub278Node* m_tree888Root;     // +0x890
    void* m_emitTreeVtbl;               // +0x898
    GraphEmitterNode* m_emitRoot;       // +0x8a0
    void* m_emitList0Vtbl;              // +0x8a8
    GraphEmitterNode* m_emitList0Head;  // +0x8b0
    GraphEmitterNode* m_emitList0Tail;  // +0x8b8
    uint32_t m_emitList0Count;          // +0x8c0
    uint32_t pad_8c4;                   // +0x8c4
    void* m_emitList1Vtbl;              // +0x8c8
    GraphEmitterNode* m_emitList1Head;  // +0x8d0
    GraphEmitterNode* m_emitList1Tail;  // +0x8d8
    uint32_t m_emitList1Count;          // +0x8e0
    uint32_t pad_8e4;                   // +0x8e4
    void* m_emitList2Vtbl;              // +0x8e8
    GraphEmitterNode* m_emitList2Head;  // +0x8f0
    GraphEmitterNode* m_emitList2Tail;  // +0x8f8
    uint32_t m_emitList2Count;          // +0x900
    uint32_t pad_904;                   // +0x904
    void* m_lisTreeVtbl;                // +0x908
    GraphListenerNode* m_lisRoot;       // +0x910
    void* m_lisList0Vtbl;               // +0x918
    GraphListenerNode* m_lisList0Head;  // +0x920
    GraphListenerNode* m_lisList0Tail;  // +0x928
    uint32_t m_lisList0Count;           // +0x930
    uint32_t pad_934;                   // +0x934
    void* m_lisList1Vtbl;               // +0x938
    GraphListenerNode* m_lisList1Head;  // +0x940
    GraphListenerNode* m_lisList1Tail;  // +0x948
    uint32_t m_lisList1Count;           // +0x950
    uint32_t pad_954;                   // +0x954
    void* m_lisList2Vtbl;               // +0x958
    GraphListenerNode* m_lisList2Head;  // +0x960
    GraphListenerNode* m_lisList2Tail;  // +0x968
    uint32_t m_lisList2Count;           // +0x970
    uint32_t pad_974;                   // +0x974
    void* m_tree978Vtbl;                // +0x978
    GraphGroupNode* m_tree978Root;      // +0x980
    uint8_t pad_988[0x10];              // +0x988
    volatile long m_l998;               // +0x998
    volatile long m_l99c;               // +0x99c
    volatile long m_l9a0;               // +0x9a0
    uint32_t pad_9a4;                   // +0x9a4
    void* m_tree9a8Vtbl;                // +0x9a8
    GraphTreeNode6* m_tree9a8Root;      // +0x9b0
    void* m_tree9b8Vtbl;                // +0x9b8
    GraphTreeNode6* m_tree9b8Root;      // +0x9c0
    uint8_t m_loadMon9c8[0x2c];         // +0x9c8
    float m_f9f4;                       // +0x9f4
    uint32_t m_u9f8;                    // +0x9f8
    uint32_t m_u9fc;                    // +0x9fc
    uint32_t m_uA00;                    // +0xa00
    uint16_t m_histA04[32];             // +0xa04
    uint16_t m_histA44[32];             // +0xa44
    float m_fa84;                       // +0xa84
    float m_fa88;                       // +0xa88
    float m_fa8c;                       // +0xa8c
    volatile long m_la90;               // +0xa90
    uint8_t pad_a94[0x24];              // +0xa94
    void* m_cmdListVtblAB8;             // +0xab8
    GraphCmdNode* m_cmdListHeadAC0;     // +0xac0
    GraphCmdNode* m_cmdListTailAC8;     // +0xac8
    uint32_t m_cmdListCountAD0;         // +0xad0
    uint32_t pad_ad4;                   // +0xad4
    void* m_cmdFreeVtblAD8;             // +0xad8
    GraphCmdNode* m_cmdFreeHeadAE0;     // +0xae0
    GraphCmdNode* m_cmdFreeTailAE8;     // +0xae8
    uint32_t m_cmdFreeCountAF0;         // +0xaf0

    int32_t SetSoundFloat800(uint32_t handle, float val);
    int32_t SetEmitterTag(uint32_t id, uint32_t val);
    int32_t SetListenerTag(uint32_t id, uint32_t val);
    int32_t SetEngineFloat3AC(float val);
    int32_t SetSub278Params(uint32_t id, uint32_t mask, const GraphSub278Param* param);
    int32_t SetBusFadeTime(uint32_t id, float target, float time);
    int32_t SetBusFadeRate(uint32_t id, float target, float rate);
    int32_t SetGroupSub278(uint32_t handle, uint32_t subHandle);
    int32_t SetGroupSub278Params(uint32_t handle, uint32_t mask, const GraphSub278Param* param);
    int32_t SetGroupParam02(uint32_t handle, float a, float b);
    int32_t SetGroupParam10(uint32_t handle, float a, float b);
    int32_t SetGroupParam08(uint32_t handle, float a, float b);
    int32_t SetGroupAsset(uint32_t handle, uint32_t assetId);
    int32_t SetGroupParam04(uint32_t handle, float a, float b);
    int32_t SetGroupParam400(uint32_t handle, float val, bool flag);
    int32_t SetGroupVirtual10(uint32_t handle, uint32_t idx, float val);
    int32_t SetGroupStreamParam4(uint32_t handle, uint32_t a, uint32_t b);
    int32_t SetGroupTrackGain(uint32_t handle, uint32_t idx, float val, float time);
    int32_t SetGroupTrackGains(uint32_t handle, uint32_t count, const uint32_t* idxs, const float* vals, const float* times);
    int32_t SetGroupPtr80(uint32_t handle, void* ptr);
    int32_t SetBusParams(uint32_t id, uint32_t mask, const GraphBusParam* param);
    int32_t SetSubObj390Params(uint32_t idx, uint32_t mask, const GraphSpatialParam* param);
    int32_t SetEngineFloatsA84(float a, float b);
    int32_t SetEmitterParams(uint32_t id, uint32_t mask, const GraphEmitterParam* param);
    int32_t SetAllEmitterParams(uint32_t a, uint32_t b, uint32_t mask, const GraphEmitterParam* param);
    int32_t SetEngineFloatA8C(float val);
    int32_t SetEngineParams9F4(float a, uint32_t b, uint32_t c);
    int32_t SetListenerParams(uint32_t id, uint32_t mask, const GraphListenerParam* param);
    int32_t SetAllListenerParams(uint32_t a, uint32_t b, uint32_t mask, const GraphListenerParam* param);
    void SetEngineU1E8(uint32_t val);

    // Group B (0x140360540..0x14036baf0)
    int32_t SetSoundSub278(uint32_t handle, uint32_t subHandle);
    int32_t SetAllSoundSub278(int32_t op, uint32_t tag, uint32_t subHandle);
    int32_t SetSoundSub278Params(uint32_t handle, uint32_t mask, const GraphSub278Param* param);
    int32_t SetAllSoundSub278Params(int32_t op, uint32_t tag, uint32_t mask, const GraphSub278Param* param);
    int32_t SetSoundParam02(uint32_t handle, float a, float b);
    int32_t SetAllSoundParam02(int32_t op, uint32_t tag, float a, float b);
    int32_t SetSoundParam10(uint32_t handle, float a, float b);
    int32_t SetAllSoundParam10(int32_t op, uint32_t tag, float a, float b);
    int32_t SetSoundParam08(uint32_t handle, float a, float b);
    int32_t SetAllSoundParam08(int32_t op, uint32_t tag, float a, float b);
    int32_t SetSoundAsset(uint32_t handle, uint32_t assetId);
    int32_t SetAllSoundAsset(int32_t op, uint32_t tag, uint32_t assetId);
    int32_t SetSoundParam04(uint32_t handle, float a, float b);
    int32_t SetAllSoundParam04(int32_t op, uint32_t tag, float a, float b);
    int32_t SetSoundParam400(uint32_t handle, float val, bool flag);
    int32_t SetAllSoundParam400(int32_t op, uint32_t tag, float val, bool flag);
    int32_t SetTree9B8(uint32_t key, bool enable);
    int32_t SetTree9A8(uint32_t key, bool enable);
    int32_t SetSoundVirtual10(uint32_t handle, uint32_t idx, float val);
    int32_t SetAllSoundVirtual10(int32_t op, uint32_t tag, uint32_t idx, float val);
    int32_t SetSoundStreamParam4(uint32_t handle, uint32_t a, uint32_t b);
    int32_t SetAllSoundStreamParam4(int32_t op, uint32_t tag, uint32_t a, uint32_t b);
    int32_t SetSoundTrackGain(uint32_t handle, uint32_t idx, float val, float time);
    int32_t SetAllSoundTrackGain(int32_t op, uint32_t tag, uint32_t idx, float val, float time);
    int32_t SetSoundTrackGains(uint32_t handle, uint32_t count, const uint32_t* idxs, const float* vals, const float* times);
    int32_t SetAllSoundTrackGains(int32_t op, uint32_t tag, uint32_t count, const uint32_t* idxs, const float* vals, const float* times);
    int32_t SetSoundPtr80(uint32_t handle, void* ptr);
    int32_t SetAllSoundPtr80(int32_t op, uint32_t tag, void* ptr);

    // Group C (0x14036c680..0x14036f040)
    int32_t SetCallback258(void* fn, void* user);
    int32_t Unsupported_Neg28_A();
    int32_t Unsupported_Neg28_B();
    int32_t StepFrame(int32_t frames);
    int32_t StopAll(uint32_t mode, float fade);
    int32_t StopGroup(uint32_t handle, uint32_t mode, float fade);
    int32_t StopSound(uint32_t handle, uint32_t mode, float fade);
    int32_t StopByTag(int32_t op, uint32_t tag, uint32_t mode, float fade);
    int32_t StopByAsset(uint32_t assetId, uint32_t mode, float fade);
    int32_t StopByBank(GraphBankObj* bank, uint32_t mode, float fade);
    void _unused_TreeCallV48_removed();
    void* AllocWithCb0(uint32_t size, uint32_t align, bool fromFront, int32_t* outErr);
    int32_t FreeWithCb0(void* ptr);
    int32_t ReleaseSub278Handle(uint32_t handle);
    int32_t UnloadBank(GraphBankObj* bank);

    // Group D (0x14036f1f0..0x1403757c0)
    int32_t UnloadBankImpl(GraphBankObj* bank);
    int32_t DetachStreamBank(GraphBankObj* bank, IGraphStreamObj** outStreamObj);
    void UpdateAllSnapshots();
    void _unused_TreeCallVD0_removed();
    uint32_t UpdateTick();
};

static_assert(offsetof(SoundEngineGraph, m_streamPktCount1d0) == 0x1d0, "m_streamPktCount1d0");
static_assert(offsetof(SoundEngineGraph, m_sfxPktBuf490) == 0x490, "m_sfxPktBuf490");
static_assert(offsetof(SoundEngineGraph, m_strPktBuf4c0) == 0x4c0, "m_strPktBuf4c0");
static_assert(offsetof(SoundEngineGraph, m_event510) == 0x510, "m_event510");
static_assert(offsetof(SoundEngineGraph, m_strDoneHead) == 0x760, "m_strDoneHead");
static_assert(offsetof(SoundEngineGraph, m_l9a0) == 0x9a0, "m_l9a0");

static_assert(offsetof(SoundEngineGraph, m_lock3) == 0xb0, "m_lock3");
static_assert(offsetof(SoundEngineGraph, m_ext190) == 0x190, "m_ext190");
static_assert(offsetof(SoundEngineGraph, m_alloc0) == 0x238, "m_alloc0");
static_assert(offsetof(SoundEngineGraph, m_cb258) == 0x258, "m_cb258");
static_assert(offsetof(SoundEngineGraph, m_event2c0) == 0x2c0, "m_event2c0");
static_assert(offsetof(SoundEngineGraph, m_b350) == 0x350, "m_b350");
static_assert(offsetof(SoundEngineGraph, m_event360) == 0x360, "m_event360");
static_assert(offsetof(SoundEngineGraph, m_bankList378) == 0x378, "m_bankList378");

static_assert(offsetof(SoundEngineGraph, m_lock0) == 0x20, "m_lock0");
static_assert(offsetof(SoundEngineGraph, m_srw0) == 0x140, "m_srw0");
static_assert(offsetof(SoundEngineGraph, m_meterCb) == 0x180, "m_meterCb");
static_assert(offsetof(SoundEngineGraph, m_f1e8) == 0x1e8, "m_f1e8");
static_assert(offsetof(SoundEngineGraph, m_sampleRate208) == 0x208, "m_sampleRate208");
static_assert(offsetof(SoundEngineGraph, m_alloc1) == 0x240, "m_alloc1");
static_assert(offsetof(SoundEngineGraph, m_alloc2) == 0x248, "m_alloc2");
static_assert(offsetof(SoundEngineGraph, m_alloc3) == 0x250, "m_alloc3");
static_assert(offsetof(SoundEngineGraph, m_subObjs390) == 0x390, "m_subObjs390");
static_assert(offsetof(SoundEngineGraph, m_f3ac) == 0x3ac, "m_f3ac");
static_assert(offsetof(SoundEngineGraph, m_tree430Root) == 0x438, "m_tree430Root");
static_assert(offsetof(SoundEngineGraph, m_busArr470) == 0x470, "m_busArr470");
static_assert(offsetof(SoundEngineGraph, m_tree528) == 0x528, "m_tree528");
static_assert(offsetof(SoundEngineGraph, m_tree558) == 0x558, "m_tree558");
static_assert(offsetof(SoundEngineGraph, m_bankRefs5d8) == 0x5d8, "m_bankRefs5d8");
static_assert(offsetof(SoundEngineGraph, m_bankRefs638) == 0x638, "m_bankRefs638");
static_assert(offsetof(SoundEngineGraph, m_sfxTree) == 0x6a0, "m_sfxTree");
static_assert(offsetof(SoundEngineGraph, m_sfxList0) == 0x6b0, "m_sfxList0");
static_assert(offsetof(SoundEngineGraph, m_sfxList1) == 0x6d0, "m_sfxList1");
static_assert(offsetof(SoundEngineGraph, m_strTree) == 0x710, "m_strTree");
static_assert(offsetof(SoundEngineGraph, m_strList0) == 0x720, "m_strList0");
static_assert(offsetof(SoundEngineGraph, m_strList1) == 0x740, "m_strList1");
static_assert(offsetof(SoundEngineGraph, m_memTree) == 0x780, "m_memTree");
static_assert(offsetof(SoundEngineGraph, m_memList0) == 0x790, "m_memList0");
static_assert(offsetof(SoundEngineGraph, m_memList1) == 0x7b0, "m_memList1");
static_assert(offsetof(SoundEngineGraph, m_tree888Root) == 0x890, "m_tree888Root");
static_assert(offsetof(SoundEngineGraph, m_emitRoot) == 0x8a0, "m_emitRoot");
static_assert(offsetof(SoundEngineGraph, m_lisRoot) == 0x910, "m_lisRoot");
static_assert(offsetof(SoundEngineGraph, m_tree978Root) == 0x980, "m_tree978Root");
static_assert(offsetof(SoundEngineGraph, m_tree9a8Root) == 0x9b0, "m_tree9a8Root");
static_assert(offsetof(SoundEngineGraph, m_tree9b8Root) == 0x9c0, "m_tree9b8Root");
static_assert(offsetof(SoundEngineGraph, m_f9f4) == 0x9f4, "m_f9f4");
static_assert(offsetof(SoundEngineGraph, m_fa84) == 0xa84, "m_fa84");
static_assert(offsetof(SoundEngineGraph, m_la90) == 0xa90, "m_la90");
static_assert(offsetof(SoundEngineGraph, m_lock4) == 0xe0, "m_lock4");
static_assert(offsetof(SoundEngineGraph, m_sfxPktCount1a8) == 0x1a8, "m_sfxPktCount1a8");
static_assert(offsetof(SoundEngineGraph, m_sfxSlotHead1b8) == 0x1b8, "m_sfxSlotHead1b8");
static_assert(offsetof(SoundEngineGraph, m_blockSize204) == 0x204, "m_blockSize204");
static_assert(offsetof(SoundEngineGraph, m_u220) == 0x220, "m_u220");
static_assert(offsetof(SoundEngineGraph, m_event2c8) == 0x2c8, "m_event2c8");
static_assert(offsetof(SoundEngineGraph, m_u2dc) == 0x2dc, "m_u2dc");
static_assert(offsetof(SoundEngineGraph, m_busIdArr3d0) == 0x3d0, "m_busIdArr3d0");
static_assert(offsetof(SoundEngineGraph, m_fadeArr420) == 0x420, "m_fadeArr420");
static_assert(offsetof(SoundEngineGraph, m_fadeBuf448) == 0x448, "m_fadeBuf448");
static_assert(offsetof(SoundEngineGraph, m_duckerArr458) == 0x458, "m_duckerArr458");
static_assert(offsetof(SoundEngineGraph, m_event520) == 0x520, "m_event520");
static_assert(offsetof(SoundEngineGraph, m_tree528Root) == 0x530, "m_tree528Root");
static_assert(offsetof(SoundEngineGraph, m_tree558Root) == 0x560, "m_tree558Root");
static_assert(offsetof(SoundEngineGraph, m_tree598) == 0x598, "m_tree598");
static_assert(offsetof(SoundEngineGraph, m_bankRefs5d8) == 0x5d8, "m_bankRefs5d8");
static_assert(offsetof(SoundEngineGraph, m_sfxDoneHead) == 0x6f0, "m_sfxDoneHead");
static_assert(offsetof(SoundEngineGraph, m_memDoneHead) == 0x7d0, "m_memDoneHead");
static_assert(offsetof(SoundEngineGraph, m_chainList0Head) == 0x800, "m_chainList0Head");
static_assert(offsetof(SoundEngineGraph, m_chainList1Head) == 0x820, "m_chainList1Head");
static_assert(offsetof(SoundEngineGraph, m_chainList2Head) == 0x840, "m_chainList2Head");
static_assert(offsetof(SoundEngineGraph, m_chainGrpHead) == 0x870, "m_chainGrpHead");
static_assert(offsetof(SoundEngineGraph, m_emitList0Head) == 0x8b0, "m_emitList0Head");
static_assert(offsetof(SoundEngineGraph, m_emitList1Head) == 0x8d0, "m_emitList1Head");
static_assert(offsetof(SoundEngineGraph, m_lisList0Head) == 0x920, "m_lisList0Head");
static_assert(offsetof(SoundEngineGraph, m_lisList1Head) == 0x940, "m_lisList1Head");
static_assert(offsetof(SoundEngineGraph, m_uA00) == 0xa00, "m_uA00");
static_assert(offsetof(SoundEngineGraph, m_cmdListHeadAC0) == 0xac0, "m_cmdListHeadAC0");
static_assert(offsetof(SoundEngineGraph, m_duckerMask468) == 0x468, "m_duckerMask468");
static_assert(offsetof(SoundEngineGraph, m_cmdFreeHeadAE0) == 0xae0, "m_cmdFreeHeadAE0");

// Vector slot update used by ApplySub278Params. kPreload selects whether the current slot
// value is read into a local before the new vector is built; both forms are equivalent, but
// MSVC only folds the slot load into cmpeqps in the preload form, and the original binary
// uses both shapes at different call sites.
#define SUB278_UPDATE_VEC(PRELOAD, BIT, SLOT, SRC, W, RESET_BC) \
    if (mask & (BIT)) { \
        if (PRELOAD) { \
            __m128 cur = _mm_load_ps((const float*)&node->SLOT); \
            __m128 v = _mm_set_ps(W, param->SRC[2], param->SRC[1], param->SRC[0]); \
            if (_mm_movemask_ps(_mm_cmpeq_ps(v, cur)) != 0xf) { \
                node->m_dirtyFlags |= (BIT); \
                _mm_store_si128((__m128i*)&node->SLOT, _mm_castps_si128(v)); \
                if (RESET_BC) node->m_valBC = -1.0f; \
            } \
        } else { \
            __m128 v = _mm_set_ps(W, param->SRC[2], param->SRC[1], param->SRC[0]); \
            if (_mm_movemask_ps(_mm_cmpeq_ps(v, _mm_load_ps((const float*)&node->SLOT))) != 0xf) { \
                node->m_dirtyFlags |= (BIT); \
                _mm_store_si128((__m128i*)&node->SLOT, _mm_castps_si128(v)); \
                if (RESET_BC) node->m_valBC = -1.0f; \
            } \
        } \
    }

// kPreloadCount: number of leading vector slots (m_vec60, m_vec70, ...) compared in preload form.
template <int kPreloadCount>
static __forceinline void ApplySub278Params(GraphSub278Node* node, uint32_t mask, const GraphSub278Param* param) {
    SUB278_UPDATE_VEC(kPreloadCount > 0, 1, m_vec60, v0, 1.0f, true)
    SUB278_UPDATE_VEC(kPreloadCount > 1, 2, m_vec70, v1, 0.0f, true)
    SUB278_UPDATE_VEC(kPreloadCount > 2, 4, m_vec80, v2, 1.0f, true)
    SUB278_UPDATE_VEC(kPreloadCount > 3, 8, m_vec90, v3, 0.0f, false)
    if (mask & 0x10) {
        float v = param->f40;
        if (node->m_valA0 != v) {
            node->m_dirtyFlags |= 0x10;
            node->m_valA0 = v;
        }
    }
}
#undef SUB278_UPDATE_VEC

// FUNCTION: KTSL2 0x140359e50
int32_t SoundEngineGraph::SetSoundFloat800(uint32_t handle, float val) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundFloat800(0, val, -59);
        return -59;
    }
    if (IsNaNF(val) || !(val >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundFloat800(handle, val, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundFloat800(handle, val, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundFloat800(handle, val, -59);
        return -59;
    }
    GraphExt_AssetHolder_Set800(obj->m_assetHolder, val);
    if (m_meterCb) m_meterCb->OnSetSoundFloat800(handle, val, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035a020
int32_t SoundEngineGraph::SetEmitterTag(uint32_t id, uint32_t val) {
    ScopedLock lock(m_lock0);
    GraphEmitterNode* node = m_emitRoot;
    while (node != NULL) {
        if (node->m_key == id) break;
        if (id < node->m_key) node = node->m_left;
        else node = node->m_right;
    }
    if (node == NULL) {
        if (m_meterCb) m_meterCb->OnSetEmitterTag(id, val, -59);
        return -59;
    }
    if (node->m_active180 == 0) {
        if (m_meterCb) m_meterCb->OnSetEmitterTag(id, val, -59);
        return -59;
    }
    node->m_tag4c = val;
    if (m_meterCb) m_meterCb->OnSetEmitterTag(id, val, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035a160
int32_t SoundEngineGraph::SetListenerTag(uint32_t id, uint32_t val) {
    ScopedLock lock(m_lock0);
    GraphListenerNode* node = m_lisRoot;
    while (node != NULL) {
        if (node->m_key == id) break;
        if (id < node->m_key) node = node->m_left;
        else node = node->m_right;
    }
    if (node == NULL) {
        if (m_meterCb) m_meterCb->OnSetListenerTag(id, val, -59);
        return -59;
    }
    if (node->m_active140 == 0) {
        if (m_meterCb) m_meterCb->OnSetListenerTag(id, val, -59);
        return -59;
    }
    node->m_tag4c = val;
    if (m_meterCb) m_meterCb->OnSetListenerTag(id, val, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035a2a0
int32_t SoundEngineGraph::SetEngineFloat3AC(float val) {
    ScopedLock lock(m_lock0);
    if (IsNaNF(val) || val < 0.0f) {
        if (m_meterCb) m_meterCb->OnSetEngineFloat3AC(val, -1);
        return -1;
    }
    {
        DirectSRWWriteLock wlock(m_srw2);
        m_f3ac = val;
    }
    if (m_meterCb) m_meterCb->OnSetEngineFloat3AC(val, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035a3b0
int32_t SoundEngineGraph::SetSub278Params(uint32_t id, uint32_t mask, const GraphSub278Param* param) {
    if ((mask & 1) && (IsNaNF(param->v0[0]) || IsNaNF(param->v0[1]) || IsNaNF(param->v0[2]))) {
        if (m_meterCb) m_meterCb->OnSetSub278Params(id, mask, param, -1);
        return -1;
    }
    if ((mask & 2) && (IsNaNF(param->v1[0]) || IsNaNF(param->v1[1]) || IsNaNF(param->v1[2]))) {
        if (m_meterCb) m_meterCb->OnSetSub278Params(id, mask, param, -1);
        return -1;
    }
    if ((mask & 4) && (IsNaNF(param->v2[0]) || IsNaNF(param->v2[1]) || IsNaNF(param->v2[2]))) {
        if (m_meterCb) m_meterCb->OnSetSub278Params(id, mask, param, -1);
        return -1;
    }
    if ((mask & 8) && (IsNaNF(param->v3[0]) || IsNaNF(param->v3[1]) || IsNaNF(param->v3[2]))) {
        if (m_meterCb) m_meterCb->OnSetSub278Params(id, mask, param, -1);
        return -1;
    }
    if ((mask & 0x10) && IsNaNF(param->f40)) {
        if (m_meterCb) m_meterCb->OnSetSub278Params(id, mask, param, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw3);
        GraphSub278Node* node = m_tree888Root;
        while (node != NULL) {
            if (node->m_key == id) break;
            if (id < node->m_key) node = node->m_left;
            else node = node->m_right;
        }
        if (node == NULL) {
            if (m_meterCb) m_meterCb->OnSetSub278Params(id, mask, param, -59);
            return -59;
        }
        if (!node->IsAlive()) {
            if (m_meterCb) m_meterCb->OnSetSub278Params(id, mask, param, -59);
            return -59;
        }
        ApplySub278Params<0>(node, mask, param);
    }
    if (m_meterCb) m_meterCb->OnSetSub278Params(id, mask, param, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035a9a0
int32_t SoundEngineGraph::SetBusFadeTime(uint32_t id, float target, float time) {
    if (IsNaNF(target) || !(target >= 0.0f && target <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetBusFadeTime(id, target, time, -1);
        return -1;
    }
    if (IsNaNF(time) || !(time >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetBusFadeTime(id, target, time, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphMultiNode* node = m_tree430Root;
    while (node != NULL) {
        if (node->m_key == id) break;
        if (id < node->m_key) node = node->m_left;
        else node = node->m_right;
    }
    if (node == NULL) {
        if (m_meterCb) m_meterCb->OnSetBusFadeTime(id, target, time, -60);
        return -60;
    }
    int32_t res;
    {
        ScopedSRWWriteLockGraph wlock(m_srw5);
        res = GraphExt_Fade_StartTime(node, target, time, 0);
    }
    if (m_meterCb) m_meterCb->OnSetBusFadeTime(id, target, time, res);
    return res;
}

// FUNCTION: KTSL2 0x14035abe0
int32_t SoundEngineGraph::SetBusFadeRate(uint32_t id, float target, float rate) {
    if (IsNaNF(target) || !(target >= 0.0f && target <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetBusFadeRate(id, target, rate, -1);
        return -1;
    }
    if (IsNaNF(rate) || !(rate >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetBusFadeRate(id, target, rate, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphMultiNode* node = m_tree430Root;
    while (node != NULL) {
        if (node->m_key == id) break;
        if (id < node->m_key) node = node->m_left;
        else node = node->m_right;
    }
    if (node == NULL) {
        if (m_meterCb) m_meterCb->OnSetBusFadeRate(id, target, rate, -60);
        return -60;
    }
    int32_t res;
    {
        ScopedSRWWriteLockGraph wlock(m_srw5);
        res = GraphExt_Fade_StartRate(node, target, rate, 0);
    }
    if (m_meterCb) m_meterCb->OnSetBusFadeRate(id, target, rate, res);
    return res;
}

// FUNCTION: KTSL2 0x14035ae20
int32_t SoundEngineGraph::SetGroupSub278(uint32_t handle, uint32_t subHandle) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupSub278(0, subHandle, -59);
        return -59;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupSub278(handle, subHandle, -59);
        return -59;
    }
    GraphSub278List toDelete;
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupSub278(handle, subHandle, -60);
            return -60;
        }
        ScopedSRWReadLock rlock(m_srw2);
        GraphSub278Node* target = NULL;
        if (subHandle != 0) {
            target = m_tree888Root;
            while (target != NULL) {
                if (target->m_key == subHandle) break;
                if (subHandle < target->m_key) target = target->m_left;
                else target = target->m_right;
            }
            if (target == NULL) {
                if (m_meterCb) m_meterCb->OnSetGroupSub278(handle, subHandle, -59);
                return -59;
            }
            if (!target->IsAlive()) {
                if (m_meterCb) m_meterCb->OnSetGroupSub278(handle, subHandle, -59);
                return -59;
            }
        }
        ScopedLock lock2(m_lock2);
        for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            GraphSub278Node* old = GraphExt_AssetHolder_SetSub278(obj->m_assetHolder, target);
            if (old != NULL) {
                toDelete.PushBackRaw(old);
            }
        }
    } else {
        ScopedSRWReadLock rlock(m_srw2);
        GraphSub278Node* target = NULL;
        if (subHandle != 0) {
            target = m_tree888Root;
            while (target != NULL) {
                if (target->m_key == subHandle) break;
                if (subHandle < target->m_key) target = target->m_left;
                else target = target->m_right;
            }
            if (target == NULL) {
                if (m_meterCb) m_meterCb->OnSetGroupSub278(handle, subHandle, -59);
                return -59;
            }
            if (!target->IsAlive()) {
                if (m_meterCb) m_meterCb->OnSetGroupSub278(handle, subHandle, -59);
                return -59;
            }
        }
        ScopedLock lock2(m_lock2);
        for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            GraphSub278Node* old = GraphExt_AssetHolder_SetSub278(obj->m_assetHolder, target);
            if (old != NULL) {
                toDelete.PushBackRaw(old);
            }
        }
    }
    for (GraphSub278Node* del = toDelete.PopFrontRaw(); del != NULL; del = toDelete.PopFrontRaw()) {
        ScopedSRWWriteLockGraph wlock(m_srw3);
        GraphExt_RemoveSub278FromTree(&m_tree888Vtbl, del);
        wlock.Unlock();
        if (m_meterCb) m_meterCb->OnDeleteSub278(del->m_key);
        del->~GraphSub278Node();
        if (m_meterCb) {
            GraphExt_FreeWithCb(this, del);
        } else {
            m_alloc1->Free(del);
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupSub278(handle, subHandle, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035b410
int32_t SoundEngineGraph::SetGroupSub278Params(uint32_t handle, uint32_t mask, const GraphSub278Param* param) {
    if ((mask & 1) && (IsNaNF(param->v0[0]) || IsNaNF(param->v0[1]) || IsNaNF(param->v0[2]))) {
        if (m_meterCb) m_meterCb->OnSetGroupSub278Params(handle, mask, param, -1);
        return -1;
    }
    if ((mask & 2) && (IsNaNF(param->v1[0]) || IsNaNF(param->v1[1]) || IsNaNF(param->v1[2]))) {
        if (m_meterCb) m_meterCb->OnSetGroupSub278Params(handle, mask, param, -1);
        return -1;
    }
    if ((mask & 4) && (IsNaNF(param->v2[0]) || IsNaNF(param->v2[1]) || IsNaNF(param->v2[2]))) {
        if (m_meterCb) m_meterCb->OnSetGroupSub278Params(handle, mask, param, -1);
        return -1;
    }
    if ((mask & 8) && (IsNaNF(param->v3[0]) || IsNaNF(param->v3[1]) || IsNaNF(param->v3[2]))) {
        if (m_meterCb) m_meterCb->OnSetGroupSub278Params(handle, mask, param, -1);
        return -1;
    }
    if ((mask & 0x10) && IsNaNF(param->f40)) {
        if (m_meterCb) m_meterCb->OnSetGroupSub278Params(handle, mask, param, -1);
        return -1;
    }
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupSub278Params(0, mask, param, -59);
        return -59;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    int32_t res;
    if (grp != NULL) {
        if (grp->m_bankKey != 0) {
            GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
            if (entry == NULL) {
                res = -60;
            } else {
                for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                    GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                    if (obj->m_sub278 != NULL) {
                        ApplySub278Params<4>(obj->m_sub278, mask, param);
                    }
                }
                res = 0;
            }
        } else {
            for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                if (obj->m_sub278 != NULL) {
                    ApplySub278Params<2>(obj->m_sub278, mask, param);
                }
            }
            res = 0;
        }
    } else {
        res = -59;
    }
    if (m_meterCb) m_meterCb->OnSetGroupSub278Params(handle, mask, param, res);
    return res;
}

// FUNCTION: KTSL2 0x14035bb90
int32_t SoundEngineGraph::SetGroupParam02(uint32_t handle, float a, float b) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupParam02(0, a, b, -59);
        return -59;
    }
    if (IsNaNF(a) || !(a >= 0.0f && a <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupParam02(handle, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupParam02(handle, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupParam02(handle, a, b, -59);
        return -59;
    }
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupParam02(handle, a, b, -60);
            return -60;
        }
            for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                GraphExt_AssetHolder_Set02(obj->m_assetHolder, a, b);
            }
    } else {
        for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            GraphExt_AssetHolder_Set02(obj->m_assetHolder, a, b);
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupParam02(handle, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035be30
int32_t SoundEngineGraph::SetGroupParam10(uint32_t handle, float a, float b) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupParam10(0, a, b, -59);
        return -59;
    }
    if (IsNaNF(a) || !(a == 0.0f || a >= 20.0f || a <= 23500.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupParam10(handle, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupParam10(handle, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupParam10(handle, a, b, -59);
        return -59;
    }
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupParam10(handle, a, b, -60);
            return -60;
        }
            for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                GraphExt_AssetHolder_Set10(obj->m_assetHolder, a, b);
            }
    } else {
        for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            GraphExt_AssetHolder_Set10(obj->m_assetHolder, a, b);
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupParam10(handle, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035c0f0
int32_t SoundEngineGraph::SetGroupParam08(uint32_t handle, float a, float b) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupParam08(0, a, b, -59);
        return -59;
    }
    if (IsNaNF(a) || !(a == 0.0f || a >= 20.0f || a <= 23500.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupParam08(handle, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupParam08(handle, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupParam08(handle, a, b, -59);
        return -59;
    }
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupParam08(handle, a, b, -60);
            return -60;
        }
            for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                GraphExt_AssetHolder_Set08(obj->m_assetHolder, a, b);
            }
    } else {
        for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            GraphExt_AssetHolder_Set08(obj->m_assetHolder, a, b);
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupParam08(handle, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035c3b0
int32_t SoundEngineGraph::SetGroupAsset(uint32_t handle, uint32_t assetId) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupAsset(0, assetId, -59);
        return -59;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupAsset(handle, assetId, -59);
        return -59;
    }
    GraphTempAssetTree tempTree;
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupAsset(handle, assetId, -60);
            return -60;
        }
        if (assetId != 0) {
            ScopedSRWWriteLockGraph wlock(m_srw0);
            GraphMultiNode* asset = GraphExt_FindAssetBank(m_tree528, assetId, m_bankRefs5d8);
            if (asset == NULL) {
                if (m_meterCb) m_meterCb->OnSetGroupAsset(handle, assetId, -1);
                return -1;
            }
            for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                GraphMultiNode* old = GraphExt_AssetHolder_SetAsset(obj->m_assetHolder, asset);
                if (old != NULL) {
                    GraphExt_RemoveAssetFromTree(m_tree528, old);
                    GraphExt_InsertTempAsset(&tempTree, old, true);
                }
            }
        } else {
            for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                GraphMultiNode* old = GraphExt_AssetHolder_SetAsset(obj->m_assetHolder, NULL);
                if (old != NULL) {
                    DirectSRWWriteLock wlock(m_srw0);
                    GraphExt_RemoveAssetFromTree(m_tree528, old);
                    GraphExt_InsertTempAsset(&tempTree, old, true);
                }
            }
        }
    } else {
        if (assetId != 0) {
            ScopedSRWWriteLockGraph wlock(m_srw0);
            GraphMultiNode* asset = GraphExt_FindAssetBank(m_tree528, assetId, m_bankRefs5d8);
            if (asset == NULL) {
                if (m_meterCb) m_meterCb->OnSetGroupAsset(handle, assetId, -1);
                return -1;
            }
            for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                GraphMultiNode* old = GraphExt_AssetHolder_SetAsset(obj->m_assetHolder, asset);
                if (old != NULL) {
                    GraphExt_RemoveAssetFromTree(m_tree528, old);
                    GraphExt_InsertTempAsset(&tempTree, old, true);
                }
            }
        } else {
            for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                GraphMultiNode* old = GraphExt_AssetHolder_SetAsset(obj->m_assetHolder, NULL);
                if (old != NULL) {
                    DirectSRWWriteLock wlock(m_srw0);
                    GraphExt_RemoveAssetFromTree(m_tree528, old);
                    GraphExt_InsertTempAsset(&tempTree, old, true);
                }
            }
        }
    }
    while (tempTree.m_root != NULL) {
        GraphMultiNode* root = tempTree.m_root;
        uint32_t key = root->m_key;
        GraphMultiNode* parent = NULL;
        GraphMultiNode* cur = root;
        while (cur != NULL) {
            if (cur->m_key == key) {
                GraphMultiNode* dup = cur;
                while (dup != NULL) {
                    if (dup == root) {
                        GraphExt_RemoveTempAsset(&tempTree, parent, cur, dup);
                        break;
                    }
                    dup = dup->m_dupNext;
                }
                break;
            }
            parent = cur;
            if (cur->m_key > key) cur = cur->m_left;
            else cur = cur->m_right;
        }
        GraphExt_ReleaseAsset(this, root);
    }
    if (m_meterCb) m_meterCb->OnSetGroupAsset(handle, assetId, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035c9b0
int32_t SoundEngineGraph::SetGroupParam04(uint32_t handle, float a, float b) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupParam04(0, a, b, -59);
        return -59;
    }
    if (IsNaNF(a) || !(a >= -1.0f && a <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupParam04(handle, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupParam04(handle, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupParam04(handle, a, b, -59);
        return -59;
    }
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupParam04(handle, a, b, -60);
            return -60;
        }
            for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                GraphExt_AssetHolder_Set04(obj->m_assetHolder, a, b);
            }
    } else {
        for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            GraphExt_AssetHolder_Set04(obj->m_assetHolder, a, b);
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupParam04(handle, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035cc70
int32_t SoundEngineGraph::SetGroupParam400(uint32_t handle, float val, bool flag) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupParam400(0, val, flag, -59);
        return -59;
    }
    if (IsNaNF(val) || !(val >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupParam400(handle, val, flag, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupParam400(handle, val, flag, -59);
        return -59;
    }
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupParam400(handle, val, flag, -60);
            return -60;
        }
            for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                GraphExt_AssetHolder_Set400(obj->m_assetHolder, val, flag);
            }
    } else {
        for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            GraphExt_AssetHolder_Set400(obj->m_assetHolder, val, flag);
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupParam400(handle, val, flag, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035cea0
int32_t SoundEngineGraph::SetGroupVirtual10(uint32_t handle, uint32_t idx, float val) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupVirtual10(0, idx, val, -59);
        return -59;
    }
    if (IsNaNF(val)) {
        if (m_meterCb) m_meterCb->OnSetGroupVirtual10(handle, idx, val, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupVirtual10(handle, idx, val, -59);
        return -59;
    }
    {
        ScopedSRWReadLock rlock(m_srw2);
        if (grp->m_bankKey != 0) {
            GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
            if (entry == NULL) {
                if (m_meterCb) m_meterCb->OnSetGroupVirtual10(handle, idx, val, -60);
                return -60;
            }
            for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                ((GraphSoundObj*)it->m_obj)->SetVirtual10(idx, val);
            }
        } else {
            for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
                ((GraphSoundObj*)it->m_obj)->SetVirtual10(idx, val);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupVirtual10(handle, idx, val, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035d140
int32_t SoundEngineGraph::SetGroupStreamParam4(uint32_t handle, uint32_t a, uint32_t b) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupStreamParam4(0, a, b, -59);
        return -59;
    }
    if (a == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupStreamParam4(handle, 0, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupStreamParam4(handle, a, b, -59);
        return -59;
    }
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupStreamParam4(handle, a, b, -60);
            return -60;
        }
            for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                if (obj->m_type == 4) {
                    GraphExt_Stream_SetParam4((char*)obj - 0x48, a, b);
                }
            }
    } else {
        for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            if (obj->m_type == 4) {
                GraphExt_Stream_SetParam4((char*)obj - 0x48, a, b);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupStreamParam4(handle, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035d350
int32_t SoundEngineGraph::SetGroupTrackGain(uint32_t handle, uint32_t idx, float val, float time) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupTrackGain(0, idx, val, time, -59);
        return -59;
    }
    if (idx >= 8) {
        if (m_meterCb) m_meterCb->OnSetGroupTrackGain(handle, idx, val, time, -1);
        return -1;
    }
    if (IsNaNF(val) || !(val >= 0.0f && val <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupTrackGain(handle, idx, val, time, -1);
        return -1;
    }
    if (IsNaNF(time) || !(time >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetGroupTrackGain(handle, idx, val, time, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupTrackGain(handle, idx, val, time, -59);
        return -59;
    }
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupTrackGain(handle, idx, val, time, -60);
            return -60;
        }
            for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
                GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
                switch (obj->m_type) {
                case 2:
                    GraphExt_Mem_SetTrackGain((char*)obj - 0x48, idx, val, time);
                    break;
                case 4:
                    GraphExt_Stream_SetTrackGain((char*)obj - 0x48, idx, val, time);
                    break;
                }
            }
    } else {
        for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            switch (obj->m_type) {
            case 2:
                GraphExt_Mem_SetTrackGain((char*)obj - 0x48, idx, val, time);
                break;
            case 4:
                GraphExt_Stream_SetTrackGain((char*)obj - 0x48, idx, val, time);
                break;
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupTrackGain(handle, idx, val, time, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035d6d0
int32_t SoundEngineGraph::SetGroupTrackGains(uint32_t handle, uint32_t count, const uint32_t* idxs, const float* vals, const float* times) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupTrackGains(0, count, idxs, vals, times, -59);
        return -59;
    }
    if (idxs == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupTrackGains(handle, count, NULL, vals, times, -1);
        return -1;
    }
    if (vals == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupTrackGains(handle, count, idxs, NULL, times, -1);
        return -1;
    }
    uint32_t seenMask = 0;
    for (uint32_t i = 0; i < count; ++i) {
        if (idxs[i] >= 8 || IsNaNF(vals[i]) || !(vals[i] >= 0.0f && vals[i] <= 1.0f) ||
            (times != NULL && (IsNaNF(times[i]) || !(times[i] >= 0.0f))) ||
            (seenMask & (1u << idxs[i])) != 0) {
            if (m_meterCb) m_meterCb->OnSetGroupTrackGains(handle, count, idxs, vals, times, -1);
            return -1;
        }
        seenMask |= (1u << idxs[i]);
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupTrackGains(handle, count, idxs, vals, times, -59);
        return -59;
    }
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupTrackGains(handle, count, idxs, vals, times, -60);
            return -60;
        }
        for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            switch (obj->m_type) {
            case 2:
                GraphExt_Mem_SetTrackGains((char*)obj - 0x48, count, idxs, vals, times);
                break;
            case 4:
                GraphExt_Stream_SetTrackGains((char*)obj - 0x48, count, idxs, vals, times);
                break;
            }
        }
    } else {
        for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            switch (obj->m_type) {
            case 2:
                GraphExt_Mem_SetTrackGains((char*)obj - 0x48, count, idxs, vals, times);
                break;
            case 4:
                GraphExt_Stream_SetTrackGains((char*)obj - 0x48, count, idxs, vals, times);
                break;
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupTrackGains(handle, count, idxs, vals, times, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035db30
int32_t SoundEngineGraph::SetGroupPtr80(uint32_t handle, void* ptr) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetGroupPtr80(0, ptr, -59);
        return -59;
    }
    ScopedLock lock(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnSetGroupPtr80(handle, ptr, -59);
        return -59;
    }
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnSetGroupPtr80(handle, ptr, -60);
            return -60;
        }
        for (GraphListLink* it = entry->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            GraphExt_AssetHolder_Set80(obj->m_assetHolder, ptr);
        }
    } else {
        for (GraphListLink* it = grp->m_listHead; it != NULL; it = it->m_next) {
            GraphSoundObj* obj = (GraphSoundObj*)it->m_obj;
            GraphExt_AssetHolder_Set80(obj->m_assetHolder, ptr);
        }
    }
    if (m_meterCb) m_meterCb->OnSetGroupPtr80(handle, ptr, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035dd20
int32_t SoundEngineGraph::SetBusParams(uint32_t id, uint32_t mask, const GraphBusParam* param) {
    if ((mask & 1) && (IsNaNF(param->f00) || param->f00 <= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetBusParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 2) && (IsNaNF(param->f04) || param->f04 <= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetBusParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 4) && (IsNaNF(param->f08) || param->f08 < 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetBusParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 8) && (IsNaNF(param->f0c) || param->f0c <= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetBusParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 0x10) && (IsNaNF(param->f10) || param->f10 <= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetBusParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 0x20) && (IsNaNF(param->f14) || param->f14 < 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetBusParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 0x40) && (IsNaNF(param->f18) || !(param->f18 >= 0.0f && param->f18 <= 1.0f))) {
        if (m_meterCb) m_meterCb->OnSetBusParams(id, mask, param, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    for (uint32_t i = 0; i < m_busCount478; ++i) {
        GraphBusEntry* found = &m_busArr470[i];
        if (found->m_id == id) {
            if ((mask & 1) && found->m_f3c != param->f00) { found->m_f3c = param->f00; found->m_dirty = 1; }
            if ((mask & 2) && found->m_f40 != param->f04) { found->m_f40 = param->f04; found->m_dirty = 1; }
            if ((mask & 4) && found->m_f44 != param->f08) { found->m_f44 = param->f08; found->m_dirty = 1; }
            if ((mask & 8) && found->m_f48 != param->f0c) { found->m_f48 = param->f0c; found->m_dirty = 1; }
            if ((mask & 0x10) && found->m_f4c != param->f10) { found->m_f4c = param->f10; found->m_dirty = 1; }
            if ((mask & 0x20) && found->m_f50 != param->f14) { found->m_f50 = param->f14; found->m_dirty = 1; }
            if ((mask & 0x40) && found->m_f54 != param->f18) { found->m_f54 = param->f18; found->m_dirty = 1; }
            if ((mask & 0x80) && found->m_u58 != param->u1c) { found->m_u58 = param->u1c; found->m_dirty = 1; }
            if (m_meterCb) m_meterCb->OnSetBusParams(id, mask, param, 0);
            return 0;
        }
    }
    if (m_meterCb) m_meterCb->OnSetBusParams(id, mask, param, -60);
    return -60;
}

static __forceinline void SetGraphFloat(float& dst, float val) {
    dst = val;
}

// FUNCTION: KTSL2 0x14035e200
int32_t SoundEngineGraph::SetSubObj390Params(uint32_t idx, uint32_t mask, const GraphSpatialParam* param) {
    if ((mask & 1) && (IsNaNF(param->v0[0]) || IsNaNF(param->v0[1]) || IsNaNF(param->v0[2]))) {
        if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
        return -1;
    }
    if (mask & 2) {
        if (IsNaNF(param->v1[0]) || IsNaNF(param->v1[1]) || IsNaNF(param->v1[2])) {
            if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
            return -1;
        }
        if (param->v1[0] == 0.0f && param->v1[1] == 0.0f && param->v1[2] == 0.0f) {
            if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
            return -1;
        }
    }
    if (mask & 4) {
        if (IsNaNF(param->v2[0]) || IsNaNF(param->v2[1]) || IsNaNF(param->v2[2])) {
            if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
            return -1;
        }
        if (param->v2[0] == 0.0f && param->v2[1] == 0.0f && param->v2[2] == 0.0f) {
            if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
            return -1;
        }
    }
    if ((mask & 8) && (IsNaNF(param->v3[0]) || IsNaNF(param->v3[1]) || IsNaNF(param->v3[2]))) {
        if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
        return -1;
    }
    if ((mask & 0x10) && (IsNaNF(param->v4[0]) || IsNaNF(param->v4[1]) || IsNaNF(param->v4[2]))) {
        if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
        return -1;
    }
    if ((mask & 0x20) && (IsNaNF(param->f50) || !(param->f50 >= 1e-6f && param->f50 <= 1000000.0f))) {
        if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
        return -1;
    }
    if ((mask & 0x40) && (IsNaNF(param->f54) || !(param->f54 >= 0.0f && param->f54 <= 10.0f))) {
        if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
        return -1;
    }
    if ((mask & 0x80) && (IsNaNF(param->f58) || !(param->f58 >= 0.0f && param->f58 <= 10.0f))) {
        if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
        return -1;
    }
    if ((mask & 0x200) && IsNaNF(param->f60)) {
        if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
        return -1;
    }
    if ((mask & 0x400) && (IsNaNF(param->f64) || !(param->f64 >= 0.0f && param->f64 <= 10.0f))) {
        if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    if (idx >= m_subObjCount398) {
        if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, -58);
        return -58;
    }
    GraphSubObj390* obj = &m_subObjs390[idx];
    if (mask & 1) obj->m_vec00 = _mm_set_ps(1.0f, param->v0[2], param->v0[1], param->v0[0]);
    if (mask & 2) _mm_store_si128((__m128i*)&obj->m_vec10, _mm_castps_si128(_mm_set_ps(0.0f, param->v1[2], param->v1[1], param->v1[0])));
    if (mask & 4) _mm_store_si128((__m128i*)&obj->m_vec20, _mm_castps_si128(_mm_set_ps(0.0f, param->v2[2], param->v2[1], param->v2[0])));
    if (mask & 8) _mm_store_si128((__m128i*)&obj->m_vec30, _mm_castps_si128(_mm_set_ps(0.0f, param->v3[2], param->v3[1], param->v3[0])));
    if (mask & 0x10) _mm_store_si128((__m128i*)&obj->m_vec40, _mm_castps_si128(_mm_set_ps(0.0f, param->v4[2], param->v4[1], param->v4[0])));
    if (mask & 0x20) SetGraphFloat(obj->m_f50, param->f50);
    if (mask & 0x40) SetGraphFloat(obj->m_f54, param->f54);
    if (mask & 0x80) SetGraphFloat(obj->m_f5c, param->f58);
    if (mask & 0x100) obj->m_u60 = param->u5c;
    if (mask & 0x200) SetGraphFloat(obj->m_f64, param->f60);
    if (mask & 0x400) SetGraphFloat(obj->m_f58, param->f64);
    if (m_meterCb) m_meterCb->OnSetSubObj390Params(idx, mask, param, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035e9e0
int32_t SoundEngineGraph::SetEngineFloatsA84(float a, float b) {
    ScopedLock lock(m_lock0);
    if (IsNaNF(a) || a < 0.0f || a > 1.0f) {
        if (m_meterCb) m_meterCb->OnSetEngineFloatsA84(a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || b < 0.0f || b > 1.0f) {
        if (m_meterCb) m_meterCb->OnSetEngineFloatsA84(a, b, -1);
        return -1;
    }
    m_fa84 = a;
    m_fa88 = b;
    if (m_meterCb) m_meterCb->OnSetEngineFloatsA84(a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035eb60
int32_t SoundEngineGraph::SetEmitterParams(uint32_t id, uint32_t mask, const GraphEmitterParam* param) {
    if ((mask & 2) && (IsNaNF(param->f04) || !(param->f04 >= 0.0f && param->f04 <= 1.0f))) {
        if (m_meterCb) m_meterCb->OnSetEmitterParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 4) && (IsNaNF(param->f08) || !(param->f08 == 0.0f || param->f08 >= 20.0f || param->f08 <= 23500.0f))) {
        if (m_meterCb) m_meterCb->OnSetEmitterParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 8) && (IsNaNF(param->f0c) || param->f0c < 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetEmitterParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 0x10) && (IsNaNF(param->v10[0]) || IsNaNF(param->v10[1]) || IsNaNF(param->v10[2]))) {
        if (m_meterCb) m_meterCb->OnSetEmitterParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 0x20) && (IsNaNF(param->v20[0]) || IsNaNF(param->v20[1]) || IsNaNF(param->v20[2]))) {
        if (m_meterCb) m_meterCb->OnSetEmitterParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 0x40) && (IsNaNF(param->v30[0]) || IsNaNF(param->v30[1]) || IsNaNF(param->v30[2]))) {
        if (m_meterCb) m_meterCb->OnSetEmitterParams(id, mask, param, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphEmitterNode* node = m_emitRoot;
    while (node != NULL) {
        if (node->m_key == id) break;
        if (id < node->m_key) node = node->m_left;
        else node = node->m_right;
    }
    if (node == NULL) {
        if (m_meterCb) m_meterCb->OnSetEmitterParams(id, mask, param, -59);
        return -59;
    }
    if (node->m_active180 == 0) {
        if (m_meterCb) m_meterCb->OnSetEmitterParams(id, mask, param, -59);
        return -59;
    }
    if (mask & 1) { uint32_t u = param->u00; node->m_dirty50 |= 4; node->m_val58 = u; }
    if (mask & 2) { float f = param->f04; node->m_dirty50 |= 8; node->m_val5c = f; }
    if (mask & 4) { float f = param->f08; node->m_dirty50 |= 0x10; node->m_val60 = f; }
    if (mask & 8) { float f = param->f0c; node->m_dirty50 |= 0x20; node->m_val64 = f; }
    if (mask & 0x10) {
        __m128 cur = _mm_load_ps((const float*)&node->m_vec70);
        __m128 v = _mm_set_ps(1.0f, param->v10[2], param->v10[1], param->v10[0]);
        if (_mm_movemask_ps(_mm_cmpeq_ps(v, cur)) != 0xf) {
            node->m_dirty50 |= 0x40;
            _mm_store_si128((__m128i*)&node->m_vec70, _mm_castps_si128(v));
        }
    }
    if (mask & 0x20) {
        __m128 cur = _mm_load_ps((const float*)&node->m_vec80);
        __m128 v = _mm_set_ps(0.0f, param->v20[2], param->v20[1], param->v20[0]);
        if (_mm_movemask_ps(_mm_cmpeq_ps(v, cur)) != 0xf) {
            node->m_dirty50 |= 0x80;
            _mm_store_si128((__m128i*)&node->m_vec80, _mm_castps_si128(v));
        }
    }
    if (mask & 0x40) {
        __m128 cur = _mm_load_ps((const float*)&node->m_vec90);
        __m128 v = _mm_set_ps(1.0f, param->v30[2], param->v30[1], param->v30[0]);
        if (_mm_movemask_ps(_mm_cmpeq_ps(v, cur)) != 0xf) {
            node->m_dirty50 |= 0x100;
            _mm_store_si128((__m128i*)&node->m_vec90, _mm_castps_si128(v));
        }
    }
    if (m_meterCb) m_meterCb->OnSetEmitterParams(id, mask, param, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035f7a0
void ApplyEmitterParamsTree(GraphEmitterNode* node, uint32_t a, uint32_t b, uint32_t mask, const GraphEmitterParam* param) {
        if (node->m_active180 != 0 && GraphExt_CheckEmitterMatch(node, a, b)) {
            if (mask & 1) { uint32_t u = param->u00; node->m_dirty50 |= 4; node->m_val58 = u; }
            if (mask & 2) { float f = param->f04; node->m_dirty50 |= 8; node->m_val5c = f; }
            if (mask & 4) { float f = param->f08; node->m_dirty50 |= 0x10; node->m_val60 = f; }
            if (mask & 8) { float f = param->f0c; node->m_dirty50 |= 0x20; node->m_val64 = f; }
            if (mask & 0x10) {
                __m128 v = _mm_set_ps(1.0f, param->v10[2], param->v10[1], param->v10[0]);
                if (_mm_movemask_ps(_mm_cmpeq_ps(v, node->m_vec70)) != 0xf) {
                    node->m_dirty50 |= 0x40;
                    _mm_store_si128((__m128i*)&node->m_vec70, _mm_castps_si128(v));
                }
            }
            if (mask & 0x20) {
                __m128 v = _mm_set_ps(0.0f, param->v20[2], param->v20[1], param->v20[0]);
                if (_mm_movemask_ps(_mm_cmpeq_ps(v, node->m_vec80)) != 0xf) {
                    node->m_dirty50 |= 0x80;
                    _mm_store_si128((__m128i*)&node->m_vec80, _mm_castps_si128(v));
                }
            }
            if (mask & 0x40) {
                __m128 v = _mm_set_ps(1.0f, param->v30[2], param->v30[1], param->v30[0]);
                if (_mm_movemask_ps(_mm_cmpeq_ps(v, node->m_vec90)) != 0xf) {
                    node->m_dirty50 |= 0x100;
                    _mm_store_si128((__m128i*)&node->m_vec90, _mm_castps_si128(v));
                }
            }
        }
    if (node->m_left != NULL) {
        ApplyEmitterParamsTree(node->m_left, a, b, mask, param);
    }
    if (node->m_right != NULL) {
        ApplyEmitterParamsTree(node->m_right, a, b, mask, param);
    }
}

// FUNCTION: KTSL2 0x14035f140
int32_t SoundEngineGraph::SetAllEmitterParams(uint32_t a, uint32_t b, uint32_t mask, const GraphEmitterParam* param) {
    if ((mask & 2) && (IsNaNF(param->f04) || !(param->f04 >= 0.0f && param->f04 <= 1.0f))) {
        if (m_meterCb) m_meterCb->OnSetAllEmitterParams(a, b, mask, param, -1);
        return -1;
    }
    if ((mask & 4) && (IsNaNF(param->f08) || !(param->f08 == 0.0f || param->f08 >= 20.0f || param->f08 <= 23500.0f))) {
        if (m_meterCb) m_meterCb->OnSetAllEmitterParams(a, b, mask, param, -1);
        return -1;
    }
    if ((mask & 8) && (IsNaNF(param->f0c) || param->f0c < 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllEmitterParams(a, b, mask, param, -1);
        return -1;
    }
    if ((mask & 0x10) && (IsNaNF(param->v10[0]) || IsNaNF(param->v10[1]) || IsNaNF(param->v10[2]))) {
        if (m_meterCb) m_meterCb->OnSetAllEmitterParams(a, b, mask, param, -1);
        return -1;
    }
    if ((mask & 0x20) && (IsNaNF(param->v20[0]) || IsNaNF(param->v20[1]) || IsNaNF(param->v20[2]))) {
        if (m_meterCb) m_meterCb->OnSetAllEmitterParams(a, b, mask, param, -1);
        return -1;
    }
    if ((mask & 0x40) && (IsNaNF(param->v30[0]) || IsNaNF(param->v30[1]) || IsNaNF(param->v30[2]))) {
        if (m_meterCb) m_meterCb->OnSetAllEmitterParams(a, b, mask, param, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    if (m_emitRoot != NULL) {
        ApplyEmitterParamsTree(m_emitRoot, a, b, mask, param);
    }
    if (m_meterCb) m_meterCb->OnSetAllEmitterParams(a, b, mask, param, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035f520
int32_t SoundEngineGraph::SetEngineFloatA8C(float val) {
    if (IsNaNF(val) || !(val >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetEngineFloatA8C(val, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    m_fa8c = val;
    long samples = (!(0.0f >= val) && m_sampleRate208 != 0) ? (long)((float)m_sampleRate208 * val) : 0;
    _InterlockedExchange(&m_la90, samples);
    if (m_meterCb) m_meterCb->OnSetEngineFloatA8C(val, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14035f630
int32_t SoundEngineGraph::SetEngineParams9F4(float a, uint32_t b, uint32_t c) {
    ScopedLock lock(m_lock0);
    int32_t res = -1;
    if (IsNaNF(a)) {
        if (m_meterCb) m_meterCb->OnSetEngineParams9F4(a, b, c, res);
        return res;
    }
    if (a > 0.0f && (b < 1 || c < 1)) {
        if (m_meterCb) m_meterCb->OnSetEngineParams9F4(a, b, c, res);
        return res;
    }
    {
        ScopedLock lock1(m_lock1);
        m_f9f4 = a;
        if (a > 0.0f) {
            m_u9f8 = b;
            m_u9fc = c;
        }
    }
    res = 0;
    if (m_meterCb) m_meterCb->OnSetEngineParams9F4(a, b, c, res);
    return res;
}

// FUNCTION: KTSL2 0x14035f9d0
void ApplyListenerParamsTree(GraphListenerNode* node, uint32_t a, uint32_t b, uint32_t mask, const GraphListenerParam* param) {
        if (node->m_active140 != 0 && GraphExt_CheckListenerMatch(node, a, b)) {
            if (mask & 1) { float f = param->f00; node->m_dirty60 |= 4; node->m_val68 = f; }
            if (mask & 2) { float f = param->f04; node->m_dirty60 |= 8; node->m_val6c = f; }
            if (mask & 4) {
                __m128 v = _mm_set_ps(1.0f, param->v10[2], param->v10[1], param->v10[0]);
                if (_mm_movemask_ps(_mm_cmpeq_ps(v, node->m_vec70)) != 0xf) {
                    node->m_dirty60 |= 0x10;
                    _mm_store_si128((__m128i*)&node->m_vec70, _mm_castps_si128(v));
                }
            }
            if (mask & 8) {
                __m128 v = _mm_set_ps(0.0f, param->v20[2], param->v20[1], param->v20[0]);
                if (_mm_movemask_ps(_mm_cmpeq_ps(v, node->m_vec80)) != 0xf) {
                    node->m_dirty60 |= 0x20;
                    _mm_store_si128((__m128i*)&node->m_vec80, _mm_castps_si128(v));
                }
            }
            if (mask & 0x10) {
                __m128 v = _mm_set_ps(1.0f, param->v30[2], param->v30[1], param->v30[0]);
                if (_mm_movemask_ps(_mm_cmpeq_ps(v, node->m_vec90)) != 0xf) {
                    node->m_dirty60 |= 0x40;
                    _mm_store_si128((__m128i*)&node->m_vec90, _mm_castps_si128(v));
                }
            }
        }
    if (node->m_left != NULL) {
        ApplyListenerParamsTree(node->m_left, a, b, mask, param);
    }
    if (node->m_right != NULL) {
        ApplyListenerParamsTree(node->m_right, a, b, mask, param);
    }
}

// FUNCTION: KTSL2 0x14035fbd0
int32_t SoundEngineGraph::SetListenerParams(uint32_t id, uint32_t mask, const GraphListenerParam* param) {
    if ((mask & 1) && (IsNaNF(param->f00) || !(param->f00 >= 0.0f && param->f00 <= 1.0f))) {
        if (m_meterCb) m_meterCb->OnSetListenerParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 2) && IsNaNF(param->f04)) {
        if (m_meterCb) m_meterCb->OnSetListenerParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 4) && (IsNaNF(param->v10[0]) || IsNaNF(param->v10[1]) || IsNaNF(param->v10[2]))) {
        if (m_meterCb) m_meterCb->OnSetListenerParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 8) && (IsNaNF(param->v20[0]) || IsNaNF(param->v20[1]) || IsNaNF(param->v20[2]))) {
        if (m_meterCb) m_meterCb->OnSetListenerParams(id, mask, param, -1);
        return -1;
    }
    if ((mask & 0x10) && (IsNaNF(param->v30[0]) || IsNaNF(param->v30[1]) || IsNaNF(param->v30[2]))) {
        if (m_meterCb) m_meterCb->OnSetListenerParams(id, mask, param, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphListenerNode* node = m_lisRoot;
    while (node != NULL) {
        if (node->m_key == id) break;
        if (id < node->m_key) node = node->m_left;
        else node = node->m_right;
    }
    if (node == NULL) {
        if (m_meterCb) m_meterCb->OnSetListenerParams(id, mask, param, -59);
        return -59;
    }
    if (node->m_active140 == 0) {
        if (m_meterCb) m_meterCb->OnSetListenerParams(id, mask, param, -59);
        return -59;
    }
    if (mask & 1) { float f = param->f00; node->m_dirty60 |= 4; node->m_val68 = f; }
    if (mask & 2) { float f = param->f04; node->m_dirty60 |= 8; node->m_val6c = f; }
    if (mask & 4) {
        __m128 cur = _mm_load_ps((const float*)&node->m_vec70);
        __m128 v = _mm_set_ps(1.0f, param->v10[2], param->v10[1], param->v10[0]);
        if (_mm_movemask_ps(_mm_cmpeq_ps(v, cur)) != 0xf) {
            node->m_dirty60 |= 0x10;
            _mm_store_si128((__m128i*)&node->m_vec70, _mm_castps_si128(v));
        }
    }
    if (mask & 8) {
        __m128 cur = _mm_load_ps((const float*)&node->m_vec80);
        __m128 v = _mm_set_ps(0.0f, param->v20[2], param->v20[1], param->v20[0]);
        if (_mm_movemask_ps(_mm_cmpeq_ps(v, cur)) != 0xf) {
            node->m_dirty60 |= 0x20;
            _mm_store_si128((__m128i*)&node->m_vec80, _mm_castps_si128(v));
        }
    }
    if (mask & 0x10) {
        __m128 cur = _mm_load_ps((const float*)&node->m_vec90);
        __m128 v = _mm_set_ps(1.0f, param->v30[2], param->v30[1], param->v30[0]);
        if (_mm_movemask_ps(_mm_cmpeq_ps(v, cur)) != 0xf) {
            node->m_dirty60 |= 0x40;
            _mm_store_si128((__m128i*)&node->m_vec90, _mm_castps_si128(v));
        }
    }
    if (m_meterCb) m_meterCb->OnSetListenerParams(id, mask, param, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140360110
int32_t SoundEngineGraph::SetAllListenerParams(uint32_t a, uint32_t b, uint32_t mask, const GraphListenerParam* param) {
    if ((mask & 1) && (IsNaNF(param->f00) || !(param->f00 >= 0.0f && param->f00 <= 1.0f))) {
        if (m_meterCb) m_meterCb->OnSetAllListenerParams(a, b, mask, param, -1);
        return -1;
    }
    if ((mask & 2) && IsNaNF(param->f04)) {
        if (m_meterCb) m_meterCb->OnSetAllListenerParams(a, b, mask, param, -1);
        return -1;
    }
    if ((mask & 4) && (IsNaNF(param->v10[0]) || IsNaNF(param->v10[1]) || IsNaNF(param->v10[2]))) {
        if (m_meterCb) m_meterCb->OnSetAllListenerParams(a, b, mask, param, -1);
        return -1;
    }
    if ((mask & 8) && (IsNaNF(param->v20[0]) || IsNaNF(param->v20[1]) || IsNaNF(param->v20[2]))) {
        if (m_meterCb) m_meterCb->OnSetAllListenerParams(a, b, mask, param, -1);
        return -1;
    }
    if ((mask & 0x10) && (IsNaNF(param->v30[0]) || IsNaNF(param->v30[1]) || IsNaNF(param->v30[2]))) {
        if (m_meterCb) m_meterCb->OnSetAllListenerParams(a, b, mask, param, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    if (m_lisRoot != NULL) {
        ApplyListenerParamsTree(m_lisRoot, a, b, mask, param);
    }
    if (m_meterCb) m_meterCb->OnSetAllListenerParams(a, b, mask, param, 0);
    return 0;
}

// FUNCTION: KTSL2 0x1403604b0
void SoundEngineGraph::SetEngineU1E8(uint32_t val) {
    ScopedLock lock(m_lock0);
    m_f1e8 = val;
    if (m_meterCb) m_meterCb->OnSetEngineU1E8(val);
}

// ============================================================================
// SoundEngineGraph Group B (0x140360540..0x14036baf0, 28 functions)
// ============================================================================

// FUNCTION: KTSL2 0x140360540
int32_t SoundEngineGraph::SetSoundSub278(uint32_t handle, uint32_t subHandle) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278(0, subHandle, -59);
        return -59;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278(handle, subHandle, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278(handle, subHandle, -59);
        return -59;
    }
    {
        ScopedSRWWriteLockGraph wlock(m_srw3);
        GraphSub278Node* target = NULL;
        if (subHandle != 0) {
            target = m_tree888Root;
            while (target != NULL) {
                if (target->m_key == subHandle) break;
                if (subHandle < target->m_key) target = target->m_left;
                else target = target->m_right;
            }
            if (target == NULL) {
                if (m_meterCb) m_meterCb->OnSetSoundSub278(handle, subHandle, -59);
                return -59;
            }
            if (!target->IsAlive()) {
                if (m_meterCb) m_meterCb->OnSetSoundSub278(handle, subHandle, -59);
                return -59;
            }
        }
        GraphSub278Node* old;
        {
            ScopedLock lock2(m_lock2);
            old = GraphExt_AssetHolder_SetSub278(obj->m_assetHolder, target);
        }
        if (old != NULL) {
            GraphExt_RemoveSub278FromTree(&m_tree888Vtbl, old);
            GraphExt_ReleaseSub278(this, old);
        }
    }
    if (m_meterCb) m_meterCb->OnSetSoundSub278(handle, subHandle, 0);
    return 0;
}

// FUNCTION: KTSL2 0x1403607f0
int32_t SoundEngineGraph::SetAllSoundSub278(int32_t op, uint32_t tag, uint32_t subHandle) {
    ScopedLock lock(m_lock0);
    {
        GraphSub278List toDelete;
        {
            ScopedSRWReadLock rlock(m_srw2);
            GraphSub278Node* target = NULL;
            if (subHandle != 0) {
                target = m_tree888Root;
                while (target != NULL) {
                    if (target->m_key == subHandle) break;
                    if (subHandle < target->m_key) target = target->m_left;
                    else target = target->m_right;
                }
                if (target == NULL) {
                    if (m_meterCb) m_meterCb->OnSetAllSoundSub278(op, tag, subHandle, -59);
                    return -59;
                }
                if (!target->IsAlive()) {
                    if (m_meterCb) m_meterCb->OnSetAllSoundSub278(op, tag, subHandle, -59);
                    return -59;
                }
            }
            ScopedLock lock2(m_lock2);
            for (GraphSoundInstance* it = m_sfxList0; it != NULL; it = it->m_next) {
                if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                    GraphSub278Node* old = GraphExt_AssetHolder_SetSub278(it->m_assetHolder, target);
                    if (old != NULL) toDelete.PushBackRaw(old);
                }
            }
            for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
                if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                    GraphSub278Node* old = GraphExt_AssetHolder_SetSub278(it->m_assetHolder, target);
                    if (old != NULL) toDelete.PushBackRaw(old);
                }
            }
            for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
                if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                    GraphSub278Node* old = GraphExt_AssetHolder_SetSub278(it->m_assetHolder, target);
                    if (old != NULL) toDelete.PushBackRaw(old);
                }
            }
            for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
                if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                    GraphSub278Node* old = GraphExt_AssetHolder_SetSub278(it->m_assetHolder, target);
                    if (old != NULL) toDelete.PushBackRaw(old);
                }
            }
            for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
                if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                    GraphSub278Node* old = GraphExt_AssetHolder_SetSub278(it->m_assetHolder, target);
                    if (old != NULL) toDelete.PushBackRaw(old);
                }
            }
            for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
                if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                    GraphSub278Node* old = GraphExt_AssetHolder_SetSub278(it->m_assetHolder, target);
                    if (old != NULL) toDelete.PushBackRaw(old);
                }
            }
        }
        for (GraphSub278Node* del = toDelete.PopFrontRaw(); del != NULL; del = toDelete.PopFrontRaw()) {
            ScopedSRWWriteLockGraph wlock(m_srw3);
            GraphExt_RemoveSub278FromTree(&m_tree888Vtbl, del);
            wlock.Unlock();
            if (m_meterCb) m_meterCb->OnDeleteSub278(del->m_key);
            del->~GraphSub278Node();
            if (m_meterCb) {
                GraphExt_FreeWithCb(this, del);
            } else {
                m_alloc1->Free(del);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundSub278(op, tag, subHandle, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140361250
int32_t SoundEngineGraph::SetSoundSub278Params(uint32_t handle, uint32_t mask, const GraphSub278Param* param) {
    if ((mask & 1) && (IsNaNF(param->v0[0]) || IsNaNF(param->v0[1]) || IsNaNF(param->v0[2]))) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278Params(handle, mask, param, -1);
        return -1;
    }
    if ((mask & 2) && (IsNaNF(param->v1[0]) || IsNaNF(param->v1[1]) || IsNaNF(param->v1[2]))) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278Params(handle, mask, param, -1);
        return -1;
    }
    if ((mask & 4) && (IsNaNF(param->v2[0]) || IsNaNF(param->v2[1]) || IsNaNF(param->v2[2]))) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278Params(handle, mask, param, -1);
        return -1;
    }
    if ((mask & 8) && (IsNaNF(param->v3[0]) || IsNaNF(param->v3[1]) || IsNaNF(param->v3[2]))) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278Params(handle, mask, param, -1);
        return -1;
    }
    if ((mask & 0x10) && IsNaNF(param->f40)) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278Params(handle, mask, param, -1);
        return -1;
    }
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278Params(0, mask, param, -59);
        return -59;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278Params(handle, mask, param, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278Params(handle, mask, param, -59);
        return -59;
    }
    GraphSub278Node* sub = obj->m_sub278;
    if (sub == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundSub278Params(handle, mask, param, -61);
        return -61;
    }
    ApplySub278Params<1>(sub, mask, param);
    if (m_meterCb) m_meterCb->OnSetSoundSub278Params(handle, mask, param, 0);
    return 0;
}

static inline void GraphUnlockShared(SRWLOCK* lock) noexcept {
    SRWLock_UnlockShared(lock);
}

// FUNCTION: KTSL2 0x140361810
int32_t SoundEngineGraph::SetAllSoundSub278Params(int32_t op, uint32_t tag, uint32_t mask, const GraphSub278Param* param) {
    if ((mask & 1) && (IsNaNF(param->v0[0]) || IsNaNF(param->v0[1]) || IsNaNF(param->v0[2]))) {
        if (m_meterCb) m_meterCb->OnSetAllSoundSub278Params(op, tag, mask, param, -1);
        return -1;
    }
    if ((mask & 2) && (IsNaNF(param->v1[0]) || IsNaNF(param->v1[1]) || IsNaNF(param->v1[2]))) {
        if (m_meterCb) m_meterCb->OnSetAllSoundSub278Params(op, tag, mask, param, -1);
        return -1;
    }
    if ((mask & 4) && (IsNaNF(param->v2[0]) || IsNaNF(param->v2[1]) || IsNaNF(param->v2[2]))) {
        if (m_meterCb) m_meterCb->OnSetAllSoundSub278Params(op, tag, mask, param, -1);
        return -1;
    }
    if ((mask & 8) && (IsNaNF(param->v3[0]) || IsNaNF(param->v3[1]) || IsNaNF(param->v3[2]))) {
        if (m_meterCb) m_meterCb->OnSetAllSoundSub278Params(op, tag, mask, param, -1);
        return -1;
    }
    if ((mask & 0x10) && IsNaNF(param->f40)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundSub278Params(op, tag, mask, param, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    SRWLock_LockShared(&m_srw2);
    for (GraphSoundInstance* it = m_sfxList0; it != NULL; it = it->m_next) {
        if (!it->m_flags64.IsBit13() && GraphExt_CheckSoundTagMatch(&it->m_playerVtable, op, tag)) {
            if (it->m_sub278 != NULL) ApplySub278Params<0>(it->m_sub278, mask, param);
        }
    }
    for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
        if (!it->m_flags64.IsBit13() && MatchObjTag(it->AsPlayer(), op, tag)) {
            if (it->m_sub278 != NULL) ApplySub278Params<0>(it->m_sub278, mask, param);
        }
    }
    for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
        if (!it->m_flags64.IsBit13() && MatchObjTag(it->AsPlayer(), op, tag)) {
            if (it->m_sub278 != NULL) ApplySub278Params<0>(it->m_sub278, mask, param);
        }
    }
    for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
        if (!it->m_flags64.IsBit13() && MatchObjTag(it->AsPlayer(), op, tag)) {
            if (it->m_sub278 != NULL) ApplySub278Params<0>(it->m_sub278, mask, param);
        }
    }
    for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
        if (!it->m_flags64.IsBit13() && MatchObjTag(it->AsPlayer(), op, tag)) {
            if (it->m_sub278 != NULL) ApplySub278Params<4>(it->m_sub278, mask, param);
        }
    }
    for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
        if (!it->m_flags64.IsBit13() && MatchObjTag(it->AsPlayer(), op, tag)) {
            if (it->m_sub278 != NULL) ApplySub278Params<4>(it->m_sub278, mask, param);
        }
    }
    GraphUnlockShared(&m_srw2);
    if (m_meterCb) m_meterCb->OnSetAllSoundSub278Params(op, tag, mask, param, 0);
    return 0;
}

// FUNCTION: KTSL2 0x1403629f0
int32_t SoundEngineGraph::SetSoundParam02(uint32_t handle, float a, float b) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundParam02(0, a, b, -59);
        return -59;
    }
    if (IsNaNF(a) || !(a >= 0.0f && a <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundParam02(handle, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundParam02(handle, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundParam02(handle, a, b, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundParam02(handle, a, b, -59);
        return -59;
    }
    GraphExt_AssetHolder_Set02(obj->m_assetHolder, a, b);
    if (m_meterCb) m_meterCb->OnSetSoundParam02(handle, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140362c30
int32_t SoundEngineGraph::SetAllSoundParam02(int32_t op, uint32_t tag, float a, float b) {
    if (IsNaNF(a) || !(a >= 0.0f && a <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundParam02(op, tag, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundParam02(op, tag, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_sfxList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && GraphExt_CheckSoundTagMatch(&it->m_playerVtable, op, tag)) {
                GraphExt_AssetHolder_Set02(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set02(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set02(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set02(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set02(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set02(it->m_assetHolder, a, b);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundParam02(op, tag, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140363760
int32_t SoundEngineGraph::SetSoundParam10(uint32_t handle, float a, float b) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundParam10(0, b, a, -59);
        return -59;
    }
    if (IsNaNF(a) || !(a == 0.0f || a >= 20.0f || a <= 23500.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundParam10(handle, b, a, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundParam10(handle, b, a, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundParam10(handle, b, a, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundParam10(handle, b, a, -59);
        return -59;
    }
    GraphExt_AssetHolder_Set10(obj->m_assetHolder, a, b);
    if (m_meterCb) m_meterCb->OnSetSoundParam10(handle, b, a, 0);
    return 0;
}

// FUNCTION: KTSL2 0x1403639c0
int32_t SoundEngineGraph::SetAllSoundParam10(int32_t op, uint32_t tag, float a, float b) {
    if (IsNaNF(a) || !(a == 0.0f || a >= 20.0f || a <= 23500.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundParam08_10(op, tag, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundParam08_10(op, tag, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_sfxList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && GraphExt_CheckSoundTagMatch(&it->m_playerVtable, op, tag)) {
                GraphExt_AssetHolder_Set10(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set10(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set10(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set10(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set10(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set10(it->m_assetHolder, a, b);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundParam08_10(op, tag, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140364500
int32_t SoundEngineGraph::SetSoundParam08(uint32_t handle, float a, float b) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundParam08(0, a, b, -59);
        return -59;
    }
    if (IsNaNF(a) || !(a == 0.0f || a >= 20.0f || a <= 23500.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundParam08(handle, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundParam08(handle, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundParam08(handle, a, b, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundParam08(handle, a, b, -59);
        return -59;
    }
    GraphExt_AssetHolder_Set08(obj->m_assetHolder, a, b);
    if (m_meterCb) m_meterCb->OnSetSoundParam08(handle, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140364740
int32_t SoundEngineGraph::SetAllSoundParam08(int32_t op, uint32_t tag, float a, float b) {
    if (IsNaNF(a) || !(a == 0.0f || a >= 20.0f || a <= 23500.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundParam08_10(op, tag, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundParam08_10(op, tag, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_sfxList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && GraphExt_CheckSoundTagMatch(&it->m_playerVtable, op, tag)) {
                GraphExt_AssetHolder_Set08(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set08(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set08(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set08(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set08(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set08(it->m_assetHolder, a, b);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundParam08_10(op, tag, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140365280
int32_t SoundEngineGraph::SetSoundAsset(uint32_t handle, uint32_t assetId) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundAsset(0, assetId, -59);
        return -59;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundAsset(handle, assetId, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundAsset(handle, assetId, -59);
        return -59;
    }
    GraphMultiNode* old;
    if (assetId != 0) {
        ScopedSRWReadLock rlock(m_srw0);
        GraphMultiNode* asset = GraphExt_FindAssetBank(m_tree528, assetId, m_bankRefs5d8);
        if (asset == NULL) {
            if (m_meterCb) m_meterCb->OnSetSoundAsset(handle, assetId, -1);
            return -1;
        }
        old = GraphExt_AssetHolder_SetAsset(obj->m_assetHolder, asset);
    } else {
        old = GraphExt_AssetHolder_SetAsset(obj->m_assetHolder, NULL);
    }
    if (old != NULL) {
        {
            DirectSRWWriteLock wlock(m_srw0);
            GraphExt_RemoveAssetFromTree(m_tree528, old);
        }
        GraphExt_ReleaseAsset(this, old);
    }
    if (m_meterCb) m_meterCb->OnSetSoundAsset(handle, assetId, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140365500
int32_t SoundEngineGraph::SetAllSoundAsset(int32_t op, uint32_t tag, uint32_t assetId) {
    ScopedLock lock(m_lock0);
    GraphTempAssetTree tempTree;
    {
        ScopedSRWReadLock rlock(m_srw2);
        #define DO_SET_ALL_ASSET_LIST(listHead, remFn, findFn) \
        for (GraphSoundInstance* it = (listHead); it != NULL; it = it->m_next) { \
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) { \
                if (assetId != 0) { \
                    ScopedSRWWriteLockGraph wlock(m_srw0); \
                    GraphMultiNode* asset = findFn(m_tree528, assetId, m_bankRefs5d8); \
                    if (asset == NULL) { \
                        if (m_meterCb) m_meterCb->OnSetAllSoundAsset(op, tag, assetId, -1); \
                        return -1; \
                    } \
                    GraphMultiNode* old = GraphExt_AssetHolder_SetAsset(it->m_assetHolder, asset); \
                    if (old != NULL) { \
                        remFn(m_tree528, old); \
                        GraphExt_InsertTempAsset(&tempTree, old, true); \
                    } \
                } else { \
                    GraphMultiNode* old = GraphExt_AssetHolder_SetAsset(it->m_assetHolder, NULL); \
                    if (old != NULL) { \
                        DirectSRWWriteLock wlock(m_srw0); \
                        remFn(m_tree528, old); \
                        GraphExt_InsertTempAsset(&tempTree, old, true); \
                    } \
                } \
            } \
        }
        DO_SET_ALL_ASSET_LIST(m_sfxList0, GraphExt_RemoveAssetFromTree, GraphExt_FindAssetBank)
        DO_SET_ALL_ASSET_LIST(m_sfxList1, GraphExt_RemoveAssetFromTreeInline, GraphExt_FindAssetBank)
        DO_SET_ALL_ASSET_LIST(m_strList0, GraphExt_RemoveAssetFromTreeInline, GraphExt_FindAssetBank)
        DO_SET_ALL_ASSET_LIST(m_strList1, GraphExt_RemoveAssetFromTreeInline, GraphExt_FindAssetBankInline)
        DO_SET_ALL_ASSET_LIST(m_memList0, GraphExt_RemoveAssetFromTreeInline, GraphExt_FindAssetBankInline)
        DO_SET_ALL_ASSET_LIST(m_memList1, GraphExt_RemoveAssetFromTreeInline, GraphExt_FindAssetBankInline)
        #undef DO_SET_ALL_ASSET_LIST
    }
    GraphMultiNode* root = tempTree.m_root;
    while (root != NULL) {
        GraphMultiNode* node = root;
        uint32_t key = node->m_key;
        GraphMultiNode* parent = NULL;
        GraphMultiNode* cur = root;
        while (cur != NULL) {
            if (cur->m_key == key) {
                GraphMultiNode* dup = cur;
                while (dup != NULL) {
                    if (dup == node) {
                        GraphExt_RemoveTempAsset(&tempTree, parent, cur, dup);
                        break;
                    }
                    dup = dup->m_dupNext;
                }
                break;
            }
            parent = cur;
            if (key < cur->m_key) cur = cur->m_left;
            else cur = cur->m_right;
        }
        root = tempTree.m_root;
        uint8_t flag48 = node->m_flag48;
        node->~GraphMultiNode();
        if (flag48 != 0) {
            if (m_meterCb) GraphExt_FreeWithCb3(this, node);
            else m_alloc3->Free(node);
        } else {
            if (m_meterCb) GraphExt_FreeWithCb2(this, node);
            else m_alloc2->Free(node);
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundAsset(op, tag, assetId, 0);
    return 0;
}

// FUNCTION: KTSL2 0x1403669a0
int32_t SoundEngineGraph::SetSoundParam04(uint32_t handle, float a, float b) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundParam04(0, a, b, -59);
        return -59;
    }
    if (IsNaNF(a) || !(a >= -1.0f && a <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundParam04(handle, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundParam04(handle, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundParam04(handle, a, b, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundParam04(handle, a, b, -59);
        return -59;
    }
    GraphExt_AssetHolder_Set04(obj->m_assetHolder, a, b);
    if (m_meterCb) m_meterCb->OnSetSoundParam04(handle, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140366be0
int32_t SoundEngineGraph::SetAllSoundParam04(int32_t op, uint32_t tag, float a, float b) {
    if (IsNaNF(a) || !(a >= -1.0f && a <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundParam04(op, tag, a, b, -1);
        return -1;
    }
    if (IsNaNF(b) || !(b >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundParam04(op, tag, a, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_sfxList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && GraphExt_CheckSoundTagMatch(&it->m_playerVtable, op, tag)) {
                GraphExt_AssetHolder_Set04(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set04(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set04(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set04(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set04(it->m_assetHolder, a, b);
            }
        }
        for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set04(it->m_assetHolder, a, b);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundParam04(op, tag, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140367720
int32_t SoundEngineGraph::SetSoundParam400(uint32_t handle, float val, bool flag) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundParam400(0, val, flag, -59);
        return -59;
    }
    if (IsNaNF(val) || !(val >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundParam400(handle, val, flag, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundParam400(handle, val, flag, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundParam400(handle, val, flag, -59);
        return -59;
    }
    GraphExt_AssetHolder_Set400(obj->m_assetHolder, val, flag);
    if (m_meterCb) m_meterCb->OnSetSoundParam400(handle, val, flag, 0);
    return 0;
}

// FUNCTION: KTSL2 0x1403678e0
int32_t SoundEngineGraph::SetAllSoundParam400(int32_t op, uint32_t tag, float val, bool flag) {
    if (IsNaNF(val) || !(val >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundParam400(op, tag, val, flag, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_sfxList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && GraphExt_CheckSoundTagMatch(&it->m_playerVtable, op, tag)) {
                GraphExt_AssetHolder_Set400(it->m_assetHolder, val, flag);
            }
        }
        for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set400(it->m_assetHolder, val, flag);
            }
        }
        for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set400(it->m_assetHolder, val, flag);
            }
        }
        for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set400(it->m_assetHolder, val, flag);
            }
        }
        for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set400(it->m_assetHolder, val, flag);
            }
        }
        for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set400(it->m_assetHolder, val, flag);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundParam400(op, tag, val, flag, 0);
    return 0;
}

// FUNCTION: KTSL2 0x1403683f0
int32_t SoundEngineGraph::SetTree9B8(uint32_t key, bool enable) {
    ScopedLock lock(m_lock0);
    {
        ScopedSRWWriteLockGraph wlock(m_srw6);
        GraphTreeNode6* node = FindTreeNode6(m_tree9b8Root, key);
        if (enable) {
            if (node == NULL) {
                void* mem;
                if (m_meterCb) {
                    mem = GraphExt_AllocWithCb1(this, sizeof(GraphTreeNode6), 8, false, NULL);
                } else {
                    mem = m_alloc1->Alloc(sizeof(GraphTreeNode6), 8, false, NULL);
                }
                if (mem == NULL) {
                    if (m_meterCb) m_meterCb->OnSetTree9B8(key, enable, -51);
                    return -51;
                }
                GraphTreeNode6* newNode = new (mem) GraphTreeNode6(key);
                GraphExt_InsertTreeNode6(&m_tree9b8Vtbl, newNode);
            }
        } else {
            if (node != NULL) {
                GraphExt_RemoveTreeNode6(&m_tree9b8Vtbl, node);
                node->~GraphTreeNode6();
                if (m_meterCb) GraphExt_FreeWithCb(this, node);
                else m_alloc1->Free(node);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetTree9B8(key, enable, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140368620
int32_t SoundEngineGraph::SetTree9A8(uint32_t key, bool enable) {
    ScopedLock lock(m_lock0);
    {
        ScopedSRWWriteLockGraph wlock(m_srw6);
        GraphTreeNode6* node = FindTreeNode6(m_tree9a8Root, key);
        if (enable) {
            if (node == NULL) {
                void* mem;
                if (m_meterCb) {
                    mem = GraphExt_AllocWithCb1(this, sizeof(GraphTreeNode6), 8, false, NULL);
                } else {
                    mem = m_alloc1->Alloc(sizeof(GraphTreeNode6), 8, false, NULL);
                }
                if (mem == NULL) {
                    if (m_meterCb) m_meterCb->OnSetTree9A8(key, enable, -51);
                    return -51;
                }
                GraphTreeNode6* newNode = new (mem) GraphTreeNode6(key);
                GraphExt_InsertTreeNode6(&m_tree9a8Vtbl, newNode);
            }
        } else {
            if (node != NULL) {
                GraphExt_RemoveTreeNode6(&m_tree9a8Vtbl, node);
                node->~GraphTreeNode6();
                if (m_meterCb) GraphExt_FreeWithCb(this, node);
                else m_alloc1->Free(node);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetTree9A8(key, enable, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140368850
int32_t SoundEngineGraph::SetSoundVirtual10(uint32_t handle, uint32_t idx, float val) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundVirtual10(0, idx, val, -59);
        return -59;
    }
    if (IsNaNF(val)) {
        if (m_meterCb) m_meterCb->OnSetSoundVirtual10(handle, idx, val, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundVirtual10(handle, idx, val, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundVirtual10(handle, idx, val, -59);
        return -59;
    }
    {
        ScopedSRWReadLock rlock(m_srw2);
        obj->SetVirtual10(idx, val);
    }
    if (m_meterCb) m_meterCb->OnSetSoundVirtual10(handle, idx, val, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140368a30
int32_t SoundEngineGraph::SetAllSoundVirtual10(int32_t op, uint32_t tag, uint32_t idx, float val) {
    if (IsNaNF(val)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundVirtual10(op, tag, idx, val, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_sfxList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && GraphExt_CheckSoundTagMatch(&it->m_playerVtable, op, tag)) {
                it->AsPlayer()->SetVirtual10(idx, val);
            }
        }
        for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchObjTag(it->AsPlayer(), op, tag)) {
                it->AsPlayer()->SetVirtual10(idx, val);
            }
        }
        for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchObjTag(it->AsPlayer(), op, tag)) {
                it->AsPlayer()->SetVirtual10(idx, val);
            }
        }
        for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchObjTag(it->AsPlayer(), op, tag)) {
                it->AsPlayer()->SetVirtual10(idx, val);
            }
        }
        for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchObjTag(it->AsPlayer(), op, tag)) {
                it->AsPlayer()->SetVirtual10(idx, val);
            }
        }
        for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchObjTag(it->AsPlayer(), op, tag)) {
                it->AsPlayer()->SetVirtual10(idx, val);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundVirtual10(op, tag, idx, val, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140369640
int32_t SoundEngineGraph::SetSoundStreamParam4(uint32_t handle, uint32_t a, uint32_t b) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundStreamParam4(0, a, b, -59);
        return -59;
    }
    if (a == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundStreamParam4(handle, 0, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    if ((uint8_t)(handle >> 28) == 4) {
        GraphSoundInstance* node = m_memTree;
        while (node != NULL) {
            if (node->m_key == handle) break;
            if (handle < node->m_key) node = node->m_left;
            else node = node->m_right;
        }
        if (node == NULL) {
            if (m_meterCb) m_meterCb->OnSetSoundStreamParam4(handle, a, b, -59);
            return -59;
        }
        if (!node->m_flags64.IsActive() || node->m_flags64.IsBit13()) {
            if (m_meterCb) m_meterCb->OnSetSoundStreamParam4(handle, a, b, -59);
            return -59;
        }
        GraphExt_Stream_SetParam4(node, a, b);
    }
    if (m_meterCb) m_meterCb->OnSetSoundStreamParam4(handle, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140369800
int32_t SoundEngineGraph::SetAllSoundStreamParam4(int32_t op, uint32_t tag, uint32_t a, uint32_t b) {
    if (a == 0) {
        if (m_meterCb) m_meterCb->OnSetAllSoundStreamParam4(op, tag, 0, b, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && GraphExt_CheckSoundTagMatch(&it->m_playerVtable, op, tag)) {
                GraphExt_Stream_SetParam4(it, a, b);
            }
        }
        for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_Stream_SetParam4(it, a, b);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundStreamParam4(op, tag, a, b, 0);
    return 0;
}

// FUNCTION: KTSL2 0x140369b70
int32_t SoundEngineGraph::SetSoundTrackGain(uint32_t handle, uint32_t idx, float val, float time) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundTrackGain(0, idx, val, time, -59);
        return -59;
    }
    if (idx >= 8) {
        if (m_meterCb) m_meterCb->OnSetSoundTrackGain(handle, idx, val, time, -1);
        return -1;
    }
    if (IsNaNF(val) || !(val >= 0.0f && val <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundTrackGain(handle, idx, val, time, -1);
        return -1;
    }
    if (IsNaNF(time) || !(time >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetSoundTrackGain(handle, idx, val, time, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    uint8_t type = (uint8_t)(handle >> 28);
    if (type == 2) {
        ScopedSRWReadLock rlock(m_srw2);
        GraphSoundInstance* node = m_sfxTree;
        while (node != NULL) {
            if (node->m_key == handle) break;
            if (handle < node->m_key) node = node->m_left;
            else node = node->m_right;
        }
        if (node == NULL) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGain(handle, idx, val, time, -59);
            return -59;
        }
        if (!node->m_flags64.IsActive() || node->m_flags64.IsBit13()) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGain(handle, idx, val, time, -59);
            return -59;
        }
    } else if (type == 3) {
        ScopedSRWReadLock rlock(m_srw2);
        GraphSoundInstance* node = m_strTree;
        while (node != NULL) {
            if (node->m_key == handle) break;
            if (handle < node->m_key) node = node->m_left;
            else node = node->m_right;
        }
        if (node == NULL) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGain(handle, idx, val, time, -59);
            return -59;
        }
        if (!node->m_flags64.IsActive() || node->m_flags64.IsBit13()) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGain(handle, idx, val, time, -59);
            return -59;
        }
        GraphExt_Mem_SetTrackGain(node, idx, val, time);
    } else if (type == 4) {
        ScopedSRWReadLock rlock(m_srw2);
        GraphSoundInstance* node = m_memTree;
        while (node != NULL) {
            if (node->m_key == handle) break;
            if (handle < node->m_key) node = node->m_left;
            else node = node->m_right;
        }
        if (node == NULL) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGain(handle, idx, val, time, -59);
            return -59;
        }
        if (!node->m_flags64.IsActive() || node->m_flags64.IsBit13()) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGain(handle, idx, val, time, -59);
            return -59;
        }
        GraphExt_Stream_SetTrackGain(node, idx, val, time);
    }
    if (m_meterCb) m_meterCb->OnSetSoundTrackGain(handle, idx, val, time, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14036a050
int32_t SoundEngineGraph::SetAllSoundTrackGain(int32_t op, uint32_t tag, uint32_t idx, float val, float time) {
    if (idx >= 8) {
        if (m_meterCb) m_meterCb->OnSetAllSoundTrackGain(op, tag, idx, val, time, -1);
        return -1;
    }
    if (IsNaNF(val) || !(val >= 0.0f && val <= 1.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundTrackGain(op, tag, idx, val, time, -1);
        return -1;
    }
    if (IsNaNF(time) || !(time >= 0.0f)) {
        if (m_meterCb) m_meterCb->OnSetAllSoundTrackGain(op, tag, idx, val, time, -1);
        return -1;
    }
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTagAnd(it->m_tag68, op, tag)) {
                GraphExt_Mem_SetTrackGain(it, idx, val, time);
            }
        }
        for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTagAnd(it->m_tag68, op, tag)) {
                GraphExt_Mem_SetTrackGain(it, idx, val, time);
            }
        }
        for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTagAnd(it->m_tag68, op, tag)) {
                GraphExt_Stream_SetTrackGain(it, idx, val, time);
            }
        }
        for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTagAnd(it->m_tag68, op, tag)) {
                GraphExt_Stream_SetTrackGain(it, idx, val, time);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundTrackGain(op, tag, idx, val, time, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14036a9f0
int32_t SoundEngineGraph::SetSoundTrackGains(uint32_t handle, uint32_t count, const uint32_t* idxs, const float* vals, const float* times) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundTrackGains(0, count, idxs, vals, times, -59);
        return -59;
    }
    if (idxs == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundTrackGains(handle, count, NULL, vals, times, -1);
        return -1;
    }
    if (vals == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundTrackGains(handle, count, idxs, NULL, times, -1);
        return -1;
    }
    uint32_t seenMask = 0;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t idx = idxs[i];
        if (idx >= 8 || IsNaNF(vals[i]) || !(vals[i] >= 0.0f && vals[i] <= 1.0f) ||
            (times != NULL && (IsNaNF(times[i]) || !(times[i] >= 0.0f))) ||
            (seenMask & (1u << idx)) != 0) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGains(handle, count, idxs, vals, times, -1);
            return -1;
        }
        seenMask |= (1u << idx);
    }
    ScopedLock lock(m_lock0);
    uint8_t type = (uint8_t)(handle >> 28);
    if (type == 2) {
        ScopedSRWReadLock rlock(m_srw2);
        GraphSoundInstance* node = m_sfxTree;
        while (node != NULL) {
            if (node->m_key == handle) break;
            if (handle < node->m_key) node = node->m_left;
            else node = node->m_right;
        }
        if (node == NULL) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGains(handle, count, idxs, vals, times, -59);
            return -59;
        }
        if (!node->m_flags64.IsActive() || node->m_flags64.IsBit13()) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGains(handle, count, idxs, vals, times, -59);
            return -59;
        }
    } else if (type == 3) {
        GraphSoundInstance* node = m_strTree;
        while (node != NULL) {
            if (node->m_key == handle) break;
            if (handle < node->m_key) node = node->m_left;
            else node = node->m_right;
        }
        if (node == NULL) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGains(handle, count, idxs, vals, times, -59);
            return -59;
        }
        if (!node->m_flags64.IsActive() || node->m_flags64.IsBit13()) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGains(handle, count, idxs, vals, times, -59);
            return -59;
        }
        GraphExt_Mem_SetTrackGains(node, count, idxs, vals, times);
    } else if (type == 4) {
        GraphSoundInstance* node = m_memTree;
        while (node != NULL) {
            if (node->m_key == handle) break;
            if (handle < node->m_key) node = node->m_left;
            else node = node->m_right;
        }
        if (node == NULL) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGains(handle, count, idxs, vals, times, -59);
            return -59;
        }
        if (!node->m_flags64.IsActive() || node->m_flags64.IsBit13()) {
            if (m_meterCb) m_meterCb->OnSetSoundTrackGains(handle, count, idxs, vals, times, -59);
            return -59;
        }
        GraphExt_Stream_SetTrackGains(node, count, idxs, vals, times);
    }
    if (m_meterCb) m_meterCb->OnSetSoundTrackGains(handle, count, idxs, vals, times, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14036aed0
int32_t SoundEngineGraph::SetAllSoundTrackGains(int32_t op, uint32_t tag, uint32_t count, const uint32_t* idxs, const float* vals, const float* times) {
    if (idxs == NULL) {
        if (m_meterCb) m_meterCb->OnSetAllSoundTrackGains(op, tag, count, NULL, vals, times, -1);
        return -1;
    }
    if (vals == NULL) {
        if (m_meterCb) m_meterCb->OnSetAllSoundTrackGains(op, tag, count, idxs, NULL, times, -1);
        return -1;
    }
    uint32_t seenMask = 0;
    for (uint32_t i = 0; i < count; ++i) {
        uint32_t idx = idxs[i];
        if (idx >= 8 || IsNaNF(vals[i]) || !(vals[i] >= 0.0f && vals[i] <= 1.0f) ||
            (times != NULL && (IsNaNF(times[i]) || !(times[i] >= 0.0f))) ||
            (seenMask & (1u << idx)) != 0) {
            if (m_meterCb) m_meterCb->OnSetAllSoundTrackGains(op, tag, count, idxs, vals, times, -1);
            return -1;
        }
        seenMask |= (1u << idx);
    }
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_Mem_SetTrackGains(it, count, idxs, vals, times);
            }
        }
        for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_Mem_SetTrackGains(it, count, idxs, vals, times);
            }
        }
        for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_Stream_SetTrackGains(it, count, idxs, vals, times);
            }
        }
        for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_Stream_SetTrackGains(it, count, idxs, vals, times);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundTrackGains(op, tag, count, idxs, vals, times, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14036b980
int32_t SoundEngineGraph::SetSoundPtr80(uint32_t handle, void* ptr) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnSetSoundPtr80(0, ptr, -59);
        return -59;
    }
    ScopedLock lock(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnSetSoundPtr80(handle, ptr, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnSetSoundPtr80(handle, ptr, -59);
        return -59;
    }
    GraphExt_AssetHolder_Set80(obj->m_assetHolder, ptr);
    if (m_meterCb) m_meterCb->OnSetSoundPtr80(handle, ptr, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14036baf0
int32_t SoundEngineGraph::SetAllSoundPtr80(int32_t op, uint32_t tag, void* ptr) {
    ScopedLock lock(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_sfxList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13()) {
                GraphSoundObj* pl = it->AsPlayer();
                if (MatchTag(pl->m_tag20, op, tag)) {
                    GraphExt_AssetHolder_Set80(pl->m_assetHolder, ptr);
                }
            }
        }
        for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set80(it->m_assetHolder, ptr);
            }
        }
        for (GraphSoundInstance* it = m_strList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set80(it->m_assetHolder, ptr);
            }
        }
        for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set80(it->m_assetHolder, ptr);
            }
        }
        for (GraphSoundInstance* it = m_memList0; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set80(it->m_assetHolder, ptr);
            }
        }
        for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
            if (!it->m_flags64.IsBit13() && MatchTag(it->m_tag68, op, tag)) {
                GraphExt_AssetHolder_Set80(it->m_assetHolder, ptr);
            }
        }
    }
    if (m_meterCb) m_meterCb->OnSetAllSoundPtr80(op, tag, ptr, 0);
    return 0;
}

// ============================================================================
// Group C (0x14036c680..0x14036f040, 15 functions)
// ============================================================================

static __forceinline void RemoveSoundInstanceLimits(GraphSoundInstance* inst) {
    GraphSoundObj* p1 = (inst != NULL) ? inst->AsPlayer() : NULL;
    if (p1->m_limitNode70 != NULL) {
        GraphExt_VoiceLimitNode_Remove(p1->m_limitNode70, p1);
    }
    if (p1->m_limitGroup50 != NULL) {
        GraphExt_VoiceLimitGroup_Remove(p1->m_limitGroup50, p1);
    }
    GraphSoundObj* p2 = (inst != NULL) ? inst->AsPlayer() : NULL;
    if (p2->m_catNode90 != NULL) {
        GraphExt_SoundCategory_Remove(p2->m_catNode90, p2);
    }
}

static __forceinline void RemovePlayerLimits(GraphSoundObj* player) {
    if (player->m_limitNode70 != NULL) {
        GraphExt_VoiceLimitNode_Remove(player->m_limitNode70, player);
    }
    if (player->m_limitGroup50 != NULL) {
        GraphExt_VoiceLimitGroup_Remove(player->m_limitGroup50, player);
    }
    if (player->m_catNode90 != NULL) {
        GraphExt_SoundCategory_Remove(player->m_catNode90, player);
    }
}

static __forceinline void RelockGuard(ScopedLock& g) {
    if (!g.m_locked) {
        g.m_lock->Lock();
        g.m_locked = true;
    }
}

// FUNCTION: KTSL2 0x14036c680
int32_t SoundEngineGraph::SetCallback258(void* fn, void* user) {
    ScopedLock lock0(m_lock0);
    ScopedLock lock3(m_lock3);
    if (m_cb258 != NULL) {
        m_cb258 = NULL;
        m_cbUser260 = NULL;
        while (GraphExt_ThreadIsValid(m_thread270)) {
            Event_Reset(&m_event268);
            lock3.Unlock();
            int32_t r = Event_Wait(&m_event268, 100);
            RelockGuard(lock3);
            if (r != -3) {
                break;
            }
            Event_Set(&m_event2c0);
        }
    }
    if (fn != NULL) {
        m_cb258 = fn;
        m_cbUser260 = user;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14036c840
int32_t SoundEngineGraph::StepFrame(int32_t frames) {
    ScopedLock lock0(m_lock0);
    if (m_ext190 == NULL) {
        return -27;
    }
    if (*(volatile uint8_t*)&m_b350 == 0) {
        return -65;
    }
    if (*(volatile long*)&m_i358 < *(volatile long*)&m_i354) {
        return -4;
    }
    if (frames != 0) {
        _InterlockedExchangeAdd(&m_i354, frames);
        Event_Reset(&m_event360);
        m_ext190->Signal28();
        lock0.Unlock();
        for (;;) {
            int32_t r = Event_Wait(&m_event360, 100);
            if (r == 0) {
                break;
            }
            if (r == -3) {
                if (V770() != 0) {
                    return -46;
                }
            }
        }
        lock0.m_lock->Lock();
        lock0.m_locked = true;
        if (*(volatile uint8_t*)&m_b350 == 0) {
            return -65;
        }
    }
    return 0;
}

static __forceinline bool ValidateStopParams(int32_t mode, float fade, bool& removeNow) {
    switch (mode) {
    case 0:
    case 6:
        return true;
    case 1:
        removeNow = true;
        return true;
    default:
        if (IsNaNF(fade) || !(fade >= 0.0f)) {
            return false;
        }
        if (fade <= 0.0f) {
            removeNow = true;
        }
        return true;
    }
}


// FUNCTION: KTSL2 0x14036c9c0
int32_t SoundEngineGraph::StopAll(uint32_t mode, float fade) {
    bool removeNow = false;
    if (!ValidateStopParams(mode, fade, removeNow)) {
        if (m_meterCb) m_meterCb->OnStopAll(mode, fade, -1);
        return -1;
    }
    ScopedLock lock0(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        #define DO_STOP_ALL_LIST(listHead) \
        for (GraphSoundInstance* it = (listHead); it != NULL; it = it->m_next) { \
            if (!it->m_flags64.IsBit13()) { \
                GraphExt_AssetHolder_Set01(it->m_assetHolder, mode, fade); \
                if (removeNow) { \
                    RemoveSoundInstanceLimits(it); \
                } \
            } \
        }
        DO_STOP_ALL_LIST(m_sfxList0)
        DO_STOP_ALL_LIST(m_sfxList1)
        DO_STOP_ALL_LIST(m_strList0)
        DO_STOP_ALL_LIST(m_strList1)
        DO_STOP_ALL_LIST(m_memList0)
        DO_STOP_ALL_LIST(m_memList1)
        #undef DO_STOP_ALL_LIST
    }
    if (m_meterCb) m_meterCb->OnStopAll(mode, fade, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14036cf70
int32_t SoundEngineGraph::StopGroup(uint32_t handle, uint32_t mode, float fade) {
    bool removeNow = false;
    if (!ValidateStopParams(mode, fade, removeNow)) {
        if (m_meterCb) m_meterCb->OnStopGroup(handle, mode, fade, -1);
        return -1;
    }
    ScopedLock lock0(m_lock0);
    GraphGroupNode* grp = m_tree978Root;
    while (grp != NULL) {
        if (grp->m_key == handle) break;
        if (handle < grp->m_key) grp = grp->m_left;
        else grp = grp->m_right;
    }
    if (grp == NULL) {
        if (m_meterCb) m_meterCb->OnStopGroup(handle, mode, fade, -59);
        return -59;
    }
    if (grp->m_bankKey != 0) {
        GraphBankGroupEntry* entry = GraphExt_FindGroupBank(m_tree558, grp->m_bankKey, m_bankRefs638);
        if (entry == NULL) {
            if (m_meterCb) m_meterCb->OnStopGroup(handle, mode, fade, -60);
            return -60;
        }
        for (GraphListLink* ln = entry->m_listHead; ln != NULL; ) {
            GraphListLink* next = ln->m_next;
            GraphSoundObj* player = (GraphSoundObj*)ln->m_obj;
            GraphExt_AssetHolder_Set01(player->m_assetHolder, mode, fade);
            if (removeNow) {
                RemovePlayerLimits(player);
            }
            ln = next;
        }
    } else {
        for (GraphListLink* ln = grp->m_listHead; ln != NULL; ) {
            GraphListLink* next = ln->m_next;
            GraphSoundObj* player = (GraphSoundObj*)ln->m_obj;
            GraphExt_AssetHolder_Set01(player->m_assetHolder, mode, fade);
            if (removeNow) {
                RemovePlayerLimits(player);
            }
            ln = next;
        }
    }
    if (m_meterCb) m_meterCb->OnStopGroup(handle, mode, fade, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14036d250
int32_t SoundEngineGraph::StopSound(uint32_t handle, uint32_t mode, float fade) {
    if (handle == 0) {
        if (m_meterCb) m_meterCb->OnStopSound(0, mode, fade, -59);
        return -59;
    }
    bool removeNow = false;
    if (!ValidateStopParams(mode, fade, removeNow)) {
        if (m_meterCb) m_meterCb->OnStopSound(handle, mode, fade, -1);
        return -1;
    }
    ScopedLock lock0(m_lock0);
    GraphSoundObj* obj = GraphExt_FindSound(this, handle);
    if (obj == NULL) {
        if (m_meterCb) m_meterCb->OnStopSound(handle, mode, fade, -59);
        return -59;
    }
    if (!obj->m_flags1c.IsActive() || obj->m_flags1c.IsBit13()) {
        if (m_meterCb) m_meterCb->OnStopSound(handle, mode, fade, -59);
        return -59;
    }
    GraphExt_AssetHolder_Set01(obj->m_assetHolder, mode, fade);
    if (removeNow) {
        GraphExt_RemoveSoundLimits(this, obj);
        if (obj->m_catNode90 != NULL) {
            GraphExt_SoundCategory_Remove(obj->m_catNode90, obj);
        }
    }
    if (m_meterCb) m_meterCb->OnStopSound(handle, mode, fade, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14036d470
int32_t SoundEngineGraph::StopByTag(int32_t op, uint32_t tag, uint32_t mode, float fade) {
    bool removeNow = false;
    if (!ValidateStopParams(mode, fade, removeNow)) {
        if (m_meterCb) m_meterCb->OnStopByTag(op, tag, mode, fade, -1);
        return -1;
    }
    ScopedLock lock0(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        #define DO_STOP_TAG_LIST(listHead) \
        for (GraphSoundInstance* it = (listHead); it != NULL; it = it->m_next) { \
            if (!it->m_flags64.IsBit13()) { \
                GraphSoundObj* pl = it->AsPlayer(); \
                if (MatchObjTag(pl, op, tag)) { \
                    GraphExt_AssetHolder_Set01(it->m_assetHolder, mode, fade); \
                    if (removeNow) { \
                        RemoveSoundInstanceLimits(it); \
                    } \
                } \
            } \
        }
        DO_STOP_TAG_LIST(m_sfxList0)
        DO_STOP_TAG_LIST(m_sfxList1)
        DO_STOP_TAG_LIST(m_strList0)
        DO_STOP_TAG_LIST(m_strList1)
        DO_STOP_TAG_LIST(m_memList0)
        DO_STOP_TAG_LIST(m_memList1)
        #undef DO_STOP_TAG_LIST
    }
    if (m_meterCb) m_meterCb->OnStopByTag(op, tag, mode, fade, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14036de60
int32_t SoundEngineGraph::StopByAsset(uint32_t assetId, uint32_t mode, float fade) {
    bool removeNow = false;
    if (!ValidateStopParams(mode, fade, removeNow)) {
        if (m_meterCb) m_meterCb->OnStopByAsset(assetId, mode, fade, -1);
        return -1;
    }
    ScopedLock lock0(m_lock0);
    {
        ScopedSRWReadLock rlock(m_srw2);
        #define DO_STOP_ASSET_LIST(listHead, getter) \
        for (GraphSoundInstance* it = (listHead); it != NULL; it = it->m_next) { \
            if (!it->m_flags64.IsBit13() && getter(it) == assetId) { \
                GraphExt_AssetHolder_Set01(it->m_assetHolder, mode, fade); \
                if (removeNow) { \
                    RemoveSoundInstanceLimits(it); \
                } \
            } \
        }
        DO_STOP_ASSET_LIST(m_sfxList0, GraphExt_SoundOwner_GetAssetId)
        DO_STOP_ASSET_LIST(m_sfxList1, GraphExt_SoundOwner_GetAssetId)
        DO_STOP_ASSET_LIST(m_strList0, GraphExt_EffectOwner_GetAssetId)
        DO_STOP_ASSET_LIST(m_strList1, GraphExt_EffectOwner_GetAssetId)
        DO_STOP_ASSET_LIST(m_memList0, GraphExt_MemOwner_GetAssetId)
        DO_STOP_ASSET_LIST(m_memList1, GraphExt_MemOwner_GetAssetId)
        #undef DO_STOP_ASSET_LIST
    }
    if (m_meterCb) m_meterCb->OnStopByAsset(assetId, mode, fade, 0);
    return 0;
}

// FUNCTION: KTSL2 0x14036e4c0
int32_t SoundEngineGraph::StopByBank(GraphBankObj* bank, uint32_t mode, float fade) {
    if (bank == NULL) {
        if (m_meterCb) m_meterCb->OnStopByBank(NULL, mode, fade, -1);
        return -1;
    }
    bool removeNow = false;
    if (!ValidateStopParams(mode, fade, removeNow)) {
        if (m_meterCb) m_meterCb->OnStopByBank(bank, mode, fade, -1);
        return -1;
    }
    ScopedLock lock0(m_lock0);
    for (GraphBankObj* found = m_bankList378; found != NULL; found = found->m_next) {
        if (found == bank) {
            ScopedLock bankLock(found->m_lock20);
            if ((found->m_flags7c & 2) == 0) {
                if (m_meterCb) m_meterCb->OnStopByBank(bank, mode, fade, -55);
                return -55;
            }
            {
                ScopedSRWReadLock rlock(m_srw2);
                #define DO_STOP_BANK_LIST(listHead) \
                for (GraphSoundInstance* it = (listHead); it != NULL; it = it->m_next) { \
                    if (!it->m_flags64.IsBit13()) { \
                        GraphSoundObj* pl = it->AsPlayer(); \
                        if ((pl->m_flags1c.raw & 4) == 0 && pl->m_bankRef28 != NULL && pl->m_bankRef28->m_owner48 == found) { \
                            GraphExt_AssetHolder_Set01(it->m_assetHolder, mode, fade); \
                            if (removeNow) { \
                                RemoveSoundInstanceLimits(it); \
                            } \
                        } \
                    } \
                }
                DO_STOP_BANK_LIST(m_sfxList0)
                DO_STOP_BANK_LIST(m_sfxList1)
                DO_STOP_BANK_LIST(m_strList0)
                DO_STOP_BANK_LIST(m_strList1)
                DO_STOP_BANK_LIST(m_memList0)
                DO_STOP_BANK_LIST(m_memList1)
                #undef DO_STOP_BANK_LIST
            }
            if (m_meterCb) m_meterCb->OnStopByBank(bank, mode, fade, 0);
            return 0;
        }
    }
    if (m_meterCb) m_meterCb->OnStopByBank(bank, mode, fade, -1);
    return -1;
}

// FUNCTION: KTSL2 0x14036ec10
void GraphSub278Tree::CallV48(GraphTree48Node* node) {
    do {
        node->V48();
        if (node->m_left != NULL) {
            CallV48(node->m_left);
        }
        node = node->m_right;
    } while (node != NULL);
}

// FUNCTION: KTSL2 0x14036ec60
void* SoundEngineGraph::AllocWithCb0(uint32_t size, uint32_t align, bool fromFront, int32_t* outErr) {
    void* ptr = m_alloc0->Alloc(size, align, fromFront, outErr);
    if (ptr == NULL) {
        if (m_meterCb != NULL) {
            AllocatorInfo info;
            if (m_alloc0->GetInfo(&info) == 0) {
                GraphStatEntry e;
                e.hash = 0xc9e039e2u;
                e.value = info.failCount;
                m_meterCb->OnStat(1, &e);
            }
        }
        return NULL;
    }
    if (m_meterCb != NULL) {
        AllocatorInfo info;
        if (m_alloc0->GetInfo(&info) == 0) {
            GraphStatEntry entries[4];
            entries[0].hash = 0x856770ccu;
            entries[0].value = info.usedBytes;
            entries[1].hash = 0x3dece27du;
            entries[1].value = info.freeBytes;
            entries[2].hash = 0x98e74b7eu;
            entries[2].value = info.usedCount;
            entries[3].hash = 0x516cbd2fu;
            entries[3].value = info.freeCount;
            m_meterCb->OnStat(4, entries);
        }
    }
    return ptr;
}

// FUNCTION: KTSL2 0x14036edc0
int32_t SoundEngineGraph::FreeWithCb0(void* ptr) {
    int32_t res = m_alloc0->Free(ptr);
    if (res == 0 && m_meterCb != NULL) {
        AllocatorInfo info;
        if (m_alloc0->GetInfo(&info) == 0) {
            GraphStatEntry entries[4];
            entries[0].hash = 0x856770ccu;
            entries[0].value = info.usedBytes;
            entries[1].hash = 0x3dece27du;
            entries[1].value = info.freeBytes;
            entries[2].hash = 0x98e74b7eu;
            entries[2].value = info.usedCount;
            entries[3].hash = 0x516cbd2fu;
            entries[3].value = info.freeCount;
            m_meterCb->OnStat(4, entries);
        }
    }
    return res;
}

// FUNCTION: KTSL2 0x14036eec0
int32_t SoundEngineGraph::ReleaseSub278Handle(uint32_t handle) {
    ScopedLock lock0(m_lock0);
    ScopedSRWWriteLockGraph wlock(m_srw3);
    GraphSub278Node* node = m_tree888Root;
    while (node != NULL) {
        if (node->m_key == handle) break;
        if (handle < node->m_key) node = node->m_left;
        else node = node->m_right;
    }
    if (node == NULL) {
        return -59;
    }
    if (_InterlockedDecrement(&node->m_ref50) <= 0) {
        if (node->IsAlive()) {
            node->CallE8();
        }
        GraphExt_RemoveSub278FromTree(&m_tree888Vtbl, node);
        wlock.Unlock();
        GraphExt_ReleaseSub278(this, node);
    }
    return 0;
}

// FUNCTION: KTSL2 0x14036f040
int32_t SoundEngineGraph::UnloadBank(GraphBankObj* bank) {
    if (bank == NULL) {
        if (m_meterCb) m_meterCb->OnUnloadBank(NULL, -1);
        return -1;
    }
    ScopedLock lock0(m_lock0);
    GraphBankObj* found = m_bankList378;
    for (;; found = found->m_next) {
        if (found == NULL) {
            if (m_meterCb) m_meterCb->OnUnloadBank(bank, -1);
            return -1;
        }
        if (found == bank) break;
    }
    ScopedLock bankLock(found->m_lock20);
    if ((found->m_flags7c & 2) == 0) {
        if (m_meterCb) m_meterCb->OnUnloadBank(bank, -55);
        return -55;
    }
    int32_t res = UnloadBankImpl(found);
    if (res != 0) {
        if (m_meterCb) m_meterCb->OnUnloadBank(bank, res);
        return res;
    }
    found->m_flags7c &= ~2u;
    if (m_meterCb) m_meterCb->OnUnloadBank(bank, 0);
    return 0;
}

// ============================================================================
// Group D (0x14036f1f0..0x1403757c0, 7 functions)
// ============================================================================

static __forceinline void UnlinkChainFromGroupTree(GraphChainGroup* root, GraphChainNode* ch) {
    uint32_t gh = ch->m_groupHandle50;
    if (gh != 0 && (uint8_t)(gh >> 28) == 6) {
        GraphChainGroup* g = root;
        while (g != NULL) {
            if (g->m_key == gh) {
                GraphExt_ChainGroup_UnlinkChain(g, ch);
                return;
            }
            g = (gh < g->m_key) ? g->m_left : g->m_right;
        }
    }
}

static __forceinline void RemoveInstFromDoubleList(
    GraphSoundInstance*& head, GraphSoundInstance*& tail, uint32_t& count, GraphSoundInstance* it)
{
    --count;
    if (head == it) {
        head = it->m_next;
        if (tail == it) {
            tail = NULL;
        } else {
            head->m_prev = NULL;
        }
    } else if (tail == it) {
        tail = it->m_prev;
        tail->m_next = NULL;
    } else {
        it->m_prev->m_next = it->m_next;
        it->m_next->m_prev = it->m_prev;
    }
    it->m_next = NULL;
    it->m_prev = NULL;
}

static __forceinline void PushInstToDoubleList(
    GraphSoundInstance*& head, GraphSoundInstance*& tail, uint32_t& count, GraphSoundInstance* it)
{
    if (it->m_prev != NULL || it->m_next != NULL) return;
    if (tail != NULL) {
        it->m_prev = tail;
        tail->m_next = it;
    } else {
        head = it;
    }
    tail = it;
    ++count;
}

static __forceinline void RemoveChainFromDoubleList(
    GraphChainNode*& head, GraphChainNode*& tail, uint32_t& count, GraphChainNode* it)
{
    --count;
    if (head == it) {
        head = it->m_next;
        if (tail == it) {
            tail = NULL;
        } else {
            head->m_prev = NULL;
        }
    } else if (tail == it) {
        tail = it->m_prev;
        tail->m_next = NULL;
    } else {
        it->m_prev->m_next = it->m_next;
        it->m_next->m_prev = it->m_prev;
    }
    it->m_next = NULL;
    it->m_prev = NULL;
}

static __forceinline void PushChainToDoubleList(
    GraphChainNode*& head, GraphChainNode*& tail, uint32_t& count, GraphChainNode* it)
{
    if (it->m_prev != NULL || it->m_next != NULL) return;
    if (tail != NULL) {
        it->m_prev = tail;
        tail->m_next = it;
    } else {
        head = it;
    }
    tail = it;
    ++count;
}

static __forceinline void RemoveChainGroupFromDoubleList(
    GraphChainGroup*& head, GraphChainGroup*& tail, uint32_t& count, GraphChainGroup* it)
{
    --count;
    if (head == it) {
        head = it->m_next;
        if (tail == it) {
            tail = NULL;
        } else {
            head->m_prev = NULL;
        }
    } else if (tail == it) {
        tail = it->m_prev;
        tail->m_next = NULL;
    } else {
        it->m_prev->m_next = it->m_next;
        it->m_next->m_prev = it->m_prev;
    }
    it->m_next = NULL;
    it->m_prev = NULL;
}

static __forceinline void PushChainRefToDone(GraphChainGroup* grp, GraphChainRefItem* ref) {
    if (ref->m_prev != NULL || ref->m_next != NULL) return;
    if (grp->m_doneTail88 != NULL) {
        ref->m_prev = grp->m_doneTail88;
        grp->m_doneTail88->m_next = ref;
    } else {
        grp->m_doneHead80 = ref;
    }
    grp->m_doneTail88 = ref;
    ++grp->m_doneCount90;
}

static __forceinline void RemoveChainRefFromActive(GraphChainGroup* grp, GraphChainRefItem* ref) {
    --grp->m_refCount70;
    if (grp->m_refHead60 == ref) {
        grp->m_refHead60 = ref->m_next;
        if (grp->m_refTail68 == ref) {
            grp->m_refTail68 = NULL;
        } else {
            grp->m_refHead60->m_prev = NULL;
        }
    } else if (grp->m_refTail68 == ref) {
        grp->m_refTail68 = ref->m_prev;
        grp->m_refTail68->m_next = NULL;
    } else {
        ref->m_prev->m_next = ref->m_next;
        ref->m_next->m_prev = ref->m_prev;
    }
    ref->m_next = NULL;
    ref->m_prev = NULL;
}

// FUNCTION: KTSL2 0x14036f1f0
int32_t SoundEngineGraph::UnloadBankImpl(GraphBankObj* bank) {
    if (bank == NULL) {
        return -4;
    }
    const uint8_t* data = (const uint8_t*)bank->m_mem60;
    if (data[0] != 'K' || data[1] != 'T' || data[2] != 'S' || data[3] != 'R') {
        return -52;
    }
    if (*(const uint16_t*)(data + 8) != 1) {
        return -54;
    }
    if (GraphExt_GetKtsrHeaderVersion(data) != 0x100) {
        return -52;
    }
    uint32_t hdrSize = *(const uint32_t*)(data + 0x18);
    uint32_t limit = bank->m_memSize68;
    if (limit > hdrSize) {
        limit = hdrSize;
    }
    if (limit < *(const uint32_t*)(data + 0x1c)) {
        return -52;
    }

    bool flag8 = ((bank->m_flags7c >> 3) & 1) != 0;
    uint32_t bankKind = *(const uint32_t*)(data + 4);

    if (bankKind == 0x9ee638c6u) {
        GraphTempAssetTree tempTree528;
        GraphTempAssetTree tempTree538;
        GraphTempAssetTree tempTree558;
        GraphTempAssetTree tempTree548;
        GraphTempAssetTree tempTree568;
        GraphRawList tempListA;
        GraphRawList tempListB;

        const uint8_t* end = data + limit;
        const uint8_t* cur = data + 0x40;
        while (cur + 8 < end) {
            uint32_t tag = *(const uint32_t*)cur;
            uint32_t recSize = *(const uint32_t*)(cur + 4);
            if (tag == 0) {
                break;
            }
            if (tag == 0x3839ee60u || tag == 0x64bb7179u) {
                if (recSize >= 0x2c) {
                    ScopedSRWWriteLockGraph wlock4(m_srw4);
                    GraphMultiNode* n = GraphExt_RemoveTree548(m_tree548, *(const uint32_t*)(cur + 0xc), cur);
                    if (n != NULL) GraphExt_InsertTempTree548(&tempTree548, n, true);
                }
            } else if (tag == 0x250fda33u) {
                if (recSize >= 0x14) {
                    uint32_t sub = *(const uint32_t*)(cur + 8);
                    GraphRawListNode* n = NULL;
                    if (sub == 0x883ef856u) {
                        ScopedSRWWriteLockGraph wlock0(m_srw0);
                        n = GraphExt_RemoveBankRefList(m_bankRefs5d8, cur);
                    } else if (sub == 0x83b4a752u) {
                        ScopedSRWWriteLockGraph wlock4(m_srw4);
                        n = GraphExt_RemoveBankRefList(m_bankRefs618, cur);
                    } else if (sub == 0x820741afu) {
                        ScopedSRWWriteLockGraph wlock0(m_srw0);
                        n = GraphExt_RemoveBankRefList(m_bankRefs678, cur);
                    } else if (sub == 0x9f1bcb94u) {
                        ScopedSRWWriteLockGraph wlock4(m_srw4);
                        n = GraphExt_RemoveBankRefList(m_bankRefs5f8, cur);
                    } else if (sub == 0xfe14bd54u) {
                        n = GraphExt_RemoveBankRefList(m_bankRefs638, cur);
                    } else if (sub == 0xabc83b0du) {
                        ScopedSRWWriteLockGraph wlock0(m_srw0);
                        n = GraphExt_RemoveBankRefList(m_bankRefs658, cur);
                    }
                    if (n != NULL) tempListA.PushBackRaw(n);
                }
            } else if (tag == 0x7f174b1bu) {
                if (recSize >= 0x18) {
                    ScopedSRWWriteLockGraph wlock0(m_srw0);
                    GraphMultiNode* n = GraphExt_RemoveTree568(m_tree568, *(const uint32_t*)(cur + 0xc), cur);
                    if (n != NULL) GraphExt_InsertTempTree568(&tempTree568, n, true);
                }
            } else if (tag == 0xfdbc6fe2u) {
                if (recSize >= 0x18) {
                    GraphMultiNode* n;
                    {
                        ScopedLock lock4(m_lock4);
                        n = GraphExt_RemoveTree558(m_tree558, *(const uint32_t*)(cur + 0xc), cur);
                    }
                    if (n != NULL) GraphExt_InsertTempTree558(&tempTree558, n, true);
                }
            } else if (tag == 0x3cc43f64u || tag == 0xf96787edu) {
                if (recSize >= 0x28) {
                    ScopedSRWWriteLockGraph wlock0(m_srw0);
                    GraphMultiNode* n = GraphExt_RemoveTree528(m_tree528, *(const uint32_t*)(cur + 8), cur);
                    if (n != NULL) GraphExt_InsertTempAsset(&tempTree528, n, true);
                }
            } else if (tag == 0xb4043521u) {
                if (recSize >= 0x20) {
                    ScopedSRWWriteLockGraph wlock0(m_srw0);
                    GraphRawListNode* n = GraphExt_RemoveList578(m_list578, cur);
                    if (n != NULL) tempListB.PushBackRaw(n);
                }
            } else if (tag == 0x6d8c8f46u || tag == 0xae4741deu || tag == 0xbfc43b5du) {
                if (recSize >= 0x20) {
                    ScopedSRWWriteLockGraph wlock4(m_srw4);
                    GraphMultiNode* n = GraphExt_RemoveTree538(m_tree538, *(const uint32_t*)(cur + 8), cur);
                    if (n != NULL) GraphExt_InsertTempTree538(&tempTree538, n, true);
                }
            }
            cur += recSize;
        }

        if (tempTree538.m_root != NULL || tempTree548.m_root != NULL) {
            GraphChainList tempChains;
            GraphChainGroupList tempGroups;
            bool hasActive = false;

            {
                ScopedSRWReadLock rlock2(m_srw2);
                for (GraphChainGroup* grp = m_chainGrpHead; grp != NULL; ) {
                    if (FindInMultiTree(tempTree548.m_root, grp->m_bank48->m_key, grp->m_bank48->m_data38)) {
                        GraphChainGroup* nextGrp = grp->m_next;
                        GraphExt_RemoveChainGroupList(&m_chainGrpListVtbl, grp);
                        for (GraphChainRefItem* ref = grp->m_refHead60; ref != NULL; ) {
                            GraphChainRefItem* nextRef = ref->m_next;
                            GraphChainNode* found0 = NULL;
                            for (GraphChainNode* ch = m_chainList0Head; ch != NULL; ch = ch->m_next) {
                                if (ch == ref->m_chain18) {
                                    found0 = ch;
                                    break;
                                }
                            }
                            if (found0 != NULL) {
                                GraphExt_RemoveChainList0(&m_chainList0Vtbl, found0);
                                GraphExt_SoundChain_StopAll(found0, false);
                                UnlinkChainFromGroupTree(m_chainGrpTreeRoot, found0);
                                tempChains.PushBackRaw(found0);
                                GraphExt_ChainGroup_RemoveRef(&grp->m_refListVtbl58, ref);
                                PushChainRefToDone(grp, ref);
                            } else {
                                for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ch = ch->m_next) {
                                    if (ch == ref->m_chain18) {
                                        hasActive = true;
                                        break;
                                    }
                                }
                            }
                            ref = nextRef;
                        }
                        tempGroups.PushBackRaw(grp);
                        grp = nextGrp;
                    } else {
                        grp = grp->m_next;
                    }
                }
                for (GraphChainNode* ch = m_chainList0Head; ch != NULL; ) {
                    if (FindInMultiTree(tempTree538.m_root, ch->m_bank48->m_key, ch->m_bank48->m_data38)) {
                        GraphChainNode* nextCh = ch->m_next;
                        GraphExt_RemoveChainList0(&m_chainList0Vtbl, ch);
                        GraphExt_SoundChain_StopAll(ch, false);
                        UnlinkChainFromGroupTree(m_chainGrpTreeRoot, ch);
                        tempChains.PushBackRaw(ch);
                        ch = nextCh;
                    } else {
                        ch = ch->m_next;
                    }
                }
                for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ch = ch->m_next) {
                    if (FindInMultiTree(tempTree538.m_root, ch->m_bank48->m_key, ch->m_bank48->m_data38)) {
                        hasActive = true;
                        break;
                    }
                }
            }

            if (hasActive) {
                for (;;) {
                    bool imm = (m_ext190 == NULL);
                    if (m_ext190 != NULL && V770() != 0) {
                        imm = true;
                    }
                    bool stillWaiting = false;
                    {
                        ScopedSRWWriteLockGraph wlock2(m_srw2);
                        if (m_b350 != 0) {
                            void* ready = _InterlockedExchangePointer(&m_chainReady4f8, NULL);
                            if (ready != NULL) {
                                uint64_t* slots = (uint64_t*)ready;
                                for (uint32_t i = 0; i < m_busCount3d8; ++i) {
                                    void* itemPtr = (void*)slots[i * 2];
                                    if (itemPtr == NULL) break;
                                    for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ch = ch->m_next) {
                                        bool matched = false;
                                        for (GraphChainItem* ci = ch->m_items68; ci != NULL; ci = ci->m_next) {
                                            if (ci == itemPtr) {
                                                matched = true;
                                                break;
                                            }
                                        }
                                        if (matched) {
                                            slots[i * 2] = 0;
                                            slots[i * 2 + 1] = 0;
                                            break;
                                        }
                                    }
                                }
                                _InterlockedCompareExchangePointer(&m_chainReady4f8, ready, NULL);
                            }
                        }
                        for (GraphChainGroup* grp = tempGroups.m_head; grp != NULL; grp = grp->m_next) {
                            for (GraphChainRefItem* ref = grp->m_refHead60; ref != NULL; ) {
                                GraphChainRefItem* nextRef = ref->m_next;
                                for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ) {
                                    GraphChainNode* nextCh = ch->m_next;
                                    if (ch == ref->m_chain18) {
                                        if (GraphExt_SoundChain_StopAll(ch, imm || m_b350 != 0) == 1) {
                                            stillWaiting = true;
                                        } else {
                                            RemoveChainFromDoubleList(m_chainList1Head, m_chainList1Tail, m_chainList1Count, ch);
                                            UnlinkChainFromGroupTree(m_chainGrpTreeRoot, ch);
                                            tempChains.PushBackRaw(ch);
                                            RemoveChainRefFromActive(grp, ref);
                                            PushChainRefToDone(grp, ref);
                                        }
                                    }
                                    ch = nextCh;
                                }
                                ref = nextRef;
                            }
                        }
                        for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ) {
                            GraphChainNode* nextCh = ch->m_next;
                            if (FindInMultiTree(tempTree538.m_root, ch->m_bank48->m_key, ch->m_bank48->m_data38)) {
                                if (GraphExt_SoundChain_StopAll(ch, imm || m_b350 != 0) == 1) {
                                    stillWaiting = true;
                                } else {
                                    RemoveChainFromDoubleList(m_chainList1Head, m_chainList1Tail, m_chainList1Count, ch);
                                    UnlinkChainFromGroupTree(m_chainGrpTreeRoot, ch);
                                    tempChains.PushBackRaw(ch);
                                }
                            }
                            ch = nextCh;
                        }
                    }
                    if (!stillWaiting) {
                        break;
                    }
                    Event_Reset(&m_event520);
                    Event_Wait(&m_event520, 5);
                }
            }

            {
                ScopedSRWReadLock rlock2(m_srw2);
                for (GraphChainNode* ch = m_chainList2Head; ch != NULL; ) {
                    GraphChainNode* nextCh = ch->m_next;
                    if (FindInMultiTree(tempTree538.m_root, ch->m_bank48->m_key, ch->m_bank48->m_data38)) {
                        RemoveChainFromDoubleList(m_chainList2Head, m_chainList2Tail, m_chainList2Count, ch);
                        UnlinkChainFromGroupTree(m_chainGrpTreeRoot, ch);
                        tempChains.PushBackRaw(ch);
                    }
                    ch = nextCh;
                }
                for (GraphChainGroup* grp = m_chainGrpHead; grp != NULL; ) {
                    GraphChainGroup* nextGrp = grp->m_next;
                    if (!GraphExt_CheckChainGroupActive(this, grp)) {
                        RemoveChainGroupFromDoubleList(m_chainGrpHead, m_chainGrpTail, m_chainGrpCount, grp);
                        tempGroups.PushBackRaw(grp);
                    }
                    grp = nextGrp;
                }
            }

            while (GraphChainNode* ch = tempChains.PopFrontRaw()) {
                GraphExt_DestroyChainNode(this, ch);
            }
            while (GraphChainGroup* grp = tempGroups.PopFrontRaw()) {
                if (m_meterCb) m_meterCb->OnV090(grp->m_key);
                GraphExt_RemoveChainGroupTree(&m_chainGrpTreeVtbl, grp);
                void* userData = NULL;
                GraphExt_SoundChain_GetUserData(grp, &userData);
                grp->~GraphChainGroup();
                if (m_meterCb) GraphExt_FreeWithCb(this, grp);
                else m_alloc1->Free(grp);
                if (userData != NULL) {
                    _InterlockedDecrement(&((GraphMultiNode*)userData)->m_ref40);
                }
            }
        }

        if (tempTree528.m_root != NULL) {
            GraphMultiNode* r = tempTree528.m_root;
            GraphExt_DestroyTree528(r);
            tempTree528.m_root = NULL;
            _InterlockedDecrement(&r->m_ref40);
            r->~GraphMultiNode();
        }
        if (tempTree538.m_root != NULL) {
            GraphMultiNode* r = tempTree538.m_root;
            GraphExt_DestroyTree538(r);
            tempTree538.m_root = NULL;
            _InterlockedDecrement(&r->m_ref40);
            r->~GraphMultiNode();
        }
        if (tempTree558.m_root != NULL) {
            GraphMultiNode* r = tempTree558.m_root;
            GraphExt_DestroyTree558(r);
            tempTree558.m_root = NULL;
            _InterlockedDecrement(&r->m_ref40);
            r->~GraphMultiNode();
        }
        if (tempTree548.m_root != NULL) {
            GraphMultiNode* r = tempTree548.m_root;
            GraphExt_DestroyTree548(r);
            tempTree548.m_root = NULL;
            _InterlockedDecrement(&r->m_ref40);
            r->~GraphMultiNode();
        }
        if (tempTree568.m_root != NULL) {
            GraphMultiNode* r = tempTree568.m_root;
            GraphExt_DestroyTree568(r);
            tempTree568.m_root = NULL;
            _InterlockedDecrement(&r->m_ref40);
            r->~GraphMultiNode();
        }
        while (GraphRawListNode* n = tempListA.PopFrontRaw()) {
            n->~GraphRawListNode();
        }
        while (GraphRawListNode* n = tempListB.PopFrontRaw()) {
            n->~GraphRawListNode();
        }
    } else if (bankKind == 0x1a487b77u) {
        GraphTempAssetTree tempTree598;
        GraphTempAssetTree tempTree5a8;
        GraphTempAssetTree tempTree5b8;

        const uint8_t* end = data + limit;
        const uint8_t* cur = data + 0x40;
        while (cur + 8 < end) {
            uint32_t tag = *(const uint32_t*)cur;
            uint32_t recSize = *(const uint32_t*)(cur + 4);
            if (tag == 0) {
                break;
            }
            if (tag == 0xf13bd2a9u) {
                if (recSize >= 0x38) {
                    ScopedSRWWriteLockGraph wlock0(m_srw0);
                    GraphMultiNode* n = GraphExt_RemoveTree598(m_tree598, *(const uint32_t*)(cur + 8), cur);
                    if (n != NULL) {
                        GraphExt_InsertTempTree598(&tempTree598, n, true);
                        if (m_meterCb) {
                            GraphSoundInfo info;
                            info.u00 = *(const uint32_t*)(cur + 8);
                            info.u04 = 4;
                            info.u08 = 0;
                            info.u0c = *(const uint32_t*)(cur + 0x14);
                            info.u10 = 0;
                            info.u14 = 0;
                            m_meterCb->OnUnregisterSoundInfo(&info, flag8);
                        }
                    }
                }
            } else if (tag == 0xcabe6f83u) {
                if (recSize >= 0x28) {
                    ScopedSRWWriteLockGraph wlock0(m_srw0);
                    GraphMultiNode* n = GraphExt_RemoveTree598(m_tree598, *(const uint32_t*)(cur + 8), cur);
                    if (n != NULL) {
                        GraphExt_InsertTempTree598(&tempTree598, n, true);
                        if (m_meterCb) {
                            GraphSoundInfo info;
                            info.u00 = *(const uint32_t*)(cur + 8);
                            info.u04 = GraphExt_GetKtsrEntryType(cur);
                            info.u08 = 0;
                            info.u0c = 0;
                            info.u10 = 0;
                            info.u14 = 0;
                            m_meterCb->OnUnregisterSoundInfo(&info, flag8);
                        }
                    }
                }
            } else if (tag == 0xc18ec4c9u) {
                if (recSize >= 0x3c) {
                    ScopedSRWWriteLockGraph wlock0(m_srw0);
                    GraphMultiNode* n = GraphExt_RemoveTree598(m_tree598, *(const uint32_t*)(cur + 8), cur);
                    if (n != NULL) {
                        GraphExt_InsertTempTree598(&tempTree598, n, true);
                        if (m_meterCb) {
                            GraphSoundInfo info;
                            info.u00 = *(const uint32_t*)(cur + 8);
                            info.u04 = GraphExt_GetKtsrEntryType(cur);
                            info.u08 = (*(const uint32_t*)(cur + 0x10) >> 2) & 1;
                            info.u0c = *(const uint32_t*)(cur + 0x2c);
                            info.u10 = *(const uint32_t*)(cur + 0x1c);
                            info.u14 = 0;
                            m_meterCb->OnUnregisterSoundInfo(&info, flag8);
                        }
                    }
                }
            } else if (tag == 0x70cbccc5u) {
                if (recSize >= 0x1c) {
                    uint32_t flags = *(const uint32_t*)(cur + 0x0c) & 0xf0000u;
                    if (flags == 0x10000u) {
                        ScopedSRWWriteLockGraph wlock0(m_srw0);
                        GraphMultiNode* n = GraphExt_RemoveTree5b8(m_tree5b8, *(const uint32_t*)(cur + 8), cur);
                        if (n != NULL) {
                            GraphExt_InsertTempTree5b8(&tempTree5b8, n, true);
                            if (m_meterCb) {
                                GraphResInfo info;
                                info.u00 = *(const uint32_t*)(cur + 8);
                                info.u04 = 2;
                                m_meterCb->OnUnregisterResInfo(&info, flag8);
                            }
                        }
                    } else if (flags == 0) {
                        ScopedSRWWriteLockGraph wlock0(m_srw0);
                        GraphMultiNode* n = GraphExt_RemoveTree5a8(m_tree5a8, *(const uint32_t*)(cur + 8), cur);
                        if (n != NULL) {
                            GraphExt_InsertTempTree5a8(&tempTree5a8, n, true);
                            if (m_meterCb) {
                                GraphResInfo info;
                                info.u00 = *(const uint32_t*)(cur + 8);
                                info.u04 = 1;
                                m_meterCb->OnUnregisterResInfo(&info, flag8);
                            }
                        }
                    }
                }
            } else if (tag == 0x368c88bdu) {
                if (recSize >= 0x30) {
                    ScopedSRWWriteLockGraph wlock0(m_srw0);
                    GraphMultiNode* n = GraphExt_RemoveTree598(m_tree598, *(const uint32_t*)(cur + 8), cur);
                    if (n != NULL) {
                        GraphExt_InsertTempTree598(&tempTree598, n, true);
                        if (m_meterCb) {
                            GraphSoundInfo info;
                            info.u00 = *(const uint32_t*)(cur + 8);
                            info.u04 = GraphExt_GetKtsrEntryType(cur);
                            info.u08 = (*(const uint32_t*)(cur + 0x0c) >> 1) & 1;
                            info.u0c = *(const uint32_t*)(cur + 0x2c);
                            info.u10 = *(const uint32_t*)(cur + 0x18);
                            info.u14 = 0;
                            m_meterCb->OnUnregisterSoundInfo(&info, flag8);
                        }
                    }
                }
            }
            cur += recSize;
        }

        if (tempTree598.m_root != NULL || tempTree5a8.m_root != NULL || tempTree5b8.m_root != NULL) {
            GraphTempAssetTree tempAssets;
            GraphSub278List tempSub278;
            GraphSoundInstList tempSfx;
            GraphSoundInstList tempStr;
            GraphSoundInstList tempMem;
            GraphSfxSlotList tempSfxSlots;
            GraphSlotList tempStrSlots;
            bool hasSfx1 = false;
            bool hasStr1 = false;
            bool hasMem1 = false;

            {
                ScopedSRWReadLock rlock2(m_srw2);
                for (GraphSoundInstance* it = m_sfxList0; it != NULL; ) {
                    if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                        FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                        GraphSoundInstance* next = it->m_next;
                        if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, 2);
                        GraphExt_RemoveSfxList0(&m_sfxList0Vtbl, it);
                        GraphExt_SoundOwner_StopAll(it, &tempSfxSlots, true);
                        it->m_state60 = 4;
                        if ((it->m_flags64.raw & 1) != 0) {
                            GraphSoundObj* pl = it->AsPlayer();
                            GraphExt_RemoveSoundLimits(this, pl);
                            if (pl->m_catNode90 != NULL) GraphExt_SoundCategory_Remove(pl->m_catNode90, pl);
                            {
                                ScopedSRWWriteLockGraph wlock0(m_srw0);
                                GraphExt_SoundOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                            }
                            pl->UpdateSnapshot();
                            GraphExt_PushSfxDone(&m_sfxDoneVtbl, it);
                            GraphExt_SoundOwner_ReleaseAssets(it);
                        } else {
                            tempSfx.PushBackRaw(it);
                        }
                        it = next;
                    } else {
                        it = it->m_next;
                    }
                }
                for (GraphSoundInstance* it = m_strList0; it != NULL; ) {
                    if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                        FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                        GraphSoundInstance* next = it->m_next;
                        if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, 2);
                        GraphExt_RemoveStrList0(&m_strList0Vtbl, it);
                        GraphExt_EffectOwner_StopAll(it, &tempStrSlots, true);
                        it->m_state60 = 4;
                        if ((it->m_flags64.raw & 1) != 0) {
                            GraphSoundObj* pl = it->AsPlayer();
                            GraphExt_RemoveSoundLimits(this, pl);
                            if (pl->m_catNode90 != NULL) GraphExt_SoundCategory_Remove(pl->m_catNode90, pl);
                            {
                                ScopedSRWWriteLockGraph wlock0(m_srw0);
                                GraphExt_EffectOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                            }
                            pl->UpdateSnapshot();
                            GraphExt_PushStrDone(&m_strDoneVtbl, it);
                            GraphExt_EffectOwner_ReleaseAssets(it);
                        } else {
                            tempStr.PushBackRaw(it);
                        }
                        it = next;
                    } else {
                        it = it->m_next;
                    }
                }
                for (GraphSoundInstance* it = m_memList0; it != NULL; ) {
                    if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                        FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                        GraphSoundInstance* next = it->m_next;
                        if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, 2);
                        GraphExt_RemoveMemList0(&m_memList0Vtbl, it);
                        GraphExt_MemOwner_StopAll(it);
                        it->m_state60 = 4;
                        if ((it->m_flags64.raw & 1) != 0) {
                            RemoveSoundInstanceLimits(it);
                            {
                                ScopedSRWWriteLockGraph wlock0(m_srw0);
                                GraphExt_MemOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                            }
                            it->AsPlayer()->UpdateSnapshot();
                            GraphExt_PushMemDone(&m_memDoneVtbl, it);
                            GraphExt_MemOwner_ReleaseAssets(it);
                        } else {
                            tempMem.PushBackRaw(it);
                        }
                        it = next;
                    } else {
                        it = it->m_next;
                    }
                }
                for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
                    if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                        FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                        hasSfx1 = true;
                        break;
                    }
                }
                for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
                    if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                        FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                        hasStr1 = true;
                        break;
                    }
                }
                for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
                    if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                        FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                        hasMem1 = true;
                        break;
                    }
                }
            }

            if (hasSfx1 || hasStr1 || hasMem1) {
                ScopedSRWWriteLockGraph wlock2(m_srw2);
                if (hasSfx1) {
                    for (GraphSoundInstance* it = m_sfxList1; it != NULL; ) {
                        if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                            FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                            GraphSoundInstance* next = it->m_next;
                            if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, 2);
                            RemoveInstFromDoubleList(m_sfxList1, m_sfxList1Tail, m_sfxList1Count, it);
                            GraphExt_SoundOwner_StopAll(it, &tempSfxSlots, true);
                            it->m_state60 = 4;
                            if ((it->m_flags64.raw & 1) != 0) {
                                RemoveSoundInstanceLimits(it);
                                {
                                    ScopedSRWWriteLockGraph wlock0(m_srw0);
                                    GraphExt_SoundOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                                }
                                it->AsPlayer()->UpdateSnapshot();
                                PushInstToDoubleList(m_sfxDoneHead, m_sfxDoneTail, m_sfxDoneCount, it);
                                GraphExt_SoundOwner_ReleaseAssets(it);
                            } else {
                                tempSfx.PushBackRaw(it);
                            }
                            it = next;
                        } else {
                            it = it->m_next;
                        }
                    }
                }
                if (hasStr1) {
                    for (GraphSoundInstance* it = m_strList1; it != NULL; ) {
                        if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                            FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                            GraphSoundInstance* next = it->m_next;
                            if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, 2);
                            RemoveInstFromDoubleList(m_strList1, m_strList1Tail, m_strList1Count, it);
                            GraphExt_EffectOwner_StopAll(it, &tempStrSlots, true);
                            it->m_state60 = 4;
                            if ((it->m_flags64.raw & 1) != 0) {
                                RemoveSoundInstanceLimits(it);
                                {
                                    ScopedSRWWriteLockGraph wlock0(m_srw0);
                                    GraphExt_EffectOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                                }
                                it->AsPlayer()->UpdateSnapshot();
                                PushInstToDoubleList(m_strDoneHead, m_strDoneTail, m_strDoneCount, it);
                                GraphExt_EffectOwner_ReleaseAssets(it);
                            } else {
                                tempStr.PushBackRaw(it);
                            }
                            it = next;
                        } else {
                            it = it->m_next;
                        }
                    }
                }
                if (hasMem1) {
                    for (GraphSoundInstance* it = m_memList1; it != NULL; ) {
                        if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                            FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                            GraphSoundInstance* next = it->m_next;
                            if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, 2);
                            RemoveInstFromDoubleList(m_memList1, m_memList1Tail, m_memList1Count, it);
                            GraphExt_MemOwner_StopAll(it);
                            it->m_state60 = 4;
                            if ((it->m_flags64.raw & 1) != 0) {
                                RemoveSoundInstanceLimits(it);
                                {
                                    ScopedSRWWriteLockGraph wlock0(m_srw0);
                                    GraphExt_MemOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                                }
                                it->AsPlayer()->UpdateSnapshot();
                                PushInstToDoubleList(m_memDoneHead, m_memDoneTail, m_memDoneCount, it);
                                GraphExt_MemOwner_ReleaseAssets(it);
                            } else {
                                tempMem.PushBackRaw(it);
                            }
                            it = next;
                        } else {
                            it = it->m_next;
                        }
                    }
                }
            }

            if (tempSfxSlots.m_count > 0) {
                _InterlockedExchange(&m_l9a0, 1);
                void* pktBuf = _InterlockedExchangePointer(&m_sfxPktBuf490, NULL);
                while (pktBuf == NULL && V770() == 0) {
                    Event_Reset(&m_event500);
                    Event_Wait(&m_event500, 5);
                    pktBuf = _InterlockedExchangePointer(&m_sfxPktBuf490, NULL);
                }
                _InterlockedExchange(&m_l9a0, 0);
                if (pktBuf != NULL) {
                    for (uint32_t i = 0; i < m_sfxPktCount1a8; ++i) {
                        *(uint32_t*)((uint8_t*)pktBuf + (size_t)i * 0x78) = 0;
                    }
                    {
                        ScopedSRWWriteLockGraph wlock1(m_srw1);
                        while (GraphSfxSlotNode* slot = tempSfxSlots.PopFrontRaw()) {
                            GraphExt_SfxSlot_RequestStop(slot, (uint8_t*)pktBuf + (size_t)slot->m_idx18 * 0x78);
                            if (slot->m_prev == NULL && slot->m_next == NULL) {
                                if (m_sfxSlotTail1c0 != NULL) {
                                    slot->m_prev = m_sfxSlotTail1c0;
                                    m_sfxSlotTail1c0->m_next = slot;
                                } else {
                                    m_sfxSlotHead1b8 = slot;
                                }
                                m_sfxSlotTail1c0 = slot;
                                ++m_sfxSlotCount1c8;
                            }
                        }
                    }
                    _InterlockedCompareExchangePointer(&m_sfxPktReady498, pktBuf, NULL);
                } else {
                    ScopedSRWWriteLockGraph wlock1(m_srw1);
                    while (GraphSfxSlotNode* slot = tempSfxSlots.PopFrontRaw()) {
                        if (slot->m_prev == NULL && slot->m_next == NULL) {
                            if (m_sfxSlotTail1c0 != NULL) {
                                slot->m_prev = m_sfxSlotTail1c0;
                                m_sfxSlotTail1c0->m_next = slot;
                            } else {
                                m_sfxSlotHead1b8 = slot;
                            }
                            m_sfxSlotTail1c0 = slot;
                            ++m_sfxSlotCount1c8;
                        }
                    }
                }
            }

            if (tempStrSlots.m_count > 0) {
                _InterlockedExchange(&m_l9a0, 1);
                void* pktBuf = _InterlockedExchangePointer(&m_strPktBuf4c0, NULL);
                while (pktBuf == NULL && V770() == 0) {
                    Event_Reset(&m_event510);
                    Event_Wait(&m_event510, 5);
                    pktBuf = _InterlockedExchangePointer(&m_strPktBuf4c0, NULL);
                }
                _InterlockedExchange(&m_l9a0, 0);
                if (pktBuf != NULL) {
                    for (uint32_t i = 0; i < m_streamPktCount1d0; ++i) {
                        *(uint32_t*)((uint8_t*)pktBuf + (size_t)i * 0x98) = 0;
                    }
                    {
                        ScopedSRWWriteLockGraph wlock1(m_srw1);
                        while (GraphSlotNode* slot = tempStrSlots.PopFrontRaw()) {
                            GraphExt_StreamSlot_RequestStop(slot, (uint8_t*)pktBuf + (size_t)slot->m_idx20 * 0x98);
                            slot->m_pool18->PushBackRaw(slot);
                        }
                    }
                    _InterlockedCompareExchangePointer(&m_strPktReady4c8, pktBuf, NULL);
                } else {
                    ScopedSRWWriteLockGraph wlock1(m_srw1);
                    while (GraphSlotNode* slot = tempStrSlots.PopFrontRaw()) {
                        slot->m_pool18->PushBackRaw(slot);
                    }
                }
            }

            {
                ScopedSRWReadLock rlock2(m_srw2);
                for (GraphSoundInstance* it = m_sfxDoneHead; it != NULL; ) {
                    if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                        FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                        GraphSoundInstance* next = it->m_next;
                        if ((it->m_flags64.raw & 1) != 0) {
                            GraphExt_SoundOwner_ReleaseAssets(it);
                        } else {
                            GraphExt_RemoveSfxList0(&m_sfxDoneVtbl, it);
                            tempSfx.PushBackRaw(it);
                        }
                        it = next;
                    } else {
                        it = it->m_next;
                    }
                }
                for (GraphSoundInstance* it = m_strDoneHead; it != NULL; ) {
                    if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                        FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                        GraphSoundInstance* next = it->m_next;
                        if ((it->m_flags64.raw & 1) != 0) {
                            GraphExt_EffectOwner_ReleaseAssets(it);
                        } else {
                            GraphExt_RemoveStrList0(&m_strDoneVtbl, it);
                            tempStr.PushBackRaw(it);
                        }
                        it = next;
                    } else {
                        it = it->m_next;
                    }
                }
                for (GraphSoundInstance* it = m_memDoneHead; it != NULL; ) {
                    if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL &&
                        FindInMultiTree(tempTree598.m_root, it->m_bankRef70->m_key30, it->m_bankRef70->m_data38)) {
                        GraphSoundInstance* next = it->m_next;
                        if ((it->m_flags64.raw & 1) != 0) {
                            GraphExt_MemOwner_ReleaseAssets(it);
                        } else {
                            GraphExt_RemoveMemList0(&m_memDoneVtbl, it);
                            tempMem.PushBackRaw(it);
                        }
                        it = next;
                    } else {
                        it = it->m_next;
                    }
                }
                for (GraphSoundInstance* it = tempSfx.m_head; it != NULL; it = it->m_next) {
                    RemoveSoundInstanceLimits(it);
                    {
                        ScopedSRWWriteLockGraph wlock0(m_srw0);
                        GraphExt_SoundOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                    }
                    GraphExt_RemoveSfxTree(&m_sfxTreeVtbl, it);
                }
                for (GraphSoundInstance* it = tempStr.m_head; it != NULL; it = it->m_next) {
                    RemoveSoundInstanceLimits(it);
                    {
                        ScopedSRWWriteLockGraph wlock0(m_srw0);
                        GraphExt_EffectOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                    }
                    GraphExt_RemoveStrTree(&m_strTreeVtbl, it);
                }
                for (GraphSoundInstance* it = tempMem.m_head; it != NULL; it = it->m_next) {
                    RemoveSoundInstanceLimits(it);
                    {
                        ScopedSRWWriteLockGraph wlock0(m_srw0);
                        GraphExt_MemOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                    }
                    GraphExt_RemoveMemTree(&m_memTreeVtbl, it);
                }
            }

            while (GraphSoundInstance* it = tempSfx.PopFrontRaw()) {
                GraphExt_DestroySfxInst(this, it, &tempSub278);
            }
            while (GraphSoundInstance* it = tempStr.PopFrontRaw()) {
                GraphExt_DestroyStreamInst(this, it, &tempSub278);
            }
            while (GraphSoundInstance* it = tempMem.PopFrontRaw()) {
                GraphExt_DestroyMemInst(this, it, &tempSub278);
            }
            for (GraphSub278Node* node = tempSub278.PopFrontRaw(); node != NULL; node = tempSub278.PopFrontRaw()) {
                ScopedSRWWriteLockGraph wlock3(m_srw3);
                GraphExt_RemoveSub278FromTree(&m_tree888Vtbl, node);
                wlock3.Unlock();
                GraphExt_ReleaseSub278(this, node);
            }

            uintptr_t memStart = bank->m_mem60;
            uintptr_t memEnd = memStart + bank->m_memSize68;
            while (V770() == 0) {
                bool safe = true;
                SRWLock_LockShared(&m_srw1);
                for (GraphSfxSlotNode* slot = m_sfxSlotHead1b8; slot != NULL; slot = slot->m_next) {
                    if (slot->m_b30 != 0 && slot->m_memPtr28 >= memStart && slot->m_memPtr28 < memEnd) {
                        safe = false;
                        break;
                    }
                }
                GraphUnlockShared(&m_srw1);
                {
                    ScopedSRWWriteLockGraph wlock2(m_srw2);
                    for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
                        if (!GraphExt_SoundOwner_CheckMemorySafe(it, memStart, memEnd)) {
                            safe = false;
                        }
                    }
                }
                if (safe) break;
                if (!GraphExt_StepWorkersSfx(this, NULL)) {
                    Event_Reset(&m_event508);
                    Event_Wait(&m_event508, 5);
                }
            }

            while (V770() == 0) {
                bool safe = true;
                SRWLock_LockShared(&m_srw1);
                for (uint32_t i = 0; i < m_poolCount1e0; ++i) {
                    for (GraphSlotNode* slot = m_poolArr1d8[i].m_head; slot != NULL; slot = slot->m_next) {
                        if (slot->m_b40 != 0 || slot->m_b41 != 0 || slot->m_p70 != NULL) {
                            if (slot->m_memPtr38 >= memStart && slot->m_memPtr38 < memEnd) {
                                safe = false;
                                break;
                            }
                        }
                    }
                    if (!safe) break;
                }
                GraphUnlockShared(&m_srw1);
                {
                    ScopedSRWWriteLockGraph wlock2(m_srw2);
                    for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
                        if (!GraphExt_EffectOwner_CheckMemRange(it, memStart, memEnd)) {
                            safe = false;
                        }
                    }
                }
                if (safe) break;
                if (!GraphExt_StepWorkersStream(this, NULL)) {
                    Event_Reset(&m_event518);
                    Event_Wait(&m_event518, 5);
                }
            }

            if (tempTree598.m_root != NULL) {
                GraphMultiNode* r = tempTree598.m_root;
                GraphExt_DestroyTree598(r);
                tempTree598.m_root = NULL;
                _InterlockedDecrement(&r->m_ref40);
                r->~GraphMultiNode();
            }
            if (tempTree5a8.m_root != NULL) {
                GraphMultiNode* r = tempTree5a8.m_root;
                GraphExt_DestroyTree5a8(r);
                tempTree5a8.m_root = NULL;
                _InterlockedDecrement(&r->m_ref40);
                r->~GraphMultiNode();
            }
            if (tempTree5b8.m_root != NULL) {
                GraphMultiNode* r = tempTree5b8.m_root;
                GraphExt_DestroyTree5b8(r);
                _InterlockedDecrement(&r->m_ref40);
                r->~GraphMultiNode();
            }
        }
    } else if (bankKind == 0x414cf273u) {
        GraphTempAssetTree tempTree538;
        GraphTempAssetTree tempTree548;

        const uint8_t* end = data + limit;
        const uint8_t* cur = data + 0x40;
        while (cur + 8 < end) {
            uint32_t tag = *(const uint32_t*)cur;
            uint32_t recSize = *(const uint32_t*)(cur + 4);
            if (tag == 0) {
                break;
            }
            if (tag == 0x6d8c8f46u || tag == 0xae4741deu || tag == 0xbfc43b5du) {
                if (recSize >= 0x20) {
                    ScopedSRWWriteLockGraph wlock4(m_srw4);
                    GraphMultiNode* n = GraphExt_RemoveTree538(m_tree538, *(const uint32_t*)(cur + 8), cur);
                    if (n != NULL) GraphExt_InsertTempTree538(&tempTree538, n, true);
                }
            } else if (tag == 0x3839ee60u || tag == 0x64bb7179u) {
                if (recSize >= 0x2c) {
                    ScopedSRWWriteLockGraph wlock4(m_srw4);
                    GraphMultiNode* n = GraphExt_RemoveTree548(m_tree548, *(const uint32_t*)(cur + 0xc), cur);
                    if (n != NULL) GraphExt_InsertTempTree548(&tempTree548, n, true);
                }
            }
            cur += recSize;
        }

        if (tempTree538.m_root != NULL || tempTree548.m_root != NULL) {
            GraphChainList tempChains;
            GraphChainGroupList tempGroups;
            bool hasActive = false;

            {
                ScopedSRWReadLock rlock2(m_srw2);
                for (GraphChainGroup* grp = m_chainGrpHead; grp != NULL; ) {
                    if (FindInMultiTree(tempTree548.m_root, grp->m_bank48->m_key, grp->m_bank48->m_data38)) {
                        GraphChainGroup* nextGrp = grp->m_next;
                        GraphExt_RemoveChainGroupList(&m_chainGrpListVtbl, grp);
                        for (GraphChainRefItem* ref = grp->m_refHead60; ref != NULL; ) {
                            GraphChainRefItem* nextRef = ref->m_next;
                            GraphChainNode* found0 = NULL;
                            for (GraphChainNode* ch = m_chainList0Head; ch != NULL; ch = ch->m_next) {
                                if (ch == ref->m_chain18) {
                                    found0 = ch;
                                    break;
                                }
                            }
                            if (found0 != NULL) {
                                GraphExt_RemoveChainList0(&m_chainList0Vtbl, found0);
                                GraphExt_SoundChain_StopAll(found0, false);
                                GraphExt_RemoveChainHelper1(this, found0);
                                tempChains.PushBackRaw(found0);
                                GraphExt_ChainGroup_RemoveRef(&grp->m_refListVtbl58, ref);
                                GraphExt_PushDoneRef(&grp->m_doneRefVtbl78, ref);
                            } else {
                                for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ch = ch->m_next) {
                                    if (ch == ref->m_chain18) {
                                        hasActive = true;
                                        break;
                                    }
                                }
                            }
                            ref = nextRef;
                        }
                        tempGroups.PushBackRaw(grp);
                        grp = nextGrp;
                    } else {
                        grp = grp->m_next;
                    }
                }
                for (GraphChainNode* ch = m_chainList0Head; ch != NULL; ) {
                    if (FindInMultiTree(tempTree538.m_root, ch->m_bank48->m_key, ch->m_bank48->m_data38)) {
                        GraphChainNode* nextCh = ch->m_next;
                        GraphExt_RemoveChainList0(&m_chainList0Vtbl, ch);
                        GraphExt_SoundChain_StopAll(ch, false);
                        GraphExt_RemoveChainHelper1(this, ch);
                        tempChains.PushBackRaw(ch);
                        ch = nextCh;
                    } else {
                        ch = ch->m_next;
                    }
                }
                for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ch = ch->m_next) {
                    if (FindInMultiTree(tempTree538.m_root, ch->m_bank48->m_key, ch->m_bank48->m_data38)) {
                        hasActive = true;
                        break;
                    }
                }
            }

            if (hasActive) {
                for (;;) {
                    bool imm = (m_ext190 == NULL);
                    if (m_ext190 != NULL && V770() != 0) {
                        imm = true;
                    }
                    bool stillWaiting = false;
                    {
                        ScopedSRWWriteLockGraph wlock2(m_srw2);
                        if (m_b350 != 0) {
                            void* ready = _InterlockedExchangePointer(&m_chainReady4f8, NULL);
                            if (ready != NULL) {
                                uint64_t* slots = (uint64_t*)ready;
                                for (uint32_t i = 0; i < m_busCount3d8; ++i) {
                                    void* itemPtr = (void*)slots[i * 2];
                                    if (itemPtr == NULL) break;
                                    for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ch = ch->m_next) {
                                        bool matched = false;
                                        for (GraphChainItem* ci = ch->m_items68; ci != NULL; ci = ci->m_next) {
                                            if (ci == itemPtr) {
                                                matched = true;
                                                break;
                                            }
                                        }
                                        if (matched) {
                                            slots[i * 2] = 0;
                                            slots[i * 2 + 1] = 0;
                                            break;
                                        }
                                    }
                                }
                                _InterlockedCompareExchangePointer(&m_chainReady4f8, ready, NULL);
                            }
                        }
                        for (GraphChainGroup* grp = tempGroups.m_head; grp != NULL; grp = grp->m_next) {
                            for (GraphChainRefItem* ref = grp->m_refHead60; ref != NULL; ) {
                                GraphChainRefItem* nextRef = ref->m_next;
                                for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ) {
                                    GraphChainNode* nextCh = ch->m_next;
                                    if (ch == ref->m_chain18) {
                                        if (GraphExt_SoundChain_StopAll(ch, imm || m_b350 != 0) == 1) {
                                            stillWaiting = true;
                                        } else {
                                            GraphExt_RemoveChainList0(&m_chainList1Vtbl, ch);
                                            UnlinkChainFromGroupTree(m_chainGrpTreeRoot, ch);
                                            tempChains.PushBackRaw(ch);
                                            GraphExt_ChainGroup_RemoveRef(&grp->m_refListVtbl58, ref);
                                            PushChainRefToDone(grp, ref);
                                        }
                                    }
                                    ch = nextCh;
                                }
                                ref = nextRef;
                            }
                        }
                        for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ) {
                            GraphChainNode* nextCh = ch->m_next;
                            if (FindInMultiTree(tempTree538.m_root, ch->m_bank48->m_key, ch->m_bank48->m_data38)) {
                                if (GraphExt_SoundChain_StopAll(ch, imm || m_b350 != 0) == 1) {
                                    stillWaiting = true;
                                } else {
                                    GraphExt_RemoveChainList0(&m_chainList1Vtbl, ch);
                                    UnlinkChainFromGroupTree(m_chainGrpTreeRoot, ch);
                                    tempChains.PushBackRaw(ch);
                                }
                            }
                            ch = nextCh;
                        }
                    }
                    if (!stillWaiting) {
                        break;
                    }
                    Event_Reset(&m_event520);
                    Event_Wait(&m_event520, 5);
                }
            }

            {
                ScopedSRWReadLock rlock2(m_srw2);
                for (GraphChainNode* ch = m_chainList2Head; ch != NULL; ) {
                    GraphChainNode* nextCh = ch->m_next;
                    if (FindInMultiTree(tempTree538.m_root, ch->m_bank48->m_key, ch->m_bank48->m_data38)) {
                        GraphExt_RemoveChainList0(&m_chainList2Vtbl, ch);
                        UnlinkChainFromGroupTree(m_chainGrpTreeRoot, ch);
                        tempChains.PushBackRaw(ch);
                    }
                    ch = nextCh;
                }
                for (GraphChainGroup* grp = m_chainGrpHead; grp != NULL; ) {
                    GraphChainGroup* nextGrp = grp->m_next;
                    if (!GraphExt_CheckChainGroupActive(this, grp)) {
                        GraphExt_RemoveChainGroupList(&m_chainGrpListVtbl, grp);
                        tempGroups.PushBackRaw(grp);
                    }
                    grp = nextGrp;
                }
            }

            while (GraphChainNode* ch = tempChains.PopFrontRaw()) {
                GraphExt_DestroyChainNode(this, ch);
            }
            while (GraphChainGroup* grp = tempGroups.PopFrontRaw()) {
                GraphExt_DestroyChainGroup(this, grp);
            }
        }

        if (tempTree538.m_root != NULL) {
            GraphMultiNode* r = tempTree538.m_root;
            GraphExt_DestroyTree538(r);
            tempTree538.m_root = NULL;
            _InterlockedDecrement(&r->m_ref40);
            r->~GraphMultiNode();
        }
        if (tempTree548.m_root != NULL) {
            GraphMultiNode* r = tempTree548.m_root;
            GraphExt_DestroyTree548(r);
            _InterlockedDecrement(&r->m_ref40);
            r->~GraphMultiNode();
        }
    }

    if (bank->m_buf70 != NULL) {
        void* buf = bank->m_buf70;
        bank->m_buf70 = NULL;
        bank->m_bufSize78 = 0;
        if (flag8) {
            if (m_meterCb) GraphExt_FreeWithCb3(this, buf);
            else m_alloc3->Free(buf);
            if (m_meterCb) {
                if (m_alloc3 == m_alloc0) GraphExt_NotifyAlloc0(this);
                else GraphExt_NotifyAlloc3(this);
            }
        } else {
            if (m_meterCb) GraphExt_FreeWithCb2(this, buf);
            else m_alloc2->Free(buf);
            if (m_meterCb) {
                if (m_alloc2 == m_alloc0) GraphExt_NotifyAlloc0(this);
                else GraphExt_NotifyAlloc2(this);
            }
        }
    }
    return 0;
}

// FUNCTION: KTSL2 0x140374680
int32_t SoundEngineGraph::DetachStreamBank(GraphBankObj* bank, IGraphStreamObj** outStreamObj) {
    if (bank == NULL) {
        if (m_meterCb) m_meterCb->OnDetachBankStream(NULL, NULL, -1);
        return -1;
    }
    ScopedLock lock0(m_lock0);
    GraphTempAssetTree tempAssets;
    GraphBankObj* found = m_bankList378;
    while (found != NULL) {
        if (found == bank) break;
        found = found->m_next;
    }
    if (found == NULL) {
        if (m_meterCb) m_meterCb->OnDetachBankStream(bank, NULL, -1);
        return -1;
    }
    ScopedLock bankLock(found->m_lock20);
    if ((found->m_flags7c & 2) == 0) {
        if (m_meterCb) m_meterCb->OnDetachBankStream(bank, NULL, -55);
        return -55;
    }
    if (found->m_streamObj88 == NULL) {
        if (m_meterCb) m_meterCb->OnDetachBankStream(bank, NULL, -55);
        return -55;
    }
    IGraphStreamObj* streamObj = found->m_streamObj88;
    found->m_streamObj88 = NULL;

    GraphSub278List tempSub278;
    GraphSlotList tempSlots;
    GraphSoundInstList tempStreams;
    bool hasStr1 = false;
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = m_strList0; it != NULL; ) {
            GraphSoundObj* pl = it->AsPlayer();
            if ((pl->m_flags1c.raw & 4) == 0 && pl->m_bankRef28 != NULL && pl->m_bankRef28->m_owner48 == found) {
                GraphSoundInstance* next = it->m_next;
                if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, 2);
                GraphExt_RemoveStrList0(&m_strList0Vtbl, it);
                GraphExt_EffectOwner_StopAll(it, &tempSlots, true);
                it->m_state60 = 4;
                if ((it->m_flags64.raw & 1) != 0) {
                    RemoveSoundInstanceLimits(it);
                    {
                        ScopedSRWWriteLockGraph wlock0(m_srw0);
                        GraphExt_EffectOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                    }
                    pl->UpdateSnapshot();
                    if (it->m_prev == NULL && it->m_next == NULL) {
                        if (m_strDoneTail != NULL) {
                            it->m_prev = m_strDoneTail;
                            m_strDoneTail->m_next = it;
                        } else {
                            m_strDoneHead = it;
                        }
                        m_strDoneTail = it;
                        ++m_strDoneCount;
                    }
                    GraphExt_EffectOwner_ReleaseAssets(it);
                } else {
                    tempStreams.PushBackRaw(it);
                }
                it = next;
            } else {
                it = it->m_next;
            }
        }
        for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
            if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL && it->m_bankRef70->m_owner48 == found) {
                hasStr1 = true;
                break;
            }
        }
    }
    if (hasStr1) {
        ScopedSRWWriteLockGraph wlock2(m_srw2);
        for (GraphSoundInstance* it = m_strList1; it != NULL; ) {
            if ((it->m_flags64.raw & 4) == 0 && it->m_bankRef70 != NULL && it->m_bankRef70->m_owner48 == found) {
                GraphSoundInstance* next = it->m_next;
                if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, 2);
                --m_strList1Count;
                if (m_strList1 == it) {
                    m_strList1 = it->m_next;
                    if (m_strList1Tail == it) {
                        m_strList1Tail = NULL;
                    } else {
                        m_strList1->m_prev = NULL;
                    }
                } else if (m_strList1Tail == it) {
                    m_strList1Tail = it->m_prev;
                    m_strList1Tail->m_next = NULL;
                } else {
                    it->m_prev->m_next = it->m_next;
                    it->m_next->m_prev = it->m_prev;
                }
                it->m_next = NULL;
                it->m_prev = NULL;
                GraphExt_EffectOwner_StopAll(it, &tempSlots, true);
                it->m_state60 = 4;
                if ((it->m_flags64.raw & 1) != 0) {
                    RemoveSoundInstanceLimits(it);
                    {
                        ScopedSRWWriteLockGraph wlock0(m_srw0);
                        GraphExt_EffectOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
                    }
                    it->AsPlayer()->UpdateSnapshot();
                    if (it->m_prev == NULL && it->m_next == NULL) {
                        if (m_strDoneTail != NULL) {
                            it->m_prev = m_strDoneTail;
                            m_strDoneTail->m_next = it;
                        } else {
                            m_strDoneHead = it;
                        }
                        m_strDoneTail = it;
                        ++m_strDoneCount;
                    }
                    GraphExt_EffectOwner_ReleaseAssets(it);
                } else {
                    tempStreams.PushBackRaw(it);
                }
                it = next;
            } else {
                it = it->m_next;
            }
        }
    }
    if (tempSlots.m_count > 0) {
        _InterlockedExchange(&m_l9a0, 1);
        void* pktBuf = _InterlockedExchangePointer(&m_strPktBuf4c0, NULL);
        while (pktBuf == NULL && V770() == 0) {
            Event_Reset(&m_event510);
            Event_Wait(&m_event510, 5);
            pktBuf = _InterlockedExchangePointer(&m_strPktBuf4c0, NULL);
        }
        _InterlockedExchange(&m_l9a0, 0);
        if (pktBuf != NULL) {
            for (uint32_t i = 0; i < m_streamPktCount1d0; ++i) {
                *(uint32_t*)((uint8_t*)pktBuf + (size_t)i * 0x98) = 0;
            }
            {
                ScopedSRWWriteLockGraph wlock1(m_srw1);
                while (GraphSlotNode* slot = tempSlots.PopFrontRaw()) {
                    GraphExt_StreamSlot_RequestStop(slot, (uint8_t*)pktBuf + (size_t)slot->m_idx20 * 0x98);
                    slot->m_pool18->PushBackRaw(slot);
                }
            }
            _InterlockedCompareExchangePointer(&m_strPktReady4c8, pktBuf, NULL);
        } else {
            ScopedSRWWriteLockGraph wlock1(m_srw1);
            for (GraphSlotNode* slot = tempSlots.PopFrontRaw(); slot != NULL; slot = tempSlots.PopFrontRaw()) {
                slot->m_pool18->PushBackRaw(slot);
            }
        }
    }
    {
        ScopedSRWReadLock rlock(m_srw2);
        for (GraphSoundInstance* it = tempStreams.m_head; it != NULL; it = it->m_next) {
            RemoveSoundInstanceLimits(it);
            {
                ScopedSRWWriteLockGraph wlock0(m_srw0);
                GraphExt_EffectOwner_ReleaseUnusedBanks(it, m_tree528, &tempAssets);
            }
            GraphExt_RemoveStrTree(&m_strTreeVtbl, it);
        }
    }
    for (GraphSoundInstance* it = tempStreams.PopFrontRaw(); it != NULL; it = tempStreams.PopFrontRaw()) {
        GraphExt_DestroyStreamInst(this, it, &tempSub278);
    }
    for (GraphSub278Node* node = tempSub278.PopFrontRaw(); node != NULL; node = tempSub278.PopFrontRaw()) {
        ScopedSRWWriteLockGraph wlock3(m_srw3);
        GraphExt_RemoveSub278FromTree(&m_tree888Vtbl, node);
        wlock3.Unlock();
        if (m_meterCb) m_meterCb->OnDeleteSub278(node->m_key);
        node->~GraphSub278Node();
        if (m_meterCb) GraphExt_FreeWithCb(this, node);
        else m_alloc1->Free(node);
    }
    uintptr_t memStart = found->m_mem60;
    uintptr_t memEnd = memStart + found->m_memSize68;
    while (V770() == 0) {
        bool safe = true;
        SRWLock_LockShared(&m_srw1);
        for (uint32_t i = 0; i < m_poolCount1e0; ++i) {
            for (GraphSlotNode* slot = m_poolArr1d8[i].m_head; slot != NULL; slot = slot->m_next) {
                if (slot->m_b40 != 0 || slot->m_b41 != 0 || slot->m_p70 != NULL) {
                    if (slot->m_memPtr38 >= memStart && slot->m_memPtr38 < memEnd) {
                        safe = false;
                        break;
                    }
                }
            }
            if (!safe) break;
        }
        GraphUnlockShared(&m_srw1);
        {
            ScopedSRWWriteLockGraph wlock2(m_srw2);
            for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
                if (!GraphExt_EffectOwner_CheckMemRange(it, memStart, memEnd)) {
                    safe = false;
                }
            }
        }
        if (safe) break;
        if (!GraphExt_StepWorkersStream(this, NULL)) {
            Event_Reset(&m_event518);
            Event_Wait(&m_event518, 5);
        }
    }
    if (streamObj != NULL) {
        streamObj->V10();
    }
    if (outStreamObj != NULL) {
        *outStreamObj = streamObj;
    }
    if (m_meterCb) m_meterCb->OnDetachBankStream(bank, streamObj, 0);
    return 0;
}

// FUNCTION: KTSL2 0x1403755a0
float OwnerRampLinear::Step(uint32_t delta) {
    if (m_dur == 0) {
        return m_cur;
    }
    m_elapsed += delta;
    if (m_elapsed >= m_dur) {
        float target = m_target;
        m_start = target;
        m_elapsed = 0;
        m_dur = 0;
        m_cur = target;
        return target;
    }
    float res = (m_target - m_start) * (float)m_elapsed / (float)m_dur + m_start;
    m_cur = res;
    return res;
}

// FUNCTION: KTSL2 0x140375610
void SoundEngineGraph::UpdateAllSnapshots() {
    ScopedSRWReadLock rlock(m_srw2);
    ScopedLock lock2(m_lock2);
    for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
        it->AsPlayer()->UpdateSnapshot();
    }
    for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
        it->AsPlayer()->UpdateSnapshot();
    }
    for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
        it->AsPlayer()->UpdateSnapshot();
    }
}

// FUNCTION: KTSL2 0x140375730
void GraphSub278Tree::CallVD0(GraphTreeD0Node* node, uint32_t a, uint32_t b) {
    do {
        node->VD0(a, b);
        if (node->m_left != NULL) {
            CallVD0(node->m_left, a, b);
        }
        node = node->m_right;
    } while (node != NULL);
}

// FUNCTION: KTSL2 0x1403757b0
uint32_t GraphUpdateTickThunk(void* ctx) {
    return ((SoundEngineGraph*)ctx)->UpdateTick();
}

typedef void (*GraphTickCbFn)(SoundEngineGraph* engine, void* user, uint32_t samples);

struct GraphTickCbGuard {
    SoundEngineGraph* m_engine;
    GraphTickCbFn m_fn;
    void* m_user;
    uint32_t m_samples;

    GraphTickCbGuard(SoundEngineGraph* eng, GraphTickCbFn fn, void* user, uint32_t samples)
        : m_engine(eng), m_fn(fn), m_user(user), m_samples(samples) {}

    ~GraphTickCbGuard() {
        if (m_fn != NULL) {
            m_fn(m_engine, m_user, m_samples);
        }
        Event_Set(&m_engine->m_event268);
    }
};

static __forceinline void RemoveEmitterFromDoubleList(
    GraphEmitterNode*& head, GraphEmitterNode*& tail, uint32_t& count, GraphEmitterNode* it)
{
    --count;
    if (head == it) {
        head = it->m_next;
        if (tail == it) {
            tail = NULL;
        } else {
            head->m_prev = NULL;
        }
    } else if (tail == it) {
        tail = it->m_prev;
        tail->m_next = NULL;
    } else {
        it->m_prev->m_next = it->m_next;
        it->m_next->m_prev = it->m_prev;
    }
    it->m_next = NULL;
    it->m_prev = NULL;
}

static __forceinline void PushEmitterToDoubleList(
    GraphEmitterNode*& head, GraphEmitterNode*& tail, uint32_t& count, GraphEmitterNode* it)
{
    if (it->m_prev != NULL || it->m_next != NULL) return;
    if (tail != NULL) {
        it->m_prev = tail;
        tail->m_next = it;
    } else {
        head = it;
    }
    tail = it;
    ++count;
}

static __forceinline void RemoveListenerFromDoubleList(
    GraphListenerNode*& head, GraphListenerNode*& tail, uint32_t& count, GraphListenerNode* it)
{
    --count;
    if (head == it) {
        head = it->m_next;
        if (tail == it) {
            tail = NULL;
        } else {
            head->m_prev = NULL;
        }
    } else if (tail == it) {
        tail = it->m_prev;
        tail->m_next = NULL;
    } else {
        it->m_prev->m_next = it->m_next;
        it->m_next->m_prev = it->m_prev;
    }
    it->m_next = NULL;
    it->m_prev = NULL;
}

static __forceinline void PushListenerToDoubleList(
    GraphListenerNode*& head, GraphListenerNode*& tail, uint32_t& count, GraphListenerNode* it)
{
    if (it->m_prev != NULL || it->m_next != NULL) return;
    if (tail != NULL) {
        it->m_prev = tail;
        tail->m_next = it;
    } else {
        head = it;
    }
    tail = it;
    ++count;
}

static __forceinline void ReleaseUnusedAssetNode(
    SoundEngineGraph* eng, GraphTempAssetTree& tempAssets, GraphMultiNode* asset)
{
    ScopedSRWWriteLockGraph wlock0(eng->m_srw0);
    GraphMultiNode* parent = NULL;
    GraphMultiNode* n = eng->m_tree528Root;
    while (n != NULL) {
        if (n->m_key == asset->m_key) {
            GraphMultiNode* dup = n;
            while (dup != NULL) {
                if (dup == asset) {
                    GraphExt_RemoveTempAsset((GraphTempAssetTree*)eng->m_tree528, parent, n, dup);
                    break;
                }
                dup = dup->m_dupNext;
            }
            break;
        }
        parent = n;
        n = (asset->m_key < n->m_key) ? n->m_left : n->m_right;
    }
    GraphExt_InsertTempAsset(&tempAssets, asset, true);
}

static __forceinline void StopTriggerVictim(
    SoundEngineGraph* eng, GraphSoundObj* victim,
    GraphSfxSlotList& sfxSlots, GraphSlotList& strSlots)
{
    if (victim == NULL) return;
    if (victim->m_flags1c.IsBit11()) {
        if (victim->m_type == 1) {
            GraphExt_SoundOwner_DispatchVfn11All((uint8_t*)victim - 0x48, &sfxSlots, eng->m_u220, eng->m_u2dc);
        } else if (victim->m_type == 2) {
            GraphExt_EffectOwner_DispatchVfn11All((uint8_t*)victim - 0x48, &strSlots, eng->m_u220, eng->m_u2dc);
        }
    } else {
        int32_t res = -2;
        if (victim->m_type == 1) {
            res = GraphExt_SoundOwner_StopAll((uint8_t*)victim - 0x48, &sfxSlots, false);
        } else if (victim->m_type == 2) {
            res = GraphExt_EffectOwner_StopAll((uint8_t*)victim - 0x48, &strSlots, false);
        } else if (victim->m_type == 4) {
            res = GraphExt_MemOwner_StopWithSlots((uint8_t*)victim - 0x48, &sfxSlots, &strSlots, false);
        }
        victim->m_stopReason2ec = 10;
        if (res == 0) {
            victim->m_state18 = 3;
        }
    }
}

// FUNCTION: KTSL2 0x1403757c0
uint32_t SoundEngineGraph::UpdateTick() {
    uint32_t loadAccumFrames = 0;
    uint32_t loadAccumTicks = 0;
    float lastLoadThresh = 0.0f;
    uint32_t loadParam1 = 1;
    uint32_t loadParam2 = 1;

    for (;;) {
        if (m_b2d8 != 0) {
            Event_Set(&m_event2c8);
            Event_Wait(&m_event2d0, 0);
        }
        Event_Wait(&m_event2c0, 0);
        if (m_b2d9 != 0) {
            return 0;
        }
        if (m_ext != NULL) {
            GraphExt_MixerExt_PostMix(m_ext, m_meterCb);
        }

        GraphTickCbFn cbFn;
        void* cbUser;
        uint32_t cbSamples;
        {
            ScopedLock lock3(m_lock3);
            long ticks210 = _InterlockedExchange(&m_i210, 0);
            cbSamples = m_blockSize204 * (uint32_t)ticks210;
            cbFn = (GraphTickCbFn)m_cb258;
            cbUser = m_cbUser260;
        }
        GraphTickCbGuard cbGuard(this, cbFn, cbUser, cbSamples);

        GraphTempAssetTree tempAssets;
        GraphSub278List tempSub278;
        GraphCmdList tempCmds;

        {
            ScopedSRWWriteLockGraph wlock2(m_srw2);
            for (GraphSoundInstance* it = m_sfxList0; it != NULL; ) {
                if (it->m_state60 == 1) {
                    GraphSoundInstance* next = it->m_next;
                    RemoveInstFromDoubleList(m_sfxList0, m_sfxList0Tail, m_sfxList0Count, it);
                    it->m_state60 = 2;
                    PushInstToDoubleList(m_sfxList1, m_sfxList1Tail, m_sfxList1Count, it);
                    it = next;
                } else {
                    it = it->m_next;
                }
            }
            for (GraphSoundInstance* it = m_strList0; it != NULL; ) {
                if (it->m_state60 == 1) {
                    GraphSoundInstance* next = it->m_next;
                    RemoveInstFromDoubleList(m_strList0, m_strList0Tail, m_strList0Count, it);
                    it->m_state60 = 2;
                    PushInstToDoubleList(m_strList1, m_strList1Tail, m_strList1Count, it);
                    it = next;
                } else {
                    it = it->m_next;
                }
            }
            for (GraphSoundInstance* it = m_memList0; it != NULL; ) {
                if (it->m_state60 == 1) {
                    GraphSoundInstance* next = it->m_next;
                    RemoveInstFromDoubleList(m_memList0, m_memList0Tail, m_memList0Count, it);
                    it->m_state60 = 2;
                    PushInstToDoubleList(m_memList1, m_memList1Tail, m_memList1Count, it);
                    it = next;
                } else {
                    it = it->m_next;
                }
            }
            for (GraphChainNode* ch = m_chainList0Head; ch != NULL; ) {
                if (ch->m_state54 == 1) {
                    GraphChainNode* next = ch->m_next;
                    RemoveChainFromDoubleList(m_chainList0Head, m_chainList0Tail, m_chainList0Count, ch);
                    PushChainToDoubleList(m_chainList1Head, m_chainList1Tail, m_chainList1Count, ch);
                    ch = next;
                } else {
                    ch = ch->m_next;
                }
            }
            for (GraphEmitterNode* em = m_emitList0Head; em != NULL; ) {
                if (em->m_active180 == 0) {
                    if (em->m_p190 != NULL) GraphExt_Emitter_Unlink190(em->m_p190, em);
                    em = em->m_next;
                } else if (em->m_b181 != 0) {
                    GraphEmitterNode* next = em->m_next;
                    RemoveEmitterFromDoubleList(m_emitList0Head, m_emitList0Tail, m_emitList0Count, em);
                    if (em->m_p190 != NULL) GraphExt_Emitter_Link190(em->m_p190, em);
                    PushEmitterToDoubleList(m_emitList1Head, m_emitList1Tail, m_emitList1Count, em);
                    em = next;
                } else {
                    em = em->m_next;
                }
            }
            for (GraphListenerNode* ls = m_lisList0Head; ls != NULL; ) {
                if (ls->m_b141 != 0) {
                    GraphListenerNode* next = ls->m_next;
                    RemoveListenerFromDoubleList(m_lisList0Head, m_lisList0Tail, m_lisList0Count, ls);
                    PushListenerToDoubleList(m_lisList1Head, m_lisList1Tail, m_lisList1Count, ls);
                    ls = next;
                } else {
                    ls = ls->m_next;
                }
            }
            for (GraphEmitterNode* em = m_emitList1Head; em != NULL; ) {
                if (em->m_b181 == 0) {
                    GraphEmitterNode* next = em->m_next;
                    RemoveEmitterFromDoubleList(m_emitList1Head, m_emitList1Tail, m_emitList1Count, em);
                    if (em->m_p190 != NULL) GraphExt_Emitter_Unlink190(em->m_p190, em);
                    PushEmitterToDoubleList(m_emitList2Head, m_emitList2Tail, m_emitList2Count, em);
                    em = next;
                } else {
                    em = em->m_next;
                }
            }
            for (GraphListenerNode* ls = m_lisList1Head; ls != NULL; ) {
                if (ls->m_b141 == 0) {
                    GraphListenerNode* next = ls->m_next;
                    RemoveListenerFromDoubleList(m_lisList1Head, m_lisList1Tail, m_lisList1Count, ls);
                    PushListenerToDoubleList(m_lisList2Head, m_lisList2Tail, m_lisList2Count, ls);
                    ls = next;
                } else {
                    ls = ls->m_next;
                }
            }
            while (m_cmdListHeadAC0 != NULL) {
                GraphCmdNode* cmd = m_cmdListHeadAC0;
                --m_cmdListCountAD0;
                m_cmdListHeadAC0 = cmd->m_next;
                if (m_cmdListHeadAC0 != NULL) {
                    m_cmdListHeadAC0->m_prev = NULL;
                } else {
                    m_cmdListTailAC8 = NULL;
                }
                cmd->m_next = NULL;
                cmd->m_prev = NULL;
                tempCmds.PushBackRaw(cmd);
            }
        }

        {
            ScopedSRWReadLock rlock2(m_srw2);
            ScopedSRWReadLock rlock3(m_srw3);
            ScopedLock lock1(m_lock1);

            loadAccumFrames += m_uA00;
            m_uA00 = 0;
            if (lastLoadThresh != m_f9f4) {
                lastLoadThresh = m_f9f4;
                memset(m_histA04, 0, 0x80);
            }
            if (lastLoadThresh > 0.0f) {
                loadParam1 = m_u9f8;
                loadParam2 = m_u9fc;
            }

            uint32_t listenerChangedMask = 0;
            for (uint32_t i = 0; i < m_subObjCount398; ++i) {
                if (GraphExt_ListenerData_UpdateState(&m_subObjs390[i])) {
                    listenerChangedMask |= (1u << i);
                }
            }
            for (GraphEmitterNode* em = m_emitList1Head; em != NULL; em = em->m_next) {
                em->V10();
            }
            for (GraphListenerNode* ls = m_lisList1Head; ls != NULL; ls = ls->m_next) {
                ls->V10();
            }

            for (GraphCmdNode* cmd = tempCmds.m_head; cmd != NULL; cmd = cmd->m_next) {
                if (cmd->m_type18 >= 1 && cmd->m_type18 <= 2) {
                    if (cmd->m_listenerIdx20 < m_subObjCount398) {
                        for (uint32_t i = 0; i < cmd->m_count2c; ++i) {
                            uint32_t id = cmd->m_ids30[i];
                            GraphEmitterNode* em = m_emitList1Head;
                            while (em != NULL && em->m_key != id) em = em->m_next;
                            if (em == NULL || (em->m_cmdFlagsB0 & 3) != 0) continue;
                            float radius = -1.0f;
                            __m128 pos;
                            if (!em->V58(&pos, &radius)) continue;
                            __m128 diff = _mm_sub_ps(pos, m_subObjs390[cmd->m_listenerIdx20].m_posE0);
                            __m128 wMask = _mm_shuffle_ps(pos, pos, 0xff);
                            __m128 z0 = _mm_move_ss(_mm_setzero_ps(), wMask);
                            diff = _mm_shuffle_ps(diff, diff, 0x27);
                            diff = _mm_move_ss(diff, z0);
                            diff = _mm_shuffle_ps(diff, diff, 0x27);
                            __m128 sq = _mm_mul_ps(diff, diff);
                            __m128 sh = _mm_shuffle_ps(sq, sq, 0x66);
                            sq = _mm_add_ss(sq, sh);
                            sh = _mm_shuffle_ps(sh, sh, 0x55);
                            sq = _mm_add_ss(sq, sh);
                            float dist = _mm_cvtss_f32(_mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0)));
                            if (dist > radius + cmd->m_radius24) continue;
                            float v60 = em->V60();
                            if (v60 < 0.0f || cmd->m_radius24 < v60) continue;
                            em->m_cmdValB4 = cmd->m_val28;
                            if (cmd->m_type18 == 1) {
                                em->m_cmdFlagsB0 = (em->m_cmdFlagsB0 & ~2u) | 1u;
                            } else {
                                em->m_cmdFlagsB0 = (em->m_cmdFlagsB0 & ~1u) | 2u;
                            }
                        }
                    }
                } else if (cmd->m_type18 >= 3 && cmd->m_type18 <= 4) {
                    if (cmd->m_listenerIdx20 < m_subObjCount398) {
                        for (uint32_t i = 0; i < cmd->m_count2c; ++i) {
                            uint32_t id = cmd->m_ids30[i];
                            GraphListenerNode* ls = m_lisList1Head;
                            while (ls != NULL && ls->m_key != id) ls = ls->m_next;
                            if (ls == NULL || (ls->m_cmdFlagsA0 & 3) != 0) continue;
                            float radius = -1.0f;
                            __m128 pos;
                            if (!ls->V28(&pos, &radius)) continue;
                            __m128 diff = _mm_sub_ps(pos, m_subObjs390[cmd->m_listenerIdx20].m_posE0);
                            __m128 wMask = _mm_shuffle_ps(pos, pos, 0xff);
                            __m128 z0 = _mm_move_ss(_mm_setzero_ps(), wMask);
                            diff = _mm_shuffle_ps(diff, diff, 0x27);
                            diff = _mm_move_ss(diff, z0);
                            diff = _mm_shuffle_ps(diff, diff, 0x27);
                            __m128 sq = _mm_mul_ps(diff, diff);
                            __m128 sh = _mm_shuffle_ps(sq, sq, 0x66);
                            sq = _mm_add_ss(sq, sh);
                            sh = _mm_shuffle_ps(sh, sh, 0x55);
                            sq = _mm_add_ss(sq, sh);
                            float dist = _mm_cvtss_f32(_mm_sqrt_ps(_mm_shuffle_ps(sq, sq, 0)));
                            if (dist > radius + cmd->m_radius24) continue;
                            float v30 = ls->V30();
                            if (v30 < 0.0f || cmd->m_radius24 < v30) continue;
                            ls->m_cmdValA4 = cmd->m_val28;
                            if (cmd->m_type18 == 3) {
                                ls->m_cmdFlagsA0 = (ls->m_cmdFlagsA0 & ~2u) | 1u;
                            } else {
                                ls->m_cmdFlagsA0 = (ls->m_cmdFlagsA0 & ~1u) | 2u;
                            }
                        }
                    }
                }
            }

            bool emitChanged = (_InterlockedExchange(&m_l998, 0) != 0);
            for (GraphEmitterNode* em = m_emitList1Head; em != NULL; em = em->m_next) {
                if (em->V18()) emitChanged = true;
            }
            bool lisChanged = (_InterlockedExchange(&m_l99c, 0) != 0);
            for (GraphListenerNode* ls = m_lisList1Head; ls != NULL; ls = ls->m_next) {
                if (ls->V18()) lisChanged = true;
            }

            uint32_t sub278Mask = (emitChanged || lisChanged)
                ? ((1u << m_subObjCount398) - 1u)
                : listenerChangedMask;
            bool tree888Changed = false;
            if (m_tree888Root != NULL) {
                tree888Changed = m_tree888Root->V10(sub278Mask);
                if (m_tree888Root->m_left != NULL) {
                    if (GraphExt_Tree888_UpdateSubtree(&m_tree888Vtbl, m_tree888Root->m_left, sub278Mask)) {
                        tree888Changed = true;
                    }
                }
                if (m_tree888Root->m_right != NULL) {
                    if (GraphExt_Tree888_UpdateSubtree(&m_tree888Vtbl, m_tree888Root->m_right, sub278Mask)) {
                        tree888Changed = true;
                    }
                }
            }
            rlock3.Unlock();

            {
                ScopedSRWWriteLockGraph wlock5(m_srw5);
                for (uint32_t i = 0; i < m_fadeCount428; ++i) {
                    GraphExt_FadeCtrl_ApplyCommand(&m_fadeArr420[i], m_sampleRate208);
                }
            }
            for (uint32_t i = 0; i < m_busCount478; ++i) {
                if (m_busArr470[i].m_dirty9d != 0) {
                    memcpy(&m_busArr470[i].m_f7c, m_busArr470[i].m_params5c, 0x20);
                    m_busArr470[i].m_dirty9d = 0;
                }
            }

            for (GraphSoundInstance* it = m_memList1; it != NULL; it = it->m_next) {
                GraphMultiNode* unusedAsset = NULL;
                GraphSub278Node* unusedSub = NULL;
                GraphExt_MemOwner_CommitParams(it, m_sampleRate208, &unusedAsset, &unusedSub);
                if (unusedAsset != NULL) ReleaseUnusedAssetNode(this, tempAssets, unusedAsset);
                if (unusedSub != NULL) tempSub278.PushBackRaw(unusedSub);
            }
            for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
                GraphMultiNode* unusedAsset = NULL;
                GraphSub278Node* unusedSub = NULL;
                GraphExt_SoundOwner_CommitParams(it, m_sampleRate208, &unusedAsset, &unusedSub,
                    listenerChangedMask, tree888Changed, emitChanged || lisChanged);
                if (unusedAsset != NULL) ReleaseUnusedAssetNode(this, tempAssets, unusedAsset);
                if (unusedSub != NULL) tempSub278.PushBackRaw(unusedSub);
            }
            for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
                GraphMultiNode* unusedAsset = NULL;
                GraphSub278Node* unusedSub = NULL;
                GraphExt_EffectOwner_CommitParams(it, m_sampleRate208, &unusedAsset, &unusedSub,
                    listenerChangedMask, tree888Changed, emitChanged || lisChanged);
                if (unusedAsset != NULL) ReleaseUnusedAssetNode(this, tempAssets, unusedAsset);
                if (unusedSub != NULL) tempSub278.PushBackRaw(unusedSub);
            }
            for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ch = ch->m_next) {
                GraphExt_SoundChain_PostMixAll(ch);
            }
        }

        while (tempAssets.m_root != NULL) {
            GraphMultiNode* r = tempAssets.m_root;
            GraphExt_RemoveTempAsset(&tempAssets, NULL, r, r);
            bool useAlloc3 = (r->m_flag48 != 0);
            r->~GraphMultiNode();
            if (useAlloc3) {
                if (m_meterCb) GraphExt_FreeWithCb3(this, r);
                else m_alloc3->Free(r);
            } else {
                if (m_meterCb) GraphExt_FreeWithCb2(this, r);
                else m_alloc2->Free(r);
            }
        }
        while (GraphSub278Node* node = tempSub278.PopFrontRaw()) {
            ScopedSRWWriteLockGraph wlock3(m_srw3);
            GraphExt_RemoveSub278FromTree(&m_tree888Vtbl, node);
            wlock3.Unlock();
            if (m_meterCb) m_meterCb->OnDeleteSub278(node->m_key);
            node->~GraphSub278Node();
            if (m_meterCb) GraphExt_FreeWithCb(this, node);
            else m_alloc1->Free(node);
        }

        uint32_t sfxDoneCnt = 0;
        uint32_t strDoneCnt = 0;
        GraphExt_StepWorkersSfx(this, &sfxDoneCnt);
        GraphExt_StepWorkersStream(this, &strDoneCnt);

        if (sfxDoneCnt != 0 || strDoneCnt != 0 || tempCmds.m_count != 0) {
            ScopedSRWWriteLockGraph wlock2(m_srw2);
            if (sfxDoneCnt != 0) {
                for (GraphSoundInstance* it = m_sfxList1; it != NULL; ) {
                    GraphSoundInstance* next = it->m_next;
                    if (it->m_state60 == 3) {
                        if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, it->m_stopReason334);
                        RemoveInstFromDoubleList(m_sfxList1, m_sfxList1Tail, m_sfxList1Count, it);
                        it->m_state60 = 4;
                        {
                            ScopedLock lock2(m_lock2);
                            it->AsPlayer()->UpdateSnapshot();
                        }
                        PushInstToDoubleList(m_sfxDoneHead, m_sfxDoneTail, m_sfxDoneCount, it);
                        GraphExt_SoundOwner_ReleaseAssets(it);
                    }
                    it = next;
                }
            }
            if (strDoneCnt != 0) {
                for (GraphSoundInstance* it = m_strList1; it != NULL; ) {
                    GraphSoundInstance* next = it->m_next;
                    if (it->m_state60 == 3) {
                        if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, it->m_stopReason334);
                        RemoveInstFromDoubleList(m_strList1, m_strList1Tail, m_strList1Count, it);
                        it->m_state60 = 4;
                        {
                            ScopedLock lock2(m_lock2);
                            it->AsPlayer()->UpdateSnapshot();
                        }
                        PushInstToDoubleList(m_strDoneHead, m_strDoneTail, m_strDoneCount, it);
                        GraphExt_EffectOwner_ReleaseAssets(it);
                    }
                    it = next;
                }
            }
            for (GraphSoundInstance* it = m_memList1; it != NULL; ) {
                GraphSoundInstance* next = it->m_next;
                if (it->m_state60 == 2 && GraphExt_MemOwner_CheckDone(it) == 0) {
                    if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, it->m_stopReason334);
                    GraphExt_MemOwner_StopAll(it);
                    RemoveInstFromDoubleList(m_memList1, m_memList1Tail, m_memList1Count, it);
                    it->m_state60 = 4;
                    {
                        ScopedLock lock2(m_lock2);
                        it->AsPlayer()->UpdateSnapshot();
                    }
                    PushInstToDoubleList(m_memDoneHead, m_memDoneTail, m_memDoneCount, it);
                    GraphExt_MemOwner_ReleaseAssets(it);
                }
                it = next;
            }
            for (GraphCmdNode* cmd = tempCmds.PopFrontRaw(); cmd != NULL; cmd = tempCmds.PopFrontRaw()) {
                if (cmd->m_prev == NULL && cmd->m_next == NULL) {
                    if (m_cmdFreeTailAE8 != NULL) {
                        cmd->m_prev = m_cmdFreeTailAE8;
                        m_cmdFreeTailAE8->m_next = cmd;
                    } else {
                        m_cmdFreeHeadAE0 = cmd;
                    }
                    m_cmdFreeTailAE8 = cmd;
                    ++m_cmdFreeCountAF0;
                }
            }
        }

        if ((uint8_t)_InterlockedExchangeAdd(&m_l9a0, 0) != 0) {
            UpdateAllSnapshots();
            continue;
        }
        void* sfxPktBuf = _InterlockedExchangePointer(&m_sfxPktBuf490, NULL);
        if (sfxPktBuf == NULL && m_sfxPktCount1a8 > 0) {
            UpdateAllSnapshots();
            continue;
        }
        void* strPktBuf = _InterlockedExchangePointer(&m_strPktBuf4c0, NULL);
        if (strPktBuf == NULL && m_streamPktCount1d0 > 0) {
            if (sfxPktBuf != NULL) {
                _InterlockedExchangePointer(&m_sfxPktBuf490, sfxPktBuf);
            }
            UpdateAllSnapshots();
            continue;
        }
        long stepTicks = _InterlockedExchange(&m_i20c, 0);
        if (stepTicks == 0) {
            _InterlockedExchangePointer(&m_sfxPktBuf490, sfxPktBuf);
            _InterlockedExchangePointer(&m_strPktBuf4c0, strPktBuf);
            UpdateAllSnapshots();
            continue;
        }

        uint32_t deltaSamples = (uint32_t)stepTicks * m_blockSize204;
        _InterlockedExchangeAdd(&m_i214, stepTicks);
        m_u220 += deltaSamples;

        void* fadeBuf = _InterlockedExchangePointer(&m_fadeBuf448, NULL);
        if (fadeBuf != NULL) {
            for (uint32_t i = 0; i < m_fadeCount428; ++i) {
                *(uint32_t*)((uint8_t*)fadeBuf + (size_t)i * 8) = 0xffffffffu;
            }
        }
        uint32_t fadeChangedMask = 0;
        uint32_t fadeOutCount = 0;
        for (uint32_t i = 0; i < m_fadeCount428; ++i) {
            GraphFadeCtrl* fc = &m_fadeArr420[i];
            void* outSlot = (fadeBuf != NULL) ? ((uint8_t*)fadeBuf + (size_t)fadeOutCount * 8) : NULL;
            if (GraphExt_FadeCtrl_Step(fc, outSlot, deltaSamples)) {
                if (fadeBuf != NULL && m_meterCb != NULL) {
                    m_meterCb->OnFadeStep(fc->m_id30, fc->m_f58, fc->m_f60);
                }
                fadeChangedMask |= (1u << i);
                ++fadeOutCount;
            }
        }

        bool duckerChanged = false;
        if (m_duckerCount460 > 0) {
            uint32_t mask = m_duckerMask468;
            for (uint32_t i = 0; i < m_duckerCount460; ++i) {
                if (GraphExt_Ducker_Update(&m_duckerArr458[i], mask, deltaSamples)) {
                    duckerChanged = true;
                }
            }
        }
        if (fadeChangedMask != 0 || duckerChanged) {
            ScopedSRWReadLock rlock0(m_srw0);
            ScopedSRWReadLock rlock5(m_srw5);
            if (m_tree528Root != NULL) {
                GraphExt_CatTree_UpdateVolumes(m_tree528Root, fadeChangedMask, m_fadeArr420, m_fadeCount428,
                    m_duckerArr458, duckerChanged ? m_duckerCount460 : 0);
            }
        }

        {
            ScopedSRWReadLock rlock2(m_srw2);
            for (GraphEmitterNode* em = m_emitList1Head; em != NULL; em = em->m_next) {
                em->V20(deltaSamples);
            }
            for (GraphListenerNode* ls = m_lisList1Head; ls != NULL; ls = ls->m_next) {
                ls->V20(deltaSamples);
            }
        }

        if (lastLoadThresh <= 0.0f) {
            GraphExt_LoadMon_Update(m_loadMon9c8, false, 0, 0);
            loadAccumTicks = 0;
            loadAccumFrames = 0;
        } else {
            loadAccumTicks += (uint32_t)stepTicks;
            if (loadAccumFrames != 0) {
                for (int i = 31; i > 0; --i) {
                    m_histA04[i] = m_histA04[i - 1];
                    m_histA44[i] = m_histA44[i - 1];
                }
                m_histA04[0] = (uint16_t)loadAccumFrames;
                m_histA44[0] = (uint16_t)loadAccumTicks;
                loadAccumTicks = 0;
                loadAccumFrames = 0;

                uint32_t sumFrames = 0;
                uint32_t sumTicks = 0;
                for (uint32_t i = 0; i < 32; ++i) {
                    if (m_histA04[i] == 0) break;
                    sumFrames += m_histA04[i];
                    sumTicks += m_histA44[i];
                }
                uint32_t threshTicks = (uint32_t)((float)(m_sampleRate208 * sumFrames) / ((float)m_blockSize204 * lastLoadThresh) + 2.0f);
                GraphExt_LoadMon_Update(m_loadMon9c8, sumTicks > threshTicks, loadParam1, loadParam2);
            }
        }

        for (uint32_t i = 0; i < m_busCount478; ++i) {
            m_busArr470[i].m_u14 = 0;
        }
        GraphBusEntry* listenerBuses[4];
        listenerBuses[0] = NULL;
        listenerBuses[1] = NULL;
        listenerBuses[2] = NULL;
        listenerBuses[3] = NULL;
        for (uint32_t i = 0; i < m_subObjCount398; ++i) {
            listenerBuses[i] = NULL;
            uint32_t bid = m_subObjs390[i].m_busId178;
            if (bid != 0) {
                for (uint32_t j = 0; j < m_busCount478; ++j) {
                    if (m_busArr470[j].m_id == bid) {
                        listenerBuses[i] = &m_busArr470[j];
                        break;
                    }
                }
            }
        }

        GraphSfxSlotList sfxSlots;
        GraphSlotList strSlots;
        {
            ScopedSRWReadLock rlock2(m_srw2);
            float f3b0Sq = m_f3b0 * m_f3b0;
            for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
                if (it->m_state60 == 2) {
                    if (GraphExt_SoundOwner_Update(it, m_sampleRate208, m_subObjs390, m_loadMon9c8,
                            &m_emitList1Vtbl, m_u220, deltaSamples, m_f3ac, f3b0Sq, &sfxSlots, m_data5c8) != 0) {
                        it->m_state60 = 3;
                    }
                }
            }
            for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
                if (it->m_state60 == 2) {
                    if (GraphExt_EffectOwner_Update(it, m_sampleRate208, m_subObjs390, m_loadMon9c8,
                            &m_emitList1Vtbl, m_u220, deltaSamples, m_f3ac, &strSlots) != 0) {
                        it->m_state60 = 3;
                    }
                }
            }

            ScopedLock lock1(m_lock1);
            {
                ScopedLock lock4(m_lock4);
                if (m_tree558Root != NULL) {
                    GraphExt_VoiceLimitNode_Enforce(m_tree558Root, &sfxSlots, &strSlots, listenerBuses);
                    GraphMultiNode* r = (GraphMultiNode*)m_tree558Root;
                    GraphExt_VoiceLimitNode_EnforceSubtree(r->m_left, &sfxSlots, &strSlots, listenerBuses);
                    GraphExt_VoiceLimitNode_EnforceSubtree(r->m_right, &sfxSlots, &strSlots, listenerBuses);
                }
                if (m_tree978Root != NULL) {
                    if (m_tree978Root->m_bankKey == 0) {
                        GraphExt_VoiceLimitGroup_Enforce(m_tree978Root, &sfxSlots, &strSlots, listenerBuses);
                    }
                    GraphExt_VoiceLimitGroup_EnforceSubtree(m_tree978Root->m_left, &sfxSlots, &strSlots, listenerBuses);
                    GraphExt_VoiceLimitGroup_EnforceSubtree(m_tree978Root->m_right, &sfxSlots, &strSlots, listenerBuses);
                }
            }

            for (GraphSoundInstance* it = m_sfxList1; it != NULL; it = it->m_next) {
                if (it->m_state60 != 2) continue;
                void* cat = (it->m_parent58 != NULL) ? it->m_parent58->m_catNode90 : it->m_catNodeD8;
                if (cat == NULL) continue;
                GraphSoundNode* node = it->m_sfxRoot348;
                while (node != NULL) {
                    if (node->CheckTrigger() != 0) {
                        GraphSoundObj* victim = NULL;
                        if (!GraphExt_SoundCategory_CheckTriggerLimit(cat, it->AsPlayer(), (uint32_t)m_i214, listenerBuses, &victim)) {
                            if (it->m_flags64.IsBit11()) {
                                GraphExt_SoundOwner_DispatchVfn11Node(it, node, &sfxSlots, m_u220, m_u2dc);
                            } else {
                                GraphExt_SoundOwner_StopAll(it, &sfxSlots, true);
                                it->m_stopReason334 = 10;
                                it->m_state60 = 3;
                            }
                        } else {
                            StopTriggerVictim(this, victim, sfxSlots, strSlots);
                            GraphExt_SoundPlayer_SetStopFlag2E8(it->AsPlayer(), (uint32_t)m_i214);
                        }
                        break;
                    }
                    if (node->m_child != NULL) {
                        node = node->m_child;
                    } else if (node->m_sibling != NULL) {
                        node = node->m_sibling;
                    } else {
                        GraphSoundNode* p = node->m_parent;
                        while (p != NULL && p->m_sibling == NULL) p = p->m_parent;
                        node = (p != NULL) ? p->m_sibling : NULL;
                    }
                }
            }

            for (GraphSoundInstance* it = m_strList1; it != NULL; it = it->m_next) {
                if (it->m_state60 != 2) continue;
                void* cat = (it->m_parent58 != NULL) ? it->m_parent58->m_catNode90 : it->m_catNodeD8;
                if (cat == NULL) continue;
                uint32_t trigFlag = 0;
                GraphStreamNode* node = it->m_strRoot4d0;
                while (node != NULL) {
                    if (node->CheckTrigger(&trigFlag) != 0) {
                        GraphSoundObj* victim = NULL;
                        if (!GraphExt_SoundCategory_CheckTriggerLimit(cat, it->AsPlayer(), (uint32_t)m_i214, listenerBuses, &victim)) {
                            if (it->m_flags64.IsBit11()) {
                                GraphExt_EffectOwner_DispatchVfn11Node(it, node, &strSlots, m_u220, m_u2dc);
                            } else {
                                GraphExt_EffectOwner_StopAll(it, &strSlots, true);
                                it->m_stopReason334 = 10;
                                it->m_state60 = 3;
                            }
                        } else {
                            StopTriggerVictim(this, victim, sfxSlots, strSlots);
                            GraphExt_SoundPlayer_SetStopFlag2E8(it->AsPlayer(), (uint32_t)m_i214);
                        }
                        break;
                    }
                    if (node->m_child != NULL) {
                        node = node->m_child;
                    } else if (node->m_sibling != NULL) {
                        node = node->m_sibling;
                    } else {
                        GraphStreamNode* p = node->m_parent;
                        while (p != NULL && p->m_sibling == NULL) p = p->m_parent;
                        node = (p != NULL) ? p->m_sibling : NULL;
                    }
                }
            }
        }

        ++m_u2dc;
        uint32_t sfxFlushed = 0;
        uint32_t strFlushed = 0;
        GraphExt_FlushSfxPackets(this, sfxPktBuf, &sfxSlots, listenerBuses, m_u220, deltaSamples, &sfxFlushed);
        GraphExt_FlushStrPackets(this, strPktBuf, &strSlots, m_u220, deltaSamples, &strFlushed);

        {
            ScopedSRWWriteLockGraph wlock2(m_srw2);
            for (GraphSoundInstance* it = m_memList1; it != NULL; ) {
                GraphSoundInstance* next = it->m_next;
                if (it->m_state60 == 2 &&
                    GraphExt_MemOwner_Update(it, this, m_sampleRate208, deltaSamples, m_blockSize204) != 0) {
                    if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, 5);
                    GraphExt_MemOwner_StopAll(it);
                    RemoveInstFromDoubleList(m_memList1, m_memList1Tail, m_memList1Count, it);
                    it->m_state60 = 4;
                    {
                        ScopedLock lock2(m_lock2);
                        it->AsPlayer()->UpdateSnapshot();
                    }
                    PushInstToDoubleList(m_memDoneHead, m_memDoneTail, m_memDoneCount, it);
                    GraphExt_MemOwner_ReleaseAssets(it);
                }
                it = next;
            }
        }

        {
            ScopedSRWReadLock rlock3(m_srw3);
            GraphSub278Tree* tree888 = (GraphSub278Tree*)&m_tree888Vtbl;
            if (tree888->m_root != NULL) {
                tree888->m_root->V48();
                if (tree888->m_root->m_left != NULL) tree888->CallV48((GraphTree48Node*)tree888->m_root->m_left);
                if (tree888->m_root->m_right != NULL) tree888->CallV48((GraphTree48Node*)tree888->m_root->m_right);
            }
            if ((m_u200 & 0x20u) != 0 && tree888->m_root != NULL) {
                uint32_t maxSamples = (uint32_t)m_la90;
                tree888->m_root->VD0(deltaSamples, maxSamples);
                if (tree888->m_root->m_left != NULL) tree888->CallVD0((GraphTreeD0Node*)tree888->m_root->m_left, deltaSamples, maxSamples);
                if (tree888->m_root->m_right != NULL) tree888->CallVD0((GraphTreeD0Node*)tree888->m_root->m_right, deltaSamples, maxSamples);
            }
        }

        if (sfxFlushed != 0 || strFlushed != 0) {
            ScopedSRWWriteLockGraph wlock2(m_srw2);
            if (sfxFlushed != 0) {
                for (GraphSoundInstance* it = m_sfxList1; it != NULL; ) {
                    GraphSoundInstance* next = it->m_next;
                    if (it->m_state60 == 3) {
                        if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, it->m_stopReason334);
                        RemoveInstFromDoubleList(m_sfxList1, m_sfxList1Tail, m_sfxList1Count, it);
                        it->m_state60 = 4;
                        {
                            ScopedLock lock2(m_lock2);
                            it->AsPlayer()->UpdateSnapshot();
                        }
                        PushInstToDoubleList(m_sfxDoneHead, m_sfxDoneTail, m_sfxDoneCount, it);
                        GraphExt_SoundOwner_ReleaseAssets(it);
                    }
                    it = next;
                }
            }
            if (strFlushed != 0) {
                for (GraphSoundInstance* it = m_strList1; it != NULL; ) {
                    GraphSoundInstance* next = it->m_next;
                    if (it->m_state60 == 3) {
                        if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, it->m_stopReason334);
                        RemoveInstFromDoubleList(m_strList1, m_strList1Tail, m_strList1Count, it);
                        it->m_state60 = 4;
                        {
                            ScopedLock lock2(m_lock2);
                            it->AsPlayer()->UpdateSnapshot();
                        }
                        PushInstToDoubleList(m_strDoneHead, m_strDoneTail, m_strDoneCount, it);
                        GraphExt_EffectOwner_ReleaseAssets(it);
                    }
                    it = next;
                }
            }
            for (GraphSoundInstance* it = m_memList1; it != NULL; ) {
                GraphSoundInstance* next = it->m_next;
                if (it->m_state60 == 2 && GraphExt_MemOwner_CheckDone(it) == 0) {
                    if (m_meterCb) m_meterCb->OnV068(it->m_key, it->m_type, it->m_stopReason334);
                    GraphExt_MemOwner_StopAll(it);
                    RemoveInstFromDoubleList(m_memList1, m_memList1Tail, m_memList1Count, it);
                    it->m_state60 = 4;
                    {
                        ScopedLock lock2(m_lock2);
                        it->AsPlayer()->UpdateSnapshot();
                    }
                    PushInstToDoubleList(m_memDoneHead, m_memDoneTail, m_memDoneCount, it);
                    GraphExt_MemOwner_ReleaseAssets(it);
                }
                it = next;
            }
        }

        void* chainBuf = _InterlockedExchangePointer(&m_chainBuf4f0, NULL);
        if (chainBuf != NULL) {
            uint64_t* slots = (uint64_t*)chainBuf;
            for (uint32_t i = 0; i < m_busCount3d8; ++i) {
                slots[i * 2] = 0;
                slots[i * 2 + 1] = 0;
            }
        }
        uint32_t chainWrittenTotal = 0;
        uint32_t chainFinishedCnt = 0;
        {
            ScopedSRWReadLock rlock2(m_srw2);
            for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ch = ch->m_next) {
                if (ch->m_state54 != 1) {
                    ++chainFinishedCnt;
                    continue;
                }
                void* outPtr = (chainBuf != NULL && chainWrittenTotal < m_busCount3d8)
                    ? ((uint8_t*)chainBuf + (size_t)chainWrittenTotal * 16)
                    : NULL;
                uint32_t maxCnt = (outPtr != NULL) ? (m_busCount3d8 - chainWrittenTotal) : 0;
                uint32_t written = 0;
                int32_t r = GraphExt_SoundChain_ProcessAll(ch, deltaSamples, outPtr, maxCnt, &written);
                if (r == 1) {
                    if (m_meterCb != NULL && written > 0) {
                        GraphMultiNode* b48 = ch->m_bank48;
                        for (GraphChainItem* ci = ch->m_items68; ci != NULL; ci = ci->m_next) {
                            uint32_t bIdx = b48->m_busIdx58[ci->m_busSlot20];
                            if (bIdx < m_busCount3d8) {
                                uint32_t busId = *(uint32_t*)((uint8_t*)m_busIdArr3d0 + (size_t)bIdx * 16);
                                uint32_t p10 = *(uint32_t*)((uint8_t*)b48->m_data38 + 0x10);
                                m_meterCb->OnChainBusEvent(busId, b48->m_key, p10, false);
                            }
                        }
                    }
                    chainWrittenTotal += written;
                } else if (r == 2) {
                    ++chainFinishedCnt;
                }
            }
        }
        if (chainFinishedCnt != 0) {
            ScopedSRWWriteLockGraph wlock2(m_srw2);
            for (GraphChainNode* ch = m_chainList1Head; ch != NULL; ) {
                GraphChainNode* next = ch->m_next;
                if (ch->m_state54 != 1) {
                    for (GraphChainItem* ci = ch->m_items68; ci != NULL; ci = ci->m_next) {
                        if (ci->V60()) {
                            GraphMultiNode* b48 = ch->m_bank48;
                            uint32_t bIdx = b48->m_busIdx58[ci->m_busSlot20];
                            if (bIdx < m_busCount3d8) {
                                m_busActiveIds3dc[bIdx] = b48->m_key;
                                if (m_meterCb != NULL) {
                                    uint32_t busId = *(uint32_t*)((uint8_t*)m_busIdArr3d0 + (size_t)bIdx * 16);
                                    uint32_t p10 = *(uint32_t*)((uint8_t*)b48->m_data38 + 0x10);
                                    m_meterCb->OnChainBusEvent(busId, b48->m_key, p10, true);
                                }
                            }
                        }
                    }
                    RemoveChainFromDoubleList(m_chainList1Head, m_chainList1Tail, m_chainList1Count, ch);
                    PushChainToDoubleList(m_chainList2Head, m_chainList2Tail, m_chainList2Count, ch);
                }
                ch = next;
            }
        }

        if (fadeBuf != NULL) {
            if (fadeOutCount > 0) {
                _InterlockedCompareExchangePointer(&m_fadeReady450, fadeBuf, NULL);
            } else {
                _InterlockedExchangePointer(&m_fadeBuf448, fadeBuf);
            }
        }
        _InterlockedCompareExchangePointer(&m_sfxPktReady498, sfxPktBuf, NULL);
        _InterlockedCompareExchangePointer(&m_strPktReady4c8, strPktBuf, NULL);
        if (chainBuf != NULL) {
            if (chainWrittenTotal != 0) {
                _InterlockedCompareExchangePointer(&m_chainReady4f8, chainBuf, NULL);
            } else {
                _InterlockedExchangePointer(&m_chainBuf4f0, chainBuf);
            }
        }

        UpdateAllSnapshots();

        if (m_meterCb != NULL) {
            GraphBusEntry* primaryBus = NULL;
            for (uint32_t i = 0; i < m_subObjCount398; ++i) {
                uint32_t bid = m_subObjs390[i].m_busId178;
                if (bid != 0) {
                    for (uint32_t j = 0; j < m_busCount478; ++j) {
                        if (m_busArr470[j].m_id == bid) {
                            primaryBus = &m_busArr470[j];
                            break;
                        }
                    }
                    if (primaryBus != NULL) break;
                }
            }
            GraphStatEntry stats[13];
            {
                ScopedSRWReadLock rlock2(m_srw2);
                ScopedSRWReadLock rlock1(m_srw1);
                uint32_t strFreeSlots = 0;
                for (uint32_t i = 0; i < m_poolCount1e0; ++i) {
                    strFreeSlots += m_poolArr1d8[i].m_count;
                }
                stats[0].hash = 0xfb780715u; stats[0].value = (uint32_t)m_i214;
                stats[1].hash = 0xb17a475cu; stats[1].value = m_u218;
                stats[2].hash = 0xdb90b3efu; stats[2].value = m_sfxPktCount1a8 - m_sfxSlotCount1c8;
                stats[3].hash = 0xa8184c4eu; stats[3].value = m_streamPktCount1d0 - strFreeSlots;
                stats[4].hash = 0x45e6b061u; stats[4].value = m_sfxList1Count + m_sfxList0Count;
                stats[5].hash = 0x6e59cd5cu; stats[5].value = m_sfxDoneCount;
                stats[6].hash = 0x1e83d1eau; stats[6].value = m_strList1Count + m_strList0Count;
                stats[7].hash = 0x9434b0a5u; stats[7].value = m_strDoneCount;
                stats[8].hash = 0x15c01873u; stats[8].value = m_memList1Count + m_memList0Count;
                stats[9].hash = 0xad7978eeu; stats[9].value = m_memDoneCount;
                stats[10].hash = 0x395fd002u; stats[10].fvalue = (primaryBus != NULL) ? primaryBus->m_f00 : 0.0f;
                stats[11].hash = 0x43b35accu; stats[11].fvalue = (primaryBus != NULL) ? primaryBus->m_f7c : 0.0f;
                stats[12].hash = 0x60e9037au; stats[12].fvalue = (primaryBus != NULL) ? primaryBus->m_f04 : 0.0f;
            }
            m_meterCb->OnStat(13, stats);
        }
    }
}

// ============================================================================
// SoundEngine tail methods (0x140379890..0x140379a88)
// ============================================================================

struct StreamTaskStub {
    uint8_t pad_00[0x78];
    HANDLE m_event;             // +0x78
};

struct StreamNodeStub {
    uint8_t pad_00[0x10];
    StreamNodeStub* m_left;     // +0x10
    StreamNodeStub* m_right;    // +0x18
    uint8_t pad_20[0x08];
    uint32_t m_key;             // +0x28
    uint8_t pad_2c[0x24];
    uint32_t m_state;           // +0x50
    uint8_t pad_54[0x284];
    uint8_t m_flags;            // +0x2d8
    uint8_t pad_2d9[0x1f7];
    StreamTaskStub* m_task;     // +0x4d0
};

struct VoiceStubA {
    uint8_t pad_00[0x30];
    uint32_t m_value30;         // +0x30

    uint32_t GetValA(uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint8_t* outFlag);
    int32_t UnsupportedA();
};

struct VoiceStubB {
    uint8_t pad_00[0x30];
    uint32_t m_value30;         // +0x30

    uint32_t GetValB(uint64_t a2, uint64_t a3, uint64_t a4, uint64_t a5, uint64_t a6, uint8_t* outFlag);
    int32_t UnsupportedB();
};

struct EngineWaitStub {
    uint8_t pad_00[0x20];
    CriticalSectionLock m_lock;         // +0x20
    uint8_t pad_50[0x30];
    CriticalSectionLock m_stateLock;    // +0x80
    uint8_t pad_b0[0xa0];
    SRWLOCK m_srwLock;                  // +0x150
    uint8_t pad_158[0x5b8];
    StreamNodeStub* m_treeRoot;         // +0x710

    int32_t WaitStreamLoad(uint32_t handle);
};

// FUNCTION: KTSL2 0x140379890
uint32_t VoiceStubA::GetValA(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint8_t* outFlag) {
    if (outFlag) {
        *outFlag = 0;
    }
    return m_value30;
}

// FUNCTION: KTSL2 0x1403798b0
uint32_t VoiceStubB::GetValB(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint8_t* outFlag) {
    if (outFlag) {
        *outFlag = 0;
    }
    return m_value30;
}

// FUNCTION: KTSL2 0x1403798f0
int32_t EngineWaitStub::WaitStreamLoad(uint32_t handle) {
    if (handle == 0) {
        return -59;
    }
    int32_t res;
    do {
        ScopedLock lock(m_lock);
        if ((uint8_t)(handle >> 28) != 3) {
            return -59;
        }
        ScopedSRWReadLock rlock(m_srwLock);
        StreamNodeStub* node = m_treeRoot;
        while (node != NULL) {
            if (node->m_key == handle) {
                break;
            }
            if (handle < node->m_key) {
                node = node->m_left;
            } else {
                node = node->m_right;
            }
        }
        if (node == NULL || node->m_state != 3) {
            return -59;
        }
        {
            ScopedLock stateLock(m_stateLock);
            if ((node->m_flags & 2) == 0) {
                return -46;
            }
        }
        StreamTaskStub* task = node->m_task;
        if (task == NULL) {
            return -4;
        }
        rlock.Unlock();
        lock.Unlock();
        res = Event_Wait(&task->m_event, 1);
        if (res == 0) {
            break;
        }
        if (res != -3) {
            return res;
        }
    } while (res == -3);
    return 0;
}

// ============================================================================
// AllocatorList & HeapAllocator (0x140379af0..0x14037aa8b)
// ============================================================================

// FUNCTION: KTSL2 0x140379bf0
HeapAllocator::HeapAllocator(void* buf, uint32_t size)
    : m_rawBuf(buf)
    , m_rawSize(size)
    , m_usedHead(NULL)
    , m_usedTail(NULL)
    , m_freeHead(NULL)
    , m_freeTail(NULL)
    , m_usedCount(0)
    , m_usedBytes(0)
    , m_freeCount(0)
    , m_freeBytes(0)
    , m_failCount(0) {
    uintptr_t start = ((uintptr_t)(this + 1) + 7) & ~(uintptr_t)7;
    uint32_t avail = (size + (uint32_t)((uintptr_t)buf - start) + 7) & ~7u;
    AllocBlock* blk = new ((void*)start) AllocBlock(this, avail);
    m_freeTail = blk;
    m_freeHead = blk;
    m_freeCount = 1;
    m_freeBytes = blk->m_blockSize;
}

// FUNCTION: KTSL2 0x140379d20
AllocatorListBase::~AllocatorListBase() {
    ScopedLock lock(m_lock);
}

// FUNCTION: KTSL2 0x140379dd0
HeapAllocator::~HeapAllocator() {
    ScopedLock lock(m_lock);
}

// FUNCTION: KTSL2 0x140379f70
bool AllocatorListBase::PushBack(HeapAllocator* item) {
    ScopedLock lock(m_lock);
    return m_list.PushBack(item);
}

// FUNCTION: KTSL2 0x14037a020
void* HeapAllocator::Alloc(uint32_t size, uint32_t align, bool fromFront, int32_t* outErr) {
    ScopedLock lock(m_lock);
    void* result = NULL;
    if (size == 0) {
        if (outErr) {
            *outErr = -1;
        }
        return result;
    }

    if (align < 8) {
        align = 8;
    } else if ((align & (align - 1)) != 0) {
        uint32_t a = align - 1;
        a |= a >> 1;
        a |= a >> 2;
        a |= a >> 4;
        a |= a >> 8;
        a |= a >> 16;
        align = a + 1;
    }

    AllocBlock* blk = NULL;
    uint32_t dataOffset;

    if (fromFront) {
        for (blk = m_freeHead; blk != NULL; blk = blk->m_next) {
            uintptr_t dataAddr = (uintptr_t)blk + sizeof(AllocBlock) + align - 1;
            dataAddr -= dataAddr % align;
            uintptr_t blkEnd = (uintptr_t)blk + blk->m_blockSize;
            uint32_t usable = (blkEnd > dataAddr) ? (uint32_t)(blkEnd - dataAddr) : 0;
            if (usable >= size) {
                uintptr_t splitAddr = dataAddr + size + align - 1;
                splitAddr -= splitAddr % align;
                if (splitAddr + 0x40 <= blkEnd) {
                    blk->Split((uint32_t)(splitAddr - (uintptr_t)blk));
                    if (blk == m_freeTail) {
                        m_freeTail = blk->m_next;
                    }
                    ++m_freeCount;
                }
                dataOffset = (uint32_t)(dataAddr - (uintptr_t)blk);
                break;
            }
        }
    } else {
        for (blk = m_freeTail; blk != NULL; blk = blk->m_prev) {
            uintptr_t blkEnd = (uintptr_t)blk + blk->m_blockSize;
            uintptr_t dataAddr = blkEnd - size;
            dataAddr -= dataAddr % align;
            if (dataAddr >= (uintptr_t)blk + sizeof(AllocBlock)) {
                uintptr_t splitAddr = dataAddr - sizeof(AllocBlock);
                if ((uintptr_t)blk + 0x40 <= splitAddr) {
                    AllocBlock* splitBlk = blk->Split((uint32_t)(splitAddr - (uintptr_t)blk));
                    if (blk == m_freeTail) {
                        m_freeTail = splitBlk;
                    }
                    blk = splitBlk;
                    ++m_freeCount;
                }
                dataOffset = (uint32_t)(dataAddr - (uintptr_t)blk);
                break;
            }
        }
    }

    if (blk != NULL) {
        AllocBlock* newTail;
        if (m_freeHead == blk) {
            newTail = blk->m_next;
            m_freeHead = newTail;
            if (m_freeTail == blk) {
                goto set_free_tail;
            }
        } else if (m_freeTail == blk) {
            newTail = blk->m_prev;
        set_free_tail:
            m_freeTail = newTail;
        }
        if (blk->m_prev != NULL) {
            blk->m_prev->m_next = blk->m_next;
        }
        if (blk->m_next != NULL) {
            blk->m_next->m_prev = blk->m_prev;
        }
        blk->m_next = NULL;
        blk->m_prev = NULL;
        --m_freeCount;
        m_freeBytes -= blk->m_blockSize;

        blk->m_dataOffset = dataOffset;
        blk->m_userSize = size;
        *(uint32_t*)((uintptr_t)blk + dataOffset - 4) = dataOffset;

        if (m_usedHead == NULL) {
            m_usedHead = blk;
        } else {
            blk->m_prev = m_usedTail;
            m_usedTail->m_next = blk;
        }
        m_usedTail = blk;
        ++m_usedCount;
        m_usedBytes += blk->m_blockSize;

        if (outErr) {
            *outErr = 0;
        }
        result = (void*)((uintptr_t)blk + blk->m_dataOffset);
    } else {
        ++m_failCount;
        if (outErr) {
            *outErr = -51;
        }
        return NULL;
    }
    return result;
}

// FUNCTION: KTSL2 0x14037a350
int32_t CreateHeapAllocator(void* buf, uint32_t size, HeapAllocator** outAlloc) {
    if (outAlloc == NULL || buf == NULL || size <= 0xa0) {
        return -1;
    }
    uintptr_t aligned = ((uintptr_t)buf + 7) & ~(uintptr_t)7;
    HeapAllocator* alloc = new ((void*)aligned) HeapAllocator(buf, size);
    g_AllocatorList.PushBack(alloc);
    *outAlloc = alloc;
    return 0;
}

// FUNCTION: KTSL2 0x14037a3f0
int32_t DestroyHeapAllocator(HeapAllocator* alloc, void** outBuf, uint32_t* outSize) {
    bool found;
    {
        ScopedLock lock(g_AllocatorList.m_lock);
        found = g_AllocatorList.m_list.Contains(alloc);
    }
    if (!found) {
        return -1;
    }
    {
        ScopedLock lock(g_AllocatorList.m_lock);
        g_AllocatorList.m_list.Remove(alloc);
    }
    if (outBuf != NULL) {
        *outBuf = alloc->m_rawBuf;
    }
    if (outSize != NULL) {
        *outSize = alloc->m_rawSize;
    }
    alloc->~HeapAllocator();
    return 0;
}

// FUNCTION: KTSL2 0x14037a510
int32_t HeapAllocator::Free(void* ptr) {
    ScopedLock lock(m_lock);
    uintptr_t addr = (uintptr_t)ptr;
    if ((addr & 7) != 0 || addr < 4) {
        return -1;
    }
    uint32_t offset = *(uint32_t*)(addr - 4);
    if (addr < offset) {
        return -1;
    }
    AllocBlock* blk = (AllocBlock*)(addr - offset);
    if (blk->m_self != blk || blk->m_owner != this || blk->m_dataOffset != offset || blk->m_userSize == 0) {
        return -1;
    }

    uint32_t blkSize = blk->m_blockSize;
    if (m_usedHead == blk) {
        m_usedHead = blk->m_next;
    }
    if (m_usedTail == blk) {
        m_usedTail = blk->m_prev;
    }
    if (blk->m_prev != NULL) {
        blk->m_prev->m_next = blk->m_next;
    }
    if (blk->m_next != NULL) {
        blk->m_next->m_prev = blk->m_prev;
    }
    blk->m_next = NULL;
    blk->m_prev = NULL;
    --m_usedCount;
    m_usedBytes -= blkSize;
    blk->m_userSize = 0;

    AllocBlock* head = m_freeHead;
    if (head == NULL) {
        m_freeTail = blk;
        m_freeHead = blk;
        ++m_freeCount;
        m_freeBytes += blkSize;
        return 0;
    }

    if (head > blk) {
        if (head == (AllocBlock*)((uintptr_t)blk + blk->m_blockSize)) {
            blk->m_blockSize += head->m_blockSize;
            blk->m_next = m_freeHead->m_next;
            if (blk->m_next != NULL) {
                blk->m_next->m_prev = blk;
            }
            if (m_freeTail == m_freeHead) {
                m_freeTail = blk;
            }
        } else {
            blk->m_next = head;
            m_freeHead->m_prev = blk;
            ++m_freeCount;
        }
        m_freeHead = blk;
        m_freeBytes += blkSize;
        return 0;
    }

    if (m_freeTail < blk) {
        AllocBlock* tail = m_freeTail;
        if (blk == (AllocBlock*)((uintptr_t)tail + tail->m_blockSize)) {
            tail->m_blockSize += blk->m_blockSize;
        } else {
            tail->m_next = blk;
            blk->m_prev = m_freeTail;
            m_freeTail = blk;
            ++m_freeCount;
        }
        m_freeBytes += blkSize;
        return 0;
    }

    AllocBlock* cur = head;
    while (cur->m_next != NULL) {
        AllocBlock* next = cur->m_next;
        if (next > blk) {
            if (blk == (AllocBlock*)((uintptr_t)cur + cur->m_blockSize)) {
                cur->m_blockSize += blk->m_blockSize;
                if (next == (AllocBlock*)((uintptr_t)cur + cur->m_blockSize)) {
                    cur->m_blockSize += next->m_blockSize;
                    cur->m_next = next->m_next;
                    if (cur->m_next != NULL) {
                        cur->m_next->m_prev = cur;
                    }
                    if (m_freeTail == next) {
                        m_freeTail = cur;
                    }
                    --m_freeCount;
                }
            } else if (next == (AllocBlock*)((uintptr_t)blk + blk->m_blockSize)) {
                blk->m_blockSize += next->m_blockSize;
                cur->m_next = blk;
                blk->m_prev = cur;
                blk->m_next = next->m_next;
                if (blk->m_next != NULL) {
                    blk->m_next->m_prev = blk;
                }
                if (m_freeTail == next) {
                    m_freeTail = blk;
                }
            } else {
                cur->m_next = blk;
                blk->m_prev = cur;
                blk->m_next = next;
                next->m_prev = blk;
                ++m_freeCount;
            }
            m_freeBytes += blkSize;
            return 0;
        }
        cur = next;
    }
    return -6;
}

// FUNCTION: KTSL2 0x14037a840
int32_t HeapAllocator::GetInfo(AllocatorInfo* outInfo) {
    ScopedLock lock(m_lock);
    outInfo->totalSize = 0;
    outInfo->usedBytes = 0;
    outInfo->freeBytes = 0;
    outInfo->usedCount = 0;
    outInfo->freeCount = 0;
    outInfo->failCount = 0;
    outInfo->totalSize = m_rawSize;
    outInfo->usedBytes = m_usedBytes;
    outInfo->freeBytes = m_freeBytes;
    outInfo->usedCount = m_usedCount;
    outInfo->freeCount = m_freeCount;
    outInfo->failCount = m_failCount;
    return 0;
}

// FUNCTION: KTSL2 0x14037a8f0
uint32_t HeapAllocator::GetBlockSize(void* ptr) {
    ScopedLock lock(m_lock);
    uintptr_t addr = (uintptr_t)ptr;
    if ((addr & 7) != 0 || addr < 4) {
        return 0;
    }
    uint32_t offset = *(uint32_t*)(addr - 4);
    if (addr < offset) {
        return 0;
    }
    AllocBlock* blk = (AllocBlock*)(addr - offset);
    if (blk->m_self != blk || blk->m_owner != this || blk->m_dataOffset != offset || blk->m_userSize == 0) {
        return 0;
    }
    return blk->m_userSize;
}

// FUNCTION: KTSL2 0x14037a990
template <>
bool IntrusiveList<HeapAllocator>::Remove(HeapAllocator* item) {
    if (!item) return false;
    --m_count;
    if (m_head == item) {
        m_head = item->m_next;
        if (m_tail == item) {
            m_tail = NULL;
        } else {
            m_head->m_prev = NULL;
        }
    } else if (m_tail == item) {
        m_tail = item->m_prev;
        m_tail->m_next = NULL;
    } else {
        item->m_prev->m_next = item->m_next;
        item->m_next->m_prev = item->m_prev;
    }
    item->m_next = NULL;
    item->m_prev = NULL;
    return true;
}

// FUNCTION: KTSL2 0x14037aa30
AllocBlock* AllocBlock::Split(uint32_t offset) {
    AllocBlock* next = new ((void*)((uintptr_t)this + offset)) AllocBlock(m_owner, m_blockSize - offset);
    next->m_prev = this;
    next->m_next = m_next;
    if (m_next != NULL) {
        m_next->m_prev = next;
    }
    m_next = next;
    m_blockSize = offset;
    return next;
}

} // namespace ktsl2

// ============================================================================
// Global-namespace KTSL2 heap bridge entrypoints (matching src/ktgl/ktgl_internal.h)
// ============================================================================

int32_t Ktsl2_CreateHeap(void* mem, uint32_t size, void** outHeap) {
    return ktsl2::CreateHeapAllocator(mem, size, reinterpret_cast<ktsl2::HeapAllocator**>(outHeap));
}

void Ktsl2_DestroyHeap(void* heap, void** outMem, uint32_t* outSize) {
    (void)ktsl2::DestroyHeapAllocator(reinterpret_cast<ktsl2::HeapAllocator*>(heap), outMem, outSize);
}
