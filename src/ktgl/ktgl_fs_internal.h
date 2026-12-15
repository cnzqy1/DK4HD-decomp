#pragma once

#include "ktgl_internal.h"
#include <wchar.h>

// ============================================================================
// KTGL 2.7.6 File System Internal Types & Declarations
// Shared between src/ktgl/ktgl_thread_input.cpp and src/ktgl/ktgl_fs.cpp
// ============================================================================

struct KtFsCore;
struct KtFsDevice;
struct KtFsMount;
struct KtFsFileEntry;
struct KtFsHandle;
struct KtFsBlockCache;
struct KtFsCache2;

// GLOBAL: KTGL 0x1442ce53c
extern uint32_t g_ktglFsCodePage;

// FS configuration structure passed to Create / CalcRequiredMemory / Initialize
struct KtFsConfig {
    uint32_t flags;             // +0x00
    int32_t maxFiles;           // +0x04
    int32_t maxMounts;          // +0x08
    int32_t threadPriority;     // +0x0C
    int32_t blockCacheSize;     // +0x10
    int32_t cache2Param;        // +0x14
};
static_assert(sizeof(KtFsConfig) == 0x18, "KtFsConfig size");

// Mount point entry (size 0x1258)
struct KtFsMount {
    int32_t m_id;                   // +0x0000
    wchar_t m_mountName[0x100];     // +0x0004
    wchar_t m_rootPath[0x400];      // +0x0204
    wchar_t m_curDir[0x400];        // +0x0A04
    uint32_t pad_1204;              // +0x1204
    KtFsDevice* m_device;           // +0x1208
    void* m_unk1210;                // +0x1210
    uint8_t m_unk1218;              // +0x1218
    uint8_t pad_1219[7];            // +0x1219
    CRITICAL_SECTION m_cs;          // +0x1220
    KtFsMount* m_prev;              // +0x1248
    KtFsMount* m_next;              // +0x1250

    KtFsMount(int32_t id);                                                              // 0x1402bc910
    ~KtFsMount();                                                                       // 0x1402bc9d0
    bool AttachHandle(KtFsHandle* h);                                                   // 0x1402bc9f0
    void InsertBefore(KtFsMount* node);                                                 // 0x1402bca80
    void Unlink();                                                                      // 0x1402bcac0
    int32_t Setup(KtFsDevice* dev, const wchar_t* src, const wchar_t* dst, bool flag);  // 0x1402bcb20
    bool DetachHandle(KtFsHandle* h);                                                   // 0x1402bcbe0
    void SetCurrentDir(const wchar_t* dir);                                             // 0x1402bcc40
    int32_t Teardown();                                                                 // 0x1402bcc60
};
static_assert(sizeof(KtFsMount) == 0x1258, "KtFsMount size");
static_assert(offsetof(KtFsMount, m_cs) == 0x1220, "KtFsMount::m_cs");
static_assert(offsetof(KtFsMount, m_next) == 0x1250, "KtFsMount::m_next");

// Date/time structure used by KTGL FS (size 0x08)
struct KtFsDateTime {
    int16_t year;                   // +0x00
    int8_t month;                   // +0x02
    int8_t day;                     // +0x03
    int8_t hour;                    // +0x04
    int8_t minute;                  // +0x05
    int8_t second;                  // +0x06
    uint8_t pad_07;                 // +0x07
};
static_assert(sizeof(KtFsDateTime) == 0x08, "KtFsDateTime size");

// External FS info / find result structure (size 0x428)
struct KtFsFileInfo {
    uint32_t type;                  // +0x000
    uint32_t attr;                  // +0x004
    uint64_t size;                  // +0x008
    KtFsDateTime createTime;        // +0x010
    KtFsDateTime accessTime;        // +0x018
    KtFsDateTime writeTime;         // +0x020
    char name[0x400];               // +0x028
};
static_assert(sizeof(KtFsFileInfo) == 0x428, "KtFsFileInfo size");

// Custom file hooks block (size 0x70)
struct KtFsCustomOps {
    uint64_t data[14];
};
static_assert(sizeof(KtFsCustomOps) == 0x70, "KtFsCustomOps size");

// I/O worker device (size 0x1328)
struct KtFsDevice {
    KtFsCore* m_fs;                 // +0x0000
    int32_t m_type;                 // +0x0008
    uint32_t pad_0C;                // +0x000C
    KtFsMount m_defaultMount;       // +0x0010 (size 0x1258 -> +0x1268)
    uint8_t m_unk1268;              // +0x1268
    uint8_t pad_1269[7];            // +0x1269
    uint64_t m_chunkSize0;          // +0x1270
    uint64_t m_chunkSize1;          // +0x1278
    void* m_unk1280;                // +0x1280
    void* m_unk1288;                // +0x1288
    void* m_unk1290;                // +0x1290
    void* m_threadHandle;           // +0x1298
    uint32_t m_threadId;            // +0x12A0
    uint32_t pad_12A4;              // +0x12A4
    void* m_unk12A8;                // +0x12A8
    void* m_unk12B0;                // +0x12B0
    HANDLE m_event;                 // +0x12B8
    void* m_queues[8];              // +0x12C0
    CRITICAL_SECTION m_cs;          // +0x1300

    KtFsDevice(KtFsCore* fs, int32_t type);                                             // 0x1402b6570
    bool EnqueueHandle(KtFsHandle* h);                                                  // 0x1402bcd10
    static int32_t GetFileInfoW(const wchar_t* path, KtFsFileInfo* outInfo);            // 0x1402bcdd0
    uint32_t GetMediaType();                                                            // 0x1402bcfd0
    int32_t Initialize(int32_t threadPrio, uint32_t stackSize);                         // 0x1402bd000
    static int32_t MakeDirW(const wchar_t* path);                                       // 0x1402bd1a0
    static int32_t MakeDirRecursiveW(const wchar_t* path);                              // 0x1402bd200
    static int32_t MoveFileW_(const wchar_t* src, const wchar_t* dst);                  // 0x1402bd3d0
    int32_t ExecClose(KtFsHandle* h);                                                   // 0x1402bd400
    int32_t ExecFlush(KtFsHandle* h);                                                   // 0x1402bd660
    int32_t ExecOpen(KtFsHandle* h);                                                    // 0x1402bd7d0
    int64_t ExecRead(KtFsHandle* h, uint64_t chunkSize);                                // 0x1402bdfd0
    int64_t ExecReadCache2(KtFsHandle* h, uint64_t chunkSize);                          // 0x1402bea20
    int64_t ExecWrite(KtFsHandle* h, uint64_t chunkSize);                               // 0x1402bec70
    static uint32_t WinOpenFileW(const wchar_t* path, uint32_t flags, HANDLE* outHandle,
                                 uint64_t* outSize, KtFsDateTime* outCreate,
                                 KtFsDateTime* outWrite, KtFsDateTime* outAccess);      // 0x1402bf370
    static uint32_t WinReadFile(HANDLE hFile, uint64_t offset, void* dst,
                                uint64_t size, uint64_t* outRead);                      // 0x1402bf520
    static int32_t RemoveDirW(const wchar_t* path);                                     // 0x1402bf5b0
    static int32_t RemoveFileW(const wchar_t* path);                                    // 0x1402bf5e0
    static int32_t RenameFileW(const wchar_t* path, const wchar_t* newName);            // 0x1402bf610
    static int32_t SetFileTimeW(const wchar_t* path, const KtFsDateTime* createDt,
                                const KtFsDateTime* writeDt,
                                const KtFsDateTime* accessDt);                          // 0x1402bf700
    int32_t Shutdown();                                                                 // 0x1402bf840
    static unsigned __stdcall ThreadProc(void* param);                                  // 0x1402bf910
    uint32_t WorkerLoop();                                                              // 0x1402bf9a0
    static uint32_t WinWriteFile(HANDLE hFile, uint64_t offset, const void* src,
                                 uint64_t size, uint64_t* outWritten);                  // 0x1402c05d0
};
static_assert(sizeof(KtFsDevice) == 0x1328, "KtFsDevice size");
static_assert(offsetof(KtFsDevice, m_defaultMount) == 0x10, "KtFsDevice::m_defaultMount");
static_assert(offsetof(KtFsDevice, m_event) == 0x12B8, "KtFsDevice::m_event");
static_assert(offsetof(KtFsDevice, m_cs) == 0x1300, "KtFsDevice::m_cs");

// File entry (size 0x8F8)
struct KtFsFileEntry {
    CRITICAL_SECTION m_cs;          // +0x0000
    uint32_t m_state;               // +0x0028
    uint32_t pad_2C;                // +0x002C
    uint32_t m_openFlags;           // +0x0030
    uint32_t pad_34;                // +0x0034
    HANDLE m_winHandle;             // +0x0038
    wchar_t m_path[0x400];          // +0x0040 (size 0x800 -> +0x840)
    KtFsDateTime m_createTime;      // +0x0840
    KtFsDateTime m_accessTime;      // +0x0848
    KtFsDateTime m_writeTime;       // +0x0850
    uint64_t m_fileSize;            // +0x0858
    uint64_t m_unk860;              // +0x0860
    union {
        uint32_t m_mediaType;       // +0x0868
        KtFsCustomOps m_customOps;  // +0x0868 (size 0x70 -> +0x8D8)
    };
    void* m_customCtx;              // +0x08D8
    uint64_t pad_8E0;               // +0x08E0
    void* m_unk8E8;                 // +0x08E8
    int32_t m_unk8F0;               // +0x08F0
    uint32_t pad_8F4;               // +0x08F4

    KtFsFileEntry();                                                                    // 0x1402b6750
    int32_t OpenForFind(KtFsMount* mount, const wchar_t* path);                         // 0x1402c7390
    int32_t OpenForFile(KtFsMount* mount, const wchar_t* path, uint32_t flags, void* unused = NULL); // 0x1402c75d0
    int32_t OpenCustom(KtFsMount* mount, const wchar_t* path, uint32_t flags,
                       const KtFsCustomOps* ops, void* ctx);                            // 0x1402c7c60
    bool IsInUse();                                                                     // 0x1402c7dc0
    void Release();                                                                     // 0x1402c81e0
};
static_assert(sizeof(KtFsFileEntry) == 0x8F8, "KtFsFileEntry size");
static_assert(offsetof(KtFsFileEntry, m_unk8F0) == 0x8F0, "KtFsFileEntry::m_unk8F0");

// Async file/dir handle (size 0x100)
struct KtFsHandle {
    int32_t m_id;                   // +0x00
    uint32_t pad_04;                // +0x04
    uint64_t m_handleValue;         // +0x08
    int32_t m_unk10;                // +0x10
    int32_t m_unk14;                // +0x14
    void* m_unk18;                  // +0x18
    int32_t m_priority;             // +0x20
    uint32_t pad_24;                // +0x24
    uint64_t m_unk28[6];            // +0x28
    void* m_reqBuf;                 // +0x58
    uint64_t m_reqSize;             // +0x60
    uint64_t m_reqOffset;           // +0x68
    uint8_t m_reqUseCache;          // +0x70
    uint8_t pad_71[7];              // +0x71
    int32_t m_unk78;                // +0x78
    uint32_t pad_7C;                // +0x7C
    void* m_unk80;                  // +0x80
    void* m_unk88;                  // +0x88
    void* m_unk90;                  // +0x90
    void* m_unk98;                  // +0x98
    CRITICAL_SECTION m_cs1;         // +0xA0
    CRITICAL_SECTION m_cs2;         // +0xC8
    HANDLE m_event1;                // +0xF0
    HANDLE m_event2;                // +0xF8

    KtFsHandle(int32_t id);                                                             // 0x1402b6670
    int32_t Cancel();                                                                   // 0x1402c5c60
    void InsertQueueAfter(KtFsHandle* node);                                            // 0x1402c5ce0
    void InsertMountAfter(KtFsHandle* node);                                            // 0x1402c5d20
    void ClearFields();                                                                 // 0x1402c5d60
    int32_t RequestClose(uint64_t* outVal);                                             // 0x1402c5da0
    int32_t RequestCloseDir(uint64_t* outVal);                                          // 0x1402c60c0
    void UnlinkQueue();                                                                 // 0x1402c6300
    void UnlinkMount();                                                                 // 0x1402c6360
    int32_t RequestFindFirst(void* findData);                                           // 0x1402c63c0
    int32_t FindFirstVirtual(void* findData, KtFsMount* mountList);                     // 0x1402c6540
    int32_t RequestFindNext(void* findData);                                            // 0x1402c6740
    int32_t FindNextVirtual(void* findData, KtFsMount* mountList);                      // 0x1402c6890
    int32_t RequestFlush();                                                             // 0x1402c6b00
    uint64_t GetHandleValue();                                                          // 0x1402c6cb0
    int32_t GetFileInfo(KtFsFileInfo* outInfo);                                         // 0x1402c6d00
    uint64_t GetFileSize();                                                             // 0x1402c6f50
    uint32_t GetOpenFlags();                                                            // 0x1402c6fd0
    uint64_t GetZeroLocked();                                                           // 0x1402c7020
    KtFsMount* GetMount();                                                              // 0x1402c7050
    uint64_t GetPositionNoLock();                                                       // 0x1402c70a0
    uint64_t GetPosition();                                                             // 0x1402c70c0
    int32_t GetPriority();                                                              // 0x1402c7150
    int32_t GetAsyncState(int32_t* outErr);                                             // 0x1402c71a0
    int32_t BindFile(KtFsFileEntry* file, uint32_t prio);                               // 0x1402c7210
    int32_t BindOpenFile(KtFsFileEntry* file, uint32_t flags, uint32_t prio);           // 0x1402c7440
    int32_t BindSubFile(KtFsHandle* parent, uint64_t offset, uint64_t size,
                        uint32_t flags, uint32_t prio);                                 // 0x1402c76c0
    int32_t BindCustomFile(KtFsFileEntry* file, uint32_t flags, uint32_t prio);         // 0x1402c7ad0
    int32_t RequestOpen();                                                              // 0x1402c7e10
    int32_t RequestRead(uint64_t offset, void* dst, uint64_t size,
                        uint64_t* outRead, KtFsDevice* overrideDev);                    // 0x1402c7fc0
    int32_t ClearError();                                                               // 0x1402c8250
    int32_t Seek(int64_t offset, uint32_t origin, uint64_t* outPos, bool allowPastEnd); // 0x1402c82b0
    int32_t SetPriority(uint32_t prio);                                                 // 0x1402c8430
    int32_t Reset(bool alreadyLocked);                                                  // 0x1402c84b0
    void WaitComplete();                                                                // 0x1402c8620
    int32_t RequestWrite(uint64_t offset, const void* src, uint64_t size,
                         uint64_t* outWritten, bool allowPastEnd);                      // 0x1402c8640
};
static_assert(sizeof(KtFsHandle) == 0x100, "KtFsHandle size");
static_assert(offsetof(KtFsHandle, m_cs1) == 0xA0, "KtFsHandle::m_cs1");
static_assert(offsetof(KtFsHandle, m_event2) == 0xF8, "KtFsHandle::m_event2");

// Block cache (size 0x80)
struct KtFsBlockCache {
    uint64_t m_unk00;               // +0x00 (void* mem)
    void* m_unk08;                  // +0x08 (activeHead)
    void* m_unk10;                  // +0x10 (activeTail)
    void* m_unk18;                  // +0x18 (freeHead)
    union {
        void* m_unk20;              // +0x20
        struct {
            int32_t m_blockSize;    // +0x20
            int32_t m_evictScan;    // +0x24
        };
    };
    CRITICAL_SECTION m_cs;          // +0x28
    uint8_t pad_50[0x30];           // +0x50

    KtFsBlockCache();                                                                   // 0x1402b6820
    void Put(const wchar_t* path, uint64_t offset, const void* data, int32_t size, bool overwrite); // 0x1402c0660
    void Clear();                                                                       // 0x1402c0e90
    int32_t Read(const wchar_t* path, uint64_t offset, void* dst, int32_t size);        // 0x1402c0fd0
    int64_t GetBlockSize();                                                             // 0x1402c1260
    bool Initialize(void* mem, int32_t memSize, int32_t blockSize);                     // 0x1402c12b0
    bool IsInitialized();                                                               // 0x1402c1510
    void InvalidateFile(const wchar_t* path);                                           // 0x1402c15c0
    void InvalidateDir(const wchar_t* dirPath);                                         // 0x1402c17e0
    void* Shutdown();                                                                   // 0x1402c19c0
};
static_assert(sizeof(KtFsBlockCache) == 0x80, "KtFsBlockCache size");

// Cache2 wait list node (size 0x18)
struct KtFsCache2WaitNode {
    KtFsCache2WaitNode* m_prev;     // +0x00
    KtFsCache2WaitNode* m_next;     // +0x08
    HANDLE* m_eventPtr;             // +0x10
};
static_assert(sizeof(KtFsCache2WaitNode) == 0x18, "KtFsCache2WaitNode size");

// Cache2 entry (size 0x868)
struct KtFsCache2Entry {
    int32_t m_state;                // +0x000
    int32_t m_blockStart;           // +0x004
    int32_t m_blockCount;           // +0x008
    wchar_t m_path[0x400];          // +0x00C
    uint32_t m_hash;                // +0x80C
    uint64_t m_subOffset;           // +0x810
    uint64_t m_fileSize;            // +0x818
    uint64_t m_cachedSize;          // +0x820
    bool m_isSubFile;               // +0x828
    uint8_t pad_829[7];             // +0x829
    union {
        struct {
            const void* m_writeBuf;       // +0x830
            int32_t m_writeSize;          // +0x838
            int32_t pad_write;            // +0x83C
            uint64_t m_ownerHandleVal;    // +0x840
            uint64_t pad_write2;          // +0x848
        };
        struct {
            uint64_t m_readOffset;        // +0x830
            void* m_readBuf;              // +0x838
            int32_t m_readSize;           // +0x840
            int32_t pad_read;             // +0x844
            int32_t* m_readActualPtr;     // +0x848
        };
    };
    KtFsCache2WaitNode* m_waitList; // +0x850
    KtFsCache2Entry* m_prev;        // +0x858
    KtFsCache2Entry* m_next;        // +0x860

    void Unlink();                  // 0x1402c2660
    void InsertAfter(KtFsCache2Entry* node);  // 0x1402c37b0
    void InsertBefore(KtFsCache2Entry* node); // 0x1402c37f0
};
static_assert(sizeof(KtFsCache2Entry) == 0x868, "KtFsCache2Entry size");
static_assert(offsetof(KtFsCache2Entry, m_hash) == 0x80C, "KtFsCache2Entry::m_hash");
static_assert(offsetof(KtFsCache2Entry, m_isSubFile) == 0x828, "KtFsCache2Entry::m_isSubFile");
static_assert(offsetof(KtFsCache2Entry, m_waitList) == 0x850, "KtFsCache2Entry::m_waitList");
static_assert(offsetof(KtFsCache2Entry, m_prev) == 0x858, "KtFsCache2Entry::m_prev");
static_assert(offsetof(KtFsCache2Entry, m_next) == 0x860, "KtFsCache2Entry::m_next");

// Disk-backed async file cache (size 0xB0)
struct KtFsCache2 {
    KtFsCore* m_core;               // +0x00
    bool m_initialized;             // +0x08
    bool m_isReadingDirect;         // +0x09
    uint8_t pad_0A[6];              // +0x0A
    uint64_t m_cacheHandleVal;      // +0x10
    int32_t m_totalBlocks;          // +0x18
    int32_t m_maxEntries;           // +0x1C
    KtFsCache2Entry* m_entries;     // +0x20
    KtFsCache2Entry* m_activeEntry; // +0x28
    KtFsCache2Entry* m_queue[8];    // +0x30
    KtFsCache2Entry* m_lruList;     // +0x70
    KtFsCache2Entry* m_freeList;    // +0x78
    KtFsCache2Entry* m_unusedList;  // +0x80
    CRITICAL_SECTION m_cs;          // +0x88

    KtFsCache2(KtFsCore* core);                                                                 // 0x1402c1a30
    void Add(KtFsHandle* handle, uint64_t offset, const void* buf, int32_t size, bool overwrite); // 0x1402c1ac0
    void InsertFreeSpan(KtFsCache2Entry* span);                                                 // 0x1402c23b0
    int32_t GetCachedSizeByHandle(KtFsHandle* handle, uint64_t* outSize, bool touchLru);        // 0x1402c26c0
    int32_t GetCachedSizeByPath(KtFsMount* mount, const wchar_t* relPath,
                                uint64_t* outSize, bool touchLru);                              // 0x1402c2a20
    KtFsCache2Entry* FindEntryAny(uint32_t hash, const wchar_t* path,
                                  uint64_t subOffset, uint64_t fileSize);                       // 0x1402c2dc0
    KtFsCache2Entry* FindNormalEntry(uint32_t hash, const wchar_t* path,
                                     uint64_t subOffset, uint64_t fileSize);                    // 0x1402c2f90
    KtFsCache2Entry* FindSubEntry(uint32_t hash, const wchar_t* path,
                                  uint64_t subOffset, uint64_t fileSize);                       // 0x1402c3190
    KtFsCache2Entry* FindPendingWrite(uint64_t handleVal);                                      // 0x1402c3390
    KtFsHandle* GetCacheHandle();                                                               // 0x1402c3420
    KtFsDevice* GetCacheDevice();                                                               // 0x1402c34c0
    static KtFsHandle* DecodeHandle(uint64_t handleVal);                                        // 0x1402c3570
    bool Initialize(int32_t entryCount, void* mem, int32_t memSize);                            // 0x1402c35f0
    bool IsReady();                                                                             // 0x1402c3830
    bool IsRangeCached(KtFsHandle* handle);                                                     // 0x1402c38a0
    KtFsHandle* BeginDirectRead(KtFsHandle* handle, uint64_t offset, uint64_t size,
                                uint64_t* outCacheOffset, uint64_t* outReadSize);               // 0x1402c3b80
    void ClearAll();                                                                            // 0x1402c3e60
    void InvalidateFile(KtFsMount* mount, const wchar_t* relPath);                              // 0x1402c4450
    void InvalidateMount(const wchar_t* mountPrefix);                                           // 0x1402c4900
    int32_t CloseCacheFile();                                                                   // 0x1402c4ce0
    int32_t OpenCacheFile(const char* path, uint64_t byteSize);                                 // 0x1402c5330
    void* Shutdown();                                                                           // 0x1402c5460
    void EndDirectRead();                                                                       // 0x1402c5510
    void Update(KtFsDevice* device);                                                            // 0x1402c5560
    void WaitPendingWrite(KtFsHandle* handle);                                                  // 0x1402c5ae0
};
static_assert(sizeof(KtFsCache2) == 0xB0, "KtFsCache2 size");
static_assert(offsetof(KtFsCache2, m_cs) == 0x88, "KtFsCache2::m_cs");

// Core FS manager object (size 0xC0)
struct KtFsCore {
    int32_t m_state;                // +0x00
    uint32_t pad_04;                // +0x04
    KtFsFileEntry* m_fileEntries;   // +0x08
    int32_t m_maxFiles;             // +0x10
    uint32_t pad_14;                // +0x14
    KtFsHandle* m_handles;          // +0x18
    int32_t m_maxHandles;           // +0x20
    uint32_t pad_24;                // +0x24
    KtFsMount* m_mounts;            // +0x28
    int32_t m_maxMounts;            // +0x30
    uint32_t pad_34;                // +0x34
    KtFsMount* m_freeMounts;        // +0x38
    KtFsMount* m_activeMounts;      // +0x40
    KtFsDevice* m_devices[3];       // +0x48
    uint8_t m_unixPathMode;         // +0x60
    uint8_t m_allowFullPath;        // +0x61
    uint8_t pad_62[6];              // +0x62
    KtFsMount* m_currentMount;      // +0x68
    KtFsBlockCache* m_blockCache;   // +0x70
    KtFsCache2* m_cache2;           // +0x78
    void* m_rawMem;                 // +0x80
    CRITICAL_SECTION m_cs;          // +0x88
    uint8_t pad_B0[0x10];           // +0xB0

    // Defined in ktgl_thread_input.cpp
    __declspec(noinline) KtFsCore(void* rawMem);                                        // 0x1402b6790
    __declspec(noinline) ~KtFsCore();                                                   // 0x1402b6860
    int32_t Cancel(uint64_t handle, bool async);                                        // 0x1402b6890
    int32_t Close(void** pHandle, uint8_t async);                                       // 0x1402b6980
    int32_t CloseDir(void** pHandle, uint8_t async);                                    // 0x1402b6a80
    int32_t ForceCloseDir(uint64_t handle);                                             // 0x1402b6b80
    int32_t ForceClose(uint64_t handle);                                                // 0x1402b6cb0
    int32_t MountA(const char* src, const char* dst, bool flag);                        // 0x1402b6de0
    int32_t MountW(const wchar_t* src, const wchar_t* dst, bool flag);                  // 0x1402b6ee0
    int32_t FindFirstA(const char* path, uint32_t flags, uint32_t mode,
                       void* findData, void** outHandle, bool async);                   // 0x1402b7290
    int32_t FindFirstW(const wchar_t* path, uint32_t flags, uint32_t mode,
                       void* findData, void** outHandle, bool async);                   // 0x1402b7370
    int32_t FindNext(uint64_t handle, void* findData, bool async);                      // 0x1402b7a70
    int32_t Flush(uint64_t handle, bool async);                                         // 0x1402b7bd0
    static uint32_t CalcRequiredMemory(const KtFsConfig* cfg);                          // 0x1402b7ce0
    int32_t GetCurrentDirA(char* buf, int32_t size);                                    // 0x1402b7dc0
    int32_t GetCurrentDirW(wchar_t* buf, int32_t size);                                 // 0x1402b7e70

    // Defined in ktgl_fs.cpp
    int32_t GetFileInfoA(const char* path, KtFsFileInfo* outInfo);                      // 0x1402b8020
    int32_t GetFileInfoW(const wchar_t* path, KtFsFileInfo* outInfo);                   // 0x1402b80d0
    int32_t GetFileInfoByHandle(uint64_t handle, KtFsFileInfo* outInfo);                // 0x1402b8360
    uint64_t GetPosition(void* handle);                                                 // 0x1402b8440
    int32_t GetPriority(void* handle);                                                  // 0x1402b84e0
    uint64_t GetFileSize(void* handle);                                                 // 0x1402b8580
    int32_t GetAsyncState(uint64_t handle, int32_t* outErr);                            // 0x1402b8620
    int32_t GetCachedSizeA(const char* path, uint64_t* outSize, bool touchLru);         // 0x1402b86d0
    int32_t GetCachedSizeW(const wchar_t* path, uint64_t* outSize, bool touchLru);      // 0x1402b8780
    int32_t GetCachedSizeByHandle(uint64_t handle, uint64_t* outSize, bool touchLru);   // 0x1402b88b0
    int32_t GetMountCount();                                                            // 0x1402b89b0
    int32_t GetMountNameA(int32_t index, char* outBuf, int32_t outCap);                 // 0x1402b8a30
    int32_t GetMountNameW(int32_t index, wchar_t* outBuf, int32_t outCap);              // 0x1402b8ba0
    uint32_t GetOpenFlags(uint64_t handle);                                             // 0x1402b8c90
    uint64_t GetZeroByHandle(uint64_t handle);                                          // 0x1402b8d30
    int32_t GetRealPathA(const char* path, char* outBuf, int32_t outCap);               // 0x1402b8dd0
    int32_t GetRealPathW(const wchar_t* path, wchar_t* outBuf, int32_t outCap);         // 0x1402b8ee0
    int32_t Initialize(const KtFsConfig* cfg, void* mem);                               // 0x1402b9090
    bool IsUnixPathMode();                                                              // 0x1402b96a0
    int32_t MakeDirA(const char* path);                                                 // 0x1402b96f0
    int32_t MakeDirW(const wchar_t* path);                                              // 0x1402b9790
    int32_t MakeDirRecursiveA(const char* path);                                        // 0x1402b9900
    int32_t MakeDirRecursiveW(const wchar_t* path);                                     // 0x1402b99a0
    int32_t MoveFileA(const char* src, const char* dst);                                // 0x1402b9b10
    int32_t MoveFileW(const wchar_t* src, const wchar_t* dst);                          // 0x1402b9c10
    int32_t OpenA(const char* path, uint32_t a3, uint32_t a4,
                  void** outHandle, void* a6, bool a7);                                 // 0x1402b9e90
    int32_t OpenW(const wchar_t* path, uint32_t flags, uint32_t prio,
                  void** outHandle, void* a6, bool async);                              // 0x1402b9f70
    int32_t OpenSub(void* parentHandle, uint64_t offset, uint64_t size,
                    uint32_t flags, uint32_t mode, void** outHandle);                   // 0x1402ba3c0
    int32_t OpenCustomA(const char* path, uint32_t flags, uint32_t prio,
                        const KtFsCustomOps* ops, void* ctx, void** outHandle,
                        bool async);                                                    // 0x1402ba530
    int32_t OpenCustomW(const wchar_t* path, uint32_t flags, uint32_t prio,
                        const KtFsCustomOps* ops, void* ctx, void** outHandle,
                        bool async);                                                    // 0x1402ba630
    int32_t ReadSequential(void* handle, void* dst, uint64_t size,
                           uint64_t* outRead, bool async);                              // 0x1402ba8f0
    int32_t Read(void* handle, uint64_t offset, void* dst,
                 uint64_t size, uint64_t* outRead, bool async);                         // 0x1402baa80
    int32_t CloseCache2File();                                                          // 0x1402bac10
    int32_t RemoveDirA(const char* path);                                               // 0x1402bac90
    int32_t RemoveDirW(const wchar_t* path);                                            // 0x1402bad30
    int32_t DeleteFileA(const char* path);                                              // 0x1402baea0
    int32_t DeleteFileW(const wchar_t* path);                                           // 0x1402baf40
    int32_t UnmountA(const char* name);                                                 // 0x1402bb110
    int32_t UnmountW(const wchar_t* name);                                              // 0x1402bb1b0
    int32_t RenameFileA(const char* path, const char* newName);                         // 0x1402bb3a0
    int32_t RenameFileW(const wchar_t* path, const wchar_t* newName);                   // 0x1402bb4a0
    int32_t ClearError(uint64_t handle);                                                // 0x1402bb670
    int32_t Seek(void* handle, int64_t offset, uint32_t origin,
                 uint64_t* outPos, bool async);                                         // 0x1402bb710
    int32_t SetCurrentDirA(const char* path);                                           // 0x1402bb7f0
    int32_t SetCurrentDirW(const wchar_t* path);                                        // 0x1402bb890
    int32_t SetPriority(void* handle, uint32_t prio);                                   // 0x1402bb9f0
    int32_t SetFileTimeA(const char* path, const KtFsDateTime* createDt,
                         const KtFsDateTime* writeDt, const KtFsDateTime* accessDt);    // 0x1402bbab0
    int32_t SetFileTimeW(const wchar_t* path, const KtFsDateTime* createDt,
                         const KtFsDateTime* writeDt, const KtFsDateTime* accessDt);    // 0x1402bbb70
    int32_t OpenCache2File(const char* path, uint64_t byteSize);                        // 0x1402bbd00
    int32_t ResolvePath(const wchar_t* path, KtFsMount** outMount,
                        wchar_t* outFullPath, int32_t outCap, bool flag);               // 0x1402bbda0
    int32_t Shutdown();                                                                 // 0x1402bc260
    int32_t WaitComplete(uint64_t handle, int32_t* outState);                           // 0x1402bc510
    int32_t WriteSequential(uint64_t handle, const void* src, uint64_t size,
                            uint64_t* outWritten, bool async);                          // 0x1402bc5f0
    int32_t Write(uint64_t handle, uint64_t offset, const void* src, uint64_t size,
                  uint64_t* outWritten, bool allowPastEnd, bool async);                 // 0x1402bc740
};
static_assert(sizeof(KtFsCore) == 0xC0, "KtFsCore size");
static_assert(offsetof(KtFsCore, m_devices) == 0x48, "KtFsCore::m_devices");
static_assert(offsetof(KtFsCore, m_rawMem) == 0x80, "KtFsCore::m_rawMem");
static_assert(offsetof(KtFsCore, m_cs) == 0x88, "KtFsCore::m_cs");

// Extended KtFsManager facade methods (not declared in ktgl_internal.h)
struct KtFsManagerExt : KtFsManager {
    uint64_t GetPosition(void* handle);                                                 // 0x1402b6100
    int32_t OpenSub(void* parentHandle, uint64_t offset,
                    uint64_t size, uint32_t flags,
                    uint32_t mode, void** outHandle);                                   // 0x1402b61f0
    int32_t ReadSequential(void* handle, void* dst, uint64_t size,
                           uint64_t* outRead, bool async);                              // 0x1402b6220
    int32_t Seek(void* handle, int64_t offset, uint32_t origin,
                 uint64_t* outPos, bool async);                                         // 0x1402b62c0
};

// External FS helper functions in ktgl_fs.cpp
int32_t KtFsCache2_CalcSize(int32_t param);                                             // 0x1402c35d0
const char* KtFsCharNextA(uint16_t cp, const char* s);                                  // 0x1402c8820
bool KtFsWildcardMatchW(const wchar_t* str, const wchar_t* pat);                        // 0x1402c8890
int32_t KtFsCompareTime(const KtFsDateTime* dt, const FILETIME* ft);                    // 0x1402c8a50
int32_t KtFsCopyW(wchar_t* dst, const wchar_t* src, int32_t count);                     // 0x1402c8b60
int32_t KtFsConvertSlashW(const wchar_t* src, wchar_t* dst, int32_t dstCap, wchar_t sep); // 0x1402c8c30
const wchar_t* KtFsFindExtW(const wchar_t* path);                                       // 0x1402c8d40
const wchar_t* KtFsFindFileNameW(const wchar_t* path);                                  // 0x1402c8e10
int32_t KtFsStrLenW(const wchar_t* s);                                                  // 0x1402c8f30
bool KtFsFileTimeToDateTime(KtFsDateTime* out, const FILETIME* ft);                     // 0x1402c8fd0
bool KtFsDateTimeToFileTime(FILETIME* out, const KtFsDateTime* dt);                     // 0x1402c9080
int32_t KtFsMapWin32Error(uint32_t err);                                                // 0x1402c9150
void KtFsLogW(int32_t level, bool suppress, const char* file, int32_t line,
              const char* func, const wchar_t* fmt, ...);                               // 0x1402c91a0
int32_t KtFsSplitPathW(const wchar_t* path, wchar_t* drive, int32_t driveCap,
                       wchar_t* dir, int32_t dirCap, wchar_t* fname, int32_t fnameCap,
                       wchar_t* ext, int32_t extCap);                                   // 0x1402c92d0
const wchar_t* KtFsStrChrW(const wchar_t* s, wchar_t ch);                               // 0x1402c9590
const char* KtFsStrRChrA(const char* s, char ch);                                       // 0x1402c9620
const wchar_t* KtFsStrRChrW(const wchar_t* s, wchar_t ch);                              // 0x1402c9750
void KtFsReplaceCharW(wchar_t* s, wchar_t from, wchar_t to);                            // 0x1402c9800
int32_t KtFsNormalizePathW(const wchar_t* base, const wchar_t* rel, wchar_t* out,
                           int32_t outCap, wchar_t sep);                                // 0x1402c98a0

// Helper to decode opaque handle to KtFsHandle*
__forceinline KtFsHandle* KtFsDecodeHandle(uint64_t h) {
    return reinterpret_cast<KtFsHandle*>((h >> 3) & 0x1FFFFFFFFFFFFFF8ULL);
}

// Scoped critical section lock helper (unconditional unlock on scope exit)
struct KtFsAutoLock {
    KtFsCore* m_fs;
    __forceinline KtFsAutoLock(KtFsCore* fs) : m_fs(fs) {
        EnterCriticalSection(&m_fs->m_cs);
    }
    __forceinline ~KtFsAutoLock() {
        LeaveCriticalSection(&m_fs->m_cs);
    }
};
