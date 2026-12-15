#include "ktgl_fs_local.h"

// ============================================================================
// Section 3: KtFsDevice & I/O Worker Thread (`0x1402bcd10 .. 0x1402c0638`)
// ============================================================================

// GLOBAL: KTGL 0x14068b6d0
static const char* g_ktglFsThreadNames[3] = {
    "KtglFsThread_Disc",
    "KtglFsThread_Hdd",
    "KtglFsThread_Nw"
};

struct KtFsCustomVtbl {
    int32_t (*fnOpen)(const char* path, uint32_t flags, void** outHandle, void* ctx);
    int32_t (*fnClose)(void* handle, void* ctx);
    int32_t (*fnRead)(void* handle, void* buf, uint64_t size, uint64_t* outRead, void* ctx);
    int32_t (*fnWrite)(void* handle, const void* buf, uint64_t size, uint64_t* outWritten, void* ctx);
    int32_t (*fnSeek)(void* handle, int64_t offset, uint32_t origin, uint64_t* outPos, void* ctx);
    int32_t (*fnGetSize)(void* handle, uint64_t* outSize, void* ctx);
    int32_t (*fnGetTime)(void* handle, KtFsDateTime* c, KtFsDateTime* w, KtFsDateTime* a, void* ctx);
    int32_t (*fnFlush)(void* handle, void* ctx);
};
static_assert(sizeof(KtFsCustomVtbl) == 0x40, "KtFsCustomVtbl size");

struct KtFsCustomOpsLayout {
    uint32_t mediaType;             // +0x00 (+0x868)
    uint32_t pad_04;                // +0x04 (+0x86C)
    uint64_t readChunk0;            // +0x08 (+0x870)
    uint64_t readChunk1;            // +0x10 (+0x878)
    uint64_t writeChunk0;           // +0x18 (+0x880)
    uint64_t writeChunk1;           // +0x20 (+0x888)
    int32_t readSliceLimit;         // +0x28 (+0x890)
    int32_t writeSliceLimit;        // +0x2C (+0x894)
    KtFsCustomVtbl vtbl;            // +0x30 (+0x898)
};
static_assert(sizeof(KtFsCustomOpsLayout) == 0x70, "KtFsCustomOpsLayout size");

__forceinline KtFsCustomOpsLayout* KtF_Ops(KtFsFileEntry* fe) {
    return reinterpret_cast<KtFsCustomOpsLayout*>(&fe->m_customOps);
}
__forceinline void*& KtF_CustomHandle(KtFsFileEntry* fe) {
    return *reinterpret_cast<void**>(&fe->pad_8E0);
}
__forceinline uint64_t& KtD_WriteChunk0(KtFsDevice* d) {
    return *reinterpret_cast<uint64_t*>(&d->m_unk1280);
}
__forceinline uint64_t& KtD_WriteChunk1(KtFsDevice* d) {
    return *reinterpret_cast<uint64_t*>(&d->m_unk1288);
}
__forceinline int32_t& KtD_ReadSliceLimit(KtFsDevice* d) {
    return reinterpret_cast<int32_t*>(&d->m_unk1290)[0];
}
__forceinline int32_t& KtD_WriteSliceLimit(KtFsDevice* d) {
    return reinterpret_cast<int32_t*>(&d->m_unk1290)[1];
}
__forceinline uint64_t& KtD_LastHandleVal(KtFsDevice* d) {
    return *reinterpret_cast<uint64_t*>(&d->m_threadHandle);
}
__forceinline int32_t& KtD_SliceCount(KtFsDevice* d) {
    return *reinterpret_cast<int32_t*>(&d->m_threadId);
}
__forceinline uint64_t& KtD_LastPos(KtFsDevice* d) {
    return *reinterpret_cast<uint64_t*>(&d->m_unk12A8);
}
__forceinline HANDLE& KtD_Thread(KtFsDevice* d) {
    return *reinterpret_cast<HANDLE*>(&d->m_unk12B0);
}

// FUNCTION: KTGL 0x1402bcd10
__declspec(noinline) bool KtFsDevice::EnqueueHandle(KtFsHandle* h) {
    KtFsDeviceAutoLock lock(this);
    if (m_unk1268 == 0) {
        return false;
    }
    int32_t prio = h->m_priority;
    if (static_cast<uint32_t>(prio) > 7u) {
        return false;
    }
    KtFsHandle* head = static_cast<KtFsHandle*>(m_queues[prio]);
    if (head == NULL) {
        m_queues[prio] = h;
        SetEvent(m_event);
        return true;
    }
    head->InsertQueueAfter(h);
    SetEvent(m_event);
    return true;
}

// FUNCTION: KTGL 0x1402bcdd0
__declspec(noinline) int32_t KtFsDevice::GetFileInfoW(const wchar_t* path, KtFsFileInfo* outInfo) {
    WIN32_FIND_DATAW fd;
    HANDLE hFind = FindFirstFileW(path, &fd);
    if (hFind == INVALID_HANDLE_VALUE) {
        return KtFsMapWin32Error(GetLastError());
    }

    wchar_t drive[3];
    _wsplitpath_s(path, drive, 3, NULL, 0, NULL, 0, NULL, 0);
    memset(outInfo, 0, sizeof(KtFsFileInfo));
    outInfo->type = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 2u : 1u;

    switch (GetDriveTypeW(drive)) {
    case DRIVE_REMOVABLE:
    case DRIVE_RAMDISK:
        outInfo->attr = 1;
        break;
    case DRIVE_FIXED:
        outInfo->attr = 2;
        break;
    case DRIVE_REMOTE:
        outInfo->attr = 3;
        break;
    case DRIVE_CDROM:
        outInfo->attr = 4;
        break;
    default:
        outInfo->attr = 0;
        break;
    }

    outInfo->size = (static_cast<uint64_t>(fd.nFileSizeHigh) << 32) + static_cast<uint64_t>(fd.nFileSizeLow);
    KtFsFileTimeToDateTime(&outInfo->createTime, &fd.ftCreationTime);
    KtFsFileTimeToDateTime(&outInfo->accessTime, &fd.ftLastWriteTime);
    KtFsFileTimeToDateTime(&outInfo->writeTime, &fd.ftLastAccessTime);

    if (WideCharToMultiByte(g_ktglFsCodePage, 0, path, -1, outInfo->name, 0x400, NULL, NULL) == 0) {
        return -15;
    }
    FindClose(hFind);
    return 0;
}

__forceinline uint32_t KtFsDevice_GetMediaTypeInline(int32_t type) {
    switch (type) {
    case 0:
        return 4;
    case 1:
        return 2;
    default:
        return 0;
    }
}

// FUNCTION: KTGL 0x1402bcfd0
__declspec(noinline) uint32_t KtFsDevice::GetMediaType() {
    switch (m_type) {
    case 0:
        return 4;
    case 1:
        return 2;
    default:
        return 0;
    }
}

// FUNCTION: KTGL 0x1402bd000
__declspec(noinline) int32_t KtFsDevice::Initialize(int32_t threadPrio, uint32_t stackSize) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_unk1268 != 0) {
        ret = -3;
    } else {
        m_defaultMount.Setup(this, L"", L"", false);
        ret = 0;
        if (m_type != 0) {
            m_chunkSize1 = 0x80000;
            m_chunkSize0 = 0x80000;
            KtD_ReadSliceLimit(this) = 10;
            KtD_WriteChunk1(this) = 0x80000;
            KtD_WriteChunk0(this) = 0x80000;
            KtD_WriteSliceLimit(this) = 10;
        } else {
            m_chunkSize0 = 0x20000;
            m_chunkSize1 = 0x40000;
            KtD_ReadSliceLimit(this) = 30;
            KtD_WriteSliceLimit(this) = 0;
            KtD_WriteChunk0(this) = 0;
            KtD_WriteChunk1(this) = 0;
        }
        unsigned int tid;
        HANDLE hThread = reinterpret_cast<HANDLE>(
            _beginthreadex(NULL, stackSize, &KtFsDevice::ThreadProc, this, CREATE_SUSPENDED, &tid));
        KtD_Thread(this) = hThread;
        if (hThread == NULL) {
            ret = -17;
        } else {
            SetThreadPriority(hThread, threadPrio);
            ResumeThread(KtD_Thread(this));
            m_unk1268 = 1;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402bd1a0
__declspec(noinline) int32_t KtFsDevice::MakeDirW(const wchar_t* path) {
    DWORD attr = GetFileAttributesW(path);
    if (attr == INVALID_FILE_ATTRIBUTES) {
        if (!CreateDirectoryW(path, NULL)) {
            return KtFsMapWin32Error(GetLastError());
        }
    } else if ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0) {
        return -6;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402bd200
__declspec(noinline) int32_t KtFsDevice::MakeDirRecursiveW(const wchar_t* path) {
    const wchar_t* cur = KtFsStrChrW(path + 1, L'\\');
    if (cur == NULL) {
        return -6;
    }
    wchar_t buf[0x400];
    ++cur;
    int32_t pos = static_cast<int32_t>(cur - path) - 1;
    KtFsCopyW(buf, path, pos);

    while (*cur != L'\0') {
        int32_t segLen = 0;
        for (;;) {
            const wchar_t* p = cur + segLen;
            wchar_t ch = *p;
            if (ch == L'\0') {
                return 0;
            }
            if (ch == L'/' || ch == L'\\') {
                break;
            }
            LPWSTR next = CharNextW(p);
            segLen += (next != NULL) ? static_cast<int32_t>(next - p) : 0;
        }
        if (segLen <= 0) {
            return -6;
        }
        buf[pos++] = L'\\';
        KtFsCopyW(buf + pos, cur, segLen);
        pos += segLen;

        DWORD attr = GetFileAttributesW(buf);
        if (attr == INVALID_FILE_ATTRIBUTES) {
            if (!CreateDirectoryW(buf, NULL)) {
                return KtFsMapWin32Error(GetLastError());
            }
        } else if ((attr & FILE_ATTRIBUTE_DIRECTORY) == 0) {
            return -6;
        }
        cur += segLen + 1;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402bd3d0
__declspec(noinline) int32_t KtFsDevice::MoveFileW_(const wchar_t* src, const wchar_t* dst) {
    if (!MoveFileW(src, dst)) {
        return KtFsMapWin32Error(GetLastError());
    }
    return 0;
}

// FUNCTION: KTGL 0x1402bd400
__declspec(noinline) int32_t KtFsDevice::ExecClose(KtFsHandle* h) {
    EnterCriticalSection(&h->m_cs1);
    int32_t ret = 0;
    if (h->m_unk10 == 0) {
        KtFsFileEntry* fe = KtH_File(h);
        bool feLocked = true;
        EnterCriticalSection(&fe->m_cs);
        if (fe->m_unk8F0 == 1) {
            HANDLE winH = fe->m_winHandle;
            fe->m_winHandle = INVALID_HANDLE_VALUE;
            LeaveCriticalSection(&fe->m_cs);
            feLocked = false;
            if (winH != INVALID_HANDLE_VALUE) {
                LeaveCriticalSection(&h->m_cs1);
                CloseHandle(winH);
                EnterCriticalSection(&h->m_cs1);
            }
        }
        KtH_SubOffset(h) = 0;
        KtH_Size(h) = 0;
        KtH_Pos(h) = 0;
        if (feLocked) {
            LeaveCriticalSection(&fe->m_cs);
        }
    } else if (h->m_unk10 == 1) {
        KtFsFileEntry* fe = KtH_File(h);
        EnterCriticalSection(&fe->m_cs);
        if (fe->m_unk8F0 == 1) {
            HANDLE findH = fe->m_winHandle;
            fe->m_winHandle = INVALID_HANDLE_VALUE;
            LeaveCriticalSection(&fe->m_cs);
            if (findH != INVALID_HANDLE_VALUE) {
                LeaveCriticalSection(&h->m_cs1);
                FindClose(findH);
                EnterCriticalSection(&h->m_cs1);
            }
        } else {
            LeaveCriticalSection(&fe->m_cs);
        }
    } else if (h->m_unk10 == 2) {
        KtFsFileEntry* fe = KtH_File(h);
        EnterCriticalSection(&fe->m_cs);
        if (fe->m_unk8F0 == 1) {
            KtFsCustomOpsLayout ops = *KtF_Ops(fe);
            HANDLE winH = fe->m_winHandle;
            void* customH = KtF_CustomHandle(fe);
            void* customCtx = fe->m_customCtx;
            LeaveCriticalSection(&fe->m_cs);
            if (winH != INVALID_HANDLE_VALUE) {
                LeaveCriticalSection(&h->m_cs1);
                ops.vtbl.fnClose(customH, customCtx);
                EnterCriticalSection(&h->m_cs1);
            }
            EnterCriticalSection(&fe->m_cs);
            fe->m_winHandle = INVALID_HANDLE_VALUE;
            KtF_CustomHandle(fe) = NULL;
        }
        KtH_SubOffset(h) = 0;
        KtH_Size(h) = 0;
        KtH_Pos(h) = 0;
        LeaveCriticalSection(&fe->m_cs);
    } else {
        ret = -18;
    }
    LeaveCriticalSection(&h->m_cs1);
    return ret;
}

// FUNCTION: KTGL 0x1402bd660
__declspec(noinline) int32_t KtFsDevice::ExecFlush(KtFsHandle* h) {
    EnterCriticalSection(&h->m_cs1);
    if (h->m_unk10 == 0) {
        KtFsFileEntry* fe = KtH_File(h);
        EnterCriticalSection(&fe->m_cs);
        HANDLE winH = fe->m_winHandle;
        LeaveCriticalSection(&fe->m_cs);
        LeaveCriticalSection(&h->m_cs1);
        if (winH == INVALID_HANDLE_VALUE) {
            return -28;
        }
        if (!FlushFileBuffers(winH)) {
            return KtFsMapWin32Error(GetLastError());
        }
        return 0;
    }
    if (h->m_unk10 == 2) {
        KtFsFileEntry* fe = KtH_File(h);
        EnterCriticalSection(&fe->m_cs);
        HANDLE winH = fe->m_winHandle;
        KtFsCustomOpsLayout ops = *KtF_Ops(fe);
        void* customH = KtF_CustomHandle(fe);
        void* customCtx = fe->m_customCtx;
        LeaveCriticalSection(&fe->m_cs);
        LeaveCriticalSection(&h->m_cs1);
        int32_t ret;
        if (winH == INVALID_HANDLE_VALUE) {
            ret = -28;
        } else {
            ret = ops.vtbl.fnFlush(customH, customCtx);
        }
        return ret;
    }
    LeaveCriticalSection(&h->m_cs1);
    return -18;
}

// FUNCTION: KTGL 0x1402bd7d0
__declspec(noinline) int32_t KtFsDevice::ExecOpen(KtFsHandle* h) {
    KtFsManualLock hLock(&h->m_cs1);
    if (h->m_unk14 == 7) {
        return -20;
    }

    if (h->m_unk10 == 0) {
        KtFsFileEntry* fe = KtH_File(h);
        EnterCriticalSection(&fe->m_cs);
        uint32_t openFlags = fe->m_openFlags;
        wchar_t fullPath[0x400];
        swprintf_s(fullPath, 0x400, L"%s%s", KtH_Mount(h)->m_rootPath, fe->m_path);
        KtFsReplaceCharW(fullPath, L'/', L'\\');
        LeaveCriticalSection(&fe->m_cs);
        hLock.Unlock();

        HANDLE winH = INVALID_HANDLE_VALUE;
        uint64_t fileSize;
        KtFsDateTime dtCreate, dtWrite, dtAccess;
        uint32_t winErr = WinOpenFileW(fullPath, openFlags, &winH, &fileSize, &dtCreate, &dtWrite, &dtAccess);
        if (winErr != 0) {
            return KtFsMapWin32Error(winErr);
        }

        hLock.Lock();
        EnterCriticalSection(&fe->m_cs);
        fe->m_winHandle = winH;
        fe->m_createTime = dtCreate;
        fe->m_accessTime = dtWrite;
        fe->m_writeTime = dtAccess;
        fe->m_fileSize = fileSize;
        KtH_Size(h) = fileSize;
        KtH_Pos(h) = 0;
        LeaveCriticalSection(&fe->m_cs);
        return 0;
    }
    if (h->m_unk10 == 1) {
        KtFsFileEntry* fe = KtH_File(h);
        EnterCriticalSection(&fe->m_cs);
        wchar_t fullPath[0x400];
        swprintf_s(fullPath, 0x400, L"%s%s", KtH_Mount(h)->m_rootPath, fe->m_path);
        KtFsReplaceCharW(fullPath, L'/', L'\\');
        LeaveCriticalSection(&fe->m_cs);
        hLock.Unlock();

        WIN32_FIND_DATAW fd;
        HANDLE hFind = FindFirstFileW(fullPath, &fd);
        if (hFind == INVALID_HANDLE_VALUE) {
            return KtFsMapWin32Error(GetLastError());
        }

        hLock.Lock();
        KtFsCsLock feLock(&fe->m_cs);
        if (KtH_Info(h) != NULL) {
            KtH_Info(h)->type = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 2u : 1u;
            KtH_Info(h)->attr = KtFsDevice_GetMediaTypeInline(m_type);
            KtH_Info(h)->size = (static_cast<uint64_t>(fd.nFileSizeHigh) << 32) + static_cast<uint64_t>(fd.nFileSizeLow);
            KtFsFileTimeToDateTime(&KtH_Info(h)->createTime, &fd.ftCreationTime);
            KtFsFileTimeToDateTime(&KtH_Info(h)->accessTime, &fd.ftLastWriteTime);
            KtFsFileTimeToDateTime(&KtH_Info(h)->writeTime, &fd.ftLastAccessTime);

            wchar_t nameBuf[0x400];
            swprintf_s(nameBuf, 0x400, L"%s%s", KtH_Mount(h)->m_mountName, fe->m_path);
            const wchar_t* slash = KtFsStrRChrW(nameBuf, L'/');
            if (slash != NULL) {
                wchar_t* dst = const_cast<wchar_t*>(slash + 1);
                wcscpy_s(dst, 0x400 - static_cast<size_t>(dst - nameBuf), fd.cFileName);
            } else {
                wcscpy_s(nameBuf, 0x400, L"");
            }
            if (WideCharToMultiByte(g_ktglFsCodePage, 0, nameBuf, -1, KtH_Info(h)->name, 0x400, NULL, NULL) == 0) {
                return -15;
            }
        }
        fe->m_winHandle = hFind;
        return 0;
    }
    if (h->m_unk10 == 2) {
        KtFsFileEntry* fe = KtH_File(h);
        EnterCriticalSection(&fe->m_cs);
        uint32_t openFlags = fe->m_openFlags;
        wchar_t pathW[0x400];
        wcscpy_s(pathW, 0x400, fe->m_path);
        KtFsCustomOpsLayout ops = *KtF_Ops(fe);
        void* customCtx = fe->m_customCtx;
        LeaveCriticalSection(&fe->m_cs);
        hLock.Unlock();

        char pathA[0x400];
        void* customH = NULL;
        if (WideCharToMultiByte(g_ktglFsCodePage, 0, pathW, -1, pathA, 0x400, NULL, NULL) == 0) {
            return -15;
        }

        int32_t rc = ops.vtbl.fnOpen(pathA, openFlags, &customH, customCtx);
        if (rc != 0) {
            return rc;
        }
        uint64_t fileSize;
        rc = ops.vtbl.fnGetSize(customH, &fileSize, customCtx);
        if (rc != 0) {
            ops.vtbl.fnClose(customH, customCtx);
            return rc;
        }
        KtFsDateTime dtCreate, dtWrite, dtAccess;
        rc = ops.vtbl.fnGetTime(customH, &dtCreate, &dtWrite, &dtAccess, customCtx);
        if (rc != 0) {
            ops.vtbl.fnClose(customH, customCtx);
            return rc;
        }

        hLock.Lock();
        EnterCriticalSection(&fe->m_cs);
        fe->m_winHandle = NULL;
        KtF_CustomHandle(fe) = customH;
        fe->m_createTime = dtCreate;
        fe->m_accessTime = dtWrite;
        fe->m_writeTime = dtAccess;
        fe->m_fileSize = fileSize;
        fe->m_unk860 = 0;
        KtH_Size(h) = fileSize;
        KtH_Pos(h) = 0;
        LeaveCriticalSection(&fe->m_cs);
        return 0;
    }
    return -18;
}

// FUNCTION: KTGL 0x1402bdfd0
__declspec(noinline) int64_t KtFsDevice::ExecRead(KtFsHandle* h, uint64_t chunkSize) {
    KtFsManualLock hLock(&h->m_cs1);
    if (h->m_unk14 == 7) {
        return -20;
    }

    if (h->m_unk10 == 0) {
        KtFsFileEntry* fe = KtH_File(h);
        KtFsManualLock feLock(&fe->m_cs, false);
        if ((KtH_Flags(h) & 0x40u) != 0 && m_fs->m_blockCache != NULL && m_fs->m_blockCache->IsInitialized()) {
            feLock.Lock();
            wchar_t pathBuf[0x400];
            swprintf_s(pathBuf, 0x400, L"%s%s", KtH_Mount(h)->m_rootPath, KtH_File(h)->m_path);
            feLock.Unlock();

            int32_t cached = m_fs->m_blockCache->Read(
                pathBuf, KtH_SubOffset(h) + h->m_reqOffset, h->m_reqBuf, static_cast<int32_t>(h->m_reqSize));
            if (cached > 0) {
                uint64_t n = static_cast<uint64_t>(static_cast<int64_t>(cached));
                KtH_Pos(h) += n;
                if (h->m_reqSize > n) {
                    h->m_reqBuf = static_cast<uint8_t*>(h->m_reqBuf) + n;
                    h->m_reqSize -= n;
                    h->m_reqOffset += n;
                } else {
                    h->m_reqOffset += h->m_reqSize;
                    h->m_reqSize = 0;
                    h->m_reqBuf = NULL;
                    return 0;
                }
            }
        }

        feLock.Lock();
        uint64_t absOffset = KtH_SubOffset(h) + h->m_reqOffset;
        HANDLE winH = fe->m_winHandle;
        feLock.Unlock();
        if (winH == INVALID_HANDLE_VALUE) {
            return -28;
        }

        void* dst = h->m_reqBuf;
        uint64_t toRead = h->m_reqSize;
        if (toRead > chunkSize) {
            toRead = chunkSize;
        }
        hLock.Unlock();

        uint64_t actual;
        uint32_t winErr = WinReadFile(winH, absOffset, dst, toRead, &actual);
        if (winErr != 0) {
            CloseHandle(winH);
            feLock.Lock();
            fe->m_winHandle = INVALID_HANDLE_VALUE;
            return KtFsMapWin32Error(winErr);
        }
        if (actual != toRead) {
            CloseHandle(winH);
            feLock.Lock();
            fe->m_winHandle = INVALID_HANDLE_VALUE;
            return -21;
        }

        hLock.Lock();
        if ((KtH_Flags(h) & 0x40u) != 0 && m_fs->m_blockCache != NULL && m_fs->m_blockCache->IsInitialized()) {
            feLock.Lock();
            wchar_t pathBuf[0x400];
            swprintf_s(pathBuf, 0x400, L"%s%s", KtH_Mount(h)->m_rootPath, KtH_File(h)->m_path);
            feLock.Unlock();
            m_fs->m_blockCache->Put(pathBuf, absOffset, dst, static_cast<int32_t>(actual), false);
        }
        if ((KtH_Flags(h) & 0x80u) != 0 && m_fs->m_cache2 != NULL && m_fs->m_cache2->IsReady()) {
            uint64_t reqOff = h->m_reqOffset;
            hLock.Unlock();
            m_fs->m_cache2->Add(h, reqOff, dst, static_cast<int32_t>(actual), false);
            hLock.Lock();
        }

        KtH_Pos(h) += actual;
        uint64_t rem = h->m_reqSize - actual;
        h->m_reqSize = rem;
        if (rem == 0) {
            h->m_reqBuf = NULL;
            return 0;
        }
        if (h->m_unk14 == 7) {
            return -20;
        }
        h->m_reqBuf = static_cast<uint8_t*>(h->m_reqBuf) + actual;
        h->m_reqOffset += actual;
        return static_cast<int64_t>(rem);
    }
    if (h->m_unk10 == 1) {
        KtFsFileEntry* fe = KtH_File(h);
        KtFsManualLock feLock(&fe->m_cs, false);
        feLock.Lock();
        HANDLE findH = fe->m_winHandle;
        feLock.Unlock();
        if (findH == INVALID_HANDLE_VALUE) {
            return -28;
        }

        hLock.Unlock();

        WIN32_FIND_DATAW fd;
        if (!FindNextFileW(findH, &fd)) {
            DWORD err = GetLastError();
            FindClose(findH);
            feLock.Lock();
            fe->m_winHandle = INVALID_HANDLE_VALUE;
            return KtFsMapWin32Error(err);
        }

        hLock.Lock();
        if (KtH_Info(h) != NULL) {
            KtH_Info(h)->type = (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) ? 2u : 1u;
            KtH_Info(h)->attr = KtFsDevice_GetMediaTypeInline(m_type);
            KtH_Info(h)->size = (static_cast<uint64_t>(fd.nFileSizeHigh) << 32) + static_cast<uint64_t>(fd.nFileSizeLow);
            KtFsFileTimeToDateTime(&KtH_Info(h)->createTime, &fd.ftCreationTime);
            KtFsFileTimeToDateTime(&KtH_Info(h)->accessTime, &fd.ftLastWriteTime);
            KtFsFileTimeToDateTime(&KtH_Info(h)->writeTime, &fd.ftLastAccessTime);

            feLock.Lock();
            wchar_t nameBuf[0x400];
            swprintf_s(nameBuf, 0x400, L"%s%s", KtH_Mount(h)->m_mountName, fe->m_path);
            feLock.Unlock();

            const wchar_t* slash = KtFsStrRChrW(nameBuf, L'/');
            if (slash != NULL) {
                wchar_t* dst = const_cast<wchar_t*>(slash + 1);
                wcscpy_s(dst, 0x400 - static_cast<size_t>(dst - nameBuf), fd.cFileName);
            } else {
                wcscpy_s(nameBuf, 0x400, L"");
            }
            if (WideCharToMultiByte(g_ktglFsCodePage, 0, nameBuf, -1, KtH_Info(h)->name, 0x400, NULL, NULL) == 0) {
                return -15;
            }
        }
        return 0;
    }
    if (h->m_unk10 == 2) {
        KtFsFileEntry* fe = KtH_File(h);
        KtFsManualLock feLock(&fe->m_cs, false);
        feLock.Lock();
        KtFsCustomOpsLayout ops = *KtF_Ops(fe);
        void* customH = KtF_CustomHandle(fe);
        uint64_t absOffset = KtH_SubOffset(h) + h->m_reqOffset;
        HANDLE winH = fe->m_winHandle;
        uint64_t curCustomPos = fe->m_unk860;
        void* customCtx = fe->m_customCtx;
        feLock.Unlock();

        if (winH == INVALID_HANDLE_VALUE) {
            return -28;
        }

        if (curCustomPos != absOffset) {
            hLock.Unlock();
            uint64_t newPos;
            int32_t rc = ops.vtbl.fnSeek(customH, static_cast<int64_t>(absOffset), 0, &newPos, customCtx);
            if (rc != 0 || absOffset != newPos) {
                ops.vtbl.fnClose(customH, customCtx);
                feLock.Lock();
                fe->m_winHandle = INVALID_HANDLE_VALUE;
                KtF_CustomHandle(fe) = NULL;
                return rc;
            }
            feLock.Lock();
            fe->m_unk860 = absOffset;
            feLock.Unlock();
            hLock.Lock();
            if (h->m_unk14 == 7) {
                return -20;
            }
        }

        uint64_t toRead = h->m_reqSize;
        if (toRead > chunkSize) {
            toRead = chunkSize;
        }
        void* dst = h->m_reqBuf;
        hLock.Unlock();

        uint64_t actual;
        int32_t rc = ops.vtbl.fnRead(customH, dst, toRead, &actual, customCtx);
        if (rc != 0) {
            ops.vtbl.fnClose(customH, customCtx);
            feLock.Lock();
            fe->m_winHandle = INVALID_HANDLE_VALUE;
            KtF_CustomHandle(fe) = NULL;
            return rc;
        }
        if (actual != toRead) {
            ops.vtbl.fnClose(customH, customCtx);
            feLock.Lock();
            fe->m_winHandle = INVALID_HANDLE_VALUE;
            KtF_CustomHandle(fe) = NULL;
            return -21;
        }

        feLock.Lock();
        fe->m_unk860 += actual;
        feLock.Unlock();

        KtFsDateTime dtAccess;
        if (ops.vtbl.fnGetTime(customH, NULL, NULL, &dtAccess, customCtx) == 0) {
            feLock.Lock();
            fe->m_writeTime = dtAccess;
            feLock.Unlock();
        }

        hLock.Lock();
        KtH_Pos(h) += actual;
        uint64_t rem = h->m_reqSize - actual;
        h->m_reqSize = rem;
        if (rem == 0) {
            h->m_reqBuf = NULL;
            return 0;
        }
        if (h->m_unk14 == 7) {
            return -20;
        }
        h->m_reqBuf = static_cast<uint8_t*>(h->m_reqBuf) + actual;
        h->m_reqOffset += actual;
        return static_cast<int64_t>(rem);
    }
    return -18;
}

// FUNCTION: KTGL 0x1402bea20
__declspec(noinline) int64_t KtFsDevice::ExecReadCache2(KtFsHandle* h, uint64_t chunkSize) {
    KtFsHandleManualLock lock(h);
    if (h->m_unk14 == 7) {
        return -20;
    }

    void* dst = h->m_reqBuf;
    uint64_t reqOff = h->m_reqOffset;
    uint64_t reqSize = h->m_reqSize;
    lock.Unlock();

    uint64_t cacheOff;
    uint64_t availSize;
    KtFsHandle* ch = m_fs->m_cache2->BeginDirectRead(h, reqOff, reqSize, &cacheOff, &availSize);
    if (ch == NULL) {
        return 0;
    }

    if (availSize < chunkSize) {
        chunkSize = availSize;
    }

    EnterCriticalSection(&ch->m_cs1);
    KtFsFileEntry* fe = KtH_File(ch);
    EnterCriticalSection(&fe->m_cs);
    HANDLE winH = fe->m_winHandle;
    LeaveCriticalSection(&fe->m_cs);
    LeaveCriticalSection(&ch->m_cs1);

    uint64_t actual;
    uint32_t winErr = WinReadFile(winH, cacheOff, dst, chunkSize, &actual);
    if (winErr != 0) {
        m_fs->m_cache2->EndDirectRead();
        return 0;
    }

    m_fs->m_cache2->EndDirectRead();
    if (actual != chunkSize) {
        return 0;
    }

    lock.Lock();
    KtH_Pos(h) += actual;
    h->m_reqSize -= actual;
    uint64_t rem = h->m_reqSize;
    if (rem != 0) {
        if (h->m_unk14 == 7) {
            return -20;
        }
        h->m_reqBuf = static_cast<uint8_t*>(h->m_reqBuf) + actual;
        h->m_reqOffset += actual;
        return static_cast<int64_t>(rem);
    }
    h->m_reqBuf = NULL;
    return 0;
}

// FUNCTION: KTGL 0x1402bec70
__declspec(noinline) int64_t KtFsDevice::ExecWrite(KtFsHandle* h, uint64_t chunkSize) {
    KtFsManualLock hLock(&h->m_cs1);
    if (h->m_unk14 == 7) {
        return -20;
    }

    if (h->m_unk10 == 0) {
        KtFsFileEntry* fe = KtH_File(h);
        KtFsManualLock feLock(&fe->m_cs, false);
        feLock.Lock();
        uint64_t absOffset = KtH_SubOffset(h) + h->m_reqOffset;
        HANDLE winH = fe->m_winHandle;
        feLock.Unlock();
        if (winH == INVALID_HANDLE_VALUE) {
            return -28;
        }

        uint64_t toWrite = h->m_reqSize;
        if (toWrite > chunkSize) {
            toWrite = chunkSize;
        }
        const void* src = h->m_reqBuf;
        hLock.Unlock();

        uint64_t actual;
        uint32_t winErr = WinWriteFile(winH, absOffset, src, toWrite, &actual);
        if (winErr != 0) {
            CloseHandle(winH);
            feLock.Lock();
            fe->m_winHandle = INVALID_HANDLE_VALUE;
            return KtFsMapWin32Error(winErr);
        }

        feLock.Lock();
        if (absOffset + actual > fe->m_fileSize) {
            fe->m_fileSize = absOffset + actual;
        }
        feLock.Unlock();

        hLock.Lock();
        uint64_t newPos = KtH_Pos(h) + actual;
        KtH_Pos(h) = newPos;
        if (newPos > KtH_Size(h)) {
            KtH_Size(h) = newPos;
        }
        if (actual != toWrite) {
            h->m_reqSize -= actual;
            h->m_reqBuf = static_cast<uint8_t*>(h->m_reqBuf) + actual;
            h->m_reqOffset += actual;
            return -21;
        }

        if ((KtH_Flags(h) & 0x40u) != 0 && m_fs->m_blockCache != NULL && m_fs->m_blockCache->IsInitialized()) {
            feLock.Lock();
            wchar_t pathBuf[0x400];
            swprintf_s(pathBuf, 0x400, L"%s%s", KtH_Mount(h)->m_rootPath, fe->m_path);
            feLock.Unlock();
            m_fs->m_blockCache->Put(pathBuf, absOffset, src, static_cast<int32_t>(actual), true);
        }
        if ((KtH_Flags(h) & 0x80u) != 0 && m_fs->m_cache2 != NULL && m_fs->m_cache2->IsReady()) {
            uint64_t reqOff = h->m_reqOffset;
            hLock.Unlock();
            m_fs->m_cache2->Add(h, reqOff, src, static_cast<int32_t>(actual), true);
            hLock.Lock();
        }

        uint64_t rem = h->m_reqSize - actual;
        h->m_reqSize = rem;
        if (rem == 0) {
            h->m_reqBuf = NULL;
            return 0;
        }
        if (h->m_unk14 == 7) {
            return -20;
        }
        h->m_reqBuf = static_cast<uint8_t*>(h->m_reqBuf) + actual;
        h->m_reqOffset += actual;
        return static_cast<int64_t>(rem);
    }
    if (h->m_unk10 == 2) {
        KtFsFileEntry* fe = KtH_File(h);
        KtFsManualLock feLock(&fe->m_cs, false);
        feLock.Lock();
        KtFsCustomOpsLayout ops = *KtF_Ops(fe);
        void* customH = KtF_CustomHandle(fe);
        uint64_t absOffset = KtH_SubOffset(h) + h->m_reqOffset;
        HANDLE winH = fe->m_winHandle;
        uint64_t curCustomPos = fe->m_unk860;
        void* customCtx = fe->m_customCtx;
        feLock.Unlock();

        if (winH == INVALID_HANDLE_VALUE) {
            return -28;
        }

        if (curCustomPos != absOffset) {
            hLock.Unlock();
            uint64_t newPos;
            int32_t rc = ops.vtbl.fnSeek(customH, static_cast<int64_t>(absOffset), 0, &newPos, customCtx);
            if (rc != 0 || absOffset != newPos) {
                ops.vtbl.fnClose(customH, customCtx);
                feLock.Lock();
                fe->m_winHandle = INVALID_HANDLE_VALUE;
                KtF_CustomHandle(fe) = NULL;
                return rc;
            }
            feLock.Lock();
            fe->m_unk860 = absOffset;
            feLock.Unlock();
            hLock.Lock();
            if (h->m_unk14 == 7) {
                return -20;
            }
        }

        uint64_t toWrite = h->m_reqSize;
        if (toWrite > chunkSize) {
            toWrite = chunkSize;
        }
        const void* src = h->m_reqBuf;
        hLock.Unlock();

        uint64_t actual;
        int32_t rc = ops.vtbl.fnWrite(customH, src, toWrite, &actual, customCtx);
        if (rc != 0) {
            ops.vtbl.fnClose(customH, customCtx);
            feLock.Lock();
            fe->m_winHandle = INVALID_HANDLE_VALUE;
            KtF_CustomHandle(fe) = NULL;
            return rc;
        }

        feLock.Lock();
        uint64_t newFePos = fe->m_unk860 + actual;
        fe->m_unk860 = newFePos;
        if (newFePos > fe->m_fileSize) {
            fe->m_fileSize = newFePos;
        }
        feLock.Unlock();

        KtFsDateTime dtWrite, dtAccess;
        if (ops.vtbl.fnGetTime(customH, NULL, &dtWrite, &dtAccess, customCtx) == 0) {
            feLock.Lock();
            fe->m_accessTime = dtWrite;
            fe->m_writeTime = dtAccess;
            feLock.Unlock();
        }

        hLock.Lock();
        uint64_t newPos = KtH_Pos(h) + actual;
        KtH_Pos(h) = newPos;
        if (newPos > KtH_Size(h)) {
            KtH_Size(h) = newPos;
        }
        if (actual != toWrite) {
            h->m_reqSize -= actual;
            h->m_reqBuf = static_cast<uint8_t*>(h->m_reqBuf) + actual;
            h->m_reqOffset += actual;
            return -21;
        }

        uint64_t rem = h->m_reqSize - actual;
        h->m_reqSize = rem;
        if (rem == 0) {
            h->m_reqBuf = NULL;
            return 0;
        }
        if (h->m_unk14 == 7) {
            return -20;
        }
        h->m_reqBuf = static_cast<uint8_t*>(h->m_reqBuf) + actual;
        h->m_reqOffset += actual;
        return static_cast<int64_t>(rem);
    }
    return -18;
}

// FUNCTION: KTGL 0x1402bf370
uint32_t KtFsDevice::WinOpenFileW(const wchar_t* path, uint32_t flags, HANDLE* outHandle,
                                  uint64_t* outSize, KtFsDateTime* outCreate,
                                  KtFsDateTime* outWrite, KtFsDateTime* outAccess) {
    DWORD access = 0;
    DWORD share = 0;
    switch (flags & 3u) {
    case 1:
        access = GENERIC_READ;
        share = FILE_SHARE_READ;
        break;
    case 2:
        access = GENERIC_WRITE;
        break;
    case 3:
        access = GENERIC_READ | GENERIC_WRITE;
        break;
    default:
        return ERROR_BAD_ARGUMENTS;
    }

    DWORD disp = OPEN_EXISTING;
    if ((access & GENERIC_WRITE) != 0 && (flags & 4u) != 0) {
        disp = ((flags & 8u) != 0) ? OPEN_ALWAYS : CREATE_ALWAYS;
    }

    HANDLE hFile = CreateFileW(path, access, share, NULL, disp, FILE_ATTRIBUTE_NORMAL, NULL);
    *outHandle = hFile;
    if (hFile == INVALID_HANDLE_VALUE) {
        return GetLastError();
    }

    if ((flags & 0xCu) == 4u) {
        *outSize = 0;
    } else {
        LARGE_INTEGER li;
        if (!GetFileSizeEx(hFile, &li)) {
            CloseHandle(*outHandle);
            return GetLastError();
        }
        *outSize = static_cast<uint64_t>(li.QuadPart);
    }

    FILETIME ftCreate, ftAccess, ftWrite;
    if (!GetFileTime(*outHandle, &ftCreate, &ftAccess, &ftWrite)) {
        CloseHandle(*outHandle);
        return GetLastError();
    }
    KtFsFileTimeToDateTime(outCreate, &ftCreate);
    KtFsFileTimeToDateTime(outWrite, &ftWrite);
    KtFsFileTimeToDateTime(outAccess, &ftAccess);
    return 0;
}

// FUNCTION: KTGL 0x1402bf520
uint32_t KtFsDevice::WinReadFile(HANDLE hFile, uint64_t offset, void* dst,
                                 uint64_t size, uint64_t* outRead) {
    OVERLAPPED ov;
    memset(&ov, 0, sizeof(ov));
    ov.Offset = static_cast<DWORD>(offset);
    ov.OffsetHigh = static_cast<DWORD>(offset >> 32);
    DWORD bytesRead;
    if (!ReadFile(hFile, dst, static_cast<DWORD>(size), &bytesRead, &ov)) {
        return GetLastError();
    }
    *outRead = static_cast<uint64_t>(bytesRead);
    return 0;
}

// FUNCTION: KTGL 0x1402bf5b0
__declspec(noinline) int32_t KtFsDevice::RemoveDirW(const wchar_t* path) {
    if (!RemoveDirectoryW(path)) {
        return KtFsMapWin32Error(GetLastError());
    }
    return 0;
}

// FUNCTION: KTGL 0x1402bf5e0
__declspec(noinline) int32_t KtFsDevice::RemoveFileW(const wchar_t* path) {
    if (!DeleteFileW(path)) {
        return KtFsMapWin32Error(GetLastError());
    }
    return 0;
}

// FUNCTION: KTGL 0x1402bf610
__declspec(noinline) int32_t KtFsDevice::RenameFileW(const wchar_t* path, const wchar_t* newName) {
    const wchar_t* fname = KtFsFindFileNameW(path);
    if (fname == NULL) {
        return -6;
    }
    wchar_t dst[MAX_PATH];
    size_t dirLen = static_cast<size_t>(fname - path);
    wcsncpy_s(dst, MAX_PATH, path, dirLen);
    wcscpy_s(dst + dirLen, MAX_PATH - dirLen, newName);
    if (!MoveFileW(path, dst)) {
        return KtFsMapWin32Error(GetLastError());
    }
    return 0;
}

// FUNCTION: KTGL 0x1402bf700
__declspec(noinline) int32_t KtFsDevice::SetFileTimeW(const wchar_t* path, const KtFsDateTime* createDt,
                                 const KtFsDateTime* writeDt, const KtFsDateTime* accessDt) {
    FILETIME ftCreate, ftWrite, ftAccess;
    if (createDt != NULL) {
        KtFsDateTimeToFileTime(&ftCreate, createDt);
    }
    if (writeDt != NULL) {
        KtFsDateTimeToFileTime(&ftWrite, writeDt);
    }
    if (accessDt != NULL) {
        KtFsDateTimeToFileTime(&ftAccess, accessDt);
    }
    HANDLE hFile = CreateFileW(path, GENERIC_WRITE, 0, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
    if (hFile == INVALID_HANDLE_VALUE) {
        return KtFsMapWin32Error(GetLastError());
    }
    DWORD err = 0;
    if (!SetFileTime(hFile,
                     createDt ? &ftCreate : NULL,
                     accessDt ? &ftAccess : NULL,
                     writeDt ? &ftWrite : NULL)) {
        err = GetLastError();
    }
    CloseHandle(hFile);
    return KtFsMapWin32Error(err);
}

// FUNCTION: KTGL 0x1402bf840
__declspec(noinline) int32_t KtFsDevice::Shutdown() {
    KtFsDeviceAutoLock lock(this);
    if (m_unk1268 != 0) {
        for (int32_t i = 7; i >= 0; --i) {
            if (m_queues[i] != NULL) {
                return -8;
            }
        }
        m_unk1268 = 0;
        SetEvent(m_event);
        WaitForSingleObject(KtD_Thread(this), INFINITE);
        DWORD exitCode;
        GetExitCodeThread(KtD_Thread(this), &exitCode);
        CloseHandle(KtD_Thread(this));
    }
    return 0;
}

// FUNCTION: KTGL 0x1402bf910
unsigned __stdcall KtFsDevice::ThreadProc(void* param) {
    KtFsDevice* self = static_cast<KtFsDevice*>(param);
    struct ThreadNameInfo {
        DWORD dwType;
        LPCSTR szName;
        DWORD dwThreadID;
        DWORD dwFlags;
    };
    ThreadNameInfo info;
    info.dwType = 0x1000;
    info.szName = g_ktglFsThreadNames[self->m_type];
    info.dwThreadID = static_cast<DWORD>(-1);
    info.dwFlags = 0;
    __try {
        RaiseException(0x406D1388u, 0, sizeof(info) / sizeof(ULONG_PTR), reinterpret_cast<const ULONG_PTR*>(&info));
    } __except (EXCEPTION_CONTINUE_EXECUTION) {
    }
    uint32_t ret = self->WorkerLoop();
    _endthreadex(0);
    return ret;
}

// FUNCTION: KTGL 0x1402bf9a0
__declspec(noinline) uint32_t KtFsDevice::WorkerLoop() {
    for (;;) {
        WaitForSingleObject(m_event, INFINITE);
        if (m_unk1268 == 0) {
            break;
        }

        EnterCriticalSection(&m_cs);

        // Re-bucket handles whose priority changed
        for (int32_t p = 7; p >= 0; --p) {
            KtFsHandle* cur = static_cast<KtFsHandle*>(m_queues[p]);
            while (cur != NULL) {
                KtFsHandle* next = static_cast<KtFsHandle*>(cur->m_unk88);
                if (cur->m_priority != p) {
                    if (m_queues[p] == cur) {
                        m_queues[p] = next;
                    }
                    cur->UnlinkQueue();
                    int32_t newPrio = cur->m_priority;
                    KtFsHandle* dstHead = static_cast<KtFsHandle*>(m_queues[newPrio]);
                    if (dstHead == NULL) {
                        m_queues[newPrio] = cur;
                    } else {
                        dstHead->InsertQueueAfter(cur);
                    }
                }
                cur = next;
            }
        }

        // Pick highest-priority non-empty queue
        int32_t prio = 7;
        KtFsHandle* h = NULL;
        for (; prio >= 0; --prio) {
            h = static_cast<KtFsHandle*>(m_queues[prio]);
            if (h != NULL) {
                break;
            }
        }

        if (h != NULL) {
            int32_t state = h->GetAsyncState(NULL);
            switch (state) {
            case 2: {
                LeaveCriticalSection(&m_cs);
                int32_t rc = ExecOpen(h);
                EnterCriticalSection(&m_cs);
                KtD_LastHandleVal(this) = h->GetHandleValue();
                KtD_SliceCount(this) = 0;
                KtD_LastPos(this) = 0;

                EnterCriticalSection(&h->m_cs1);
                m_queues[prio] = h->m_unk88;
                h->UnlinkQueue();
                if (rc == 0) {
                    h->m_unk14 = 1;
                } else {
                    h->m_unk78 = rc;
                    h->m_unk14 = 8;
                }
                SetEvent(h->m_event1);
                LeaveCriticalSection(&h->m_cs1);
                break;
            }
            case 3: {
                LeaveCriticalSection(&m_cs);
                int32_t rc = ExecClose(h);
                EnterCriticalSection(&m_cs);
                KtD_LastHandleVal(this) = 0;
                KtD_SliceCount(this) = 0;
                KtD_LastPos(this) = 0;

                EnterCriticalSection(&h->m_cs1);
                m_queues[prio] = h->m_unk88;
                h->UnlinkQueue();
                if (rc == 0) {
                    h->m_unk14 = 0;
                    h->Reset(true);
                } else {
                    h->m_unk78 = rc;
                    h->m_unk14 = 8;
                    SetEvent(h->m_event1);
                }
                LeaveCriticalSection(&h->m_cs1);
                break;
            }
            case 4: {
                EnterCriticalSection(&h->m_cs1);
                uint8_t useCache2 = (h->m_unk10 == 0) ? h->m_reqUseCache : 0;
                LeaveCriticalSection(&h->m_cs1);

                int64_t rem;
                if (useCache2) {
                    KtFsHandle* cacheH = m_fs->m_cache2->GetCacheHandle();
                    if (KtD_LastHandleVal(this) == cacheH->GetHandleValue() &&
                        KtD_LastPos(this) == cacheH->GetPositionNoLock()) {
                        LeaveCriticalSection(&m_cs);
                        rem = ExecReadCache2(h, m_chunkSize1);
                        EnterCriticalSection(&m_cs);
                        KtD_SliceCount(this)++;
                        KtD_LastPos(this) = h->GetPositionNoLock();
                    } else {
                        LeaveCriticalSection(&m_cs);
                        rem = ExecReadCache2(h, m_chunkSize0);
                        EnterCriticalSection(&m_cs);
                        KtD_LastHandleVal(this) = cacheH->GetHandleValue();
                        KtD_SliceCount(this) = 1;
                        KtD_LastPos(this) = cacheH->GetPositionNoLock();
                    }
                    EnterCriticalSection(&h->m_cs1);
                } else {
                    if (KtD_LastHandleVal(this) == h->GetHandleValue() &&
                        KtD_LastPos(this) == h->GetPositionNoLock()) {
                        uint64_t chunk = m_chunkSize1;
                        if (h->m_unk10 == 2) {
                            KtFsFileEntry* fe = KtH_File(h);
                            EnterCriticalSection(&fe->m_cs);
                            uint64_t customChunk = KtF_Ops(fe)->readChunk1;
                            if (customChunk != 0) {
                                chunk = customChunk;
                            }
                            LeaveCriticalSection(&fe->m_cs);
                        }
                        LeaveCriticalSection(&m_cs);
                        rem = ExecRead(h, chunk);
                        EnterCriticalSection(&m_cs);
                        KtD_SliceCount(this)++;
                    } else {
                        uint64_t chunk = m_chunkSize0;
                        if (h->m_unk10 == 2) {
                            KtFsFileEntry* fe = KtH_File(h);
                            EnterCriticalSection(&fe->m_cs);
                            uint64_t customChunk = KtF_Ops(fe)->readChunk0;
                            if (customChunk != 0) {
                                chunk = customChunk;
                            }
                            LeaveCriticalSection(&fe->m_cs);
                        }
                        LeaveCriticalSection(&m_cs);
                        rem = ExecRead(h, chunk);
                        EnterCriticalSection(&m_cs);
                        KtD_LastHandleVal(this) = h->GetHandleValue();
                        KtD_SliceCount(this) = 1;
                    }
                    KtD_LastPos(this) = h->GetPositionNoLock();

                    EnterCriticalSection(&h->m_cs1);
                    if (rem <= 0 && (KtH_Flags(h) & 0x80u) != 0) {
                        LeaveCriticalSection(&h->m_cs1);
                        LeaveCriticalSection(&m_cs);
                        if (m_fs->m_cache2 != NULL && m_fs->m_cache2->IsReady()) {
                            m_fs->m_cache2->WaitPendingWrite(h);
                        }
                        EnterCriticalSection(&m_cs);
                        EnterCriticalSection(&h->m_cs1);
                    }
                }

                if (rem <= 0) {
                    m_queues[prio] = h->m_unk88;
                    if (rem == 0) {
                        h->UnlinkQueue();
                        if (useCache2 && h->m_reqSize > 0) {
                            h->m_reqUseCache = 0;
                            KtFsDevice* origDev = KtH_Mount(h)->m_device;
                            EnterCriticalSection(&origDev->m_cs);
                            int32_t hp = h->m_priority;
                            KtFsHandle* dstHead = static_cast<KtFsHandle*>(origDev->m_queues[hp]);
                            if (dstHead == NULL) {
                                origDev->m_queues[hp] = h;
                            } else {
                                dstHead->InsertQueueAfter(h);
                            }
                            SetEvent(origDev->m_event);
                            LeaveCriticalSection(&origDev->m_cs);
                        } else {
                            h->m_unk14 = 1;
                            SetEvent(h->m_event1);
                        }
                    } else {
                        h->UnlinkQueue();
                        h->m_unk78 = static_cast<int32_t>(rem);
                        h->m_unk14 = 8;
                        SetEvent(h->m_event1);
                    }
                } else {
                    int32_t limit = KtD_ReadSliceLimit(this);
                    if (h->m_unk10 == 2) {
                        KtFsFileEntry* fe = KtH_File(h);
                        EnterCriticalSection(&fe->m_cs);
                        int32_t customLim = KtF_Ops(fe)->readSliceLimit;
                        if (customLim > 0) {
                            limit = customLim;
                        }
                        LeaveCriticalSection(&fe->m_cs);
                    }
                    if (KtD_SliceCount(this) >= limit) {
                        KtFsHandle* next = static_cast<KtFsHandle*>(h->m_unk88);
                        if (next != NULL) {
                            m_queues[prio] = next;
                            h->UnlinkQueue();
                            static_cast<KtFsHandle*>(m_queues[prio])->InsertQueueAfter(h);
                        } else {
                            KtD_SliceCount(this) = 0;
                        }
                    }
                }
                LeaveCriticalSection(&h->m_cs1);
                break;
            }
            case 5: {
                int64_t rem;
                if (KtD_LastHandleVal(this) == h->GetHandleValue() &&
                    KtD_LastPos(this) == h->GetPositionNoLock()) {
                    uint64_t chunk = KtD_WriteChunk1(this);
                    if (h->m_unk10 == 2) {
                        KtFsFileEntry* fe = KtH_File(h);
                        EnterCriticalSection(&fe->m_cs);
                        uint64_t customChunk = KtF_Ops(fe)->writeChunk1;
                        if (customChunk != 0) {
                            chunk = customChunk;
                        }
                        LeaveCriticalSection(&fe->m_cs);
                    }
                    LeaveCriticalSection(&m_cs);
                    rem = ExecWrite(h, chunk);
                    EnterCriticalSection(&m_cs);
                    KtD_SliceCount(this)++;
                } else {
                    uint64_t chunk = KtD_WriteChunk0(this);
                    if (h->m_unk10 == 2) {
                        KtFsFileEntry* fe = KtH_File(h);
                        EnterCriticalSection(&fe->m_cs);
                        uint64_t customChunk = KtF_Ops(fe)->writeChunk0;
                        if (customChunk != 0) {
                            chunk = customChunk;
                        }
                        LeaveCriticalSection(&fe->m_cs);
                    }
                    LeaveCriticalSection(&m_cs);
                    rem = ExecWrite(h, chunk);
                    EnterCriticalSection(&m_cs);
                    KtD_LastHandleVal(this) = h->GetHandleValue();
                    KtD_SliceCount(this) = 1;
                }
                KtD_LastPos(this) = h->GetPositionNoLock();

                EnterCriticalSection(&h->m_cs1);
                if (rem <= 0) {
                    if (h->m_unk10 == 0 && (KtH_Flags(h) & 0x80u) != 0) {
                        LeaveCriticalSection(&h->m_cs1);
                        LeaveCriticalSection(&m_cs);
                        if (m_fs->m_cache2 != NULL && m_fs->m_cache2->IsReady()) {
                            m_fs->m_cache2->WaitPendingWrite(h);
                        }
                        EnterCriticalSection(&m_cs);
                        EnterCriticalSection(&h->m_cs1);
                    }
                    m_queues[prio] = h->m_unk88;
                    h->UnlinkQueue();
                    if (rem == 0) {
                        h->m_unk14 = 1;
                    } else {
                        h->m_unk78 = static_cast<int32_t>(rem);
                        h->m_unk14 = 8;
                    }
                    SetEvent(h->m_event1);
                } else {
                    int32_t limit = KtD_WriteSliceLimit(this);
                    if (h->m_unk10 == 2) {
                        KtFsFileEntry* fe = KtH_File(h);
                        EnterCriticalSection(&fe->m_cs);
                        int32_t customLim = KtF_Ops(fe)->writeSliceLimit;
                        if (customLim > 0) {
                            limit = customLim;
                        }
                        LeaveCriticalSection(&fe->m_cs);
                    }
                    if (KtD_SliceCount(this) >= limit) {
                        KtFsHandle* next = static_cast<KtFsHandle*>(h->m_unk88);
                        if (next != NULL) {
                            m_queues[prio] = next;
                            h->UnlinkQueue();
                            static_cast<KtFsHandle*>(m_queues[prio])->InsertQueueAfter(h);
                        } else {
                            KtD_SliceCount(this) = 0;
                        }
                    }
                }
                LeaveCriticalSection(&h->m_cs1);
                break;
            }
            case 6: {
                LeaveCriticalSection(&m_cs);
                int32_t rc = ExecFlush(h);
                EnterCriticalSection(&m_cs);
                KtD_LastHandleVal(this) = 0;

                EnterCriticalSection(&h->m_cs1);
                m_queues[prio] = h->m_unk88;
                h->UnlinkQueue();
                if (rc == 0) {
                    h->m_unk14 = 1;
                } else {
                    h->m_unk78 = rc;
                    h->m_unk14 = 8;
                }
                SetEvent(h->m_event1);
                LeaveCriticalSection(&h->m_cs1);
                break;
            }
            case 7: {
                EnterCriticalSection(&h->m_cs1);
                m_queues[prio] = h->m_unk88;
                h->UnlinkQueue();
                h->m_unk78 = -20;
                h->m_unk14 = 8;
                SetEvent(h->m_event1);
                LeaveCriticalSection(&h->m_cs1);
                break;
            }
            default: {
                EnterCriticalSection(&h->m_cs1);
                m_queues[prio] = h->m_unk88;
                h->UnlinkQueue();
                h->m_unk78 = -14;
                h->m_unk14 = 8;
                SetEvent(h->m_event1);
                LeaveCriticalSection(&h->m_cs1);
                break;
            }
            }

            for (int32_t p = 7; p >= 0; --p) {
                if (m_queues[p] != NULL) {
                    SetEvent(m_event);
                    break;
                }
            }
        }

        LeaveCriticalSection(&m_cs);

        if (m_fs->m_cache2 != NULL) {
            m_fs->m_cache2->Update(this);
        }
    }
    return 0;
}

// FUNCTION: KTGL 0x1402c05d0
uint32_t KtFsDevice::WinWriteFile(HANDLE hFile, uint64_t offset, const void* src,
                                  uint64_t size, uint64_t* outWritten) {
    OVERLAPPED ov;
    memset(&ov, 0, sizeof(ov));
    ov.Offset = static_cast<DWORD>(offset);
    ov.OffsetHigh = static_cast<DWORD>(offset >> 32);
    DWORD bytesWritten;
    if (!WriteFile(hFile, src, static_cast<DWORD>(size), &bytesWritten, &ov)) {
        return GetLastError();
    }
    *outWritten = static_cast<uint64_t>(bytesWritten);
    return 0;
}
