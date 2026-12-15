#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <stdint.h>
#include <stddef.h>
#include <new>

namespace ktsl2 {

// Win32 Sync primitives (defined in ktsl2_sync.cpp)
int32_t CriticalSection_Create(CRITICAL_SECTION* cs, uint32_t flags);
int32_t CriticalSection_Destroy(CRITICAL_SECTION* cs);
int32_t CriticalSection_Lock(CRITICAL_SECTION* cs);
int32_t CriticalSection_Unlock(CRITICAL_SECTION* cs);
int32_t CriticalSection_TryLock(CRITICAL_SECTION* cs);

int32_t Event_Create(HANDLE* ev, char initialState, char manualReset, const wchar_t* name = NULL);
int32_t Event_Destroy(HANDLE* ev);
int32_t Event_Reset(HANDLE* ev);
int32_t Event_Set(HANDLE* ev);
int32_t Event_TryWait(HANDLE* ev);
int32_t Event_Wait(HANDLE* ev, uint32_t timeoutMs);

int32_t SRWLock_Create(SRWLOCK* lock);
int32_t SRWLock_Destroy(SRWLOCK* lock);
int32_t SRWLock_LockShared(SRWLOCK* lock);
int32_t SRWLock_LockExclusive(SRWLOCK* lock);
int32_t SRWLock_TryLockShared(SRWLOCK* lock);
int32_t SRWLock_TryLockExclusive(SRWLOCK* lock);
int32_t SRWLock_UnlockShared(SRWLOCK* lock);
int32_t SRWLock_UnlockExclusive(SRWLOCK* lock);

// Lock interface (vtable 0x1405c46f0, size 0x08)
class ILock {
public:
    virtual ~ILock() {}
    virtual int32_t Lock() = 0;
    virtual int32_t Unlock() = 0;
};
static_assert(sizeof(ILock) == 0x08, "ILock size");

// CriticalSection lock (vtable 0x1405c4710, size 0x30)
class CriticalSectionLock : public ILock {
public:
    CRITICAL_SECTION m_cs;

    CriticalSectionLock() {
        CriticalSection_Create(&m_cs, 0);
    }
    virtual ~CriticalSectionLock() {
        CriticalSection_Destroy(&m_cs);
    }
    virtual int32_t Lock() {
        return CriticalSection_Lock(&m_cs);
    }
    // FUNCTION: KTSL2 0x14033d260
    virtual int32_t Unlock() {
        return CriticalSection_Unlock(&m_cs);
    }
};
static_assert(sizeof(CriticalSectionLock) == 0x30, "CriticalSectionLock size");

// RAII ScopedLock (size 0x10; ~ScopedLock at 0x1403094a0)
class ScopedLock {
public:
    bool m_locked;
    ILock* m_lock;

    explicit ScopedLock(ILock& lock) : m_locked(true), m_lock(&lock) {
        m_lock->Lock();
    }
    ~ScopedLock() {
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
};
static_assert(sizeof(ScopedLock) == 0x10, "ScopedLock size");

// RAII ScopedSRWReadLock (size 0x10; ~ScopedSRWReadLock at 0x140309460)
class ScopedSRWReadLock {
public:
    bool m_locked;
    SRWLOCK* m_lock;

    explicit ScopedSRWReadLock(SRWLOCK& lock) : m_locked(true), m_lock(&lock) {
        SRWLock_LockShared(m_lock);
    }
    ~ScopedSRWReadLock() {
        if (m_locked) {
            SRWLock_UnlockShared(m_lock);
        }
    }
    void Unlock() {
        if (m_locked) {
            SRWLock_UnlockShared(m_lock);
            m_locked = false;
        }
    }
};
static_assert(sizeof(ScopedSRWReadLock) == 0x10, "ScopedSRWReadLock size");

// Intrusive doubly-linked list node (size 0x18)
template <typename T>
class IntrusiveNode {
public:
    T* m_prev;
    T* m_next;

    IntrusiveNode() : m_prev(NULL), m_next(NULL) {}
    virtual ~IntrusiveNode() {}
};

// Intrusive doubly-linked list (size 0x20)
template <typename T>
class IntrusiveList {
public:
    T* m_head;
    T* m_tail;
    uint32_t m_count;

    IntrusiveList() : m_head(NULL), m_tail(NULL), m_count(0) {}
    virtual ~IntrusiveList() {}

    bool PushBack(T* item) {
        if (!item) return false;
        if (item->m_prev != NULL || item->m_next != NULL) return false;
        if (m_tail != NULL) {
            item->m_prev = m_tail;
            m_tail->m_next = item;
        } else {
            m_head = item;
        }
        m_tail = item;
        ++m_count;
        return true;
    }

    bool Remove(T* item) {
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

    T* PopFront() {
        T* item = m_head;
        if (!item) return NULL;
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

    bool Contains(const T* item) const {
        T* cur = m_head;
        while (cur != NULL) {
            if (cur == item) return true;
            cur = cur->m_next;
        }
        return false;
    }

    void ClearRaw() {
        m_tail = NULL;
        m_head = NULL;
        m_count = 0;
    }
};

// Allocator statistics struct (size 0x18)
struct AllocatorInfo {
    uint32_t totalSize;     // +0x00
    uint32_t usedBytes;     // +0x04
    uint32_t freeBytes;     // +0x08
    uint32_t usedCount;     // +0x0c
    uint32_t freeCount;     // +0x10
    uint32_t failCount;     // +0x14
};
static_assert(sizeof(AllocatorInfo) == 0x18, "AllocatorInfo size");

// Allocator interface (vtable 0x1405c8630, size 0x08)
class IAllocator {
public:
    virtual void* Alloc(uint32_t size, uint32_t align, bool fromFront, int32_t* outErr) = 0;
    virtual int32_t Free(void* ptr) = 0;
    virtual uint32_t GetBlockSize(void* ptr) = 0;
    virtual int32_t GetInfo(AllocatorInfo* outInfo) = 0;
    virtual ~IAllocator() {}
};
static_assert(sizeof(IAllocator) == 0x08, "IAllocator size");

// Property / Callback descriptor linked-list header (used by AudioMixer::GetProperty / GetCallback)
struct MixerParamHeader {
    uint32_t id;                // +0x00
    uint32_t size;              // +0x04
    MixerParamHeader* next;     // +0x08
};

struct MixerRateParam : public MixerParamHeader {
    uint32_t sampleRate;        // +0x10
    uint32_t samplesPer10ms;    // +0x14
};

struct MixerCallbackParam : public MixerParamHeader {
    void* func;                 // +0x10
    void* userData;             // +0x18
};

} // namespace ktsl2
