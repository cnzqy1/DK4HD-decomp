#pragma once

#include "ktsl2_common.h"

namespace ktsl2 {

class HeapAllocator;

template <>
bool IntrusiveList<HeapAllocator>::Remove(HeapAllocator* item);

// Allocation block header inside HeapAllocator buffer (size 0x38)
struct AllocBlock {
    AllocBlock* m_self;         // +0x00
    HeapAllocator* m_owner;     // +0x08
    uint32_t m_blockSize;       // +0x10
    uint32_t m_dataOffset;      // +0x14
    uint32_t m_userSize;        // +0x18
    uint32_t m_pad1c;           // +0x1c
    AllocBlock* m_prev;         // +0x20
    AllocBlock* m_next;         // +0x28
    uint64_t m_pad30;           // +0x30

    AllocBlock(HeapAllocator* owner, uint32_t blockSize)
        : m_self(this)
        , m_owner(owner)
        , m_blockSize(blockSize)
        , m_dataOffset(0)
        , m_userSize(0)
        , m_prev(NULL)
        , m_next(NULL) {}

    AllocBlock* Split(uint32_t offset);
};
static_assert(sizeof(AllocBlock) == 0x38, "AllocBlock size");

// Thread-safe intrusive list of HeapAllocator (vtable 0x1405c83c0 / 0x1405c83d8, size 0x58)
class AllocatorListBase {
public:
    CriticalSectionLock m_lock;             // +0x08
    IntrusiveList<HeapAllocator> m_list;    // +0x38

    virtual ~AllocatorListBase();
    virtual void OnClear() {}

    bool PushBack(HeapAllocator* item);
};
static_assert(sizeof(AllocatorListBase) == 0x58, "AllocatorListBase size");

class AllocatorList : public AllocatorListBase {
public:
    virtual void OnClear() {}
};
static_assert(sizeof(AllocatorList) == 0x58, "AllocatorList size");

// HeapAllocator (vtables 0x1405c8670 / 0x1405c86a0, size 0x98)
class HeapAllocator : public IAllocator, public IntrusiveNode<HeapAllocator> {
public:
    CriticalSectionLock m_lock;     // +0x20
    void* m_rawBuf;                 // +0x50
    uint32_t m_rawSize;             // +0x58
    uint32_t m_pad5c;               // +0x5c
    AllocBlock* m_usedHead;         // +0x60
    AllocBlock* m_usedTail;         // +0x68
    AllocBlock* m_freeHead;         // +0x70
    AllocBlock* m_freeTail;         // +0x78
    uint32_t m_usedCount;           // +0x80
    uint32_t m_usedBytes;           // +0x84
    uint32_t m_freeCount;           // +0x88
    uint32_t m_freeBytes;           // +0x8c
    uint32_t m_failCount;           // +0x90
    uint32_t m_pad94;               // +0x94

    HeapAllocator(void* buf, uint32_t size);
    virtual ~HeapAllocator();

    static void* operator new(size_t, void* p) { return p; }
    static void operator delete(void*, void*) {}
    static void operator delete(void*) {}

    virtual void* Alloc(uint32_t size, uint32_t align, bool fromFront, int32_t* outErr);
    virtual int32_t Free(void* ptr);
    virtual uint32_t GetBlockSize(void* ptr);
    virtual int32_t GetInfo(AllocatorInfo* outInfo);
};
static_assert(sizeof(HeapAllocator) == 0x98, "HeapAllocator size");

int32_t CreateHeapAllocator(void* buf, uint32_t size, HeapAllocator** outAlloc);
int32_t DestroyHeapAllocator(HeapAllocator* alloc, void** outBuf, uint32_t* outSize);

} // namespace ktsl2
