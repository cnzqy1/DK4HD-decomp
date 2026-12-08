#include "ktsl2_common.h"

namespace ktsl2 {

// ============================================================================
// Win32 OS Synchronization Primitives (0x14037aab0..0x14037ade9, 19 functions)
// ============================================================================

// FUNCTION: KTSL2 0x14037aab0
int32_t CriticalSection_Create(CRITICAL_SECTION* cs, uint32_t) {
    InitializeCriticalSection(cs);
    return 0;
}

// FUNCTION: KTSL2 0x14037aad0
int32_t Event_Create(HANDLE* ev, char initialState, char manualReset, const wchar_t*) {
    HANDLE h = CreateEventW(NULL, manualReset, initialState, NULL);
    *ev = h;
    if (h == NULL) {
        return -5;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037ab20
int32_t SRWLock_Create(SRWLOCK* lock) {
    InitializeSRWLock(lock);
    return 0;
}

// FUNCTION: KTSL2 0x14037ab40
int32_t CriticalSection_Destroy(CRITICAL_SECTION* cs) {
    DeleteCriticalSection(cs);
    return 0;
}

// FUNCTION: KTSL2 0x14037ab60
int32_t Event_Destroy(HANDLE* ev) {
    if (!CloseHandle(*ev)) {
        return -5;
    }
    *ev = NULL;
    return 0;
}

// FUNCTION: KTSL2 0x14037aba0
int32_t SRWLock_Destroy(SRWLOCK*) {
    return 0;
}

// FUNCTION: KTSL2 0x14037abb0
int32_t CriticalSection_Lock(CRITICAL_SECTION* cs) {
    EnterCriticalSection(cs);
    return 0;
}

// FUNCTION: KTSL2 0x14037abd0
int32_t CriticalSection_Unlock(CRITICAL_SECTION* cs) {
    LeaveCriticalSection(cs);
    return 0;
}

// FUNCTION: KTSL2 0x14037abf0
int32_t SRWLock_LockShared(SRWLOCK* lock) {
    AcquireSRWLockShared(lock);
    return 0;
}

// FUNCTION: KTSL2 0x14037ac10
int32_t SRWLock_LockExclusive(SRWLOCK* lock) {
    AcquireSRWLockExclusive(lock);
    return 0;
}

// FUNCTION: KTSL2 0x14037ac30
int32_t Event_Reset(HANDLE* ev) {
    if (!ResetEvent(*ev)) {
        return -5;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037ac60
int32_t Event_Set(HANDLE* ev) {
    if (!SetEvent(*ev)) {
        return -5;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037ac90
int32_t CriticalSection_TryLock(CRITICAL_SECTION* cs) {
    if (!TryEnterCriticalSection(cs)) {
        return -2;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037acc0
int32_t SRWLock_TryLockShared(SRWLOCK* lock) {
    if (!TryAcquireSRWLockShared(lock)) {
        return -2;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037acf0
int32_t SRWLock_TryLockExclusive(SRWLOCK* lock) {
    if (!TryAcquireSRWLockExclusive(lock)) {
        return -2;
    }
    return 0;
}

// FUNCTION: KTSL2 0x14037ad20
int32_t Event_TryWait(HANDLE* ev) {
    switch (WaitForSingleObject(*ev, 0)) {
    case WAIT_OBJECT_0:
        return 0;
    case WAIT_TIMEOUT:
        return -2;
    default:
        return -5;
    }
}

// FUNCTION: KTSL2 0x14037ad70
int32_t SRWLock_UnlockShared(SRWLOCK* lock) {
    ReleaseSRWLockShared(lock);
    return 0;
}

// FUNCTION: KTSL2 0x14037ad90
int32_t SRWLock_UnlockExclusive(SRWLOCK* lock) {
    ReleaseSRWLockExclusive(lock);
    return 0;
}

// FUNCTION: KTSL2 0x14037adb0
int32_t Event_Wait(HANDLE* ev, uint32_t timeoutMs) {
    DWORD ms = (timeoutMs == 0) ? INFINITE : timeoutMs;
    switch (WaitForSingleObject(*ev, ms)) {
    case WAIT_OBJECT_0:
        return 0;
    case WAIT_TIMEOUT:
        return -3;
    default:
        return -5;
    }
}

} // namespace ktsl2
