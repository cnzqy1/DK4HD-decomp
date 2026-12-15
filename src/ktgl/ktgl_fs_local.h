#ifndef KTGL_FS_LOCAL_H
#define KTGL_FS_LOCAL_H

// Private helpers shared by the KTGL 2.7.6 file system translation units:
//   ktgl_fs.cpp         KtFsCore, KtFsMount                      (0x1402b8020 .. 0x1402bcce4)
//   ktgl_fs_device.cpp  KtFsDevice + I/O worker thread            (0x1402bcd10 .. 0x1402c0638)
//   ktgl_fs_cache.cpp   block cache, cache2, handles, file entries,
//                       string/time utilities, KtDx11ContextBase 0 (0x1402c0660 .. 0x1402cbfd8)
// The split follows the original: KtFsCore::Initialize, KtFsCore::GetCachedSizeA and
// KtFsDevice::SetFileTimeW/ExecReadCache2 only match when the callees in the later
// sections (KtFsCache2_CalcSize, KtFsMapWin32Error, ...) are opaque (separate TU).

#include "ktgl_fs_internal.h"
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <wctype.h>
#include <process.h>

// ============================================================================
// KTGL 2.7.6 File System Engine (`0x1402b8020 .. 0x1402cbf70`)
// ============================================================================

// External KTGL logger functions in ktgl_core.cpp
uint32_t KtGetLogFlags();                                                               // 0x1402af340
void KtLogOutput(int32_t level, bool suppress, const char* file, int32_t line,
                 const char* func, const char* fmt, ...);                               // 0x1402af370

// Helper accessors for KtFsHandle::m_unk28 fields
__forceinline KtFsMount* KtH_Mount(KtFsHandle* h) {
    return static_cast<KtFsMount*>(h->m_unk18);
}
__forceinline uint32_t& KtH_Flags(KtFsHandle* h) {
    return *reinterpret_cast<uint32_t*>(&h->m_unk28[0]);
}
__forceinline KtFsFileEntry*& KtH_File(KtFsHandle* h) {
    return *reinterpret_cast<KtFsFileEntry**>(&h->m_unk28[1]);
}
__forceinline uint64_t& KtH_SubOffset(KtFsHandle* h) {
    return h->m_unk28[2];
}
__forceinline KtFsMount*& KtH_VirtMount(KtFsHandle* h) {
    return *reinterpret_cast<KtFsMount**>(&h->m_unk28[2]);
}
__forceinline uint64_t& KtH_Size(KtFsHandle* h) {
    return h->m_unk28[3];
}
__forceinline uint64_t& KtH_Pos(KtFsHandle* h) {
    return h->m_unk28[4];
}
__forceinline uint8_t& KtH_IsSub(KtFsHandle* h) {
    return *reinterpret_cast<uint8_t*>(&h->m_unk28[5]);
}
__forceinline KtFsFileInfo* KtH_Info(KtFsHandle* h) {
    return static_cast<KtFsFileInfo*>(h->m_reqBuf);
}


struct KtFsCsLock {
    CRITICAL_SECTION* m_cs;
    __forceinline KtFsCsLock(CRITICAL_SECTION* cs) : m_cs(cs) {
        EnterCriticalSection(m_cs);
    }
    __forceinline ~KtFsCsLock() {
        LeaveCriticalSection(m_cs);
    }
};

struct KtFsManualLock {
    CRITICAL_SECTION* m_cs;
    bool m_locked;
    __forceinline KtFsManualLock(CRITICAL_SECTION* cs, bool lockNow = true) : m_cs(cs), m_locked(lockNow) {
        if (m_locked) {
            EnterCriticalSection(m_cs);
        }
    }
    __forceinline void Lock() {
        EnterCriticalSection(m_cs);
        m_locked = true;
    }
    __forceinline void Unlock() {
        LeaveCriticalSection(m_cs);
        m_locked = false;
    }
    __forceinline ~KtFsManualLock() {
        if (m_locked) {
            LeaveCriticalSection(m_cs);
        }
    }
};

struct KtFsCache2AutoLock {
    KtFsCache2* m_obj;
    __forceinline KtFsCache2AutoLock(KtFsCache2* o) : m_obj(o) { EnterCriticalSection(&m_obj->m_cs); }
    __forceinline ~KtFsCache2AutoLock() { LeaveCriticalSection(&m_obj->m_cs); }
};

struct KtFsCache2ManualLock {
    KtFsCache2* m_obj;
    bool m_locked;
    __forceinline KtFsCache2ManualLock(KtFsCache2* o) : m_obj(o), m_locked(true) {
        EnterCriticalSection(&m_obj->m_cs);
    }
    __forceinline void Lock() {
        if (!m_locked) {
            EnterCriticalSection(&m_obj->m_cs);
            m_locked = true;
        }
    }
    __forceinline void Unlock() {
        if (m_locked) {
            LeaveCriticalSection(&m_obj->m_cs);
            m_locked = false;
        }
    }
    __forceinline ~KtFsCache2ManualLock() {
        if (m_locked) {
            LeaveCriticalSection(&m_obj->m_cs);
        }
    }
};

struct KtFsHandleManualLock {
    KtFsHandle* m_h;
    bool m_locked;
    __forceinline KtFsHandleManualLock(KtFsHandle* h) : m_h(h), m_locked(true) {
        EnterCriticalSection(&m_h->m_cs1);
    }
    __forceinline void Lock() {
        if (!m_locked) {
            EnterCriticalSection(&m_h->m_cs1);
            m_locked = true;
        }
    }
    __forceinline void Unlock() {
        if (m_locked) {
            LeaveCriticalSection(&m_h->m_cs1);
            m_locked = false;
        }
    }
    __forceinline ~KtFsHandleManualLock() {
        if (m_locked) {
            LeaveCriticalSection(&m_h->m_cs1);
        }
    }
};

struct KtFsDeviceAutoLock {
    KtFsDevice* m_obj;
    __forceinline KtFsDeviceAutoLock(KtFsDevice* o) : m_obj(o) { EnterCriticalSection(&m_obj->m_cs); }
    __forceinline ~KtFsDeviceAutoLock() { LeaveCriticalSection(&m_obj->m_cs); }
};

struct KtFsHandleAutoLock {
    KtFsHandle* m_obj;
    __forceinline KtFsHandleAutoLock(KtFsHandle* o) : m_obj(o) { EnterCriticalSection(&m_obj->m_cs1); }
    __forceinline ~KtFsHandleAutoLock() { LeaveCriticalSection(&m_obj->m_cs1); }
};

struct KtFsFileEntryAutoLock {
    KtFsFileEntry* m_obj;
    __forceinline KtFsFileEntryAutoLock(KtFsFileEntry* o) : m_obj(o) { EnterCriticalSection(&m_obj->m_cs); }
    __forceinline ~KtFsFileEntryAutoLock() { LeaveCriticalSection(&m_obj->m_cs); }
};

struct KtFsMountAutoLock {
    KtFsMount* m_obj;
    __forceinline KtFsMountAutoLock(KtFsMount* o) : m_obj(o) { EnterCriticalSection(&m_obj->m_cs); }
    __forceinline ~KtFsMountAutoLock() { LeaveCriticalSection(&m_obj->m_cs); }
};

#endif // KTGL_FS_LOCAL_H
