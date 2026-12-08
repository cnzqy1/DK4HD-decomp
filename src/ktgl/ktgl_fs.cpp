#include "ktgl_fs_local.h"

// ============================================================================
// Section 1: KtFsCore (`0x1402b8020 .. 0x1402bc850`)
// ============================================================================

// FUNCTION: KTGL 0x1402b8020
int32_t KtFsCore::GetFileInfoA(const char* path, KtFsFileInfo* outInfo) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    return GetFileInfoW(pathW, outInfo);
}


// FUNCTION: KTGL 0x1402b80d0
__declspec(noinline) int32_t KtFsCore::GetFileInfoW(const wchar_t* path, KtFsFileInfo* outInfo) {
    if (outInfo == NULL) {
        return -1;
    }

    KtFsManualLock lock(&m_cs);
    if (m_state == 0) {
        return -12;
    }

    KtFsMount* mount = NULL;
    wchar_t relPath[0x400];
    int32_t ret = ResolvePath(path, &mount, relPath, 0x400, true);
    if (ret != 0) {
        return ret;
    }
    if (mount == NULL) {
        return -6;
    }

    EnterCriticalSection(&mount->m_cs);
    wchar_t realPath[0x400];
    wchar_t mountName[0x100];
    swprintf_s(realPath, 0x400, L"%s%s", mount->m_rootPath, relPath);
    wcscpy_s(mountName, 0x100, mount->m_mountName);
    uint32_t mediaType = mount->m_device->GetMediaType();
    LeaveCriticalSection(&mount->m_cs);
    lock.Unlock();

    ret = KtFsDevice::GetFileInfoW(realPath, outInfo);
    if (ret == 0) {
        wchar_t virtPath[0x400];
        swprintf_s(virtPath, 0x400, L"%s%s", mountName, relPath);
        KtFsReplaceCharW(virtPath, L'\\', L'/');
        if (WideCharToMultiByte(g_ktglFsCodePage, 0, virtPath, -1, outInfo->name, 0x400, NULL, NULL) == 0) {
            return -15;
        }
        outInfo->attr = mediaType;
    }
    return ret;
}

// FUNCTION: KTGL 0x1402b8360
__declspec(noinline) int32_t KtFsCore::GetFileInfoByHandle(uint64_t handle, KtFsFileInfo* outInfo) {
    if (outInfo == NULL) {
        return -1;
    }
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_state == 0) {
        ret = -12;
    } else {
        KtFsHandle* h = KtFsDecodeHandle(handle);
        if (h != NULL && h->GetHandleValue() == handle) {
            ret = h->GetFileInfo(outInfo);
        } else {
            ret = -16;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b8440
uint64_t KtFsCore::GetPosition(void* handle) {
    EnterCriticalSection(&m_cs);
    uint64_t ret;
    if (m_state == 0) {
        ret = 0;
    } else {
        uint64_t val = reinterpret_cast<uint64_t>(handle);
        KtFsHandle* h = KtFsDecodeHandle(val);
        if (h != NULL && h->GetHandleValue() == val) {
            ret = h->GetPosition();
        } else {
            ret = 0;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b84e0
int32_t KtFsCore::GetPriority(void* handle) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_state == 0) {
        ret = 2;
    } else {
        uint64_t val = reinterpret_cast<uint64_t>(handle);
        KtFsHandle* h = KtFsDecodeHandle(val);
        if (h != NULL && h->GetHandleValue() == val) {
            ret = h->GetPriority();
        } else {
            ret = 2;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b8580
uint64_t KtFsCore::GetFileSize(void* handle) {
    EnterCriticalSection(&m_cs);
    uint64_t ret;
    if (m_state == 0) {
        ret = 0;
    } else {
        uint64_t val = reinterpret_cast<uint64_t>(handle);
        KtFsHandle* h = KtFsDecodeHandle(val);
        if (h != NULL && h->GetHandleValue() == val) {
            ret = h->GetFileSize();
        } else {
            ret = 0;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b8620
int32_t KtFsCore::GetAsyncState(uint64_t handle, int32_t* outErr) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_state == 0) {
        ret = -1;
    } else {
        KtFsHandle* h = KtFsDecodeHandle(handle);
        if (h != NULL && h->GetHandleValue() == handle) {
            ret = h->GetAsyncState(outErr);
        } else {
            ret = 0;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b86d0
int32_t KtFsCore::GetCachedSizeA(const char* path, uint64_t* outSize, bool touchLru) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    return GetCachedSizeW(pathW, outSize, touchLru);
}

// FUNCTION: KTGL 0x1402b8780
__declspec(noinline) int32_t KtFsCore::GetCachedSizeW(const wchar_t* path, uint64_t* outSize, bool touchLru) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_state == 0) {
        ret = -12;
    } else {
        KtFsMount* mount = NULL;
        wchar_t relPath[0x400];
        ret = ResolvePath(path, &mount, relPath, 0x400, true);
        if (ret == 0) {
            if (mount == NULL) {
                ret = -6;
            } else if (m_cache2 != NULL && m_cache2->IsReady()) {
                ret = m_cache2->GetCachedSizeByPath(mount, relPath, outSize, touchLru);
            } else {
                if (outSize != NULL) {
                    *outSize = 0;
                }
                ret = 0;
            }
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b88b0
int32_t KtFsCore::GetCachedSizeByHandle(uint64_t handle, uint64_t* outSize, bool touchLru) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }
    KtFsHandle* h = KtFsDecodeHandle(handle);
    if (h == NULL || h->GetHandleValue() != handle) {
        return -16;
    }
    if (m_cache2 != NULL && m_cache2->IsReady()) {
        return m_cache2->GetCachedSizeByHandle(h, outSize, touchLru);
    }
    if (outSize != NULL) {
        *outSize = 0;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402b89b0
int32_t KtFsCore::GetMountCount() {
    EnterCriticalSection(&m_cs);
    int32_t count = 0;
    for (KtFsMount* m = m_activeMounts; m != NULL; m = m->m_next) {
        ++count;
    }
    LeaveCriticalSection(&m_cs);
    return count;
}

// FUNCTION: KTGL 0x1402b8a30
int32_t KtFsCore::GetMountNameA(int32_t index, char* outBuf, int32_t outCap) {
    EnterCriticalSection(&m_cs);
    if (m_state == 0) {
        LeaveCriticalSection(&m_cs);
        return -12;
    }
    if (index < 0) {
        LeaveCriticalSection(&m_cs);
        return -1;
    }
    KtFsMount* m = m_activeMounts;
    while (index > 0) {
        if (m == NULL) {
            LeaveCriticalSection(&m_cs);
            return -1;
        }
        m = m->m_next;
        --index;
    }
    if (m == NULL) {
        LeaveCriticalSection(&m_cs);
        return -1;
    }
    if (KtFsStrLenW(m->m_mountName) >= 0x400) {
        LeaveCriticalSection(&m_cs);
        return -15;
    }
    wchar_t wbuf[0x400];
    wcscpy_s(wbuf, 0x400, m->m_mountName);
    LeaveCriticalSection(&m_cs);

    if (WideCharToMultiByte(g_ktglFsCodePage, 0, wbuf, -1, outBuf, outCap, NULL, NULL) == 0) {
        return -15;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402b8ba0
int32_t KtFsCore::GetMountNameW(int32_t index, wchar_t* outBuf, int32_t outCap) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_state == 0) {
        ret = -12;
    } else if (index < 0) {
        ret = -1;
    } else {
        KtFsMount* m = m_activeMounts;
        while (index > 0) {
            if (m == NULL) {
                break;
            }
            m = m->m_next;
            --index;
        }
        if (m == NULL) {
            ret = -1;
        } else if (outCap <= KtFsStrLenW(m->m_mountName)) {
            ret = -15;
        } else {
            wcscpy_s(outBuf, static_cast<size_t>(outCap), m->m_mountName);
            ret = 0;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b8c90
uint32_t KtFsCore::GetOpenFlags(uint64_t handle) {
    EnterCriticalSection(&m_cs);
    uint32_t ret;
    if (m_state == 0) {
        ret = 0;
    } else {
        KtFsHandle* h = KtFsDecodeHandle(handle);
        if (h != NULL && h->GetHandleValue() == handle) {
            ret = h->GetOpenFlags();
        } else {
            ret = 0;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b8d30
uint64_t KtFsCore::GetZeroByHandle(uint64_t handle) {
    EnterCriticalSection(&m_cs);
    uint64_t ret;
    if (m_state == 0) {
        ret = 0;
    } else {
        KtFsHandle* h = KtFsDecodeHandle(handle);
        if (h != NULL && h->GetHandleValue() == handle) {
            ret = h->GetZeroLocked();
        } else {
            ret = 0;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b8dd0
int32_t KtFsCore::GetRealPathA(const char* path, char* outBuf, int32_t outCap) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    wchar_t outW[0x400];
    int32_t ret = GetRealPathW(pathW, outW, 0x400);
    if (ret == 0) {
        if (WideCharToMultiByte(g_ktglFsCodePage, 0, outW, -1, outBuf, outCap, NULL, NULL) == 0) {
            ret = -15;
        }
    }
    return ret;
}

// FUNCTION: KTGL 0x1402b8ee0
__declspec(noinline) int32_t KtFsCore::GetRealPathW(const wchar_t* path, wchar_t* outBuf, int32_t outCap) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }
    KtFsMount* mount = NULL;
    wchar_t relPath[0x400];
    int32_t ret = ResolvePath(path, &mount, relPath, 0x400, true);
    if (ret != 0) {
        return ret;
    }
    if (mount == NULL) {
        return -6;
    }
    EnterCriticalSection(&mount->m_cs);
    int32_t rootLen = KtFsStrLenW(mount->m_rootPath);
    int32_t relLen = KtFsStrLenW(relPath);
    if (outCap <= rootLen + relLen) {
        ret = -15;
    } else if (KtFsCopyW(outBuf, mount->m_rootPath, rootLen) == 0 &&
               KtFsCopyW(outBuf + rootLen, relPath, relLen) == 0) {
        ret = 0;
    } else {
        ret = -6;
    }
    LeaveCriticalSection(&mount->m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b9090
int32_t KtFsCore::Initialize(const KtFsConfig* cfg, void* mem) {
    if (cfg->maxFiles <= 0) {
        return -1;
    }
    int32_t maxMounts = cfg->maxMounts;
    if ((cfg->flags & 0x20000u) != 0) {
        ++maxMounts;
    }
    if (maxMounts <= 0 || (cfg->flags & 7u) == 0 ||
        static_cast<uint32_t>(cfg->threadPriority + 2) > 4u || mem == NULL) {
        return -1;
    }

    {
        KtFsAutoLock lock(this);
        if (g_ktgl->fsManager != NULL) {
            return -2;
        }
        if (m_state != 0) {
            return -3;
        }

        g_ktglFsCodePage = ((cfg->flags & 0x200000u) != 0) ? 65001u : 0u;
        uint8_t* ptr = static_cast<uint8_t*>(mem);

        if ((cfg->flags & 0x80000u) != 0) {
            KtFsBlockCache* bc = new (ptr) KtFsBlockCache();
            m_blockCache = bc;
            ptr += 0x80;
            int32_t bcSize = ((cfg->blockCacheSize + 63) / 64) * 64;
            if (bc->Initialize(ptr, bcSize, 0x8000)) {
                ptr += bcSize;
            }
        }

        if ((cfg->flags & 0x100000u) != 0) {
            KtFsCache2* c2 = (ptr != NULL) ? new (ptr) KtFsCache2(this) : NULL;
            m_cache2 = c2;
            ptr += 0xC0;
            int32_t c2Size = ((KtFsCache2_CalcSize(cfg->cache2Param) + 63) / 64) * 64;
            if (m_cache2->Initialize(cfg->cache2Param, ptr, c2Size)) {
                ptr += c2Size;
            }
        }

        m_fileEntries = reinterpret_cast<KtFsFileEntry*>(ptr);
        for (int32_t i = 0; i < cfg->maxFiles; ++i) {
            KtFsFileEntry* fe = &m_fileEntries[i];
            if (fe != NULL) {
                new (fe) KtFsFileEntry();
            }
        }
        m_maxFiles = cfg->maxFiles;
        ptr += static_cast<int64_t>(cfg->maxFiles) * static_cast<int64_t>(sizeof(KtFsFileEntry));

        m_handles = reinterpret_cast<KtFsHandle*>(ptr);
        for (int32_t i = 0; i < cfg->maxFiles; ++i) {
            KtFsHandle* h = &m_handles[i];
            if (h != NULL) {
                new (h) KtFsHandle(i);
            }
        }
        m_maxHandles = cfg->maxFiles;
        ptr += static_cast<int64_t>(cfg->maxFiles) * static_cast<int64_t>(sizeof(KtFsHandle));

        m_mounts = reinterpret_cast<KtFsMount*>(ptr);
        for (int32_t i = 0; i < maxMounts; ++i) {
            KtFsMount* m = &m_mounts[i];
            if (m != NULL) {
                new (m) KtFsMount(i);
            }
            if (m_freeMounts != NULL) {
                m_freeMounts->InsertBefore(&m_mounts[i]);
            }
            m_freeMounts = &m_mounts[i];
        }
        m_maxMounts = maxMounts;
        ptr += static_cast<int64_t>(maxMounts) * static_cast<int64_t>(sizeof(KtFsMount));

        if ((cfg->flags & 1u) != 0) {
            KtFsDevice* dev = (ptr != NULL) ? new (ptr) KtFsDevice(this, 0) : NULL;
            m_devices[0] = dev;
            int32_t rc = dev->Initialize(cfg->threadPriority, 0x20000);
            if (rc != 0) {
                Shutdown();
                return rc;
            }
            ptr += sizeof(KtFsDevice);
        }

        if ((cfg->flags & 2u) != 0) {
            KtFsDevice* dev = (ptr != NULL) ? new (ptr) KtFsDevice(this, 1) : NULL;
            m_devices[1] = dev;
            int32_t rc = dev->Initialize(cfg->threadPriority, 0x20000);
            if (rc != 0) {
                Shutdown();
                return rc;
            }
            ptr += sizeof(KtFsDevice);
        }

        if ((cfg->flags & 4u) != 0) {
            KtFsDevice* dev = (ptr != NULL) ? new (ptr) KtFsDevice(this, 2) : NULL;
            m_devices[2] = dev;
            int32_t rc = dev->Initialize(cfg->threadPriority, 0x20000);
            if (rc != 0) {
                Shutdown();
                return rc;
            }
        }

        m_allowFullPath = static_cast<uint8_t>((cfg->flags >> 18) & 1u);
        m_unixPathMode = static_cast<uint8_t>((cfg->flags >> 16) & 1u);
        m_state = 1;
    }

    if ((cfg->flags & 0x20000u) != 0) {
        wchar_t cwd[MAX_PATH];
        GetCurrentDirectoryW(MAX_PATH, cwd);
        wchar_t drive[3];
        _wsplitpath_s(cwd, drive, 3, NULL, 0, NULL, 0, NULL, 0);
        if (m_unixPathMode != 0) {
            wchar_t mountName[3];
            mountName[0] = L'/';
            size_t len = wcslen(drive);
            wcsncpy_s(mountName + 1, 2, drive, len - 1);
            mountName[len] = L'\0';
            MountW(drive, mountName, false);
        } else {
            MountW(drive, drive, false);
        }
        if (m_unixPathMode != 0) {
            wchar_t* colon = wcschr(cwd, L':');
            int32_t pos = static_cast<int32_t>(colon - cwd);
            for (int32_t i = pos; i > 0; --i) {
                cwd[i] = cwd[i - 1];
            }
            cwd[0] = L'/';
        }
        SetCurrentDirW(cwd);
    }
    return 0;
}

// FUNCTION: KTGL 0x1402b96a0
bool KtFsCore::IsUnixPathMode() {
    EnterCriticalSection(&m_cs);
    bool ret = *reinterpret_cast<const bool*>(&m_unixPathMode);
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402b96f0
int32_t KtFsCore::MakeDirA(const char* path) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    return MakeDirW(pathW);
}

// FUNCTION: KTGL 0x1402b9790
__declspec(noinline) int32_t KtFsCore::MakeDirW(const wchar_t* path) {
    wchar_t fullPath[0x400];
    {
        KtFsAutoLock lock(this);
        if (m_state == 0) {
            return -12;
        }
        KtFsMount* mount = NULL;
        wchar_t relPath[0x400];
        int32_t ret = ResolvePath(path, &mount, relPath, 0x400, true);
        if (ret != 0) {
            return ret;
        }
        if (mount == NULL) {
            return -6;
        }
        EnterCriticalSection(&mount->m_cs);
        swprintf_s(fullPath, 0x400, L"%s%s", mount->m_rootPath, relPath);
        LeaveCriticalSection(&mount->m_cs);
    }
    return KtFsDevice::MakeDirW(fullPath);
}

// FUNCTION: KTGL 0x1402b9900
int32_t KtFsCore::MakeDirRecursiveA(const char* path) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    return MakeDirRecursiveW(pathW);
}

// FUNCTION: KTGL 0x1402b99a0
__declspec(noinline) int32_t KtFsCore::MakeDirRecursiveW(const wchar_t* path) {
    wchar_t fullPath[0x400];
    {
        KtFsAutoLock lock(this);
        if (m_state == 0) {
            return -12;
        }
        KtFsMount* mount = NULL;
        wchar_t relPath[0x400];
        int32_t ret = ResolvePath(path, &mount, relPath, 0x400, true);
        if (ret != 0) {
            return ret;
        }
        if (mount == NULL) {
            return -6;
        }
        EnterCriticalSection(&mount->m_cs);
        swprintf_s(fullPath, 0x400, L"%s%s", mount->m_rootPath, relPath);
        LeaveCriticalSection(&mount->m_cs);
    }
    return KtFsDevice::MakeDirRecursiveW(fullPath);
}

// FUNCTION: KTGL 0x1402b9b10
int32_t KtFsCore::MoveFileA(const char* src, const char* dst) {
    wchar_t srcW[0x400];
    wchar_t dstW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, src, -1, srcW, 0x400) == 0 ||
        MultiByteToWideChar(g_ktglFsCodePage, 0, dst, -1, dstW, 0x400) == 0) {
        return -15;
    }
    return MoveFileW(srcW, dstW);
}

// FUNCTION: KTGL 0x1402b9c10
__declspec(noinline) int32_t KtFsCore::MoveFileW(const wchar_t* src, const wchar_t* dst) {
    wchar_t srcFull[0x400];
    wchar_t dstFull[0x400];
    {
        KtFsAutoLock lock(this);
        if (m_state == 0) {
            return -12;
        }
        KtFsMount* mount = NULL;
        wchar_t srcRel[0x400];
        int32_t ret = ResolvePath(src, &mount, srcRel, 0x400, true);
        if (ret != 0) {
            return ret;
        }
        KtFsMount* srcMount = mount;
        if (srcMount == NULL) {
            return -6;
        }

        mount = NULL;
        wchar_t dstRel[0x400];
        ret = ResolvePath(dst, &mount, dstRel, 0x400, true);
        if (ret != 0) {
            return ret;
        }
        KtFsMount* dstMount = mount;
        if (dstMount == NULL) {
            return -6;
        }

        EnterCriticalSection(&srcMount->m_cs);
        swprintf_s(srcFull, 0x400, L"%s%s", srcMount->m_rootPath, srcRel);
        LeaveCriticalSection(&srcMount->m_cs);

        EnterCriticalSection(&dstMount->m_cs);
        swprintf_s(dstFull, 0x400, L"%s%s", dstMount->m_rootPath, dstRel);
        LeaveCriticalSection(&dstMount->m_cs);

        if (m_cache2 != NULL && m_cache2->IsReady()) {
            m_cache2->InvalidateFile(srcMount, srcRel);
        }
        if (m_blockCache != NULL && m_blockCache->IsInitialized()) {
            m_blockCache->InvalidateFile(srcFull);
        }
    }
    return KtFsDevice::MoveFileW_(srcFull, dstFull);
}

// FUNCTION: KTGL 0x1402b9e90
__declspec(noinline) int32_t KtFsCore::OpenA(const char* path, uint32_t flags, uint32_t prio,
                        void** outHandle, void* a6, bool async) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    return OpenW(pathW, flags, prio, outHandle, a6, async);
}

// FUNCTION: KTGL 0x1402b9f70
__declspec(noinline) int32_t KtFsCore::OpenW(const wchar_t* path, uint32_t flags, uint32_t prio,
                        void** outHandle, void* a6, bool async) {
    KtFsAutoLock lock(this);
    if (m_state != 1) {
        return -12;
    }

    KtFsMount* mount = NULL;
    wchar_t relPath[0x400];
    bool forceFull = ((flags & 0x1000u) != 0);
    if (!forceFull) {
        int32_t rc = ResolvePath(path, &mount, relPath, 0x400, false);
        if (rc != 0) {
            if ((flags & 0x2000u) != 0) {
                return rc;
            }
        }
    }

    if (mount == NULL) {
        if (m_allowFullPath == 0 && !forceFull) {
            return -6;
        }
        if (wcsncmp(path, L"\\\\", 2) == 0) {
            if (m_devices[2] != NULL) {
                mount = &m_devices[2]->m_defaultMount;
            }
            wcscpy_s(relPath, 0x400, path);
            KtFsReplaceCharW(relPath + 2, L'\\', L'/');
        } else {
            if (_wfullpath(relPath, path, 0x400) == NULL) {
                return -6;
            }
            wchar_t drive[0x100];
            _wsplitpath_s(relPath, drive, 0x100, NULL, 0, NULL, 0, NULL, 0);
            wcscat_s(drive, 0x100, L"\\");
            switch (GetDriveTypeW(drive)) {
            case DRIVE_REMOVABLE:
            case DRIVE_FIXED:
            case DRIVE_RAMDISK:
                if (m_devices[1] != NULL) {
                    mount = &m_devices[1]->m_defaultMount;
                }
                break;
            case DRIVE_REMOTE:
                if (m_devices[2] != NULL) {
                    mount = &m_devices[2]->m_defaultMount;
                }
                break;
            case DRIVE_CDROM:
                if (m_devices[0] != NULL) {
                    mount = &m_devices[0]->m_defaultMount;
                }
                break;
            default:
                break;
            }
            KtFsReplaceCharW(relPath, L'\\', L'/');
        }
        if (mount == NULL) {
            return -6;
        }
    }

    KtFsFileEntry* fe = NULL;
    for (int32_t i = 0; i < m_maxFiles; ++i) {
        if (!m_fileEntries[i].IsInUse()) {
            fe = &m_fileEntries[i];
            break;
        }
    }
    if (fe == NULL) {
        return -5;
    }

    KtFsHandle* h = NULL;
    for (int32_t i = 0; i < m_maxHandles; ++i) {
        if (m_handles[i].GetHandleValue() == 0) {
            h = &m_handles[i];
            break;
        }
    }
    if (h == NULL) {
        return -5;
    }

    int32_t err = fe->OpenForFile(mount, relPath, flags, a6);
    if (err != 0) {
        return err;
    }

    err = h->BindOpenFile(fe, flags, prio);
    if (err != 0) {
        fe->Release();
        return err;
    }

    err = h->RequestOpen();
    if (err != 0) {
        h->Reset(false);
        return err;
    }

    if (!async) {
        LeaveCriticalSection(&m_cs);
        h->WaitComplete();
        EnterCriticalSection(&m_cs);
        switch (h->GetAsyncState(&err)) {
        case 1:
            break;
        case 8:
            h->Reset(false);
            return err;
        default:
            h->Reset(false);
            return -14;
        }
    }

    *outHandle = reinterpret_cast<void*>(h->GetHandleValue());
    return 0;
}

// FUNCTION: KTGL 0x1402ba3c0
int32_t KtFsCore::OpenSub(void* parentHandle, uint64_t offset, uint64_t size,
                          uint32_t flags, uint32_t prio, void** outHandle) {
    KtFsAutoLock lock(this);
    if (m_state != 1) {
        return -12;
    }

    uint64_t val = reinterpret_cast<uint64_t>(parentHandle);
    KtFsHandle* parent = KtFsDecodeHandle(val);
    if (parent == NULL || parent->GetHandleValue() != val) {
        return -16;
    }

    KtFsHandle* h = NULL;
    for (int32_t i = 0; i < m_maxHandles; ++i) {
        if (m_handles[i].GetHandleValue() == 0) {
            h = &m_handles[i];
            break;
        }
    }
    if (h == NULL) {
        return -5;
    }

    int32_t rc = h->BindSubFile(parent, offset, size, flags, prio);
    if (rc != 0) {
        return rc;
    }

    *outHandle = reinterpret_cast<void*>(h->GetHandleValue());
    return 0;
}

// FUNCTION: KTGL 0x1402ba530
int32_t KtFsCore::OpenCustomA(const char* path, uint32_t flags, uint32_t prio,
                              const KtFsCustomOps* ops, void* ctx, void** outHandle,
                              bool async) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    return OpenCustomW(pathW, flags, prio, ops, ctx, outHandle, async);
}

// FUNCTION: KTGL 0x1402ba630
__declspec(noinline) int32_t KtFsCore::OpenCustomW(const wchar_t* path, uint32_t flags, uint32_t prio,
                              const KtFsCustomOps* ops, void* ctx, void** outHandle,
                              bool async) {
    KtFsAutoLock lock(this);
    if (m_state != 1) {
        return -12;
    }

    int32_t mediaType = static_cast<int32_t>(ops->data[0]);
    KtFsDevice* dev = NULL;
    switch (mediaType) {
    case 0:
    case 1:
    case 2:
        dev = m_devices[1];
        break;
    case 3:
        dev = m_devices[2];
        break;
    case 4:
        dev = m_devices[0];
        break;
    default:
        break;
    }
    if (dev == NULL) {
        return -1;
    }
    KtFsMount* mount = reinterpret_cast<KtFsMount*>(
        reinterpret_cast<uint8_t*>(dev) + offsetof(KtFsDevice, m_defaultMount));
    if (mount == NULL) {
        return -1;
    }

    KtFsFileEntry* fe = NULL;
    for (int32_t i = 0; i < m_maxFiles; ++i) {
        if (!m_fileEntries[i].IsInUse()) {
            fe = &m_fileEntries[i];
            break;
        }
    }
    if (fe == NULL) {
        return -5;
    }

    KtFsHandle* h = NULL;
    for (int32_t i = 0; i < m_maxHandles; ++i) {
        if (m_handles[i].GetHandleValue() == 0) {
            h = &m_handles[i];
            break;
        }
    }
    if (h == NULL) {
        return -5;
    }

    int32_t err = fe->OpenCustom(mount, path, flags, ops, ctx);
    if (err != 0) {
        return err;
    }

    err = h->BindCustomFile(fe, flags, prio);
    if (err != 0) {
        fe->Release();
        return err;
    }

    err = h->RequestOpen();
    if (err != 0) {
        h->Reset(false);
        return err;
    }

    if (!async) {
        LeaveCriticalSection(&m_cs);
        h->WaitComplete();
        EnterCriticalSection(&m_cs);
        switch (h->GetAsyncState(&err)) {
        case 1:
            break;
        case 8:
            h->Reset(false);
            return err;
        default:
            h->Reset(false);
            return -14;
        }
    }

    *outHandle = reinterpret_cast<void*>(h->GetHandleValue());
    return 0;
}

// FUNCTION: KTGL 0x1402ba8f0
int32_t KtFsCore::ReadSequential(void* handle, void* dst, uint64_t size,
                                 uint64_t* outRead, bool async) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }

    uint64_t val = reinterpret_cast<uint64_t>(handle);
    KtFsHandle* h = KtFsDecodeHandle(val);
    if (h == NULL || h->GetHandleValue() != val) {
        return -16;
    }

    KtFsDevice* overrideDev = (m_cache2 != NULL && m_cache2->IsRangeCached(h))
        ? m_cache2->GetCacheDevice() : NULL;

    int32_t err = h->RequestRead(~0ULL, dst, size, outRead, overrideDev);
    if (err != 0) {
        return err;
    }

    if (async) {
        return 0;
    }

    LeaveCriticalSection(&m_cs);
    h->WaitComplete();
    EnterCriticalSection(&m_cs);
    switch (h->GetAsyncState(&err)) {
    case 1:
        return 0;
    case 8:
        return err;
    default:
        return -14;
    }
}

// FUNCTION: KTGL 0x1402baa80
int32_t KtFsCore::Read(void* handle, uint64_t offset, void* dst,
                       uint64_t size, uint64_t* outRead, bool async) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }

    uint64_t val = reinterpret_cast<uint64_t>(handle);
    KtFsHandle* h = KtFsDecodeHandle(val);
    if (h == NULL || h->GetHandleValue() != val) {
        return -16;
    }

    KtFsDevice* overrideDev = (m_cache2 != NULL && m_cache2->IsRangeCached(h))
        ? m_cache2->GetCacheDevice() : NULL;

    int32_t err = h->RequestRead(offset, dst, size, outRead, overrideDev);
    if (err != 0) {
        return err;
    }

    if (async) {
        return 0;
    }

    LeaveCriticalSection(&m_cs);
    h->WaitComplete();
    EnterCriticalSection(&m_cs);
    switch (h->GetAsyncState(&err)) {
    case 1:
        return 0;
    case 8:
        return err;
    default:
        return -14;
    }
}

// FUNCTION: KTGL 0x1402bac10
int32_t KtFsCore::CloseCache2File() {
    EnterCriticalSection(&m_cs);
    if (m_state == 1 && m_cache2 != NULL) {
        KtFsCache2* c2 = m_cache2;
        LeaveCriticalSection(&m_cs);
        return c2->CloseCacheFile();
    }
    LeaveCriticalSection(&m_cs);
    return -12;
}

// FUNCTION: KTGL 0x1402bac90
int32_t KtFsCore::RemoveDirA(const char* path) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    return RemoveDirW(pathW);
}

// FUNCTION: KTGL 0x1402bad30
__declspec(noinline) int32_t KtFsCore::RemoveDirW(const wchar_t* path) {
    wchar_t fullPath[0x400];
    {
        KtFsAutoLock lock(this);
        if (m_state == 0) {
            return -12;
        }
        KtFsMount* mount = NULL;
        wchar_t relPath[0x400];
        int32_t ret = ResolvePath(path, &mount, relPath, 0x400, true);
        if (ret != 0) {
            return ret;
        }
        if (mount == NULL) {
            return -6;
        }
        EnterCriticalSection(&mount->m_cs);
        swprintf_s(fullPath, 0x400, L"%s%s", mount->m_rootPath, relPath);
        LeaveCriticalSection(&mount->m_cs);
    }
    return KtFsDevice::RemoveDirW(fullPath);
}

// FUNCTION: KTGL 0x1402baea0
__declspec(noinline) int32_t KtFsCore::DeleteFileA(const char* path) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    return DeleteFileW(pathW);
}

// FUNCTION: KTGL 0x1402baf40
__declspec(noinline) int32_t KtFsCore::DeleteFileW(const wchar_t* path) {
    wchar_t fullPath[0x400];
    {
        KtFsAutoLock lock(this);
        if (m_state == 0) {
            return -12;
        }
        KtFsMount* mount = NULL;
        wchar_t relPath[0x400];
        int32_t ret = ResolvePath(path, &mount, relPath, 0x400, true);
        if (ret != 0) {
            return ret;
        }
        if (mount == NULL) {
            return -6;
        }
        EnterCriticalSection(&mount->m_cs);
        swprintf_s(fullPath, 0x400, L"%s%s", mount->m_rootPath, relPath);
        LeaveCriticalSection(&mount->m_cs);

        if (m_cache2 != NULL && m_cache2->IsReady()) {
            m_cache2->InvalidateFile(mount, relPath);
        }
        if (m_blockCache != NULL && m_blockCache->IsInitialized()) {
            m_blockCache->InvalidateFile(fullPath);
        }
    }
    return KtFsDevice::RemoveFileW(fullPath);
}

// FUNCTION: KTGL 0x1402bb110
int32_t KtFsCore::UnmountA(const char* name) {
    wchar_t nameW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, name, -1, nameW, 0x400) == 0) {
        return -15;
    }
    return UnmountW(nameW);
}

// FUNCTION: KTGL 0x1402bb1b0
__declspec(noinline) int32_t KtFsCore::UnmountW(const wchar_t* name) {
    bool locked = true;
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_state == 0) {
        ret = -12;
    } else {
        KtFsMount* m = m_activeMounts;
        while (m != NULL) {
            int32_t cmp = (m_unixPathMode != 0) ? wcscmp(m->m_mountName, name) : _wcsicmp(m->m_mountName, name);
            if (cmp == 0) {
                EnterCriticalSection(&m->m_cs);
                if (m_blockCache != NULL && m_blockCache->IsInitialized()) {
                    m_blockCache->InvalidateDir(m->m_rootPath);
                }
                ret = m->Teardown();
                if (ret == 0) {
                    if (m_currentMount == m) {
                        m_currentMount = NULL;
                    }
                    LeaveCriticalSection(&m_cs);
                    locked = false;
                    if (m_cache2 != NULL && m_cache2->IsReady()) {
                        m_cache2->InvalidateMount(name);
                    }
                    if (m_activeMounts == m) {
                        m_activeMounts = m->m_next;
                    }
                    m->Unlink();
                    if (m_freeMounts != NULL) {
                        m_freeMounts->InsertBefore(m);
                    }
                    m_freeMounts = m;
                }
                LeaveCriticalSection(&m->m_cs);
                if (locked) {
                    goto unlock_out;
                }
                return ret;
            }
            m = m->m_next;
        }
        ret = 0;
    }
unlock_out:
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402bb3a0
int32_t KtFsCore::RenameFileA(const char* path, const char* newName) {
    wchar_t pathW[0x400];
    wchar_t newNameW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0 ||
        MultiByteToWideChar(g_ktglFsCodePage, 0, newName, -1, newNameW, 0x400) == 0) {
        return -15;
    }
    return RenameFileW(pathW, newNameW);
}

// FUNCTION: KTGL 0x1402bb4a0
__declspec(noinline) int32_t KtFsCore::RenameFileW(const wchar_t* path, const wchar_t* newName) {
    wchar_t fullPath[0x400];
    {
        KtFsAutoLock lock(this);
        if (m_state == 0) {
            return -12;
        }
        KtFsMount* mount = NULL;
        wchar_t relPath[0x400];
        int32_t ret = ResolvePath(path, &mount, relPath, 0x400, true);
        if (ret != 0) {
            return ret;
        }
        if (mount == NULL) {
            return -6;
        }
        EnterCriticalSection(&mount->m_cs);
        swprintf_s(fullPath, 0x400, L"%s%s", mount->m_rootPath, relPath);
        LeaveCriticalSection(&mount->m_cs);

        if (m_cache2 != NULL && m_cache2->IsReady()) {
            m_cache2->InvalidateFile(mount, relPath);
        }
        if (m_blockCache != NULL && m_blockCache->IsInitialized()) {
            m_blockCache->InvalidateFile(fullPath);
        }
    }
    return KtFsDevice::RenameFileW(fullPath, newName);
}

// FUNCTION: KTGL 0x1402bb670
int32_t KtFsCore::ClearError(uint64_t handle) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }
    KtFsHandle* h = KtFsDecodeHandle(handle);
    if (h != NULL && h->GetHandleValue() == handle) {
        return h->ClearError();
    }
    return -16;
}

// FUNCTION: KTGL 0x1402bb710
int32_t KtFsCore::Seek(void* handle, int64_t offset, uint32_t origin,
                       uint64_t* outPos, bool allowPastEnd) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_state == 0) {
        ret = -12;
    } else {
        uint64_t val = reinterpret_cast<uint64_t>(handle);
        KtFsHandle* h = KtFsDecodeHandle(val);
        if (h != NULL && h->GetHandleValue() == val) {
            ret = h->Seek(offset, origin, outPos, allowPastEnd);
        } else {
            ret = -16;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402bb7f0
int32_t KtFsCore::SetCurrentDirA(const char* path) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    return SetCurrentDirW(pathW);
}

// FUNCTION: KTGL 0x1402bb890
__declspec(noinline) int32_t KtFsCore::SetCurrentDirW(const wchar_t* path) {
    EnterCriticalSection(&m_cs);
    if (m_state == 0) {
        LeaveCriticalSection(&m_cs);
        return -12;
    }
    KtFsMount* mount = NULL;
    wchar_t relPath[0x400];
    int32_t ret = ResolvePath(path, &mount, relPath, 0x400, false);
    if (ret != 0) {
        LeaveCriticalSection(&m_cs);
        return ret;
    }
    int32_t len = KtFsStrLenW(relPath);
    if (len >= 1 && relPath[len - 1] == L'/') {
        relPath[len - 1] = L'\0';
    }
    if (mount != NULL) {
        mount->SetCurrentDir(relPath);
    }
    m_currentMount = mount;
    LeaveCriticalSection(&m_cs);
    return 0;
}

// FUNCTION: KTGL 0x1402bb9f0
int32_t KtFsCore::SetPriority(void* handle, uint32_t prio) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_state == 0) {
        ret = -12;
    } else {
        uint64_t val = reinterpret_cast<uint64_t>(handle);
        KtFsHandle* h = KtFsDecodeHandle(val);
        if (h != NULL && h->GetHandleValue() == val) {
            ret = h->SetPriority(prio);
        } else {
            ret = -16;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402bbab0
int32_t KtFsCore::SetFileTimeA(const char* path, const KtFsDateTime* createDt,
                               const KtFsDateTime* writeDt, const KtFsDateTime* accessDt) {
    wchar_t pathW[0x400];
    if (MultiByteToWideChar(g_ktglFsCodePage, 0, path, -1, pathW, 0x400) == 0) {
        return -15;
    }
    return SetFileTimeW(pathW, createDt, writeDt, accessDt);
}

// FUNCTION: KTGL 0x1402bbb70
__declspec(noinline) int32_t KtFsCore::SetFileTimeW(const wchar_t* path, const KtFsDateTime* createDt,
                               const KtFsDateTime* writeDt, const KtFsDateTime* accessDt) {
    wchar_t fullPath[0x400];
    {
        KtFsAutoLock lock(this);
        if (m_state == 0) {
            return -12;
        }
        KtFsMount* mount = NULL;
        wchar_t relPath[0x400];
        int32_t ret = ResolvePath(path, &mount, relPath, 0x400, true);
        if (ret != 0) {
            return ret;
        }
        if (mount == NULL) {
            return -6;
        }
        EnterCriticalSection(&mount->m_cs);
        swprintf_s(fullPath, 0x400, L"%s%s", mount->m_rootPath, relPath);
        LeaveCriticalSection(&mount->m_cs);
    }
    return KtFsDevice::SetFileTimeW(fullPath, createDt, writeDt, accessDt);
}

// FUNCTION: KTGL 0x1402bbd00
int32_t KtFsCore::OpenCache2File(const char* path, uint64_t byteSize) {
    EnterCriticalSection(&m_cs);
    if (m_state == 1 && m_cache2 != NULL) {
        KtFsCache2* c2 = m_cache2;
        LeaveCriticalSection(&m_cs);
        return c2->OpenCacheFile(path, byteSize);
    }
    LeaveCriticalSection(&m_cs);
    return -12;
}

// FUNCTION: KTGL 0x1402bbda0
__declspec(noinline) int32_t KtFsCore::ResolvePath(const wchar_t* path, KtFsMount** outMount,
                              wchar_t* outFullPath, int32_t outCap, bool useBackslash) {
    if (path[0] == L'\\' && path[1] == L'\\') {
        return -6;
    }

    if (m_unixPathMode != 0) {
        wchar_t normBuf[0x400];
        if (path[0] == L'/') {
            if (path[1] == L'\0') {
                swprintf_s(normBuf, 0x400, L"%c", L'/');
            } else {
                int32_t rc = KtFsNormalizePathW(L"", path + 1, normBuf, 0x400, L'/');
                if (rc != 0) {
                    return rc;
                }
            }
        } else {
            wchar_t baseBuf[0x400];
            if (m_currentMount != NULL) {
                KtFsMount* curM = m_currentMount;
                EnterCriticalSection(&curM->m_cs);
                wcscpy_s(baseBuf, 0x400, m_currentMount->m_mountName);
                int32_t nameLen = KtFsStrLenW(baseBuf);
                KtFsConvertSlashW(m_currentMount->m_curDir, baseBuf + nameLen, 0x400 - nameLen, L'/');
                LeaveCriticalSection(&curM->m_cs);
            } else {
                baseBuf[0] = L'\0';
            }
            int32_t rc = KtFsNormalizePathW(baseBuf, path, normBuf, 0x400, L'/');
            if (rc != 0) {
                return rc;
            }
        }

        if (normBuf[0] == L'\0') {
            *outMount = NULL;
            outFullPath[0] = L'\0';
            return 0;
        }
        if (normBuf[0] == L'/' && normBuf[1] == L'\0') {
            *outMount = NULL;
            swprintf_s(outFullPath, static_cast<size_t>(outCap), L"%c", useBackslash ? L'\\' : L'/');
            return 0;
        }

        for (KtFsMount* m = m_activeMounts; m != NULL; m = m->m_next) {
            int32_t mLen = KtFsStrLenW(m->m_mountName);
            if (wcsncmp(m->m_mountName, normBuf, static_cast<size_t>(mLen)) == 0) {
                wchar_t nextCh = normBuf[mLen];
                if (nextCh == L'/' || nextCh == L'\\' || nextCh == L'\0') {
                    *outMount = m;
                    return KtFsConvertSlashW(normBuf + mLen, outFullPath, outCap, useBackslash ? L'\\' : L'/');
                }
            }
        }
        return -6;
    }

    const wchar_t* colon = KtFsStrChrW(path, L':');
    if (colon != NULL) {
        wchar_t driveBuf[0x100];
        KtFsCopyW(driveBuf, path, static_cast<int32_t>(colon - path) + 1);
        *outMount = NULL;
        KtFsMount* m = m_activeMounts;
        if (m == NULL) {
            return -6;
        }
        for (; m != NULL; m = m->m_next) {
            if (_wcsicmp(m->m_mountName, driveBuf) == 0) {
                *outMount = m;
                path = colon + 1;
                break;
            }
        }
    } else {
        *outMount = m_currentMount;
    }

    KtFsMount* m = *outMount;
    if (m == NULL) {
        return -6;
    }

    if (path[0] == L'/' || path[0] == L'\\') {
        return KtFsNormalizePathW(L"", path + 1, outFullPath, outCap, useBackslash ? L'\\' : L'/');
    }

    EnterCriticalSection(&m->m_cs);
    const wchar_t* curDir = (*outMount)->m_curDir;
    int32_t cap = outCap;
    wchar_t sep = useBackslash ? L'\\' : L'/';
    int32_t ret = KtFsNormalizePathW(curDir, path, outFullPath, cap, sep);
    LeaveCriticalSection(&m->m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402bc260
__declspec(noinline) int32_t KtFsCore::Shutdown() {
    KtFsAutoLock lock(this);
    if (m_state != 1) {
        return -12;
    }

    m_state = 0;

    for (int32_t i = 0; i < m_maxHandles; ++i) {
        m_handles[i].Reset(false);
        KtFsHandle* h = &m_handles[i];
        h->m_handleValue = 0;
        CloseHandle(h->m_event2);
        CloseHandle(h->m_event1);
        DeleteCriticalSection(&h->m_cs2);
        DeleteCriticalSection(&h->m_cs1);
    }
    m_handles = NULL;
    m_maxHandles = 0;

    for (int32_t i = 0; i < m_maxFiles; ++i) {
        DeleteCriticalSection(&m_fileEntries[i].m_cs);
    }
    m_fileEntries = NULL;
    m_maxFiles = 0;

    for (int32_t i = 0; i < m_maxMounts; ++i) {
        KtFsMount* m = &m_mounts[i];
        EnterCriticalSection(&m->m_cs);
        m_mounts[i].Teardown();
        LeaveCriticalSection(&m->m_cs);
    }

    for (int32_t i = 0; i < 3; ++i) {
        if (m_devices[i] != NULL) {
            m_devices[i]->Shutdown();
            KtFsDevice* dev = m_devices[i];
            DeleteCriticalSection(&dev->m_cs);
            CloseHandle(dev->m_event);
            dev->m_defaultMount.~KtFsMount();
            m_devices[i] = NULL;
        }
    }

    for (int32_t i = 0; i < m_maxMounts; ++i) {
        m_mounts[i].~KtFsMount();
    }
    m_activeMounts = NULL;
    m_freeMounts = NULL;
    m_mounts = NULL;

    if (m_cache2 != NULL) {
        m_cache2->Shutdown();
        DeleteCriticalSection(&m_cache2->m_cs);
        m_cache2 = NULL;
    }

    if (m_blockCache != NULL) {
        m_blockCache->Shutdown();
        KtFsBlockCache* bc = m_blockCache;
        bc->Shutdown();
        DeleteCriticalSection(&bc->m_cs);
        m_blockCache = NULL;
    }

    return 0;
}

// FUNCTION: KTGL 0x1402bc510
int32_t KtFsCore::WaitComplete(uint64_t handle, int32_t* outState) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_state == 0) {
        ret = -12;
    } else {
        KtFsHandle* h = KtFsDecodeHandle(handle);
        if (h != NULL && h->GetHandleValue() == handle) {
            LeaveCriticalSection(&m_cs);
            h->WaitComplete();
            EnterCriticalSection(&m_cs);
            *outState = h->GetAsyncState(NULL);
            ret = 0;
        } else {
            ret = -16;
        }
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402bc5f0
int32_t KtFsCore::WriteSequential(uint64_t handle, const void* src, uint64_t size,
                                  uint64_t* outWritten, bool async) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }
    KtFsHandle* h = KtFsDecodeHandle(handle);
    if (h == NULL || h->GetHandleValue() != handle) {
        return -16;
    }
    int32_t err = h->RequestWrite(~0ULL, src, size, outWritten, false);
    if (err != 0) {
        return err;
    }
    if (async) {
        return 0;
    }
    LeaveCriticalSection(&m_cs);
    h->WaitComplete();
    EnterCriticalSection(&m_cs);
    switch (h->GetAsyncState(&err)) {
    case 1:
        return 0;
    case 8:
        return err;
    default:
        return -14;
    }
}

// FUNCTION: KTGL 0x1402bc740
int32_t KtFsCore::Write(uint64_t handle, uint64_t offset, const void* src, uint64_t size,
                        uint64_t* outWritten, bool allowPastEnd, bool async) {
    KtFsAutoLock lock(this);
    if (m_state == 0) {
        return -12;
    }
    KtFsHandle* h = KtFsDecodeHandle(handle);
    if (h == NULL || h->GetHandleValue() != handle) {
        return -16;
    }
    int32_t err = h->RequestWrite(offset, src, size, outWritten, allowPastEnd);
    if (err != 0) {
        return err;
    }
    if (async) {
        return 0;
    }
    LeaveCriticalSection(&m_cs);
    h->WaitComplete();
    EnterCriticalSection(&m_cs);
    switch (h->GetAsyncState(&err)) {
    case 1:
        return 0;
    case 8:
        return err;
    default:
        return -14;
    }
}

// ============================================================================
// Section 2: KtFsMount (`0x1402bc910 .. 0x1402bcce4`)
// Note: 0x1402bc8a0 is UCRT COMDAT `swprintf_s` (emitted automatically)
// ============================================================================

// FUNCTION: KTGL 0x1402bc910
__declspec(noinline) KtFsMount::KtFsMount(int32_t id)
    : m_id(id),
      m_device(NULL),
      m_unk1210(NULL),
      m_unk1218(0)
{
    InitializeCriticalSection(&m_cs);
    m_prev = NULL;
    m_next = NULL;
    wcscpy_s(m_mountName, 0x100, L"");
    wcscpy_s(m_rootPath, 0x400, L"");
    wcscpy_s(m_curDir, 0x400, L"");
}

// FUNCTION: KTGL 0x1402bc9d0
__declspec(noinline) KtFsMount::~KtFsMount() {
    DeleteCriticalSection(&m_cs);
}

// FUNCTION: KTGL 0x1402bc9f0
__declspec(noinline) bool KtFsMount::AttachHandle(KtFsHandle* h) {
    if (h->m_unk18 != NULL || h->m_unk90 != NULL || h->m_unk98 != NULL) {
        return false;
    }
    if (m_unk1210 == NULL) {
        m_unk1210 = h;
    } else {
        static_cast<KtFsHandle*>(m_unk1210)->InsertMountAfter(h);
    }
    h->m_unk18 = this;
    return true;
}

// FUNCTION: KTGL 0x1402bca80
__declspec(noinline) void KtFsMount::InsertBefore(KtFsMount* node) {
    if (m_prev != NULL) {
        m_prev->m_next = node;
        node->m_prev = m_prev;
    }
    m_prev = node;
    node->m_next = this;
}

// FUNCTION: KTGL 0x1402bcac0
__declspec(noinline) void KtFsMount::Unlink() {
    if (m_prev != NULL) {
        m_prev->m_next = m_next;
    }
    if (m_next != NULL) {
        m_next->m_prev = m_prev;
    }
    m_next = NULL;
    m_prev = NULL;
}

// FUNCTION: KTGL 0x1402bcb20
__declspec(noinline) int32_t KtFsMount::Setup(KtFsDevice* dev, const wchar_t* src, const wchar_t* dst, bool flag) {
    if (m_device != NULL) {
        return -3;
    }
    wcscpy_s(m_mountName, 0x100, dst);
    wcscpy_s(m_rootPath, 0x400, src);
    wcscpy_s(m_curDir, 0x400, L"");
    m_unk1218 = static_cast<uint8_t>(flag);
    m_device = dev;
    return 0;
}

// FUNCTION: KTGL 0x1402bcbe0
__declspec(noinline) bool KtFsMount::DetachHandle(KtFsHandle* h) {
    if (h->m_unk18 != this) {
        return false;
    }
    if (m_unk1210 == h) {
        m_unk1210 = h->m_unk88;
    }
    h->UnlinkMount();
    h->m_unk18 = NULL;
    return true;
}

// FUNCTION: KTGL 0x1402bcc40
__declspec(noinline) void KtFsMount::SetCurrentDir(const wchar_t* dir) {
    wcscpy_s(m_curDir, 0x400, dir);
}

// FUNCTION: KTGL 0x1402bcc60
__declspec(noinline) int32_t KtFsMount::Teardown() {
    if (m_device != NULL) {
        if (m_unk1210 != NULL) {
            return -8;
        }
        wcscpy_s(m_mountName, 0x100, L"");
        wcscpy_s(m_rootPath, 0x400, L"");
        wcscpy_s(m_curDir, 0x400, L"");
        m_device = NULL;
        m_unk1210 = NULL;
    }
    return 0;
}
