#include "ktgl_fs_local.h"

// ============================================================================
// Section 4a: KtFsBlockCache (`0x1402c0660 .. 0x1402c1a10`)
// ============================================================================

struct KtFsBlockNode {
    __forceinline KtFsBlockNode(uint8_t* d)
        : data(d), validSize(0), fileOffset(0), hitCount(0), pathHash(0), prev(NULL), next(NULL) {}
    uint8_t* data;                  // +0x000
    int32_t validSize;              // +0x008
    uint32_t pad_0C;                // +0x00C
    uint64_t fileOffset;            // +0x010
    int32_t hitCount;               // +0x018
    wchar_t path[0x400];            // +0x01C (size 0x800 -> +0x81C)
    uint32_t pathHash;              // +0x81C
    KtFsBlockNode* prev;            // +0x820
    KtFsBlockNode* next;            // +0x828

    __forceinline void Unlink() {
        if (prev != NULL) {
            prev->next = next;
        }
        if (next != NULL) {
            next->prev = prev;
        }
        next = NULL;
        prev = NULL;
    }

    __forceinline void InsertBefore(KtFsBlockNode* node) {
        if (prev != NULL) {
            prev->next = node;
            node->prev = prev;
        }
        prev = node;
        node->next = this;
    }

    __forceinline void ClearMeta() {
        validSize = 0;
        fileOffset = 0;
        hitCount = 0;
        path[0] = L'\0';
        pathHash = 0;
    }
};
static_assert(sizeof(KtFsBlockNode) == 0x830, "KtFsBlockNode size");
static_assert(offsetof(KtFsBlockNode, pathHash) == 0x81C, "KtFsBlockNode::pathHash");
static_assert(offsetof(KtFsBlockNode, next) == 0x828, "KtFsBlockNode::next");

// FUNCTION: KTGL 0x1402c1560
uint32_t KtFsHashW(const wchar_t* s) {
    uint32_t hash = 0;
    while (*s != L'\0') {
        uint32_t chunk = 0;
        for (int32_t i = 0; i < 2 && *s != L'\0'; ++i) {
            chunk |= (static_cast<uint32_t>(*s++) << (i * (sizeof(wchar_t) * 8)));
        }
        hash ^= chunk;
    }
    return hash;
}

// FUNCTION: KTGL 0x1402c0660
__declspec(noinline) void KtFsBlockCache::Put(const wchar_t* path, uint64_t offset, const void* data, int32_t size, bool overwrite) {
    EnterCriticalSection(&m_cs);
    if (m_unk00 != 0) {
        uint32_t hash = KtFsHashW(path);
        const uint8_t* src = static_cast<const uint8_t*>(data);
        while (size > 0) {
            int64_t blkSz = m_blockSize;
            uint64_t rem = offset % static_cast<uint64_t>(blkSz);
            int32_t chunk = static_cast<int32_t>(blkSz) - static_cast<int32_t>(rem);
            if (chunk > size) {
                chunk = size;
            }

            KtFsBlockNode* node = static_cast<KtFsBlockNode*>(m_unk08);
            while (node != NULL) {
                if (node->pathHash == hash && wcscmp(node->path, path) == 0) {
                    uint64_t nOff = node->fileOffset;
                    int64_t nRem = static_cast<int64_t>(nOff % static_cast<uint64_t>(blkSz));
                    uint64_t blkBase = nOff - nRem;
                    if (offset >= blkBase && offset < blkBase + blkSz &&
                        offset <= nOff + node->validSize && nOff <= offset + chunk) {
                        break;
                    }
                }
                node = node->next;
            }

            if (node != NULL) {
                bool changed = false;
                if (overwrite) {
                    memcpy(node->data + static_cast<int32_t>(rem), src, static_cast<size_t>(chunk));
                    if (offset < node->fileOffset) {
                        int32_t diff = static_cast<int32_t>(node->fileOffset) - static_cast<int32_t>(offset);
                        node->fileOffset = offset;
                        node->validSize += diff;
                        changed = true;
                    }
                    uint64_t newEnd = offset + chunk;
                    uint64_t curEnd = node->fileOffset + node->validSize;
                    if (newEnd > curEnd) {
                        node->validSize += static_cast<int32_t>(newEnd - curEnd);
                        changed = true;
                    }
                } else {
                    if (offset < node->fileOffset) {
                        int32_t pre = static_cast<int32_t>(node->fileOffset) - static_cast<int32_t>(offset);
                        memcpy(node->data + static_cast<int32_t>(rem), src, static_cast<size_t>(pre));
                        node->validSize += pre;
                        node->fileOffset = offset;
                        changed = true;
                    }
                    uint64_t curEnd = node->fileOffset + node->validSize;
                    uint64_t newEnd = offset + chunk;
                    if (newEnd > curEnd) {
                        int32_t post = static_cast<int32_t>(newEnd - curEnd);
                        uint64_t dstOff = curEnd % static_cast<uint64_t>(m_blockSize);
                        memcpy(node->data + dstOff, src + (dstOff - static_cast<int32_t>(rem)), static_cast<size_t>(post));
                        node->validSize += post;
                        changed = true;
                    }
                }

                if (changed) {
                    KtFsBlockNode* other = node->next;
                    while (other != NULL) {
                        KtFsBlockNode* nextOther = other->next;
                        if (other->pathHash == hash && wcscmp(other->path, path) == 0) {
                            uint64_t oOff = other->fileOffset;
                            int64_t bs = m_blockSize;
                            int64_t oRem = static_cast<int64_t>(oOff % static_cast<uint64_t>(bs));
                            uint64_t oBase = oOff - oRem;
                            uint64_t nOff = node->fileOffset;
                            if (nOff >= oBase && nOff < oBase + bs &&
                                nOff <= oOff + other->validSize && oOff <= nOff + node->validSize) {
                                if (oOff < nOff) {
                                    int32_t pre = static_cast<int32_t>(nOff) - static_cast<int32_t>(oOff);
                                    memcpy(node->data + oRem, other->data + oRem, static_cast<size_t>(pre));
                                    node->validSize += pre;
                                    node->fileOffset = other->fileOffset;
                                }
                                uint64_t nEnd = node->fileOffset + node->validSize;
                                uint64_t oEnd = other->fileOffset + other->validSize;
                                if (oEnd > nEnd) {
                                    int32_t post = static_cast<int32_t>(oEnd - nEnd);
                                    uint64_t dstOff = nEnd % static_cast<uint64_t>(m_blockSize);
                                    memcpy(node->data + dstOff, other->data + dstOff, static_cast<size_t>(post));
                                    node->validSize += post;
                                }
                                if (other->hitCount > node->hitCount) {
                                    node->hitCount = other->hitCount;
                                }
                                if (m_unk08 == other) {
                                    m_unk08 = other->next;
                                }
                                if (m_unk10 == other) {
                                    m_unk10 = other->prev;
                                }
                                other->Unlink();
                                other->ClearMeta();
                                KtFsBlockNode* fh = static_cast<KtFsBlockNode*>(m_unk18);
                                if (fh != NULL) {
                                    fh->InsertBefore(other);
                                }
                                m_unk18 = other;
                            }
                        }
                        other = nextOther;
                    }
                }

                if (m_unk08 != node) {
                    if (m_unk10 == node) {
                        m_unk10 = node->prev;
                    }
                    node->Unlink();
                    static_cast<KtFsBlockNode*>(m_unk08)->InsertBefore(node);
                    m_unk08 = node;
                }
                ++node->hitCount;
            } else {
                KtFsBlockNode* dstNode = static_cast<KtFsBlockNode*>(m_unk18);
                if (dstNode != NULL) {
                    m_unk18 = dstNode->next;
                } else {
                    KtFsBlockNode* scan = static_cast<KtFsBlockNode*>(m_unk10);
                    for (int32_t i = 0; i < m_evictScan && scan != NULL; ++i) {
                        --scan->hitCount;
                        if (dstNode == NULL || scan->hitCount < dstNode->hitCount) {
                            dstNode = scan;
                        }
                        scan = scan->prev;
                    }
                    if (dstNode == m_unk08) {
                        m_unk08 = dstNode->next;
                    }
                    if (dstNode == m_unk10) {
                        m_unk10 = dstNode->prev;
                    }
                }
                if (dstNode->prev != NULL) {
                    dstNode->prev->next = dstNode->next;
                }
                if (dstNode->next != NULL) {
                    dstNode->next->prev = dstNode->prev;
                }
                dstNode->prev = NULL;
                dstNode->next = NULL;
                dstNode->validSize = chunk;
                dstNode->fileOffset = offset;
                wcscpy_s(dstNode->path, 0x400, path);
                dstNode->pathHash = hash;
                memcpy(dstNode->data + static_cast<int32_t>(rem), src, static_cast<size_t>(chunk));
                dstNode->hitCount = 1;
                KtFsBlockNode* ah = static_cast<KtFsBlockNode*>(m_unk08);
                if (ah != NULL) {
                    ah->InsertBefore(dstNode);
                }
                m_unk08 = dstNode;
                if (m_unk10 == NULL) {
                    m_unk10 = dstNode;
                }
            }

            offset += chunk;
            src += chunk;
            size -= chunk;
        }
    }
    LeaveCriticalSection(&m_cs);
}

// FUNCTION: KTGL 0x1402c0e90
void KtFsBlockCache::Clear() {
    EnterCriticalSection(&m_cs);
    if (m_unk00 != 0) {
        while (m_unk08 != NULL) {
            KtFsBlockNode* node = static_cast<KtFsBlockNode*>(m_unk08);
            m_unk08 = node->next;
            if (m_unk10 == node) {
                m_unk10 = NULL;
            }
            node->Unlink();
            node->ClearMeta();
            KtFsBlockNode* fh = static_cast<KtFsBlockNode*>(m_unk18);
            if (fh != NULL) {
                fh->InsertBefore(node);
            }
            m_unk18 = node;
        }
    }
    LeaveCriticalSection(&m_cs);
}

// FUNCTION: KTGL 0x1402c0fd0
__declspec(noinline) int32_t KtFsBlockCache::Read(const wchar_t* path, uint64_t offset, void* dst, int32_t size) {
    EnterCriticalSection(&m_cs);
    int32_t totalRead = 0;
    if (m_unk00 != 0) {
        uint32_t hash = KtFsHashW(path);
        uint8_t* out = static_cast<uint8_t*>(dst);
        while (size > 0) {
            KtFsBlockNode* head = static_cast<KtFsBlockNode*>(m_unk08);
            KtFsBlockNode* node = head;
            while (node != NULL) {
                if (node->pathHash == hash && wcscmp(node->path, path) == 0 &&
                    offset >= node->fileOffset && offset < node->fileOffset + node->validSize) {
                    break;
                }
                node = node->next;
            }
            if (node == NULL) {
                break;
            }
            if (head != node) {
                if (m_unk10 == node) {
                    m_unk10 = node->prev;
                }
                node->Unlink();
                static_cast<KtFsBlockNode*>(m_unk08)->InsertBefore(node);
                m_unk08 = node;
            }
            ++node->hitCount;
            uint64_t relOff = offset - node->fileOffset;
            int32_t avail = node->validSize - static_cast<int32_t>(relOff);
            if (avail > size) {
                avail = size;
            }
            uint64_t blkOff = node->fileOffset % static_cast<uint64_t>(m_blockSize);
            memcpy(out, node->data + blkOff + relOff, static_cast<size_t>(avail));
            out += avail;
            offset += avail;
            size -= avail;
            totalRead += avail;
        }
    }
    LeaveCriticalSection(&m_cs);
    return totalRead;
}

// FUNCTION: KTGL 0x1402c1260
int64_t KtFsBlockCache::GetBlockSize() {
    EnterCriticalSection(&m_cs);
    int64_t sz = m_blockSize;
    LeaveCriticalSection(&m_cs);
    return sz;
}

// FUNCTION: KTGL 0x1402c12b0
__declspec(noinline) bool KtFsBlockCache::Initialize(void* mem, int32_t memSize, int32_t blockSize) {
    EnterCriticalSection(&m_cs);
    bool ret;
    if (m_unk00 != 0) {
        goto fail;
    }
    {
        int32_t alignedBlk = ((blockSize + 0x3F) / 0x40) * 0x40;
        m_blockSize = alignedBlk;
        uint8_t* memBase = static_cast<uint8_t*>(mem);
        uint8_t* memEnd = memBase + static_cast<int64_t>(memSize);
        int32_t count = static_cast<int32_t>(
            static_cast<uint64_t>(static_cast<int64_t>(memSize)) /
            (static_cast<uint64_t>(static_cast<int64_t>(alignedBlk)) + sizeof(KtFsBlockNode)));
        if (count <= 0) {
            goto fail;
        }
        uint8_t* dataBase = reinterpret_cast<uint8_t*>(
            reinterpret_cast<uintptr_t>(memBase + static_cast<int64_t>(count) * sizeof(KtFsBlockNode) + 0x3F) &
            ~static_cast<uintptr_t>(0x3F));
        while (dataBase + static_cast<int64_t>(count * alignedBlk) > memEnd) {
            --count;
            if (count <= 0) {
                goto fail;
            }
            dataBase = reinterpret_cast<uint8_t*>(
                reinterpret_cast<uintptr_t>(memBase + static_cast<int64_t>(count) * sizeof(KtFsBlockNode) + 0x3F) &
                ~static_cast<uintptr_t>(0x3F));
        }
        KtFsBlockNode* nodes = static_cast<KtFsBlockNode*>(mem);
        for (int32_t i = 0; i < count; ++i) {
            new (&nodes[i]) KtFsBlockNode(dataBase + m_blockSize * i);
            KtFsBlockNode* fh = static_cast<KtFsBlockNode*>(m_unk18);
            if (fh != NULL) {
                fh->InsertBefore(&nodes[i]);
            }
            m_unk18 = &nodes[i];
        }
        m_unk10 = NULL;
        m_unk08 = NULL;
        int32_t scan = count / 5;
        m_evictScan = scan;
        if (scan <= 0) {
            m_evictScan = 1;
        } else if (scan > 0x80) {
            m_evictScan = 0x80;
        }
        m_unk00 = reinterpret_cast<uint64_t>(mem);
        ret = true;
        goto unlock;
    }
fail:
    ret = false;
unlock:
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402c1510
__declspec(noinline) bool KtFsBlockCache::IsInitialized() {
    EnterCriticalSection(&m_cs);
    bool init = (m_unk00 != 0);
    LeaveCriticalSection(&m_cs);
    return init;
}

// FUNCTION: KTGL 0x1402c15c0
__declspec(noinline) void KtFsBlockCache::InvalidateFile(const wchar_t* path) {
    EnterCriticalSection(&m_cs);
    if (m_unk00 != 0) {
        uint32_t hash = KtFsHashW(path);
        KtFsBlockNode* node = static_cast<KtFsBlockNode*>(m_unk08);
        while (node != NULL) {
            KtFsBlockNode* next = node->next;
            if (node->pathHash == hash && wcscmp(node->path, path) == 0) {
                if (m_unk08 == node) {
                    m_unk08 = next;
                }
                if (m_unk10 == node) {
                    m_unk10 = node->prev;
                }
                node->Unlink();
                node->ClearMeta();
                KtFsBlockNode* fh = static_cast<KtFsBlockNode*>(m_unk18);
                if (fh != NULL) {
                    fh->InsertBefore(node);
                }
                m_unk18 = node;
            }
            node = next;
        }
    }
    LeaveCriticalSection(&m_cs);
}

// FUNCTION: KTGL 0x1402c17e0
__declspec(noinline) void KtFsBlockCache::InvalidateDir(const wchar_t* dirPath) {
    EnterCriticalSection(&m_cs);
    if (m_unk00 != 0) {
        int32_t dirLen = static_cast<int32_t>(wcslen(dirPath));
        KtFsBlockNode* node = static_cast<KtFsBlockNode*>(m_unk08);
        while (node != NULL) {
            KtFsBlockNode* next = node->next;
            if (wcsncmp(node->path, dirPath, static_cast<size_t>(dirLen)) == 0 &&
                node->path[dirLen] == L'/') {
                if (m_unk08 == node) {
                    m_unk08 = node->next;
                }
                if (m_unk10 == node) {
                    m_unk10 = node->prev;
                }
                node->Unlink();
                node->ClearMeta();
                KtFsBlockNode* fh = static_cast<KtFsBlockNode*>(m_unk18);
                if (fh != NULL) {
                    fh->InsertBefore(node);
                }
                m_unk18 = node;
            }
            node = next;
        }
    }
    LeaveCriticalSection(&m_cs);
}

// FUNCTION: KTGL 0x1402c19c0
__declspec(noinline) void* KtFsBlockCache::Shutdown() {
    EnterCriticalSection(&m_cs);
    void* mem = reinterpret_cast<void*>(m_unk00);
    m_unk18 = NULL;
    m_unk10 = NULL;
    m_unk08 = NULL;
    m_unk20 = NULL;
    m_unk00 = 0;
    LeaveCriticalSection(&m_cs);
    return mem;
}

// ============================================================================
// Section 4b: KtFsCache2 (`0x1402c1a30 .. 0x1402c5c10`)
// ============================================================================

static __forceinline uint32_t KtFsCache2_HashInline(const wchar_t* s) {
    uint32_t h = 0;
    const wchar_t* p = s;
    while (*p != L'\0') {
        uint32_t chunk = 0;
        for (int32_t i = 0; i < 2; ++i) {
            wchar_t ch = *p;
            if (ch == L'\0') {
                break;
            }
            ++p;
            chunk |= (static_cast<uint32_t>(ch) << (i * (sizeof(wchar_t) * 8)));
        }
        h ^= chunk;
    }
    return h;
}

static __forceinline void KtFsCache2_PushWaitNode(KtFsCache2Entry* entry, KtFsCache2WaitNode* node) {
    KtFsCache2WaitNode* head = entry->m_waitList;
    if (head != NULL) {
        if (head->m_prev != NULL) {
            head->m_prev->m_next = node;
            node->m_prev = head->m_prev;
        }
        head->m_prev = node;
        node->m_next = head;
    }
    entry->m_waitList = node;
}

static __forceinline void KtFsCache2_UnlinkWaitNode(KtFsCache2Entry* entry, KtFsCache2WaitNode* node, bool clearLinks) {
    if (entry->m_waitList == node) {
        entry->m_waitList = node->m_next;
    }
    if (node->m_prev != NULL) {
        node->m_prev->m_next = node->m_next;
    }
    if (node->m_next != NULL) {
        node->m_next->m_prev = node->m_prev;
    }
    if (clearLinks) {
        node->m_next = NULL;
        node->m_prev = NULL;
    }
}

static __forceinline void KtFsCache2_WakeWaiters(KtFsCache2Entry* entry) {
    KtFsCache2WaitNode* w = entry->m_waitList;
    while (w != NULL) {
        SetEvent(*w->m_eventPtr);
        w = w->m_next;
    }
}

// FUNCTION: KTGL 0x1402c1a30
__declspec(noinline) KtFsCache2::KtFsCache2(KtFsCore* core)
    : m_core(core)
    , m_initialized(false)
    , m_cacheHandleVal(0)
    , m_totalBlocks(0)
    , m_maxEntries(0)
    , m_entries(NULL)
    , m_lruList(NULL)
    , m_freeList(NULL)
    , m_unusedList(NULL)
{
    InitializeCriticalSection(&m_cs);
    for (int32_t i = 0; i < 8; ++i) {
        m_queue[i] = NULL;
    }
}

// FUNCTION: KTGL 0x1402c1ac0
__declspec(noinline) void KtFsCache2::Add(KtFsHandle* handle, uint64_t offset, const void* buf, int32_t size, bool overwrite) {
    KtFsMount* mount = handle->GetMount();
    if (mount == NULL) {
        return;
    }
    KtFsDevice* dev = mount->m_device;
    if (dev == NULL) {
        return;
    }

    EnterCriticalSection(&m_cs);
    if (!m_initialized || m_cacheHandleVal == 0) {
        LeaveCriticalSection(&m_cs);
        return;
    }
    KtFsHandle* cacheHandle = DecodeHandle(m_cacheHandleVal);
    if (dev == KtH_Mount(cacheHandle)->m_device) {
        LeaveCriticalSection(&m_cs);
        return;
    }
    LeaveCriticalSection(&m_cs);

    EnterCriticalSection(&handle->m_cs1);
    if (handle->m_unk10 != 0) {
        LeaveCriticalSection(&handle->m_cs1);
        return;
    }
    KtFsFileEntry* fileEntry = KtH_File(handle);
    EnterCriticalSection(&fileEntry->m_cs);
    wchar_t pathBuf[0x400];
    swprintf_s(pathBuf, 0x400, L"%s%s", KtH_Mount(handle)->m_mountName, fileEntry->m_path);
    LeaveCriticalSection(&fileEntry->m_cs);

    uint64_t subOffset = KtH_SubOffset(handle);
    bool isSubFile = (KtH_IsSub(handle) != 0);
    LeaveCriticalSection(&handle->m_cs1);

    uint32_t hash = KtFsCache2_HashInline(pathBuf);
    uint64_t fileSize = handle->GetFileSize();

    EnterCriticalSection(&m_cs);
    if (!m_initialized) {
        LeaveCriticalSection(&m_cs);
        return;
    }

    KtFsCache2Entry* entry = isSubFile
        ? FindSubEntry(hash, pathBuf, subOffset, fileSize)
        : FindNormalEntry(hash, pathBuf, subOffset, fileSize);

    if (entry != NULL) {
        while (entry->m_state != 2) {
            if (entry->m_state != 4) {
                LeaveCriticalSection(&m_cs);
                return;
            }
            KtFsCache2WaitNode waitNode;
            waitNode.m_prev = NULL;
            waitNode.m_next = NULL;
            waitNode.m_eventPtr = &handle->m_event2;
            ResetEvent(*waitNode.m_eventPtr);
            KtFsCache2_PushWaitNode(entry, &waitNode);
            LeaveCriticalSection(&m_cs);
            WaitForSingleObject(*waitNode.m_eventPtr, INFINITE);
            EnterCriticalSection(&m_cs);
            KtFsCache2_UnlinkWaitNode(entry, &waitNode, false);
            if (entry->m_hash != hash ||
                wcscmp(entry->m_path, pathBuf) != 0 ||
                entry->m_subOffset != subOffset ||
                entry->m_fileSize != fileSize) {
                LeaveCriticalSection(&m_cs);
                return;
            }
        }
        if (entry->m_cachedSize < offset) {
            LeaveCriticalSection(&m_cs);
            return;
        }
        if (!overwrite) {
            if (entry->m_cachedSize >= offset + static_cast<uint64_t>(static_cast<int64_t>(size))) {
                LeaveCriticalSection(&m_cs);
                return;
            }
            int32_t overlap = static_cast<int32_t>(entry->m_cachedSize) - static_cast<int32_t>(offset);
            if (overlap > 0) {
                size -= overlap;
                buf = static_cast<const uint8_t*>(buf) + overlap;
            }
        } else {
            entry->m_cachedSize = offset;
        }
    } else {
        if (offset != 0) {
            LeaveCriticalSection(&m_cs);
            return;
        }
        int32_t needBlocks = static_cast<int32_t>((fileSize + 0x7FFFULL) >> 15);
        KtFsCache2Entry* freeCur = m_freeList;
        while (freeCur != NULL) {
            if (freeCur->m_blockCount >= needBlocks) {
                break;
            }
            freeCur = freeCur->m_next;
        }
        if (freeCur != NULL) {
            if (m_freeList == freeCur) {
                m_freeList = freeCur->m_next;
            }
            freeCur->Unlink();
            entry = freeCur;
        } else {
            KtFsCache2Entry* lru = m_lruList;
            if (lru == NULL) {
                LeaveCriticalSection(&m_cs);
                return;
            }
            while (lru->m_next != NULL) {
                lru = lru->m_next;
            }
            while (lru != NULL) {
                KtFsCache2Entry* prevLru = lru->m_prev;
                lru->m_path[0] = L'\0';
                lru->m_hash = 0;
                lru->m_cachedSize = 0;
                lru->m_fileSize = 0;
                lru->m_subOffset = 0;
                if (m_lruList == lru) {
                    m_lruList = NULL;
                } else {
                    lru->Unlink();
                }

                if (lru->m_blockCount >= needBlocks) {
                    entry = lru;
                    break;
                }

                // Coalesce evicted span into sorted m_freeList
                KtFsCache2Entry* f = m_freeList;
                KtFsCache2Entry* merged = NULL;
                if (f == NULL) {
                    lru->m_state = 1;
                    m_freeList = lru;
                } else {
                    while (f != NULL) {
                        if (lru->m_blockStart < f->m_blockStart) {
                            if (f->m_blockStart > lru->m_blockStart + lru->m_blockCount) {
                                lru->m_state = 1;
                                f->InsertBefore(lru);
                                if (m_freeList == f) {
                                    m_freeList = lru;
                                }
                                break;
                            } else if (f->m_blockStart == lru->m_blockStart + lru->m_blockCount) {
                                f->m_blockStart = lru->m_blockStart;
                                f->m_blockCount += lru->m_blockCount;
                                lru->m_state = 0;
                                if (m_unusedList != NULL) {
                                    m_unusedList->InsertBefore(lru);
                                }
                                m_unusedList = lru;
                                if (f->m_blockCount >= needBlocks) {
                                    merged = f;
                                }
                                break;
                            }
                        } else {
                            int32_t fEnd = f->m_blockStart + f->m_blockCount;
                            if (lru->m_blockStart == fEnd) {
                                f->m_blockCount += lru->m_blockCount;
                                lru->m_state = 0;
                                if (m_unusedList != NULL) {
                                    m_unusedList->InsertBefore(lru);
                                }
                                m_unusedList = lru;
                                KtFsCache2Entry* nextF = f->m_next;
                                if (nextF != NULL && nextF->m_blockStart == f->m_blockStart + f->m_blockCount) {
                                    f->m_blockCount += nextF->m_blockCount;
                                    nextF->Unlink();
                                    nextF->m_state = 0;
                                    if (m_unusedList != NULL) {
                                        m_unusedList->InsertBefore(nextF);
                                    }
                                    m_unusedList = nextF;
                                }
                                if (f->m_blockCount >= needBlocks) {
                                    merged = f;
                                }
                                break;
                            } else if (lru->m_blockStart > fEnd && f->m_next == NULL) {
                                lru->m_state = 1;
                                f->InsertAfter(lru);
                                break;
                            }
                        }
                        f = f->m_next;
                    }
                    if (merged != NULL) {
                        if (merged == m_freeList) {
                            m_freeList = merged->m_next;
                        }
                        merged->Unlink();
                        entry = merged;
                        break;
                    }
                }
                lru = prevLru;
            }
            if (entry == NULL) {
                LeaveCriticalSection(&m_cs);
                return;
            }
        }

        if (entry->m_blockCount > needBlocks && m_unusedList != NULL) {
            KtFsCache2Entry* rem = m_unusedList;
            m_unusedList = rem->m_next;
            rem->Unlink();
            rem->m_blockStart = entry->m_blockStart + needBlocks;
            rem->m_blockCount = entry->m_blockCount - needBlocks;
            rem->m_state = 1;
            entry->m_blockCount = needBlocks;
            InsertFreeSpan(rem);
        }

        wcscpy_s(entry->m_path, 0x400, pathBuf);
        entry->m_subOffset = subOffset;
        entry->m_hash = hash;
        entry->m_fileSize = fileSize;
        entry->m_cachedSize = 0;
        entry->m_isSubFile = isSubFile;
        entry->m_state = 2;
        if (m_lruList != NULL) {
            m_lruList->InsertBefore(entry);
        }
        m_lruList = entry;
    }

    if (m_lruList == entry) {
        m_lruList = entry->m_next;
    }
    entry->Unlink();
    if (m_queue[7] != NULL) {
        KtFsCache2Entry* tail = m_queue[7];
        while (tail->m_next != NULL) {
            tail = tail->m_next;
        }
        tail->InsertAfter(entry);
    } else {
        m_queue[7] = entry;
    }
    SetEvent(KtH_Mount(cacheHandle)->m_device->m_event);
    entry->m_writeBuf = buf;
    entry->m_writeSize = size;
    entry->m_ownerHandleVal = handle->GetHandleValue();
    entry->m_state = 4;

    LeaveCriticalSection(&m_cs);
}

__forceinline void KtFsCache2Entry_InsertBeforeInline(KtFsCache2Entry* self, KtFsCache2Entry* node) {
    if (self->m_prev != NULL) {
        self->m_prev->m_next = node;
        node->m_prev = self->m_prev;
    }
    self->m_prev = node;
    node->m_next = self;
}

__forceinline void KtFsCache2Entry_InsertAfterInline(KtFsCache2Entry* self, KtFsCache2Entry* node) {
    if (self->m_next != NULL) {
        self->m_next->m_prev = node;
        node->m_next = self->m_next;
    }
    self->m_next = node;
    node->m_prev = self;
}

// FUNCTION: KTGL 0x1402c23b0
__declspec(noinline) void KtFsCache2::InsertFreeSpan(KtFsCache2Entry* span) {
    KtFsCache2Entry* cur = m_freeList;
    if (cur == NULL) {
        span->m_state = 1;
        m_freeList = span;
        return;
    }

    while (cur != NULL) {
        if (span->m_blockStart < cur->m_blockStart) {
            if (cur->m_blockStart > span->m_blockStart + span->m_blockCount) {
                span->m_state = 1;
                KtFsCache2Entry_InsertBeforeInline(cur, span);
                if (m_freeList == cur) {
                    m_freeList = span;
                }
                return;
            } else if (cur->m_blockStart == span->m_blockStart + span->m_blockCount) {
                cur->m_blockStart = span->m_blockStart;
                cur->m_blockCount += span->m_blockCount;
                span->m_state = 0;
                if (m_unusedList != NULL) {
                    KtFsCache2Entry_InsertBeforeInline(m_unusedList, span);
                }
                m_unusedList = span;
                return;
            }
        } else {
            int32_t curEnd = cur->m_blockStart + cur->m_blockCount;
            if (span->m_blockStart == curEnd) {
                cur->m_blockCount += span->m_blockCount;
                span->m_state = 0;
                if (m_unusedList != NULL) {
                    KtFsCache2Entry_InsertBeforeInline(m_unusedList, span);
                }
                m_unusedList = span;

                KtFsCache2Entry* next = cur->m_next;
                if (next != NULL && next->m_blockStart == cur->m_blockStart + cur->m_blockCount) {
                    cur->m_blockCount += next->m_blockCount;
                    next->Unlink();
                    next->m_state = 0;
                    if (m_unusedList != NULL) {
                        KtFsCache2Entry_InsertBeforeInline(m_unusedList, next);
                    }
                    m_unusedList = next;
                }
                return;
            } else if (span->m_blockStart > curEnd && cur->m_next == NULL) {
                span->m_state = 1;
                KtFsCache2Entry_InsertAfterInline(cur, span);
                return;
            }
        }
        cur = cur->m_next;
    }
}

// FUNCTION: KTGL 0x1402c2660
void KtFsCache2Entry::Unlink() {
    if (m_prev != NULL) {
        m_prev->m_next = m_next;
    }
    if (m_next != NULL) {
        m_next->m_prev = m_prev;
    }
    m_next = NULL;
    m_prev = NULL;
}

// FUNCTION: KTGL 0x1402c26c0
__declspec(noinline) int32_t KtFsCache2::GetCachedSizeByHandle(KtFsHandle* handle, uint64_t* outSize, bool touchLru) {
    KtFsMount* mount = handle->GetMount();
    if (mount == NULL) {
        return -16;
    }
    KtFsDevice* dev = mount->m_device;
    if (dev == NULL) {
        return -16;
    }

    KtFsCache2ManualLock lock(this);
    if (!m_initialized || m_entries == NULL || m_cacheHandleVal == 0) {
        return -12;
    }
    if (dev == KtH_Mount(DecodeHandle(m_cacheHandleVal))->m_device) {
        lock.Unlock();
        if (outSize != NULL) {
            *outSize = 0;
        }
        return 0;
    }
    lock.Unlock();

    EnterCriticalSection(&handle->m_cs1);
    if (handle->m_unk10 == 0) {
        KtFsFileEntry* fileEntry = KtH_File(handle);
        EnterCriticalSection(&fileEntry->m_cs);
        wchar_t pathBuf[0x400];
        swprintf_s(pathBuf, 0x400, L"%s%s", KtH_Mount(handle)->m_mountName, fileEntry->m_path);
        LeaveCriticalSection(&fileEntry->m_cs);
        bool isSubFile = (KtH_IsSub(handle) != 0);
        uint64_t subOffset = KtH_SubOffset(handle);
        LeaveCriticalSection(&handle->m_cs1);

        uint32_t hash = KtFsCache2_HashInline(pathBuf);
        uint64_t fileSize = handle->GetFileSize();

        lock.Lock();
        if (!m_initialized) {
            return -12;
        }
        KtFsCache2Entry* entry = isSubFile
            ? FindSubEntry(hash, pathBuf, subOffset, fileSize)
            : FindNormalEntry(hash, pathBuf, subOffset, fileSize);
        if (entry == NULL) {
            if (outSize != NULL) {
                *outSize = 0;
            }
            return 0;
        }
        if (touchLru && entry->m_state == 2 && m_lruList != entry) {
            entry->Unlink();
            m_lruList->InsertBefore(entry);
            m_lruList = entry;
        }
        if (outSize != NULL) {
            *outSize = entry->m_cachedSize;
        }
        return 0;
    }
    LeaveCriticalSection(&handle->m_cs1);
    return -16;
}

// FUNCTION: KTGL 0x1402c2a20
__declspec(noinline) int32_t KtFsCache2::GetCachedSizeByPath(KtFsMount* mount, const wchar_t* relPath,
                                        uint64_t* outSize, bool touchLru) {
    KtFsDevice* dev = mount->m_device;
    if (dev == NULL) {
        return -6;
    }

    KtFsManualLock lock(&m_cs);
    if (!m_initialized || m_entries == NULL || m_cacheHandleVal == 0) {
        return -12;
    }
    if (dev == KtH_Mount(DecodeHandle(m_cacheHandleVal))->m_device) {
        lock.Unlock();
        if (outSize != NULL) {
            *outSize = 0;
        }
        return 0;
    }

    EnterCriticalSection(&mount->m_cs);
    wchar_t pathBuf[0x400];
    swprintf_s(pathBuf, 0x400, L"%s%s", mount->m_mountName, relPath);
    KtFsReplaceCharW(pathBuf, L'\\', L'/');
    LeaveCriticalSection(&mount->m_cs);

    uint32_t hash = KtFsCache2_HashInline(pathBuf);
    KtFsCache2Entry* entry = m_activeEntry;
    if (entry != NULL && !entry->m_isSubFile && entry->m_hash == hash &&
        wcscmp(entry->m_path, pathBuf) == 0) {
        goto found;
    }
    for (int32_t i = 0; i < 8; ++i) {
        entry = m_queue[i];
        while (entry != NULL) {
            if (!entry->m_isSubFile && entry->m_hash == hash &&
                wcscmp(entry->m_path, pathBuf) == 0) {
                goto found;
            }
            entry = entry->m_next;
        }
    }
    entry = m_lruList;
    while (entry != NULL) {
        if (!entry->m_isSubFile && entry->m_hash == hash &&
            wcscmp(entry->m_path, pathBuf) == 0) {
            goto found;
        }
        entry = entry->m_next;
    }
    entry = NULL;

found:
    if (entry == NULL) {
        if (outSize != NULL) {
            *outSize = 0;
        }
        return 0;
    }
    if (touchLru && entry->m_state == 2 && m_lruList != entry) {
        entry->Unlink();
        m_lruList->InsertBefore(entry);
        m_lruList = entry;
    }
    if (outSize != NULL) {
        *outSize = entry->m_cachedSize;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402c2dc0
__declspec(noinline) KtFsCache2Entry* KtFsCache2::FindEntryAny(uint32_t hash, const wchar_t* path,
                                          uint64_t subOffset, uint64_t fileSize) {
    KtFsCache2Entry* e = m_activeEntry;
    if (e != NULL && e->m_hash == hash && wcscmp(e->m_path, path) == 0 &&
        (fileSize == 0 || (e->m_subOffset == subOffset && e->m_fileSize == fileSize))) {
        return e;
    }
    for (int32_t i = 0; i < 8; ++i) {
        for (e = m_queue[i]; e != NULL; e = e->m_next) {
            if (e->m_hash == hash && wcscmp(e->m_path, path) == 0 &&
                (fileSize == 0 || (e->m_subOffset == subOffset && e->m_fileSize == fileSize))) {
                return e;
            }
        }
    }
    for (e = m_lruList; e != NULL; e = e->m_next) {
        if (e->m_hash == hash && wcscmp(e->m_path, path) == 0 &&
            (fileSize == 0 || (e->m_subOffset == subOffset && e->m_fileSize == fileSize))) {
            return e;
        }
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402c2f90
__declspec(noinline) KtFsCache2Entry* KtFsCache2::FindNormalEntry(uint32_t hash, const wchar_t* path,
                                             uint64_t subOffset, uint64_t fileSize) {
    KtFsCache2Entry* e = m_activeEntry;
    if (e != NULL && !e->m_isSubFile && e->m_hash == hash && wcscmp(e->m_path, path) == 0 &&
        (fileSize == 0 || (e->m_subOffset == subOffset && e->m_fileSize == fileSize))) {
        return e;
    }
    for (int32_t i = 0; i < 8; ++i) {
        for (e = m_queue[i]; e != NULL; e = e->m_next) {
            if (!e->m_isSubFile && e->m_hash == hash && wcscmp(e->m_path, path) == 0 &&
                (fileSize == 0 || (e->m_subOffset == subOffset && e->m_fileSize == fileSize))) {
                return e;
            }
        }
    }
    for (e = m_lruList; e != NULL; e = e->m_next) {
        if (!e->m_isSubFile && e->m_hash == hash && wcscmp(e->m_path, path) == 0 &&
            (fileSize == 0 || (e->m_subOffset == subOffset && e->m_fileSize == fileSize))) {
            return e;
        }
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402c3190
__declspec(noinline) KtFsCache2Entry* KtFsCache2::FindSubEntry(uint32_t hash, const wchar_t* path,
                                          uint64_t subOffset, uint64_t fileSize) {
    KtFsCache2Entry* e = m_activeEntry;
    if (e != NULL && e->m_isSubFile && e->m_hash == hash && wcscmp(e->m_path, path) == 0 &&
        (fileSize == 0 || (e->m_subOffset == subOffset && e->m_fileSize == fileSize))) {
        return e;
    }
    for (int32_t i = 0; i < 8; ++i) {
        for (e = m_queue[i]; e != NULL; e = e->m_next) {
            if (e->m_isSubFile && e->m_hash == hash && wcscmp(e->m_path, path) == 0 &&
                (fileSize == 0 || (e->m_subOffset == subOffset && e->m_fileSize == fileSize))) {
                return e;
            }
        }
    }
    for (e = m_lruList; e != NULL; e = e->m_next) {
        if (e->m_isSubFile && e->m_hash == hash && wcscmp(e->m_path, path) == 0 &&
            (fileSize == 0 || (e->m_subOffset == subOffset && e->m_fileSize == fileSize))) {
            return e;
        }
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402c3390
__declspec(noinline) KtFsCache2Entry* KtFsCache2::FindPendingWrite(uint64_t handleVal) {
    KtFsCache2Entry* e = m_activeEntry;
    if (e != NULL && e->m_state == 4 && e->m_ownerHandleVal == handleVal) {
        return e;
    }
    for (int32_t i = 0; i < 8; ++i) {
        for (e = m_queue[i]; e != NULL; e = e->m_next) {
            if (e->m_state == 4 && e->m_ownerHandleVal == handleVal) {
                return e;
            }
        }
    }
    for (e = m_lruList; e != NULL; e = e->m_next) {
        if (e->m_state == 4 && e->m_ownerHandleVal == handleVal) {
            return e;
        }
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402c3420
__declspec(noinline) KtFsHandle* KtFsCache2::GetCacheHandle() {
    KtFsCache2AutoLock lock(this);
    if (!m_initialized || m_entries == NULL) {
        return NULL;
    }
    uint64_t val = m_cacheHandleVal;
    KtFsHandle* h = KtFsDecodeHandle(val);
    if (h != NULL && h->GetHandleValue() == val) {
        return h;
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402c34c0
__declspec(noinline) KtFsDevice* KtFsCache2::GetCacheDevice() {
    KtFsCache2AutoLock lock(this);
    if (!m_initialized || m_entries == NULL) {
        return NULL;
    }
    uint64_t val = m_cacheHandleVal;
    KtFsHandle* h = KtFsDecodeHandle(val);
    if (h == NULL || h->GetHandleValue() != val) {
        return NULL;
    }
    KtFsMount* m = h->GetMount();
    if (m == NULL) {
        return NULL;
    }
    return m->m_device;
}

// FUNCTION: KTGL 0x1402c3570
__declspec(noinline) KtFsHandle* KtFsCache2::DecodeHandle(uint64_t handleVal) {
    KtFsHandle* h = KtFsDecodeHandle(handleVal);
    if (h != NULL && h->GetHandleValue() == handleVal) {
        return h;
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402c35d0
__declspec(noinline) int32_t KtFsCache2_CalcSize(int32_t param) {
    return ((param * static_cast<int32_t>(sizeof(KtFsCache2Entry)) + 63) / 64) * 64;
}

// FUNCTION: KTGL 0x1402c35f0
__declspec(noinline) bool KtFsCache2::Initialize(int32_t entryCount, void* mem, int32_t memSize) {
    KtFsCache2AutoLock lock(this);
    int32_t needSize = ((entryCount * static_cast<int32_t>(sizeof(KtFsCache2Entry)) + 63) / 64) * 64;
    if (m_entries != NULL || entryCount < 0 || mem == NULL || memSize < needSize) {
        return false;
    }
    m_entries = static_cast<KtFsCache2Entry*>(mem);
    for (int32_t i = 0; i < entryCount; ++i) {
        KtFsCache2Entry* e = &m_entries[i];
        if (e != NULL) {
            e->m_state = 0;
            e->m_blockStart = 0;
            e->m_blockCount = 0;
            e->m_hash = 0;
            e->m_subOffset = 0;
            e->m_fileSize = 0;
            e->m_cachedSize = 0;
            e->m_waitList = NULL;
            e->m_prev = NULL;
            e->m_next = NULL;
        }
        if (i > 0) {
            KtFsCache2Entry_InsertBeforeInline(m_unusedList, &m_entries[i]);
        }
        m_unusedList = &m_entries[i];
    }
    m_maxEntries = entryCount;
    m_initialized = true;
    return true;
}

// FUNCTION: KTGL 0x1402c37b0
void KtFsCache2Entry::InsertAfter(KtFsCache2Entry* node) {
    if (m_next != NULL) {
        m_next->m_prev = node;
        node->m_next = m_next;
    }
    m_next = node;
    node->m_prev = this;
}

// FUNCTION: KTGL 0x1402c37f0
void KtFsCache2Entry::InsertBefore(KtFsCache2Entry* node) {
    if (m_prev != NULL) {
        m_prev->m_next = node;
        node->m_prev = m_prev;
    }
    m_prev = node;
    node->m_next = this;
}

// FUNCTION: KTGL 0x1402c3830
__declspec(noinline) bool KtFsCache2::IsReady() {
    EnterCriticalSection(&m_cs);
    bool ret = (m_initialized && m_entries != NULL && m_cacheHandleVal != 0);
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402c38a0
__declspec(noinline) bool KtFsCache2::IsRangeCached(KtFsHandle* handle) {
    KtFsMount* mount = handle->GetMount();
    if (mount == NULL) {
        return false;
    }
    KtFsDevice* dev = mount->m_device;
    if (dev == NULL) {
        return false;
    }

    KtFsCache2ManualLock lock(this);
    if (!m_initialized || m_cacheHandleVal == 0 ||
        dev == KtH_Mount(DecodeHandle(m_cacheHandleVal))->m_device) {
        return false;
    }
    lock.Unlock();

    EnterCriticalSection(&handle->m_cs1);
    if (handle->m_unk10 != 0) {
        LeaveCriticalSection(&handle->m_cs1);
        return false;
    }
    KtFsFileEntry* fileEntry = KtH_File(handle);
    EnterCriticalSection(&fileEntry->m_cs);
    wchar_t pathBuf[0x400];
    swprintf_s(pathBuf, 0x400, L"%s%s", KtH_Mount(handle)->m_mountName, fileEntry->m_path);
    LeaveCriticalSection(&fileEntry->m_cs);
    uint64_t subOffset = KtH_SubOffset(handle);
    bool isSubFile = (KtH_IsSub(handle) != 0);
    LeaveCriticalSection(&handle->m_cs1);

    uint32_t hash = KtFsCache2_HashInline(pathBuf);
    uint64_t fileSize = handle->GetFileSize();
    uint64_t pos = handle->GetPosition();

    lock.Lock();
    if (m_initialized) {
        KtFsCache2Entry* entry = isSubFile
            ? FindEntryAny(hash, pathBuf, subOffset, fileSize)
            : FindNormalEntry(hash, pathBuf, subOffset, fileSize);
        if (entry != NULL && pos < entry->m_cachedSize) {
            return true;
        }
    }
    return false;
}

// FUNCTION: KTGL 0x1402c3b80
__declspec(noinline) KtFsHandle* KtFsCache2::BeginDirectRead(KtFsHandle* handle, uint64_t offset, uint64_t size,
                                        uint64_t* outCacheOffset, uint64_t* outReadSize) {
    EnterCriticalSection(&handle->m_cs1);
    if (handle->m_unk10 == 0) {
        KtFsFileEntry* fileEntry = KtH_File(handle);
        EnterCriticalSection(&fileEntry->m_cs);
        wchar_t pathBuf[0x400];
        swprintf_s(pathBuf, 0x400, L"%s%s", KtH_Mount(handle)->m_mountName, fileEntry->m_path);
        LeaveCriticalSection(&fileEntry->m_cs);
        uint64_t subOffset = KtH_SubOffset(handle);
        bool isSubFile = (KtH_IsSub(handle) != 0);
        LeaveCriticalSection(&handle->m_cs1);

        uint32_t hash = KtFsCache2_HashInline(pathBuf);
        uint64_t fileSize = handle->GetFileSize();

        KtFsCache2AutoLock lock(this);
        if (!m_initialized) {
            return NULL;
        }
        KtFsCache2Entry* entry = isSubFile
            ? FindEntryAny(hash, pathBuf, subOffset, fileSize)
            : FindNormalEntry(hash, pathBuf, subOffset, fileSize);
        if (entry == NULL || offset >= entry->m_cachedSize) {
            return NULL;
        }
        uint64_t avail = entry->m_cachedSize - offset;
        if (size > avail) {
            size = avail;
        }
        if (size == 0) {
            return NULL;
        }
        *outCacheOffset = (static_cast<uint64_t>(static_cast<int64_t>(entry->m_blockStart)) << 15) + offset;
        *outReadSize = size;
        KtFsHandle* ch = DecodeHandle(m_cacheHandleVal);
        if (ch == NULL) {
            return NULL;
        }
        m_isReadingDirect = true;
        return ch;
    }
    LeaveCriticalSection(&handle->m_cs1);
    return NULL;
}

// FUNCTION: KTGL 0x1402c3e00
uint32_t KtFsCache2HashW(const wchar_t* s) {
    uint32_t hash = 0;
    while (*s != L'\0') {
        uint32_t chunk = 0;
        for (int32_t i = 0; i < 2 && *s != L'\0'; ++i) {
            chunk |= (static_cast<uint32_t>(*s++) << (i * (sizeof(wchar_t) * 8)));
        }
        hash ^= chunk;
    }
    return hash;
}

// FUNCTION: KTGL 0x1402c3e60
void KtFsCache2::ClearAll() {
    EnterCriticalSection(&m_cs);
    if (m_initialized && m_entries != NULL && m_cacheHandleVal != 0) {
        for (;;) {
            for (int32_t i = 0; i < 8; ++i) {
                while (m_queue[i] != NULL) {
                    KtFsCache2Entry* e = m_queue[i];
                    m_queue[i] = e->m_next;
                    e->Unlink();
                    e->m_path[0] = L'\0';
                    e->m_hash = 0;
                    e->m_cachedSize = 0;
                    e->m_fileSize = 0;
                    e->m_subOffset = 0;
                    e->m_blockStart = 0;
                    e->m_blockCount = 0;
                    e->m_state = 0;
                    KtFsCache2_WakeWaiters(e);
                    if (m_unusedList != NULL) {
                        m_unusedList->InsertBefore(e);
                    }
                    m_unusedList = e;
                }
            }
            while (m_lruList != NULL) {
                KtFsCache2Entry* e = m_lruList;
                m_lruList = e->m_next;
                e->Unlink();
                e->m_path[0] = L'\0';
                e->m_hash = 0;
                e->m_cachedSize = 0;
                e->m_fileSize = 0;
                e->m_subOffset = 0;
                e->m_blockStart = 0;
                e->m_blockCount = 0;
                e->m_state = 0;
                if (m_unusedList != NULL) {
                    m_unusedList->InsertBefore(e);
                }
                m_unusedList = e;
            }
            while (m_freeList != NULL) {
                KtFsCache2Entry* e = m_freeList;
                m_freeList = e->m_next;
                e->Unlink();
                e->m_path[0] = L'\0';
                e->m_hash = 0;
                e->m_cachedSize = 0;
                e->m_fileSize = 0;
                e->m_subOffset = 0;
                e->m_blockStart = 0;
                e->m_blockCount = 0;
                e->m_state = 0;
                if (m_unusedList != NULL) {
                    m_unusedList->InsertBefore(e);
                }
                m_unusedList = e;
            }

            KtFsCache2Entry* active = m_activeEntry;
            if (active == NULL) {
                break;
            }
            HANDLE hEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
            KtFsCache2WaitNode waitNode;
            waitNode.m_prev = NULL;
            waitNode.m_next = NULL;
            waitNode.m_eventPtr = &hEvent;
            KtFsCache2_PushWaitNode(active, &waitNode);
            LeaveCriticalSection(&m_cs);
            WaitForSingleObject(*waitNode.m_eventPtr, INFINITE);
            EnterCriticalSection(&m_cs);
            KtFsCache2_UnlinkWaitNode(active, &waitNode, true);
            CloseHandle(hEvent);
        }

        KtFsCache2Entry* span = m_unusedList;
        m_freeList = span;
        m_unusedList = span->m_next;
        span->Unlink();
        m_freeList->m_blockStart = 0;
        m_freeList->m_blockCount = m_totalBlocks;
        m_freeList->m_state = 1;
    }
    LeaveCriticalSection(&m_cs);
}

// FUNCTION: KTGL 0x1402c4450
__declspec(noinline) void KtFsCache2::InvalidateFile(KtFsMount* mount, const wchar_t* relPath) {
    KtFsCache2AutoLock lock(this);
    if (!m_initialized || m_entries == NULL || m_cacheHandleVal == 0) {
        return;
    }
    EnterCriticalSection(&mount->m_cs);
    wchar_t pathBuf[0x400];
    swprintf_s(pathBuf, 0x400, L"%s%s", mount->m_mountName, relPath);
    KtFsReplaceCharW(pathBuf, L'\\', L'/');
    LeaveCriticalSection(&mount->m_cs);

    uint32_t hash = KtFsCache2_HashInline(pathBuf);
    for (;;) {
        KtFsCache2Entry* entry = m_activeEntry;
        if (entry != NULL && entry->m_hash == hash && wcscmp(entry->m_path, pathBuf) == 0) {
            goto found_entry;
        }
        for (int32_t i = 0; i < 8; ++i) {
            entry = m_queue[i];
            while (entry != NULL) {
                if (entry->m_hash == hash && wcscmp(entry->m_path, pathBuf) == 0) {
                    goto found_entry;
                }
                entry = entry->m_next;
            }
        }
        entry = m_lruList;
        while (entry != NULL) {
            if (entry->m_hash == hash && wcscmp(entry->m_path, pathBuf) == 0) {
                goto found_entry;
            }
            entry = entry->m_next;
        }
        entry = NULL;

    found_entry:
        if (entry == NULL) {
            break;
        }
        while (entry->m_state != 2) {
            if (entry->m_state != 3 && entry->m_state != 4) {
                return;
            }
            HANDLE hEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
            KtFsCache2WaitNode waitNode;
            waitNode.m_prev = NULL;
            waitNode.m_next = NULL;
            waitNode.m_eventPtr = &hEvent;
            KtFsCache2_PushWaitNode(entry, &waitNode);
            LeaveCriticalSection(&m_cs);
            WaitForSingleObject(*waitNode.m_eventPtr, INFINITE);
            EnterCriticalSection(&m_cs);
            KtFsCache2_UnlinkWaitNode(entry, &waitNode, true);
            if (entry->m_hash != hash || wcscmp(entry->m_path, pathBuf) != 0) {
                CloseHandle(hEvent);
                goto next_iter;
            }
            CloseHandle(hEvent);
        }
        if (m_lruList == entry) {
            m_lruList = entry->m_next;
        }
        entry->Unlink();
        InsertFreeSpan(entry);
    next_iter:;
    }
}

// FUNCTION: KTGL 0x1402c4900
__declspec(noinline) void KtFsCache2::InvalidateMount(const wchar_t* mountPrefix) {
    EnterCriticalSection(&m_cs);
    if (m_initialized && m_entries != NULL && m_cacheHandleVal != 0) {
        size_t prefixLen = wcslen(mountPrefix);
        for (;;) {
            for (int32_t i = 0; i < 8; ++i) {
                KtFsCache2Entry* cur = m_queue[i];
                while (cur != NULL) {
                    KtFsCache2Entry* next = cur->m_next;
                    if (wcsncmp(cur->m_path, mountPrefix, prefixLen) == 0 &&
                        (cur->m_path[prefixLen] == L'/' || cur->m_path[prefixLen] == L'\\')) {
                        if (m_queue[i] == cur) {
                            m_queue[i] = cur->m_next;
                        }
                        cur->Unlink();
                        cur->m_path[0] = L'\0';
                        cur->m_hash = 0;
                        cur->m_cachedSize = 0;
                        cur->m_fileSize = 0;
                        cur->m_subOffset = 0;
                        cur->m_state = 1;
                        KtFsCache2_WakeWaiters(cur);
                        InsertFreeSpan(cur);
                    }
                    cur = next;
                }
            }
            KtFsCache2Entry* active = m_activeEntry;
            if (active == NULL) {
                break;
            }
            if (wcsncmp(active->m_path, mountPrefix, prefixLen) == 0 &&
                (active->m_path[prefixLen] == L'/' || active->m_path[prefixLen] == L'\\')) {
                HANDLE hEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
                KtFsCache2WaitNode waitNode;
                waitNode.m_prev = NULL;
                waitNode.m_next = NULL;
                waitNode.m_eventPtr = &hEvent;
                KtFsCache2_PushWaitNode(active, &waitNode);
                LeaveCriticalSection(&m_cs);
                WaitForSingleObject(*waitNode.m_eventPtr, INFINITE);
                EnterCriticalSection(&m_cs);
                KtFsCache2_UnlinkWaitNode(active, &waitNode, true);
                CloseHandle(hEvent);
            }
        }
    }
    LeaveCriticalSection(&m_cs);
}

// FUNCTION: KTGL 0x1402c4ce0
__declspec(noinline) int32_t KtFsCache2::CloseCacheFile() {
    KtFsManualLock lock(&m_cs);
    if (!m_initialized || m_entries == NULL) {
        return -12;
    }
    if (m_cacheHandleVal == 0) {
        return -19;
    }

    for (;;) {
        for (int32_t i = 0; i < 8; ++i) {
            while (m_queue[i] != NULL) {
                KtFsCache2Entry* e = m_queue[i];
                m_queue[i] = e->m_next;
                e->Unlink();
                e->m_path[0] = L'\0';
                e->m_hash = 0;
                e->m_cachedSize = 0;
                e->m_fileSize = 0;
                e->m_subOffset = 0;
                e->m_blockStart = 0;
                e->m_blockCount = 0;
                e->m_state = 0;
                KtFsCache2_WakeWaiters(e);
                if (m_unusedList != NULL) {
                    m_unusedList->InsertBefore(e);
                }
                m_unusedList = e;
            }
        }
        while (m_lruList != NULL) {
            KtFsCache2Entry* e = m_lruList;
            m_lruList = e->m_next;
            e->Unlink();
            e->m_path[0] = L'\0';
            e->m_hash = 0;
            e->m_cachedSize = 0;
            e->m_fileSize = 0;
            e->m_subOffset = 0;
            e->m_blockStart = 0;
            e->m_blockCount = 0;
            e->m_state = 0;
            if (m_unusedList != NULL) {
                m_unusedList->InsertBefore(e);
            }
            m_unusedList = e;
        }
        while (m_freeList != NULL) {
            KtFsCache2Entry* e = m_freeList;
            m_freeList = e->m_next;
            e->Unlink();
            e->m_path[0] = L'\0';
            e->m_hash = 0;
            e->m_cachedSize = 0;
            e->m_fileSize = 0;
            e->m_subOffset = 0;
            e->m_blockStart = 0;
            e->m_blockCount = 0;
            e->m_state = 0;
            if (m_unusedList != NULL) {
                m_unusedList->InsertBefore(e);
            }
            m_unusedList = e;
        }

        if (m_isReadingDirect) {
            while (m_isReadingDirect) {
                lock.Unlock();
                Sleep(20);
                lock.Lock();
            }
            continue;
        }

        KtFsCache2Entry* active = m_activeEntry;
        if (active == NULL) {
            break;
        }
        HANDLE hEvent = CreateEventA(NULL, FALSE, FALSE, NULL);
        KtFsCache2WaitNode waitNode;
        waitNode.m_prev = NULL;
        waitNode.m_next = NULL;
        waitNode.m_eventPtr = &hEvent;
        KtFsCache2_PushWaitNode(active, &waitNode);
        lock.Unlock();
        WaitForSingleObject(*waitNode.m_eventPtr, INFINITE);
        lock.Lock();
        KtFsCache2_UnlinkWaitNode(active, &waitNode, true);
        CloseHandle(hEvent);
    }

    KtFsFileInfo info;
    if (m_core->GetFileInfoByHandle(m_cacheHandleVal, &info) != 0) {
        info.name[0] = '\0';
    }
    m_core->ForceClose(m_cacheHandleVal);
    m_cacheHandleVal = 0;
    m_totalBlocks = 0;
    if (info.name[0] != '\0') {
        lock.Unlock();
        m_core->DeleteFileA(info.name);
    }
    return 0;
}

// FUNCTION: KTGL 0x1402c5330
__declspec(noinline) int32_t KtFsCache2::OpenCacheFile(const char* path, uint64_t byteSize) {
    KtFsCache2AutoLock lock(this);
    if (!m_initialized || m_entries == NULL) {
        return -12;
    }
    if (m_cacheHandleVal != 0) {
        return -11;
    }
    m_totalBlocks = static_cast<int32_t>(byteSize >> 15);
    if (m_totalBlocks <= 0) {
        return -1;
    }
    int32_t ret = m_core->OpenA(path, 7, 2, reinterpret_cast<void**>(&m_cacheHandleVal), NULL, false);
    if (ret != 0) {
        return ret;
    }
    KtFsCache2Entry* span = m_unusedList;
    m_freeList = span;
    m_unusedList = span->m_next;
    span->Unlink();
    m_freeList->m_blockStart = 0;
    m_freeList->m_blockCount = m_totalBlocks;
    m_freeList->m_state = 1;
    return 0;
}

// FUNCTION: KTGL 0x1402c5460
__declspec(noinline) void* KtFsCache2::Shutdown() {
    EnterCriticalSection(&m_cs);
    void* mem = NULL;
    if (m_initialized) {
        void* tmp = m_entries;
        m_entries = NULL;
        m_initialized = false;
        m_totalBlocks = 0;
        m_maxEntries = 0;
        m_activeEntry = NULL;
        for (int32_t i = 0; i < 8; ++i) {
            m_queue[i] = NULL;
        }
        m_lruList = NULL;
        m_freeList = NULL;
        m_unusedList = NULL;
        mem = tmp;
    }
    LeaveCriticalSection(&m_cs);
    return mem;
}

// FUNCTION: KTGL 0x1402c5510
__declspec(noinline) void KtFsCache2::EndDirectRead() {
    EnterCriticalSection(&m_cs);
    if (m_initialized) {
        m_isReadingDirect = false;
    }
    LeaveCriticalSection(&m_cs);
}

__forceinline void KtFsCache2Entry_UnlinkInline(KtFsCache2Entry* self) {
    if (self->m_prev != NULL) {
        self->m_prev->m_next = self->m_next;
    }
    if (self->m_next != NULL) {
        self->m_next->m_prev = self->m_prev;
    }
    self->m_next = NULL;
    self->m_prev = NULL;
}

static __forceinline void KtFsCache2_DetachHead(KtFsCache2Entry*& head, KtFsCache2Entry* e) {
    if (head == e) {
        head = e->m_next;
    }
    KtFsCache2Entry_UnlinkInline(e);
}

// FUNCTION: KTGL 0x1402c5560
__declspec(noinline) void KtFsCache2::Update(KtFsDevice* device) {
    KtFsCache2AutoLock lock(this);
    if (m_entries == NULL) {
        return;
    }
    uint64_t val = m_cacheHandleVal;
    KtFsHandle* cacheHandle = KtFsDecodeHandle(val);
    if (cacheHandle == NULL || cacheHandle->GetHandleValue() != val) {
        return;
    }
    KtFsMount* mount = cacheHandle->GetMount();
    if (mount == NULL || mount->m_device != device) {
        return;
    }

    if (m_activeEntry != NULL) {
        int32_t err;
        int32_t state = cacheHandle->GetAsyncState(&err);
        if (state == 1) {
            switch (m_activeEntry->m_state) {
            case 3:
                *m_activeEntry->m_readActualPtr = m_activeEntry->m_readSize;
                break;
            case 4:
                m_activeEntry->m_cachedSize += static_cast<uint64_t>(static_cast<int64_t>(m_activeEntry->m_writeSize));
                break;
            }
            KtFsCache2_WakeWaiters(m_activeEntry);
            m_activeEntry->m_state = 2;
            if (m_lruList != NULL) {
                m_lruList->InsertBefore(m_activeEntry);
            }
            m_lruList = m_activeEntry;
            m_activeEntry = NULL;
        } else if (state != 8) {
            for (int32_t p = 0; p < 8; ++p) {
                if (m_queue[p] != NULL) {
                    if (p > cacheHandle->GetPriority()) {
                        cacheHandle->SetPriority(static_cast<uint32_t>(p));
                    }
                    break;
                }
            }
        }
    }

    if (m_activeEntry == NULL) {
        for (int32_t p = 0; p < 8; ++p) {
            KtFsCache2Entry* e = m_queue[p];
            while (e != NULL) {
                switch (e->m_state) {
                case 4: {
                    KtFsCache2_DetachHead(m_queue[p], e);
                    cacheHandle->SetPriority(static_cast<uint32_t>(p));
                    uint64_t actual;
                    int32_t rc = cacheHandle->RequestWrite(
                        (static_cast<uint64_t>(static_cast<int64_t>(e->m_blockStart)) << 15) + e->m_cachedSize,
                        e->m_writeBuf,
                        static_cast<uint64_t>(static_cast<int64_t>(e->m_writeSize)),
                        &actual,
                        true);
                    if (rc != 0) {
                        KtFsCache2_WakeWaiters(e);
                        if (m_lruList != NULL) {
                            KtFsCache2Entry* tail = m_lruList;
                            while (tail->m_next != NULL) {
                                tail = tail->m_next;
                            }
                            KtFsCache2Entry_InsertAfterInline(tail, e);
                        } else {
                            m_lruList = e;
                        }
                    } else {
                        if (e->m_writeSize > static_cast<int32_t>(actual)) {
                            e->m_writeSize = static_cast<int32_t>(actual);
                        }
                        m_activeEntry = e;
                    }
                    break;
                }
                case 3: {
                    KtFsCache2_DetachHead(m_queue[p], e);
                    cacheHandle->SetPriority(static_cast<uint32_t>(p));
                    uint64_t actual;
                    int32_t rc = cacheHandle->RequestRead(
                        (static_cast<uint64_t>(static_cast<int64_t>(e->m_blockStart)) << 15) + e->m_readOffset,
                        e->m_readBuf,
                        static_cast<uint64_t>(static_cast<int64_t>(e->m_readSize)),
                        &actual,
                        NULL);
                    if (rc != 0) {
                        *e->m_readActualPtr = 0;
                        KtFsCache2_WakeWaiters(e);
                        if (m_lruList != NULL) {
                            KtFsCache2Entry* tail = m_lruList;
                            while (tail->m_next != NULL) {
                                tail = tail->m_next;
                            }
                            KtFsCache2Entry_InsertAfterInline(tail, e);
                        } else {
                            m_lruList = e;
                        }
                    } else {
                        if (e->m_readSize > static_cast<int32_t>(actual)) {
                            e->m_readSize = static_cast<int32_t>(actual);
                        }
                        m_activeEntry = e;
                    }
                    break;
                }
                }
                if (m_activeEntry != NULL) {
                    break;
                }
                e = m_queue[p];
            }
            if (m_activeEntry != NULL) {
                break;
            }
        }
    }
}

// FUNCTION: KTGL 0x1402c5ae0
__declspec(noinline) void KtFsCache2::WaitPendingWrite(KtFsHandle* handle) {
    KtFsCache2WaitNode waitNode;
    EnterCriticalSection(&m_cs);
    if (m_initialized) {
        KtFsCache2Entry* entry = FindPendingWrite(handle->GetHandleValue());
        if (entry != NULL) {
            waitNode.m_prev = NULL;
            waitNode.m_next = NULL;
            waitNode.m_eventPtr = &handle->m_event2;
            ResetEvent(*waitNode.m_eventPtr);
            KtFsCache2_PushWaitNode(entry, &waitNode);
            LeaveCriticalSection(&m_cs);
            WaitForSingleObject(*waitNode.m_eventPtr, INFINITE);
            EnterCriticalSection(&m_cs);
            KtFsCache2_UnlinkWaitNode(entry, &waitNode, true);
        }
    }
    LeaveCriticalSection(&m_cs);
}

// ============================================================================
// Section 5: KtFsHandle & KtFsFileEntry (`0x1402c5c60 .. 0x1402c87af`)
// ============================================================================

// GLOBAL: KTGL 0x14068b6ec
static uint32_t g_ktglFsHandleSeq = 1;

// FUNCTION: KTGL 0x1402c5c60
int32_t KtFsHandle::Cancel() {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    switch (m_unk14) {
    case -1:
        ret = -14;
        break;
    case 0:
    case 1:
    case 8:
        ret = -9;
        break;
    default:
        m_unk14 = 7;
        ret = 0;
        break;
    }
    LeaveCriticalSection(&m_cs1);
    return ret;
}

// FUNCTION: KTGL 0x1402c5ce0
__declspec(noinline) void KtFsHandle::InsertQueueAfter(KtFsHandle* node) {
    KtFsHandle* cur = this;
    for (;;) {
        memcpy(&node->m_unk80, &cur, sizeof(cur));
        if (cur->m_unk88 == NULL) {
            break;
        }
        cur = static_cast<KtFsHandle*>(cur->m_unk88);
    }
    memcpy(&cur->m_unk88, &node, sizeof(node));
}

// FUNCTION: KTGL 0x1402c5d20
__declspec(noinline) void KtFsHandle::InsertMountAfter(KtFsHandle* node) {
    KtFsHandle* cur = this;
    for (;;) {
        memcpy(&node->m_unk90, &cur, sizeof(cur));
        if (cur->m_unk98 == NULL) {
            break;
        }
        cur = static_cast<KtFsHandle*>(cur->m_unk98);
    }
    memcpy(&cur->m_unk98, &node, sizeof(node));
}

// FUNCTION: KTGL 0x1402c5d60
void KtFsHandle::ClearFields() {
    memset(m_unk28, 0, sizeof(m_unk28));
    m_handleValue = 0;
    m_unk10 = -1;
    m_unk78 = 0;
    m_unk14 = 0;
    m_priority = 2;
}

// FUNCTION: KTGL 0x1402c5da0
int32_t KtFsHandle::RequestClose(uint64_t* outVal) {
    KtFsManualLock lock(&m_cs1);
    switch (m_unk14) {
    case -1:
        return -14;
    case 0:
        *outVal = 0;
        return 0;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return -8;
    default:
        break;
    }
    int32_t ret;
    if (m_unk10 == 0 || m_unk10 == 2) {
        KtFsFileEntry* fe = KtH_File(this);
        EnterCriticalSection(&fe->m_cs);
        if (fe->m_unk8F0 > 1) {
            --fe->m_unk8F0;
            LeaveCriticalSection(&fe->m_cs);
            KtFsMount* m = static_cast<KtFsMount*>(m_unk18);
            m_unk14 = 3;
            if (m != NULL) {
                EnterCriticalSection(&m->m_cs);
                static_cast<KtFsMount*>(m_unk18)->DetachHandle(this);
                LeaveCriticalSection(&m->m_cs);
            }
            ClearFields();
            SetEvent(m_event1);
            *outVal = 0;
            ret = 0;
        } else {
            LeaveCriticalSection(&fe->m_cs);
            m_unk14 = 3;
            KtFsDevice* dev = static_cast<KtFsMount*>(m_unk18)->m_device;
            if (reinterpret_cast<uint64_t>(dev->m_unk1280) > 0) {
                ResetEvent(m_event1);
                lock.Unlock();
                if (!dev->EnqueueHandle(this)) {
                    lock.Lock();
                    SetEvent(m_event1);
                    m_unk78 = -14;
                    m_unk14 = 8;
                    ret = -14;
                } else {
                    *outVal = m_handleValue;
                    ret = 0;
                }
            } else {
                LeaveCriticalSection(&m_cs1);
                dev->ExecClose(this);
                EnterCriticalSection(&m_cs1);
                KtFsFileEntry* f2 = KtH_File(this);
                if (f2 != NULL) {
                    f2->Release();
                    KtH_File(this) = NULL;
                }
                KtFsMount* m = static_cast<KtFsMount*>(m_unk18);
                if (m != NULL) {
                    EnterCriticalSection(&m->m_cs);
                    static_cast<KtFsMount*>(m_unk18)->DetachHandle(this);
                    LeaveCriticalSection(&m->m_cs);
                }
                ClearFields();
                SetEvent(m_event1);
                *outVal = 0;
                return 0;
            }
        }
    } else {
        ret = -18;
    }
    return ret;
}

// FUNCTION: KTGL 0x1402c60c0
int32_t KtFsHandle::RequestCloseDir(uint64_t* outVal) {
    KtFsManualLock lock(&m_cs1);
    switch (m_unk14) {
    case -1:
        return -14;
    case 0:
        *outVal = 0;
        return 0;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        return -8;
    default:
        break;
    }
    if (m_unk10 == 1) {
        KtFsMount* m = static_cast<KtFsMount*>(m_unk18);
        if (m != NULL) {
            m_unk14 = 3;
            KtFsDevice* dev = m->m_device;
            if (reinterpret_cast<uint64_t>(dev->m_unk1280) > 0) {
                ResetEvent(m_event1);
                lock.Unlock();
                if (!dev->EnqueueHandle(this)) {
                    lock.Lock();
                    SetEvent(m_event1);
                    m_unk14 = 8;
                    m_unk78 = -14;
                    return -14;
                }
                *outVal = m_handleValue;
                return 0;
            }
            LeaveCriticalSection(&m_cs1);
            dev->ExecClose(this);
            EnterCriticalSection(&m_cs1);
            KtFsMount* m2 = static_cast<KtFsMount*>(m_unk18);
            EnterCriticalSection(&m2->m_cs);
            static_cast<KtFsMount*>(m_unk18)->DetachHandle(this);
            LeaveCriticalSection(&m2->m_cs);
        }
        KtFsFileEntry* fe = KtH_File(this);
        if (fe != NULL) {
            fe->Release();
            KtH_File(this) = NULL;
        }
        ClearFields();
        SetEvent(m_event1);
        *outVal = 0;
    } else {
        return -18;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402c6300
__declspec(noinline) void KtFsHandle::UnlinkQueue() {
    if (m_unk80 != NULL) {
        static_cast<KtFsHandle*>(m_unk80)->m_unk88 = m_unk88;
    }
    if (m_unk88 != NULL) {
        static_cast<KtFsHandle*>(m_unk88)->m_unk80 = m_unk80;
    }
    m_unk88 = NULL;
    m_unk80 = NULL;
}

// FUNCTION: KTGL 0x1402c6360
__declspec(noinline) void KtFsHandle::UnlinkMount() {
    if (m_unk90 != NULL) {
        static_cast<KtFsHandle*>(m_unk90)->m_unk98 = m_unk98;
    }
    if (m_unk98 != NULL) {
        static_cast<KtFsHandle*>(m_unk98)->m_unk90 = m_unk90;
    }
    m_unk98 = NULL;
    m_unk90 = NULL;
}

// FUNCTION: KTGL 0x1402c63c0
int32_t KtFsHandle::RequestFindFirst(void* findData) {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    switch (m_unk14) {
    case 0:
        if (m_handleValue != 0) {
            break;
        }
    case -1:
        ret = -14;
        goto unlock;
    case 1:
        ret = -11;
        goto unlock;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        ret = -8;
        goto unlock;
    case 8:
        goto err_18;
    }
    {
        KtFsDevice* dev = static_cast<KtFsMount*>(m_unk18)->m_device;
        if (m_unk10 == 1) {
            m_reqBuf = findData;
            m_unk14 = 2;
            ResetEvent(m_event1);
            LeaveCriticalSection(&m_cs1);
            if (!dev->EnqueueHandle(this)) {
                EnterCriticalSection(&m_cs1);
                SetEvent(m_event1);
                ret = -14;
                m_unk14 = 8;
                m_unk78 = -14;
                goto unlock;
            }
            return 0;
        }
    }
err_18:
    ret = -18;
unlock:
    LeaveCriticalSection(&m_cs1);
    return ret;
}

// FUNCTION: KTGL 0x1402c6540
int32_t KtFsHandle::FindFirstVirtual(void* findData, KtFsMount* mountList) {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    switch (m_unk14) {
    case 0:
        if (m_handleValue != 0 && m_unk18 == NULL) {
            break;
        }
    case -1:
        ret = -14;
        goto unlock;
    case 1:
        ret = -11;
        goto unlock;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        ret = -8;
        goto unlock;
    case 8:
        goto err_18;
    }
    if (m_unk10 == 1) {
        KtFsMount* m = mountList;
        while (m != NULL) {
            if (KtFsWildcardMatchW(m->m_mountName + 1, KtH_File(this)->m_path + 1)) {
                KtFsFileInfo* info = static_cast<KtFsFileInfo*>(findData);
                memset(info, 0, sizeof(KtFsFileInfo));
                info->type = 2;
                info->attr = 0;
                wchar_t wbuf[0x400];
                swprintf_s(wbuf, 0x400, L"%s", m->m_mountName);
                ret = 0;
                if (WideCharToMultiByte(g_ktglFsCodePage, 0, wbuf, -1, info->name, 0x400, NULL, NULL) == 0) {
                    ret = -15;
                } else {
                    m_unk14 = 1;
                    KtH_VirtMount(this) = m;
                }
                goto unlock;
            }
            m = m->m_next;
        }
        ret = -24;
        goto unlock;
    }
err_18:
    ret = -18;
unlock:
    LeaveCriticalSection(&m_cs1);
    return ret;
}

// FUNCTION: KTGL 0x1402c6740
int32_t KtFsHandle::RequestFindNext(void* findData) {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    switch (m_unk14) {
    case -1:
        ret = -14;
        break;
    case 0:
        ret = -19;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        ret = -8;
        break;
    case 8:
        ret = m_unk78;
        break;
    default:
        if (m_unk10 == 1) {
            m_reqBuf = findData;
            m_unk14 = 4;
            ResetEvent(m_event1);
            KtFsDevice* dev = static_cast<KtFsMount*>(m_unk18)->m_device;
            LeaveCriticalSection(&m_cs1);
            if (!dev->EnqueueHandle(this)) {
                EnterCriticalSection(&m_cs1);
                SetEvent(m_event1);
                ret = -14;
                m_unk14 = 8;
                m_unk78 = -14;
                break;
            }
            return 0;
        } else {
            ret = -18;
        }
        break;
    }
    LeaveCriticalSection(&m_cs1);
    return ret;
}

// FUNCTION: KTGL 0x1402c6890
int32_t KtFsHandle::FindNextVirtual(void* findData, KtFsMount* mountList) {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    switch (m_unk14) {
    case 0:
        ret = -19;
        goto unlock;
    case 8:
        ret = m_unk78;
        goto unlock;
    case 1:
        if (m_unk18 == NULL) {
            break;
        }
    case -1:
        ret = -14;
        goto unlock;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        ret = -8;
        goto unlock;
    }
    if (m_unk10 == 1) {
        KtFsMount* m = mountList;
        while (m != NULL) {
            bool found = (m == KtH_VirtMount(this));
            m = m->m_next;
            if (found) {
                goto found_cur;
            }
        }
        ret = -24;
        goto unlock;

    found_cur:
        while (m != NULL) {
            KtFsFileEntry* fe = KtH_File(this);
            EnterCriticalSection(&fe->m_cs);
            if (KtFsWildcardMatchW(m->m_mountName + 1, KtH_File(this)->m_path + 1)) {
                KtFsFileInfo* info = static_cast<KtFsFileInfo*>(findData);
                memset(info, 0, sizeof(KtFsFileInfo));
                info->type = 2;
                info->attr = 0;
                wchar_t wbuf[0x400];
                swprintf_s(wbuf, 0x400, L"%s", m->m_mountName);
                ret = 0;
                if (WideCharToMultiByte(g_ktglFsCodePage, 0, wbuf, -1, info->name, 0x400, NULL, NULL) == 0) {
                    ret = -15;
                } else {
                    KtH_VirtMount(this) = m;
                }
                LeaveCriticalSection(&fe->m_cs);
                goto unlock;
            }
            LeaveCriticalSection(&fe->m_cs);
            m = m->m_next;
        }
        ret = -24;
        goto unlock;
    }
    ret = -18;
unlock:
    LeaveCriticalSection(&m_cs1);
    return ret;
}

// FUNCTION: KTGL 0x1402c6b00
int32_t KtFsHandle::RequestFlush() {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    switch (m_unk14) {
    case -1:
        ret = -14;
        goto unlock;
    case 0:
        ret = -19;
        goto unlock;
    case 8:
        ret = m_unk78;
        goto unlock;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
        ret = -8;
        goto unlock;
    case 6:
        ret = 0;
        goto unlock;
    case 1:
        break;
    }
    if (m_unk10 != 0 && m_unk10 != 2) {
        ret = -18;
        goto unlock;
    }
    if ((KtH_Flags(this) & 3) >= 2) {
        m_unk14 = 6;
        ResetEvent(m_event1);
        KtFsDevice* dev = static_cast<KtFsMount*>(m_unk18)->m_device;
        LeaveCriticalSection(&m_cs1);
        if (!dev->EnqueueHandle(this)) {
            EnterCriticalSection(&m_cs1);
            SetEvent(m_event1);
            ret = -14;
            m_unk14 = 8;
            m_unk78 = -14;
            goto unlock;
        }
        ret = 0;
        goto done;
    }
    ret = -23;
unlock:
    LeaveCriticalSection(&m_cs1);
done:
    return ret;
}

// FUNCTION: KTGL 0x1402c6cb0
__declspec(noinline) uint64_t KtFsHandle::GetHandleValue() {
    EnterCriticalSection(&m_cs1);
    uint64_t val = m_handleValue;
    LeaveCriticalSection(&m_cs1);
    return val;
}

// FUNCTION: KTGL 0x1402c6d00
__declspec(noinline) int32_t KtFsHandle::GetFileInfo(KtFsFileInfo* outInfo) {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    if (m_unk10 == 0) {
        memset(outInfo, 0, sizeof(KtFsFileInfo));
        outInfo->type = 1;
        ret = 0;
        outInfo->attr = KtH_File(this)->m_mediaType;
        outInfo->size = KtH_Size(this);
        outInfo->createTime = KtH_File(this)->m_createTime;
        outInfo->accessTime = KtH_File(this)->m_accessTime;
        outInfo->writeTime = KtH_File(this)->m_writeTime;
        if (KtH_IsSub(this) != 0) {
            strcpy_s(outInfo->name, 0x400, "");
        } else {
            wchar_t wbuf[0x400];
            swprintf_s(wbuf, 0x400, L"%s%s", static_cast<KtFsMount*>(m_unk18)->m_mountName, KtH_File(this)->m_path);
            if (WideCharToMultiByte(g_ktglFsCodePage, 0, wbuf, -1, outInfo->name, 0x400, NULL, NULL) == 0) {
                ret = -15;
            }
        }
    } else if (m_unk10 == 2) {
        memset(outInfo, 0, sizeof(KtFsFileInfo));
        outInfo->type = 1;
        ret = 0;
        outInfo->attr = KtH_File(this)->m_mediaType;
        outInfo->size = KtH_Size(this);
        outInfo->createTime = KtH_File(this)->m_createTime;
        outInfo->accessTime = KtH_File(this)->m_accessTime;
        outInfo->writeTime = KtH_File(this)->m_writeTime;
        if (KtH_IsSub(this) != 0) {
            strcpy_s(outInfo->name, 0x400, "");
        } else {
            wchar_t wbuf[0x400];
            wcscpy_s(wbuf, 0x400, KtH_File(this)->m_path);
            if (WideCharToMultiByte(g_ktglFsCodePage, 0, wbuf, -1, outInfo->name, 0x400, NULL, NULL) == 0) {
                ret = -15;
            }
        }
    } else {
        ret = -18;
    }
    LeaveCriticalSection(&m_cs1);
    return ret;
}

// FUNCTION: KTGL 0x1402c6f50
__declspec(noinline) uint64_t KtFsHandle::GetFileSize() {
    EnterCriticalSection(&m_cs1);
    uint64_t sz;
    int32_t t = m_unk10;
    if (t == 0) {
        if (m_unk14 != 5) {
            sz = KtH_Size(this);
        } else {
            uint64_t endPos = m_reqSize + KtH_Pos(this);
            uint64_t cur = KtH_Size(this);
            sz = (endPos > cur) ? endPos : cur;
        }
    } else if (t == 2) {
        if (m_unk14 != 5) {
            sz = KtH_Size(this);
        } else {
            uint64_t endPos = m_reqSize + KtH_Pos(this);
            uint64_t cur = KtH_Size(this);
            sz = (endPos > cur) ? endPos : cur;
        }
    } else {
        sz = 0;
    }
    LeaveCriticalSection(&m_cs1);
    return sz;
}

// FUNCTION: KTGL 0x1402c6fd0
__declspec(noinline) uint32_t KtFsHandle::GetOpenFlags() {
    EnterCriticalSection(&m_cs1);
    uint32_t fl = KtH_Flags(this);
    LeaveCriticalSection(&m_cs1);
    return fl;
}

// FUNCTION: KTGL 0x1402c7020
__declspec(noinline) uint64_t KtFsHandle::GetZeroLocked() {
    EnterCriticalSection(&m_cs1);
    LeaveCriticalSection(&m_cs1);
    return 0;
}

// FUNCTION: KTGL 0x1402c7050
__declspec(noinline) KtFsMount* KtFsHandle::GetMount() {
    EnterCriticalSection(&m_cs1);
    KtFsMount* m = static_cast<KtFsMount*>(m_unk18);
    LeaveCriticalSection(&m_cs1);
    return m;
}

// FUNCTION: KTGL 0x1402c70a0
__declspec(noinline) uint64_t KtFsHandle::GetPositionNoLock() {
    int32_t t = m_unk10;
    if (t == 0) {
        return KtH_Pos(this);
    }
    if (t == 2) {
        return KtH_Pos(this);
    }
    return 0;
}

// FUNCTION: KTGL 0x1402c70c0
__declspec(noinline) uint64_t KtFsHandle::GetPosition() {
    EnterCriticalSection(&m_cs1);
    uint64_t pos;
    int32_t t = m_unk10;
    if (t == 0) {
        switch (m_unk14) {
        case 4:
            pos = m_reqSize + KtH_Pos(this);
            break;
        case 5:
            pos = m_reqSize + KtH_Pos(this);
            break;
        default:
            pos = KtH_Pos(this);
            break;
        }
    } else if (t == 2) {
        switch (m_unk14) {
        case 4:
            pos = m_reqSize + KtH_Pos(this);
            break;
        case 5:
            pos = m_reqSize + KtH_Pos(this);
            break;
        default:
            pos = KtH_Pos(this);
            break;
        }
    } else {
        pos = 0;
    }
    LeaveCriticalSection(&m_cs1);
    return pos;
}

// FUNCTION: KTGL 0x1402c7150
__declspec(noinline) int32_t KtFsHandle::GetPriority() {
    EnterCriticalSection(&m_cs1);
    int32_t p = m_priority;
    LeaveCriticalSection(&m_cs1);
    return p;
}

// FUNCTION: KTGL 0x1402c71a0
__declspec(noinline) int32_t KtFsHandle::GetAsyncState(int32_t* outErr) {
    EnterCriticalSection(&m_cs1);
    if (outErr != NULL && m_unk14 == 8) {
        *outErr = m_unk78;
    }
    int32_t st = m_unk14;
    LeaveCriticalSection(&m_cs1);
    return st;
}

// FUNCTION: KTGL 0x1402c7210
int32_t KtFsHandle::BindFile(KtFsFileEntry* file, uint32_t prio) {
    KtFsHandleAutoLock hLock(this);
    if (m_handleValue != 0) {
        return -14;
    }
    KtFsFileEntryAutoLock feLock(file);
    if (file->m_state != 2 || file->m_unk8F0 > 1) {
        return -14;
    }
    KtFsMount* m = static_cast<KtFsMount*>(file->m_unk8E8);
    if (m != NULL) {
        KtFsMountAutoLock mLock(m);
        if (!m->AttachHandle(this)) {
            return -14;
        }
    }
    memset(m_unk28, 0, sizeof(m_unk28));
    KtH_File(this) = file;
    m_priority = static_cast<int32_t>(prio);
    m_unk10 = 1;
    m_unk14 = 0;
    m_unk78 = 0;
    uint64_t val;
    do {
        val = (g_ktglFsHandleSeq++ & 0x1F) | (reinterpret_cast<uintptr_t>(this) << 3);
    } while (val == 0);
    m_handleValue = val;
    SetEvent(m_event1);
    return 0;
}

// FUNCTION: KTGL 0x1402c7390
int32_t KtFsFileEntry::OpenForFind(KtFsMount* mount, const wchar_t* path) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_unk8F0 > 0) {
        ret = -14;
    } else {
        memset(&m_openFlags, 0, 0x810);
        m_winHandle = INVALID_HANDLE_VALUE;
        wcscpy_s(m_path, 0x400, path);
        m_unk8E8 = mount;
        m_state = 2;
        m_unk8F0 = 1;
        ret = 0;
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402c7440
__declspec(noinline) int32_t KtFsHandle::BindOpenFile(KtFsFileEntry* file, uint32_t flags, uint32_t prio) {
    KtFsHandleAutoLock hLock(this);
    if (m_handleValue != 0) {
        return -14;
    }
    KtFsFileEntryAutoLock feLock(file);
    if (file->m_state != 1 || file->m_unk8F0 > 1) {
        return -14;
    }
    KtFsMount* m = static_cast<KtFsMount*>(file->m_unk8E8);
    {
        KtFsMountAutoLock mLock(m);
        if (!m->AttachHandle(this)) {
            return -14;
        }
    }
    memset(m_unk28, 0, sizeof(m_unk28));
    KtH_Flags(this) = flags;
    KtH_File(this) = file;
    KtH_SubOffset(this) = 0;
    KtH_Size(this) = 0;
    KtH_Pos(this) = 0;
    KtH_IsSub(this) = 0;
    m_priority = static_cast<int32_t>(prio);
    m_unk10 = 0;
    m_unk14 = 0;
    m_unk78 = 0;
    uint64_t val;
    do {
        val = (g_ktglFsHandleSeq++ & 0x1F) | (reinterpret_cast<uintptr_t>(this) << 3);
    } while (val == 0);
    m_handleValue = val;
    SetEvent(m_event1);
    return 0;
}

// FUNCTION: KTGL 0x1402c75d0
__declspec(noinline) int32_t KtFsFileEntry::OpenForFile(KtFsMount* mount, const wchar_t* path, uint32_t flags, void* /*unused*/) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_unk8F0 > 0) {
        ret = -14;
    } else {
        KtFsDevice* dev = mount->m_device;
        memset(&m_openFlags, 0, 0x840);
        m_openFlags = flags;
        m_winHandle = INVALID_HANDLE_VALUE;
        wcscpy_s(m_path, 0x400, path);
        m_mediaType = dev->GetMediaType();
        m_unk8E8 = mount;
        m_state = 1;
        m_unk8F0 = 1;
        ret = 0;
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402c76c0
__declspec(noinline) int32_t KtFsHandle::BindSubFile(KtFsHandle* parent, uint64_t offset, uint64_t size,
                                uint32_t flags, uint32_t prio) {
    KtFsHandleAutoLock hLock(this);
    if (m_handleValue != 0) {
        return -14;
    }
    KtFsHandleAutoLock parentLock(parent);
    if (parent->m_unk10 == 0) {
        KtFsFileEntry* fe = KtH_File(parent);
        if (fe == NULL) {
            return -1;
        }
        KtFsFileEntryAutoLock feLock(fe);
        if (fe->m_state != 1 || fe->m_winHandle == INVALID_HANDLE_VALUE) {
            return -1;
        }
        if (KtH_IsSub(parent) != 0) {
            if (offset + size > KtH_Size(parent)) {
                return -1;
            }
            offset += KtH_SubOffset(parent);
        }
        if (offset >= fe->m_fileSize || offset + size > fe->m_fileSize) {
            return -1;
        }
        if ((flags & 3) != 1) {
            if ((flags & 3) > 1) {
                return -23;
            }
            return -1;
        }
        if ((fe->m_openFlags & 3) != 1) {
            return -22;
        }
        flags &= ~0xEu;
        KtFsMount* m = static_cast<KtFsMount*>(fe->m_unk8E8);
        {
            KtFsMountAutoLock mLock(m);
            if (!static_cast<KtFsMount*>(fe->m_unk8E8)->AttachHandle(this)) {
                return -14;
            }
        }
        memset(m_unk28, 0, sizeof(m_unk28));
        m_priority = static_cast<int32_t>(prio);
        KtH_Flags(this) = flags;
        KtH_File(this) = fe;
        KtH_SubOffset(this) = offset;
        KtH_Size(this) = size;
        KtH_Pos(this) = 0;
        KtH_IsSub(this) = 1;
        m_unk10 = 0;
        m_unk78 = 0;
        m_unk14 = 1;
        ++fe->m_unk8F0;
        uint64_t val;
        do {
            val = (g_ktglFsHandleSeq++ & 0x1F) | (reinterpret_cast<uintptr_t>(this) << 3);
        } while (val == 0);
        m_handleValue = val;
        SetEvent(m_event1);
        return 0;
    } else if (parent->m_unk10 == 2) {
        KtFsFileEntry* fe = KtH_File(parent);
        if (fe == NULL) {
            return -1;
        }
        KtFsFileEntryAutoLock feLock(fe);
        if (fe->m_state != 3) {
            return -1;
        }
        if (KtH_IsSub(parent) != 0) {
            if (offset + size > KtH_Size(parent)) {
                return -1;
            }
            offset += KtH_SubOffset(parent);
        }
        if (offset >= fe->m_fileSize || offset + size > fe->m_fileSize) {
            return -1;
        }
        if ((flags & 3) != 1) {
            if ((flags & 3) > 1) {
                return -23;
            }
            return -1;
        }
        if ((fe->m_openFlags & 3) != 1) {
            return -22;
        }
        flags &= ~0xEu;
        KtFsMount* m = static_cast<KtFsMount*>(fe->m_unk8E8);
        {
            KtFsMountAutoLock mLock(m);
            if (!static_cast<KtFsMount*>(fe->m_unk8E8)->AttachHandle(this)) {
                return -14;
            }
        }
        memset(m_unk28, 0, sizeof(m_unk28));
        m_priority = static_cast<int32_t>(prio);
        KtH_Flags(this) = flags;
        KtH_File(this) = fe;
        KtH_SubOffset(this) = offset;
        KtH_Size(this) = size;
        KtH_Pos(this) = 0;
        KtH_IsSub(this) = 1;
        m_unk10 = 2;
        m_unk78 = 0;
        m_unk14 = 1;
        ++fe->m_unk8F0;
        uint64_t val;
        do {
            val = (g_ktglFsHandleSeq++ & 0x1F) | (reinterpret_cast<uintptr_t>(this) << 3);
        } while (val == 0);
        m_handleValue = val;
        SetEvent(m_event1);
        return 0;
    }
    return -1;
}

// FUNCTION: KTGL 0x1402c7ad0
__declspec(noinline) int32_t KtFsHandle::BindCustomFile(KtFsFileEntry* file, uint32_t flags, uint32_t prio) {
    KtFsHandleAutoLock hLock(this);
    if (m_handleValue != 0) {
        return -14;
    }
    KtFsFileEntryAutoLock feLock(file);
    if (file->m_state != 3 || file->m_unk8F0 > 1) {
        return -14;
    }
    KtFsMount* m = static_cast<KtFsMount*>(file->m_unk8E8);
    {
        KtFsMountAutoLock mLock(m);
        if (!m->AttachHandle(this)) {
            return -14;
        }
    }
    memset(m_unk28, 0, sizeof(m_unk28));
    KtH_Flags(this) = flags;
    KtH_File(this) = file;
    KtH_SubOffset(this) = 0;
    KtH_Size(this) = 0;
    KtH_Pos(this) = 0;
    KtH_IsSub(this) = 0;
    m_priority = static_cast<int32_t>(prio);
    m_unk10 = 2;
    m_unk14 = 0;
    m_unk78 = 0;
    uint64_t val;
    do {
        val = (g_ktglFsHandleSeq++ & 0x1F) | (reinterpret_cast<uintptr_t>(this) << 3);
    } while (val == 0);
    m_handleValue = val;
    SetEvent(m_event1);
    return 0;
}

// FUNCTION: KTGL 0x1402c7c60
__declspec(noinline) int32_t KtFsFileEntry::OpenCustom(KtFsMount* mount, const wchar_t* path, uint32_t flags,
                                  const KtFsCustomOps* ops, void* ctx) {
    EnterCriticalSection(&m_cs);
    int32_t ret;
    if (m_unk8F0 > 0) {
        ret = -14;
    } else {
        memset(&m_openFlags, 0, 0x8B8);
        m_openFlags = flags;
        m_winHandle = INVALID_HANDLE_VALUE;
        wcscpy_s(m_path, 0x400, path);
        m_unk860 = 0;
        m_customOps = *ops;
        m_customCtx = ctx;
        m_unk8E8 = mount;
        m_state = 3;
        m_unk8F0 = 1;
        ret = 0;
    }
    LeaveCriticalSection(&m_cs);
    return ret;
}

// FUNCTION: KTGL 0x1402c7dc0
__declspec(noinline) bool KtFsFileEntry::IsInUse() {
    EnterCriticalSection(&m_cs);
    bool inUse = (m_unk8F0 > 0);
    LeaveCriticalSection(&m_cs);
    return inUse;
}

// FUNCTION: KTGL 0x1402c7e10
__declspec(noinline) int32_t KtFsHandle::RequestOpen() {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    switch (m_unk14) {
    case 0:
        if (m_handleValue != 0) {
            break;
        }
    case -1:
        ret = -14;
        goto unlock;
    case 1:
        ret = -11;
        goto unlock;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        ret = -8;
        goto unlock;
    case 8:
        goto err_18;
    }
    {
        KtFsDevice* dev = static_cast<KtFsMount*>(m_unk18)->m_device;
        if (m_unk10 == 0) {
            uint32_t mode = KtH_Flags(this) & 3;
            if (mode == 1) {
                goto queue_open;
            }
            if (mode > 1) {
                if (reinterpret_cast<uint64_t>(dev->m_unk1280) > 0) {
                    goto queue_open;
                }
                ret = -23;
                goto unlock;
            }
            ret = -1;
            goto unlock;
        }
        if (m_unk10 == 2) {
        queue_open:
            m_unk14 = 2;
            ResetEvent(m_event1);
            LeaveCriticalSection(&m_cs1);
            if (!dev->EnqueueHandle(this)) {
                EnterCriticalSection(&m_cs1);
                SetEvent(m_event1);
                ret = -14;
                m_unk14 = 8;
                m_unk78 = -14;
                goto unlock;
            }
            return 0;
        }
    }
err_18:
    ret = -18;
unlock:
    LeaveCriticalSection(&m_cs1);
    return ret;
}

// FUNCTION: KTGL 0x1402c7fc0
__declspec(noinline) int32_t KtFsHandle::RequestRead(uint64_t offset, void* dst, uint64_t size,
                                uint64_t* outRead, KtFsDevice* overrideDev) {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    switch (m_unk14) {
    case -1:
        ret = -14;
        break;
    case 0:
        ret = -19;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        ret = -8;
        break;
    case 8:
        ret = m_unk78;
        break;
    default:
        if (m_unk10 == 0) {
            switch (KtH_Flags(this) & 3) {
            case 1:
                if (offset == ~0ULL) {
                    offset = KtH_Pos(this);
                }
                if (offset + size > KtH_Size(this)) {
                    size = KtH_Size(this) - offset;
                }
                m_reqUseCache = (overrideDev != NULL) ? 1 : 0;
                goto queue_read;
            case 3:
                if (offset == ~0ULL) {
                    offset = KtH_Pos(this);
                }
                if (offset + size > KtH_Size(this)) {
                    size = KtH_Size(this) - offset;
                }
                m_reqUseCache = (overrideDev != NULL) ? 1 : 0;
                goto queue_read;
            default:
                ret = -22;
                goto unlock_read;
            }
        } else if (m_unk10 == 2) {
            switch (KtH_Flags(this) & 3) {
            case 1:
                break;
            case 3:
                break;
            default:
                ret = -22;
                goto unlock_read;
            }
            if (offset == ~0ULL) {
                offset = KtH_Pos(this);
            }
            uint64_t fsz = KtH_Size(this);
            if (offset + size > fsz) {
                size = fsz - offset;
            }
            m_reqUseCache = 0;
            goto queue_read;
        }
        ret = -18;
        break;
    }
unlock_read:
    LeaveCriticalSection(&m_cs1);
    return ret;

queue_read:
    m_reqOffset = offset;
    m_reqSize = size;
    m_reqBuf = dst;
    m_unk14 = 4;
    ResetEvent(m_event1);
    KtFsDevice* dev = overrideDev;
    if (dev == NULL) {
        dev = static_cast<KtFsMount*>(m_unk18)->m_device;
    }
    LeaveCriticalSection(&m_cs1);
    if (!dev->EnqueueHandle(this)) {
        EnterCriticalSection(&m_cs1);
        SetEvent(m_event1);
        m_unk14 = 8;
        m_unk78 = -14;
        LeaveCriticalSection(&m_cs1);
        return -14;
    }
    if (outRead != NULL) {
        *outRead = size;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402c81e0
__declspec(noinline) void KtFsFileEntry::Release() {
    EnterCriticalSection(&m_cs);
    --m_unk8F0;
    if (m_unk8F0 <= 0) {
        m_state = 0;
        memset(&m_openFlags, 0, 0x8B8);
        m_winHandle = INVALID_HANDLE_VALUE;
        m_unk8E8 = NULL;
    }
    LeaveCriticalSection(&m_cs);
}

// FUNCTION: KTGL 0x1402c8250
__declspec(noinline) int32_t KtFsHandle::ClearError() {
    EnterCriticalSection(&m_cs1);
    if (m_unk14 == 8) {
        m_unk14 = 1;
    }
    LeaveCriticalSection(&m_cs1);
    return 0;
}

// FUNCTION: KTGL 0x1402c82b0
__declspec(noinline) int32_t KtFsHandle::Seek(int64_t offset, uint32_t origin, uint64_t* outPos, bool allowPastEnd) {
    KtFsHandleAutoLock lock(this);
    switch (m_unk14) {
    case -1:
        return -14;
    case 0:
        return -19;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
        return -8;
    case 8:
        return m_unk78;
    case 1:
    case 6:
    default:
        break;
    }
    if (m_unk10 == 0) {
        int64_t newPos = offset;
        switch (origin) {
        case 0:
            break;
        case 1:
            newPos += static_cast<int64_t>(KtH_Pos(this));
            break;
        case 2:
            newPos += static_cast<int64_t>(KtH_Size(this));
            break;
        default:
            return -1;
        }
        if (newPos < 0) {
            newPos = 0;
        } else if (!allowPastEnd) {
            int64_t fsz = static_cast<int64_t>(KtH_Size(this));
            if (newPos > fsz) {
                newPos = fsz;
            }
        }
        KtH_Pos(this) = static_cast<uint64_t>(newPos);
        if (outPos != NULL) {
            *outPos = static_cast<uint64_t>(newPos);
        }
        return 0;
    } else if (m_unk10 == 2) {
        int64_t newPos = offset;
        switch (origin) {
        case 0:
            break;
        case 1:
            newPos += static_cast<int64_t>(KtH_Pos(this));
            break;
        case 2:
            newPos += static_cast<int64_t>(KtH_Size(this));
            break;
        default:
            return -1;
        }
        if (newPos < 0) {
            newPos = 0;
        } else if (!allowPastEnd) {
            int64_t fsz = static_cast<int64_t>(KtH_Size(this));
            if (newPos > fsz) {
                newPos = fsz;
            }
        }
        KtH_Pos(this) = static_cast<uint64_t>(newPos);
        if (outPos != NULL) {
            *outPos = static_cast<uint64_t>(newPos);
        }
        return 0;
    }
    return -18;
}

// FUNCTION: KTGL 0x1402c8430
__declspec(noinline) int32_t KtFsHandle::SetPriority(uint32_t prio) {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    switch (m_unk14) {
    case -1:
        ret = -14;
        break;
    case 0:
        ret = -19;
        break;
    default:
        m_priority = static_cast<int32_t>(prio);
        ret = 0;
        break;
    }
    LeaveCriticalSection(&m_cs1);
    return ret;
}

// FUNCTION: KTGL 0x1402c84b0
__declspec(noinline) int32_t KtFsHandle::Reset(bool alreadyLocked) {
    KtFsManualLock lock(&m_cs1, !alreadyLocked);
    if (m_handleValue != 0) {
        if (((m_unk14 - 1) & ~7) == 0 && m_unk14 != 2) {
            m_unk14 = 3;
            lock.Unlock();
            static_cast<KtFsMount*>(m_unk18)->m_device->ExecClose(this);
            lock.Lock();
        }
        KtFsMount* m = static_cast<KtFsMount*>(m_unk18);
        if (m != NULL) {
            EnterCriticalSection(&m->m_cs);
            static_cast<KtFsMount*>(m_unk18)->DetachHandle(this);
            LeaveCriticalSection(&m->m_cs);
        }
        KtFsFileEntry* fe = KtH_File(this);
        if (fe != NULL) {
            fe->Release();
            KtH_File(this) = NULL;
        }
        ClearFields();
        SetEvent(m_event1);
    }
    return 0;
}

// FUNCTION: KTGL 0x1402c8620
__declspec(noinline) void KtFsHandle::WaitComplete() {
    WaitForSingleObject(m_event1, INFINITE);
}

// FUNCTION: KTGL 0x1402c8640
__declspec(noinline) int32_t KtFsHandle::RequestWrite(uint64_t offset, const void* src, uint64_t size,
                                 uint64_t* outWritten, bool allowPastEnd) {
    EnterCriticalSection(&m_cs1);
    int32_t ret;
    switch (m_unk14) {
    case -1:
        ret = -14;
        break;
    case 0:
        ret = -19;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        ret = -8;
        break;
    case 8:
        ret = m_unk78;
        break;
    default:
        if (m_unk10 == 0) {
            if ((KtH_Flags(this) & 3) < 2) {
                ret = -23;
                break;
            }
        } else if (m_unk10 == 2) {
            if ((KtH_Flags(this) & 3) <= 1) {
                ret = -23;
                break;
            }
        } else {
            ret = -18;
            break;
        }
        if (offset == ~0ULL) {
            offset = KtH_Pos(this);
        } else if (!allowPastEnd) {
            if (offset > KtH_Size(this)) {
                offset = KtH_Size(this);
            }
        }
        m_reqOffset = offset;
        m_reqSize = size;
        m_reqBuf = const_cast<void*>(src);
        m_unk14 = 5;
        ResetEvent(m_event1);
        {
            KtFsDevice* dev = static_cast<KtFsMount*>(m_unk18)->m_device;
            LeaveCriticalSection(&m_cs1);
            if (!dev->EnqueueHandle(this)) {
                EnterCriticalSection(&m_cs1);
                SetEvent(m_event1);
                m_unk14 = 8;
                m_unk78 = -14;
                ret = -14;
                break;
            }
        }
        if (outWritten != NULL) {
            *outWritten = size;
        }
        return 0;
    }
    LeaveCriticalSection(&m_cs1);
    return ret;
}

// ============================================================================
// Section 6: String, Path, Time & Error Utilities (`0x1402c8820 .. 0x1402c9ab6`)
// ============================================================================

// FUNCTION: KTGL 0x1402c8820
const char* KtFsCharNextA(uint16_t cp, const char* s) {
    switch (cp) {
    case 0:
        return CharNextA(s);
    case 0xFDE9:
        if (s != NULL) {
            uint8_t c = static_cast<uint8_t>(*s);
            if (c != 0) {
                if (static_cast<int8_t>(c) >= 0) {
                    return s + 1;
                }
                if ((c & 0xE0) == 0xC0) {
                    return s + 2;
                }
                if ((c & 0xF0) == 0xE0) {
                    return s + 3;
                }
                if ((c & 0xF8) == 0xF0) {
                    return s + 4;
                }
                return s + 1;
            }
        }
        break;
    default:
        break;
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402c8890
__declspec(noinline) bool KtFsWildcardMatchW(const wchar_t* str, const wchar_t* pat) {
    if (pat == NULL || str == NULL || *pat == L'\0') {
        return false;
    }
    while (*pat != L'\0') {
        if (*str == L'\0') {
            return false;
        }
        const wchar_t* next = CharNextW(pat);
        size_t len = (next != NULL) ? static_cast<size_t>(next - pat) : 0;
        if (len > 1) {
            while (len != 0) {
                --len;
                wchar_t c1 = *pat++;
                wchar_t c2 = *str++;
                if (c1 != c2) {
                    return false;
                }
            }
        } else {
            wchar_t ch = *pat;
            if (ch == L'*') {
                if (pat[1] == L'\0') {
                    return true;
                }
                for (;;) {
                    const wchar_t* nextStr = CharNextW(str);
                    size_t slen = (nextStr != NULL) ? static_cast<size_t>(nextStr - str) : 0;
                    if (slen > 1) {
                        str += slen;
                    } else {
                        if (iswcntrl(*str) != 0) {
                            return false;
                        }
                        str += 1;
                    }
                    if (*str == L'\0') {
                        return false;
                    }
                    if (KtFsWildcardMatchW(str, pat + 1)) {
                        return true;
                    }
                }
            } else if (ch == L'?') {
                ++pat;
                ++str;
            } else {
                if (iswcntrl(ch) != 0) {
                    return false;
                }
                if (towupper(*pat++) != towupper(*str++)) {
                    return false;
                }
            }
        }
    }
    return (*str == L'\0');
}

// FUNCTION: KTGL 0x1402c8a50
int32_t KtFsCompareTime(const KtFsDateTime* dt, const FILETIME* ft) {
    FILETIME localFt;
    SYSTEMTIME st;
    FileTimeToLocalFileTime(ft, &localFt);
    FileTimeToSystemTime(&localFt, &st);

    if (dt->year > st.wYear) {
        return 1;
    }
    if (dt->year < st.wYear) {
        return -1;
    }
    if (dt->month > static_cast<int8_t>(st.wMonth)) {
        return 1;
    }
    if (dt->month < static_cast<int8_t>(st.wMonth)) {
        return -1;
    }
    if (dt->day > static_cast<int8_t>(st.wDay)) {
        return 1;
    }
    if (dt->day < static_cast<int8_t>(st.wDay)) {
        return -1;
    }
    if (dt->hour > static_cast<int8_t>(st.wHour)) {
        return 1;
    }
    if (dt->hour < static_cast<int8_t>(st.wHour)) {
        return -1;
    }
    if (dt->minute > static_cast<int8_t>(st.wMinute)) {
        return 1;
    }
    if (dt->minute < static_cast<int8_t>(st.wMinute)) {
        return -1;
    }
    if (dt->second > static_cast<int8_t>(st.wSecond)) {
        return 1;
    }
    if (dt->second < static_cast<int8_t>(st.wSecond)) {
        return -1;
    }
    return 0;
}

// FUNCTION: KTGL 0x1402c8b60
__declspec(noinline) int32_t KtFsCopyW(wchar_t* dst, const wchar_t* src, int32_t count) {
    while (count > 0) {
        const wchar_t* next = CharNextW(src);
        size_t len = (next != NULL) ? static_cast<size_t>(next - src) : 0;
        if (len > 1) {
            if (static_cast<int32_t>(len) > count) {
                return -1;
            }
            memcpy(dst, src, len);
            dst += len;
            src += len;
            count -= static_cast<int32_t>(len);
        } else {
            if (iswcntrl(*src) != 0) {
                return -1;
            }
            *dst = *src;
            dst += 1;
            src += 1;
            --count;
        }
    }
    *dst = L'\0';
    return 0;
}

// FUNCTION: KTGL 0x1402c8c30
__declspec(noinline) int32_t KtFsConvertSlashW(const wchar_t* src, wchar_t* dst, int32_t dstCap, wchar_t sep) {
    while (dstCap > 0) {
        const wchar_t* next = CharNextW(src);
        size_t len = (next != NULL) ? static_cast<size_t>(next - src) : 0;
        if (len > 1) {
            if (static_cast<int32_t>(len) > dstCap) {
                return -15;
            }
            memcpy(dst, src, len);
            dst += len;
            src += len;
            dstCap -= static_cast<int32_t>(len);
        } else {
            wchar_t ch = *src;
            if (ch == L'/' || ch == L'\\') {
                *dst++ = sep;
                ++src;
                --dstCap;
            } else {
                if (iswcntrl(ch) != 0) {
                    if (*src != L'\0') {
                        return -15;
                    }
                    *dst = L'\0';
                    return 0;
                }
                *dst++ = *src++;
                --dstCap;
            }
        }
    }
    return -15;
}

// FUNCTION: KTGL 0x1402c8d40
const wchar_t* KtFsFindExtW(const wchar_t* path) {
    if (path == NULL) {
        return NULL;
    }
    const wchar_t* lastDot = NULL;
    for (;;) {
        const wchar_t* next = CharNextW(path);
        size_t len = (next != NULL) ? static_cast<size_t>(next - path) : 0;
        if (len > 1) {
            path += len;
        } else {
            if (iswcntrl(*path) != 0) {
                if (*path != L'\0') {
                    return NULL;
                }
                return lastDot;
            }
            wchar_t ch = *path;
            if (ch == L'/' || ch == L'\\') {
                lastDot = NULL;
            } else if (ch == L'.') {
                lastDot = path;
            }
            path += 1;
        }
    }
}

// FUNCTION: KTGL 0x1402c8e10
__declspec(noinline) const wchar_t* KtFsFindFileNameW(const wchar_t* path) {
    if (path == NULL) {
        return NULL;
    }
    const wchar_t* lastSep = path;
    for (;;) {
        const wchar_t* next = CharNextW(path);
        size_t len = (next != NULL) ? static_cast<size_t>(next - path) : 0;
        if (len > 1) {
            path += len;
        } else {
            if (iswcntrl(*path) != 0) {
                if (*path != L'\0') {
                    return NULL;
                }
                if (lastSep == NULL) {
                    return path;
                }
                wchar_t ch = *lastSep;
                if (ch == L'/' || ch == L'\\' || ch == L':') {
                    ++lastSep;
                }
                if (*lastSep == L'\0') {
                    return NULL;
                }
                return lastSep;
            }
            wchar_t ch = *path;
            if (ch == L'/' || ch == L'\\' || ch == L':') {
                lastSep = path;
            }
            path += 1;
        }
    }
}

// FUNCTION: KTGL 0x1402c8f30
__declspec(noinline) int32_t KtFsStrLenW(const wchar_t* s) {
    if (s == NULL) {
        return 0;
    }
    int32_t len = 0;
    for (;;) {
        const wchar_t* p = s + len;
        const wchar_t* next = CharNextW(p);
        size_t clen = (next != NULL) ? static_cast<size_t>(next - p) : 0;
        if (clen > 1) {
            len += static_cast<int32_t>(clen);
        } else {
            if (iswcntrl(*p) != 0) {
                return len;
            }
            ++len;
        }
    }
}

// FUNCTION: KTGL 0x1402c8fd0
__declspec(noinline) bool KtFsFileTimeToDateTime(KtFsDateTime* out, const FILETIME* ft) {
    FILETIME localFt;
    SYSTEMTIME st;
    FileTimeToLocalFileTime(ft, &localFt);
    FileTimeToSystemTime(&localFt, &st);

    memset(out, 0, sizeof(KtFsDateTime));
    out->year = static_cast<int16_t>(st.wYear);
    out->month = static_cast<int8_t>(st.wMonth);
    out->day = static_cast<int8_t>(st.wDay);
    out->hour = static_cast<int8_t>(st.wHour);
    out->minute = static_cast<int8_t>(st.wMinute);
    out->second = static_cast<int8_t>(st.wSecond);
    return true;
}

// FUNCTION: KTGL 0x1402c9080
__declspec(noinline) bool KtFsDateTimeToFileTime(FILETIME* out, const KtFsDateTime* dt) {
    SYSTEMTIME st;
    memset(&st, 0, sizeof(st));
    st.wYear = static_cast<WORD>(dt->year);
    st.wMonth = static_cast<WORD>(dt->month);
    st.wDay = static_cast<WORD>(dt->day);
    st.wHour = static_cast<WORD>(dt->hour);
    st.wMinute = static_cast<WORD>(dt->minute);
    st.wSecond = static_cast<WORD>(dt->second);

    FILETIME localFt;
    if (SystemTimeToFileTime(&st, &localFt) == 0) {
        return false;
    }
    return LocalFileTimeToFileTime(&localFt, out) != 0;
}

// FUNCTION: KTGL 0x1402c9150
__declspec(noinline) int32_t KtFsMapWin32Error(uint32_t err) {
    switch (err) {
    case 0:
        return 0;
    case 2:
        return -26;
    case 18:
        return -24;
    case 160:
        return -1;
    case 183:
        return -34;
    default:
        return -28;
    }
}

// FUNCTION: KTGL 0x1402c91a0
void KtFsLogW(int32_t level, bool suppress, const char* file, int32_t line,
              const char* func, const wchar_t* fmt, ...) {
    if ((KtGetLogFlags() & (1u << level)) != 0 && !suppress) {
        va_list ap;
        va_start(ap, fmt);
        wchar_t wbuf[0x400];
        vswprintf_s(wbuf, 0x400, fmt, ap);
        va_end(ap);

        char abuf[0x400];
        WideCharToMultiByte(CP_ACP, 0, wbuf, -1, abuf, 0x400, NULL, NULL);
        KtLogOutput(level, false, file, line, func, abuf);
    }
}

__forceinline const wchar_t* KtFsStrChrW_Inline(const wchar_t* s, wchar_t ch) {
    if (s == NULL) {
        return NULL;
    }
    for (;;) {
        const wchar_t* next = CharNextW(s);
        size_t len = (next != NULL) ? static_cast<size_t>(next - s) : 0;
        if (len > 1) {
            s += len;
        } else {
            if (*s == ch) {
                return s;
            }
            if (iswcntrl(*s) != 0) {
                return NULL;
            }
            s += 1;
        }
    }
}

// FUNCTION: KTGL 0x1402c92d0
int32_t KtFsSplitPathW(const wchar_t* path, wchar_t* drive, int32_t driveCap,
                       wchar_t* dir, int32_t dirCap, wchar_t* fname, int32_t fnameCap,
                       wchar_t* ext, int32_t extCap) {
    const wchar_t* cur = path;
    const wchar_t* colon = KtFsStrChrW_Inline(cur, L':');

    if (colon != NULL) {
        if (drive != NULL && driveCap > 0) {
            int32_t dlen = static_cast<int32_t>(colon - cur) + 1;
            if (dlen < driveCap) {
                memcpy(drive, cur, static_cast<size_t>(dlen));
                drive[dlen] = L'\0';
            } else {
                return -15;
            }
        }
        cur = colon + 1;
    } else {
        if (drive != NULL && driveCap > 0) {
            drive[0] = L'\0';
        }
    }

    const wchar_t* lastSlash = KtFsStrRChrW(cur, L'/');
    if (lastSlash == NULL) {
        lastSlash = KtFsStrRChrW(cur, L'\\');
    } else {
        const wchar_t* lastBs = KtFsStrRChrW(cur, L'\\');
        if (lastBs != NULL && lastBs > lastSlash) {
            lastSlash = lastBs;
        }
    }

    if (lastSlash != NULL) {
        if (dir != NULL && dirCap > 0) {
            int32_t dlen = static_cast<int32_t>(lastSlash - cur) + 1;
            if (dlen >= dirCap) {
                return -15;
            }
            memcpy(dir, cur, static_cast<size_t>(dlen));
            dir[dlen] = L'\0';
        }
        cur = lastSlash + 1;
    } else {
        if (dir != NULL && dirCap > 0) {
            dir[0] = L'\0';
        }
    }

    const wchar_t* dot = KtFsStrRChrW(cur, L'.');
    if (dot == NULL) {
        if (fname != NULL && fnameCap > 0) {
            int32_t flen = KtFsStrLenW(cur);
            if (flen >= fnameCap) {
                return -15;
            }
            memcpy(fname, cur, static_cast<size_t>(flen));
            fname[flen] = L'\0';
        }
        if (ext != NULL && extCap > 0) {
            ext[0] = L'\0';
        }
    } else {
        if (fname != NULL && fnameCap > 0) {
            int32_t flen = static_cast<int32_t>(dot - cur);
            if (flen >= fnameCap) {
                return -15;
            }
            memcpy(fname, cur, static_cast<size_t>(flen));
            fname[flen] = L'\0';
        }
        if (ext != NULL && extCap > 0) {
            int32_t elen = KtFsStrLenW(dot);
            if (elen >= extCap) {
                return -15;
            }
            memcpy(ext, dot, static_cast<size_t>(elen));
            ext[elen] = L'\0';
        }
    }
    return 0;
}

// FUNCTION: KTGL 0x1402c9590
__declspec(noinline) const wchar_t* KtFsStrChrW(const wchar_t* s, wchar_t ch) {
    if (s == NULL) {
        return NULL;
    }
    for (;;) {
        const wchar_t* next = CharNextW(s);
        size_t len = (next != NULL) ? static_cast<size_t>(next - s) : 0;
        if (len > 1) {
            s += len;
        } else {
            if (*s == ch) {
                return s;
            }
            if (iswcntrl(*s) != 0) {
                return NULL;
            }
            s += 1;
        }
    }
}

static __forceinline const char* KtFsCharNextA_Inline(uint16_t cp, const char* s) {
    switch (cp) {
    case 0:
        return CharNextA(s);
    default:
        return NULL;
    case 0xFDE9:
        if (s != NULL) {
            uint8_t c = static_cast<uint8_t>(*s);
            if (c != 0) {
                if (static_cast<int8_t>(c) >= 0) {
                    return s + 1;
                }
                if ((c & 0xE0) == 0xC0) {
                    return s + 2;
                }
                if ((c & 0xF0) == 0xE0) {
                    return s + 3;
                }
                if ((c & 0xF8) == 0xF0) {
                    return s + 4;
                }
                return s + 1;
            }
        }
        return NULL;
    }
}

// FUNCTION: KTGL 0x1402c9620
const char* KtFsStrRChrA(const char* s, char ch) {
    if (s == NULL) {
        return NULL;
    }
    const char* last = NULL;
    for (;;) {
        const char* next = KtFsCharNextA_Inline(static_cast<uint16_t>(g_ktglFsCodePage), s);
        size_t len = (next != NULL) ? static_cast<size_t>(next - s) : 0;
        if (len > 1) {
            s += len;
        } else {
            uint8_t c = static_cast<uint8_t>(*s);
            if (static_cast<char>(c) == ch) {
                last = s;
                s += 1;
            } else {
                if (iscntrl(c) != 0) {
                    return last;
                }
                s += 1;
            }
        }
    }
}

// FUNCTION: KTGL 0x1402c9750
__declspec(noinline) const wchar_t* KtFsStrRChrW(const wchar_t* s, wchar_t ch) {
    if (s == NULL) {
        return NULL;
    }
    const wchar_t* last = NULL;
    for (;;) {
        const wchar_t* next = CharNextW(s);
        size_t len = (next != NULL) ? static_cast<size_t>(next - s) : 0;
        if (len > 1) {
            s += len;
        } else {
            if (*s == ch) {
                last = s;
                s += 1;
            } else {
                if (iswcntrl(*s) != 0) {
                    return last;
                }
                s += 1;
            }
        }
    }
}

// FUNCTION: KTGL 0x1402c9800
__declspec(noinline) void KtFsReplaceCharW(wchar_t* s, wchar_t from, wchar_t to) {
    for (;;) {
        const wchar_t* next = CharNextW(s);
        size_t len = (next != NULL) ? static_cast<size_t>(next - s) : 0;
        if (len > 1) {
            s += len;
        } else {
            if (*s == from) {
                *s = to;
                s += 1;
            } else {
                if (iswcntrl(*s) != 0) {
                    return;
                }
                s += 1;
            }
        }
    }
}

// FUNCTION: KTGL 0x1402c98a0
__declspec(noinline) int32_t KtFsNormalizePathW(const wchar_t* base, const wchar_t* rel, wchar_t* out,
                           int32_t outCap, wchar_t sep) {
    int32_t outLen = 0;
    while (*base != L'\0') {
        const wchar_t* next = CharNextW(base);
        size_t len = (next != NULL) ? static_cast<size_t>(next - base) : 0;
        if (len > 1) {
            if (outLen + static_cast<int32_t>(len) > outCap) {
                break;
            }
            memcpy(out + outLen, base, len);
            outLen += static_cast<int32_t>(len);
            base += len;
        } else {
            wchar_t ch = *base;
            if (ch == L'/' || ch == L'\\') {
                out[outLen++] = sep;
                ++base;
            } else {
                if (iswcntrl(ch) != 0) {
                    return -6;
                }
                out[outLen++] = *base++;
            }
        }
    }
    out[outLen] = L'\0';

    if (*rel != L'\0') {
        bool trailingSep = false;
        wchar_t curCh = *rel;
        do {
            int32_t segLen = 0;
            if (curCh != L'\0') {
                const wchar_t* p = rel;
                do {
                    wchar_t ch = *p;
                    if (ch == L'/' || ch == L'\\') {
                        break;
                    }
                    LPWSTR next = CharNextW(p);
                    segLen += static_cast<int32_t>((next != NULL) ? (next - p) : 0);
                    p = rel + segLen;
                } while (*p != L'\0');
            }
            if (segLen <= 0) {
                return -6;
            }
            if (segLen == 2 && wcsncmp(rel, L"..", 2) == 0) {
                const wchar_t* lastSep = KtFsStrRChrW(out, sep);
                if (lastSep == NULL) {
                    return -6;
                }
                *const_cast<wchar_t*>(lastSep) = L'\0';
                outLen = static_cast<int32_t>(lastSep - out);
            } else if (segLen != 1 || wcsncmp(rel, L".", 1) != 0) {
                if (outLen + 1 + segLen >= outCap) {
                    return -15;
                }
                out[outLen++] = sep;
                KtFsCopyW(out + outLen, rel, segLen);
                outLen += segLen;
            }
            rel += segLen;
            if (*rel == L'/' || *rel == L'\\') {
                ++rel;
                trailingSep = true;
            } else {
                trailingSep = false;
            }
            curCh = *rel;
        } while (curCh != L'\0');

        if (trailingSep) {
            if (outLen + 1 >= outCap) {
                return -15;
            }
            out[outLen] = sep;
            out[outLen + 1] = L'\0';
        }
    }
    return 0;
}

// ============================================================================
// Section 7: KtDx11ContextBase Part 0 (`0x1402c9b40 .. 0x1402cbfd8`)
// (Compiler-synthesized SDD: 0x1402caf80, 55B)
// ============================================================================

#include "ktgl_dx11_cmd_internal.h"
#include <float.h>
#include <emmintrin.h>

// External KtDx11ContextBase methods in ktgl_dx11_cmd.cpp
struct KtDx11StateNode16;
struct KtDx11StateNode24;
struct KtDx11StateCollect16;
struct KtDx11StateCollect24;
struct KtDx11StateEraseCtx;

bool KtDx11BTree16_CollectA(KtDx11StateNode16* node, KtDx11StateCollect16* col, uint32_t depth);   // 0x1402cee50
bool KtDx11BTree24_Collect(KtDx11StateNode24* node, KtDx11StateCollect24* col, uint32_t depth);    // 0x1402cef30
bool KtDx11BTree16_CollectB(KtDx11StateNode16* node, KtDx11StateCollect16* col, uint32_t depth);   // 0x1402cf020
bool KtDx11BTree16_CollectC(KtDx11StateNode16* node, KtDx11StateCollect16* col, uint32_t depth);   // 0x1402cf100
bool KtDx11BTree16_EraseA(KtDx11StateNode16* node, void* entry, KtDx11StateEraseCtx* ctx);         // 0x1402cf510
bool KtDx11BTree24_Erase(KtDx11StateNode24* node, void* entry, KtDx11StateEraseCtx* ctx);          // 0x1402cfc50
bool KtDx11BTree16_EraseB(KtDx11StateNode16* node, void* entry, KtDx11StateEraseCtx* ctx);         // 0x1402d04f0
bool KtDx11BTree16_EraseC(KtDx11StateNode16* node, void* entry, KtDx11StateEraseCtx* ctx);         // 0x1402d0c30

__forceinline void KtDx11ContextBase_ApplyClipPlane(KtDx11ContextBase* ctx) {
    ctx->UpdateDepthBias();
}
__forceinline void KtDx11ContextBase_ClearTarget(KtDx11ContextBase* ctx, uint32_t flags, uint32_t color,
                                                 float depth, uint32_t stencil) {
    ctx->ClearTargets(flags, color, depth, stencil);
}
__forceinline bool KtDx11ContextBase_PushRTsAndDS_Impl(KtDx11ContextBase* ctx, KtDx11Surface** rts,
                                                       KtDx11Surface* ds, int32_t rtCount, bool keepVp,
                                                       uint32_t clearFlags, uint32_t clearColor,
                                                       float clearDepth, uint32_t clearStencil) {
    return ctx->PushRTsAndDSBase(rts, ds, rtCount, keepVp, clearFlags, clearColor, clearDepth, clearStencil);
}
__forceinline void KtDx11ContextBase_SetPS(KtDx11ContextBase* ctx, void* ps) {
    ctx->SetPixelShader(ps);
}
__forceinline void KtDx11ContextBase_SetVS(KtDx11ContextBase* ctx, void* vs) {
    ctx->SetVertexShader(vs);
}
__forceinline void KtDx11ContextBase_ResetStates(KtDx11ContextBase* ctx) {
    ctx->ResetStatesBase();
}
__forceinline void KtDx11ContextBase_BindRenderTargets(KtDx11ContextBase* ctx) {
    ctx->ApplyRenderTargets();
}
__forceinline void KtDx11ContextBase_SetScissorRects(KtDx11ContextBase* ctx, uint32_t count, KtRect* rects) {
    ctx->ApplyScissorRects(count, rects);
}
__forceinline void KtDx11ContextBase_SetViewports(KtDx11ContextBase* ctx, uint32_t count, KtRect* vps) {
    ctx->ApplyViewports(count, vps);
}

// 18 ID3D11DeviceContext compiler-synthesized COMDAT vcall thunks (`0x1402c9b40 .. 0x1402c9c00`)
// Emitted automatically as `??_9ID3D11DeviceContext@@$B...` via member-function pointer tables.
typedef void (__stdcall ID3D11DeviceContext::*KtD3D11SetSrvFn)(UINT, UINT, ID3D11ShaderResourceView* const*);
typedef void (__stdcall ID3D11DeviceContext::*KtD3D11SetSamplerFn)(UINT, UINT, ID3D11SamplerState* const*);
typedef void (__stdcall ID3D11DeviceContext::*KtD3D11SetCbFn)(UINT, UINT, ID3D11Buffer* const*);

extern const KtD3D11SetSrvFn g_ktglDx11SetSrvThunks[6] = {
    &ID3D11DeviceContext::VSSetShaderResources,  // 0x1402c9b40 (+0xC8)
    &ID3D11DeviceContext::HSSetShaderResources,  // 0x1402c9b4c (+0x1D8)
    &ID3D11DeviceContext::DSSetShaderResources,  // 0x1402c9b58 (+0x1F8)
    &ID3D11DeviceContext::GSSetShaderResources,  // 0x1402c9b64 (+0xF8)
    &ID3D11DeviceContext::PSSetShaderResources,  // 0x1402c9b70 (+0x40)
    &ID3D11DeviceContext::CSSetShaderResources,  // 0x1402c9b78 (+0x218)
};

extern const KtD3D11SetSamplerFn g_ktglDx11SetSamplerThunks[6] = {
    &ID3D11DeviceContext::VSSetSamplers,         // 0x1402c9b84 (+0xD0)
    &ID3D11DeviceContext::HSSetSamplers,         // 0x1402c9b90 (+0x1E8)
    &ID3D11DeviceContext::DSSetSamplers,         // 0x1402c9b9c (+0x208)
    &ID3D11DeviceContext::GSSetSamplers,         // 0x1402c9ba8 (+0x100)
    &ID3D11DeviceContext::PSSetSamplers,         // 0x1402c9bb4 (+0x50)
    &ID3D11DeviceContext::CSSetSamplers,         // 0x1402c9bbc (+0x230)
};

extern const KtD3D11SetCbFn g_ktglDx11SetCbThunks[6] = {
    &ID3D11DeviceContext::VSSetConstantBuffers,  // 0x1402c9bc8 (+0x38)
    &ID3D11DeviceContext::HSSetConstantBuffers,  // 0x1402c9bd0 (+0x1F0)
    &ID3D11DeviceContext::DSSetConstantBuffers,  // 0x1402c9bdc (+0x210)
    &ID3D11DeviceContext::GSSetConstantBuffers,  // 0x1402c9be8 (+0xB0)
    &ID3D11DeviceContext::PSSetConstantBuffers,  // 0x1402c9bf4 (+0x80)
    &ID3D11DeviceContext::CSSetConstantBuffers,  // 0x1402c9c00 (+0x238)
};

// B-tree state map clear helpers (`0x1402c9c10 .. 0x1402ca2b0`)
struct KtDx11StateEntry16 {
    IUnknown* obj;
    uint64_t key;
};
static_assert(sizeof(KtDx11StateEntry16) == 0x10, "KtDx11StateEntry16 size");

struct KtDx11StateEntry24 {
    IUnknown* obj;
    uint64_t key0;
    uint64_t key1;
};
static_assert(sizeof(KtDx11StateEntry24) == 0x18, "KtDx11StateEntry24 size");

struct KtDx11StateNode16 {
    KtDx11StateEntry16 entries[18];         // +0x000
    KtDx11StateNode16* children[19];        // +0x120
    uint32_t count;                         // +0x1B8
    uint32_t pad_1BC;                       // +0x1BC
};
static_assert(offsetof(KtDx11StateNode16, children) == 0x120, "KtDx11StateNode16::children");
static_assert(offsetof(KtDx11StateNode16, count) == 0x1B8, "KtDx11StateNode16::count");

struct KtDx11StateNode24 {
    KtDx11StateEntry24 entries[18];         // +0x000
    KtDx11StateNode24* children[19];        // +0x1B0
    uint32_t count;                         // +0x248
    uint32_t pad_24C;                       // +0x24C
};
static_assert(offsetof(KtDx11StateNode24, children) == 0x1B0, "KtDx11StateNode24::children");
static_assert(offsetof(KtDx11StateNode24, count) == 0x248, "KtDx11StateNode24::count");

struct KtDx11StateCollect16 {
    KtDx11StateEntry16* buf;
    uint32_t cap;
    uint32_t count;
};

struct KtDx11StateCollect24 {
    KtDx11StateEntry24* buf;
    uint32_t cap;
    uint32_t count;
};

struct KtDx11StateEraseCtx {
    void* map;
    uint32_t erased;
    uint32_t pad;
};

struct KtDx11StateMapLayout16 {
    KtDx11StateNode16* root;                // +0x00
    KtDx11StateNode16* freeList;            // +0x08
    void* blockList;                        // +0x10
    KtDx11Allocator* allocator;             // +0x18
    uint32_t field_20;                      // +0x20
    uint32_t freeCount;                     // +0x24
    uint32_t count;                         // +0x28
    uint32_t pad_2C;                        // +0x2C
};

struct KtDx11StateMapLayout24 {
    KtDx11StateNode24* root;                // +0x00
    KtDx11StateNode24* freeList;            // +0x08
    void* blockList;                        // +0x10
    KtDx11Allocator* allocator;             // +0x18
    uint32_t field_20;                      // +0x20
    uint32_t freeCount;                     // +0x24
    uint32_t count;                         // +0x28
    uint32_t pad_2C;                        // +0x2C
};

template <typename NodeT, typename EntryT, typename CollectT, typename MapT,
          bool (*CollectFn)(NodeT*, CollectT*, uint32_t),
          bool (*EraseFn)(NodeT*, void*, KtDx11StateEraseCtx*)>
__forceinline void KtDx11StateMap_ClearImpl(MapT* map) {
    uint32_t collected;
    do {
        EntryT items[16];
        CollectT col = { items, 16, 0 };

        NodeT* root = map->root;
        uint32_t i = 0;
        for (; i < root->count; ++i) {
            if (root->children[i] != NULL) {
                if (CollectFn(root->children[i], &col, 0)) {
                    goto done_collect;
                }
            }
            col.buf[col.count] = root->entries[i];
            ++col.count;
            if (col.count >= col.cap) {
                goto done_collect;
            }
        }
        if (root->children[root->count] != NULL) {
            CollectFn(root->children[root->count], &col, 0);
        }

    done_collect:
        collected = col.count;
        for (uint32_t k = 0; k < collected; ++k) {
            if (items[k].obj != NULL) {
                items[k].obj->Release();
                items[k].obj = NULL;
            }
            KtDx11StateEraseCtx ectx;
            ectx.map = map;
            ectx.erased = 0;
            if (!EraseFn(map->root, &items[k], &ectx)) {
                NodeT* r = map->root;
                NodeT* c0 = r->children[0];
                if (c0 != NULL && r->count == 0) {
                    map->root = c0;
                    r->children[1] = NULL;
                    r->count = 0;
                    r->children[0] = map->freeList;
                    ++map->freeCount;
                    map->freeList = r;
                }
            }
            map->count -= ectx.erased;
        }
    } while (collected != 0);
}

// FUNCTION: KTGL 0x1402c9c10
__declspec(noinline) void KtDx11ContextBase_ClearSamplerMap(KtDx11ContextBase* ctx, KtDx11StateMapLayout16* map) {
    (void)ctx;
    KtDx11StateMap_ClearImpl<KtDx11StateNode16, KtDx11StateEntry16, KtDx11StateCollect16,
                             KtDx11StateMapLayout16, KtDx11BTree16_CollectA, KtDx11BTree16_EraseA>(map);
}

// FUNCTION: KTGL 0x1402c9e40
__declspec(noinline) void KtDx11ContextBase_ClearRsMap(KtDx11ContextBase* ctx, KtDx11StateMapLayout24* map) {
    (void)ctx;
    KtDx11StateMap_ClearImpl<KtDx11StateNode24, KtDx11StateEntry24, KtDx11StateCollect24,
                             KtDx11StateMapLayout24, KtDx11BTree24_Collect, KtDx11BTree24_Erase>(map);
}

// FUNCTION: KTGL 0x1402ca080
__declspec(noinline) void KtDx11ContextBase_ClearBsMap(KtDx11ContextBase* ctx, KtDx11StateMapLayout16* map) {
    (void)ctx;
    KtDx11StateMap_ClearImpl<KtDx11StateNode16, KtDx11StateEntry16, KtDx11StateCollect16,
                             KtDx11StateMapLayout16, KtDx11BTree16_CollectB, KtDx11BTree16_EraseB>(map);
}

// FUNCTION: KTGL 0x1402ca2b0
__declspec(noinline) void KtDx11ContextBase_ClearDsMap(KtDx11ContextBase* ctx, KtDx11StateMapLayout16* map) {
    (void)ctx;
    KtDx11StateMap_ClearImpl<KtDx11StateNode16, KtDx11StateEntry16, KtDx11StateCollect16,
                             KtDx11StateMapLayout16, KtDx11BTree16_CollectC, KtDx11BTree16_EraseC>(map);
}

// Constant buffer 16-byte vector upload helpers (`0x1402ca4e0`, `0x1402ca570`, `0x1402ca600`)
struct KtDx11CbVecBinding {
    uint32_t packed;
    uint32_t count;
};

struct KtDx11CbSlotDesc {
    uint8_t pad_00[0x30];
    KtDx11CbVecBinding bind0;   // +0x30
    uint32_t pad_38;            // +0x38
    KtDx11CbVecBinding bind1;   // +0x3C
    uint32_t pad_44;            // +0x44
    KtDx11CbVecBinding bind2;   // +0x48
};

__forceinline void KtDx11UploadCbVecs(KtDx11ContextBase* ctx, const KtDx11CbVecBinding& bind, int32_t stage) {
    uint32_t packed = bind.packed;
    const float* src = reinterpret_cast<const float*>(reinterpret_cast<uint8_t*>(ctx) + 0x27E0);
    uint32_t count = bind.count;
    uint32_t slot = packed >> 28;
    uint8_t* dst = ctx->m_cbShadowBufs[stage][slot] + static_cast<uint16_t>(packed);
    for (uint32_t i = 0; i < count; ++i) {
        _mm_store_si128(reinterpret_cast<__m128i*>(dst), _mm_castps_si128(_mm_load_ps(src)));
        src += 4;
        dst += 0x10;
    }
    ctx->m_cbDirtyMask[stage] |= (1 << slot);
}

// FUNCTION: KTGL 0x1402ca4e0
void KtDx11ContextBase_FlushDS(KtDx11ContextBase* ctx, KtDx11DomainShader* ds, int32_t stage) {
    const KtDx11CbSlotDesc* desc = reinterpret_cast<const KtDx11CbSlotDesc*>(ds);
    KtDx11UploadCbVecs(ctx, desc->bind0, stage);
}

// FUNCTION: KTGL 0x1402ca570
void KtDx11ContextBase_FlushGS(KtDx11ContextBase* ctx, KtDx11GeometryShader* gs, int32_t stage) {
    const KtDx11CbSlotDesc* desc = reinterpret_cast<const KtDx11CbSlotDesc*>(gs);
    KtDx11UploadCbVecs(ctx, desc->bind1, stage);
}

// FUNCTION: KTGL 0x1402ca600
void KtDx11ContextBase_FlushVS(KtDx11ContextBase* ctx, KtDx11VertexShader* vs, int32_t stage) {
    const KtDx11CbSlotDesc* desc = reinterpret_cast<const KtDx11CbSlotDesc*>(vs);
    KtDx11UploadCbVecs(ctx, desc->bind2, stage);
}

// Helper view of unexposed tail fields in KtDx11ContextBase
struct KtDx11ContextTailView {
    uint8_t pad_0000[0x2790];
    uint32_t flags_2790;                    // +0x2790
    uint8_t pad_2794[0x34];
    uint32_t flags_27c8;                    // +0x27C8
    uint32_t pad_27cc;
    uint32_t field_27d0;                    // +0x27D0
    uint8_t pad_27d4[0xC8];
    uint32_t dirtyFlags_289c;               // +0x289C
    uint8_t pad_28a0[0x138];
    uint32_t cb2DTransformPacked;           // +0x29D8
    uint32_t cb2DColorPacked;               // +0x29DC
    float scale2DX;                         // +0x29E0
    float scale2DY;                         // +0x29E4
    uint64_t pad_29e8;
    float color2D[4];                       // +0x29F0
    uint8_t pad_2a00[0x08];
    void* field_2a08;                       // +0x2A08
    void* field_2a10;                       // +0x2A10
    void* field_2a18;                       // +0x2A18
    uint64_t batchVertCount;                // +0x2A20
    uint64_t field_2a28;                    // +0x2A28
    uint64_t field_2a30;                    // +0x2A30
    uint64_t field_2a38;                    // +0x2A38
    uint32_t field_2a40;                    // +0x2A40
    uint32_t pad_2a44;
    void* field_2a48;                       // +0x2A48
    uint32_t field_2a50;                    // +0x2A50
    uint32_t pad_2a54;
    void* field_2a58;                       // +0x2A58
    uint32_t field_2a60;                    // +0x2A60
    uint32_t pad_2a64;
    bool saved2DDepthTest;                  // +0x2A68
    uint8_t pad_2a69[3];
    uint32_t saved2DCullMode;               // +0x2A6C
    void* saved2DIB;                        // +0x2A70
    void* saved2DVB0;                       // +0x2A78
    uint32_t saved2DVB0Offset;              // +0x2A80
    uint32_t saved2DVB0Stride;              // +0x2A84
    void* saved2DInputLayout;               // +0x2A88
    uint32_t saved2DClipPlaneMask;          // +0x2A90
    uint32_t pad_2a94;
    uint8_t frameBegun_2a98;                // +0x2A98
    uint8_t pad_2a99[3];
    uint32_t curFrameSlot;                  // +0x2A9C
    uint32_t field_2aa0;                    // +0x2AA0
    uint32_t pad_2aa4;
    KtDx11QueryPool* tsPools;               // +0x2AA8
    void* field_2ab0;                       // +0x2AB0
    uint64_t field_2ab8;                    // +0x2AB8
    KtDx11QueryPool* psPools;               // +0x2AC0
    void* field_2ac8;                       // +0x2AC8
    void* field_2ad0;                       // +0x2AD0
    uint64_t field_2ad8;                    // +0x2AD8
    uint64_t field_2ae0;                    // +0x2AE0
    uint8_t pixEventEnabled;                // +0x2AE8
    uint8_t pad_2ae9[7];
    void (*pixBeginEventFn)(uint32_t, const wchar_t*); // +0x2AF0
    void* pixEndEventFn;                    // +0x2AF8
    struct KtPixAnnotator {
        virtual void vfunc_00() = 0;
        virtual void vfunc_08() = 0;
        virtual void vfunc_10() = 0;
        virtual void BeginEvent(const wchar_t* name) = 0; // +0x18
    }* pixAnnotator;                        // +0x2B00
};
static_assert(offsetof(KtDx11ContextTailView, dirtyFlags_289c) == 0x289C, "dirtyFlags_289c");
static_assert(offsetof(KtDx11ContextTailView, scale2DX) == 0x29E0, "scale2DX");
static_assert(offsetof(KtDx11ContextTailView, field_2ab8) == 0x2AB8, "field_2ab8");
static_assert(offsetof(KtDx11ContextTailView, pixAnnotator) == 0x2B00, "pixAnnotator");

struct KtDx11StateBlockNode {
    void* mem;
    KtDx11StateBlockNode* next;
};

__forceinline void KtDx11FreeStateMapBlocks(KtDx11StateMapBase& map) {
    KtDx11StateBlockNode* node = static_cast<KtDx11StateBlockNode*>(map.m_blockList);
    if (node != NULL) {
        do {
            KtDx11StateBlockNode* next = node->next;
            map.m_allocator->Free(node->mem);
            node = next;
        } while (node != NULL);
        map.m_blockList = NULL;
        map.m_freeList = NULL;
        map.m_allocator = NULL;
        map.m_field_20 = NULL;
        map.m_root = NULL;
        map.m_count = 0;
    }
}

// FUNCTION: KTGL 0x1402ca690
KtDx11ContextBase::KtDx11ContextBase() {
    m_clipPlaneMask = 0;

    m_samplerMap.m_root = NULL;
    m_samplerMap.m_freeList = NULL;
    m_samplerMap.m_blockList = NULL;
    m_samplerMap.m_field_20 = NULL;
    m_samplerMap.m_count = 0;

    m_rsMap.m_root = NULL;
    m_rsMap.m_freeList = NULL;
    m_rsMap.m_blockList = NULL;
    m_rsMap.m_field_20 = NULL;
    m_rsMap.m_count = 0;

    m_bsMap.m_root = NULL;
    m_bsMap.m_freeList = NULL;
    m_bsMap.m_blockList = NULL;
    m_bsMap.m_field_20 = NULL;
    m_bsMap.m_count = 0;

    m_dsMap.m_root = NULL;
    m_dsMap.m_freeList = NULL;
    m_dsMap.m_blockList = NULL;
    m_dsMap.m_field_20 = NULL;
    m_dsMap.m_count = 0;

    m_saved2DClipPlaneMask = 0;

    m_d3dCtx = NULL;
    m_allocator = NULL;
    m_d3dDevice = NULL;
    m_isDeferred = 0;
    m_cs = NULL;
    m_ownerThreadId = 0xFFFFFFFFu;
    memset(&m_ctxDesc, 0, sizeof(m_ctxDesc));
    memset(&m_initDesc, 0, sizeof(m_initDesc));
    m_rtStack = NULL;
    m_rtStackCapacity = 0;
    m_rtStackTop = -1;

    KtDx11ContextTailView* tail = reinterpret_cast<KtDx11ContextTailView*>(this);
    tail->field_27d0 = 9;
    *reinterpret_cast<uint64_t*>(&m_field_2898) = 0;
    m_defaultSampler = NULL;
    m_field_2938 = NULL;
    m_field_2940 = 0;

    for (int32_t s = 0; s < 6; ++s) {
        for (int32_t i = 0; i < 128; ++i) {
            m_srvs[s][i] = NULL;
        }
        for (int32_t i = 0; i < 16; ++i) {
            m_samplerKeys[s][i] = ~0ULL;
        }
        m_srvDirty[s] = 0;
        m_samplerDirty[s] = 0;
    }

    for (int32_t i = 0; i < 8; ++i) {
        m_csUavs[i] = NULL;
        m_omUavs[i] = NULL;
    }
    m_field_20e0 = 0;

    for (int32_t s = 0; s < 6; ++s) {
        for (int32_t slot = 0; slot < 14; ++slot) {
            m_d3dCBs[s][slot] = NULL;
            m_cbShadowBufs[s][slot] = NULL;
            m_cbSizes[s][slot] = 0;
        }
        m_cbDirtyMask[s] = 0;
    }

    for (int32_t i = 0; i < 4; ++i) {
        m_soBuffers[i] = NULL;
        m_soOffsets[i] = 0;
    }

    KtDx11ContextBase_ResetStates(this);

    m_in2DBatch = 0;
    m_default2DVS = NULL;
    m_alphaTestRefFloat = -FLT_MAX;
    for (int32_t i = 0; i < 10; ++i) {
        m_default2DPS[i] = NULL;
    }
    tail->cb2DTransformPacked = 0;
    tail->cb2DColorPacked = 0;
    tail->scale2DX = 1.0f;
    tail->scale2DY = 1.0f;
    tail->color2D[0] = 1.0f;
    tail->color2D[1] = 1.0f;
    tail->color2D[2] = 1.0f;
    tail->color2D[3] = 1.0f;
    m_quadIB = NULL;
    tail->field_2a08 = NULL;
    tail->field_2a10 = NULL;
    tail->field_2a18 = NULL;
    tail->batchVertCount = 0;
    tail->field_2a28 = 0;
    tail->field_2a30 = 0;
    tail->field_2a38 = 0;
    tail->field_2a48 = NULL;
    tail->field_2a50 = 0;
    tail->field_2a58 = NULL;
    tail->field_2a60 = 0;
    m_saved2DDepthTest = false;
    m_saved2DIB = NULL;
    m_saved2DVB0 = NULL;
    m_saved2DVB0Offset = 0;
    m_saved2DVB0Stride = 0;
    m_saved2DInputLayout = NULL;
    m_saved2DClipPlaneMask = 0;
    tail->frameBegun_2a98 = 0;
    tail->curFrameSlot = 0;
    tail->field_2aa0 = 0;
    tail->tsPools = NULL;
    tail->field_2ab0 = NULL;
    tail->psPools = NULL;
    tail->field_2ac8 = NULL;
    tail->field_2ad0 = NULL;
    tail->field_2ad8 = 0;
    tail->field_2ae0 = 0;
    tail->pixEventEnabled = 0;
    tail->pixBeginEventFn = NULL;
    tail->pixEndEventFn = NULL;
    tail->pixAnnotator = NULL;
    tail->field_2a40 = 3;
    m_saved2DCullMode = 1;
    tail->field_2ab8 = 1;
}

// FUNCTION: KTGL 0x1402cacd0
__declspec(noinline) KtDx11ContextBase::~KtDx11ContextBase() {
    ShutdownContext();
    if (m_cs != NULL) {
        m_cs->ReleaseSyncInline();
        m_cs = NULL;
    }
    if (m_d3dCtx != NULL) {
        m_d3dCtx->Release();
        m_d3dCtx = NULL;
    }
    KtDx11FreeStateMapBlocks(m_samplerMap);
    KtDx11FreeStateMapBlocks(m_rsMap);
    KtDx11FreeStateMapBlocks(m_bsMap);
    if (m_field_2938 != NULL && m_allocator != NULL) {
        m_allocator->Free(m_field_2938);
        m_field_2938 = NULL;
    }
    KtDx11FreeStateMapBlocks(m_dsMap);
}

// FUNCTION: KTGL 0x1402cafd0
void KtDx11StateNode24_InsertFront(KtDx11StateNode24* node, KtDx11StateNode24* child, const KtDx11StateEntry24* entry) {
    node->children[node->count + 1] = node->children[node->count];
    for (uint32_t i = node->count; i != 0; --i) {
        node->entries[i] = node->entries[i - 1];
        node->children[i] = node->children[i - 1];
    }
    ++node->count;
    node->entries[0] = *entry;
    node->children[0] = child;
}

// FUNCTION: KTGL 0x1402cb0b0
bool KtDx11ContextBase_Begin2DImpl(KtDx11ContextBase* ctx) {
    KtDx11ContextTailView* tail = reinterpret_cast<KtDx11ContextTailView*>(ctx);
    ctx->m_saved2DDepthTest = ctx->m_depthTestEnable;
    ctx->m_saved2DCullMode = ctx->m_cullMode;
    ctx->m_saved2DVB0Offset = ctx->m_vbOffsets[0];
    ctx->m_saved2DVB0Stride = ctx->m_vbStrides[0];
    ctx->m_saved2DClipPlaneMask = ctx->m_clipPlaneMask;
    ctx->m_saved2DIB = ctx->m_indexBuffer;
    ctx->m_saved2DVB0 = ctx->m_vertexBuffers[0];
    ctx->m_saved2DInputLayout = ctx->m_inputLayout;

    if (ctx->m_depthTestEnable) {
        if (ctx->m_batchVertCount != 0) {
            ctx->Flush2DBatch();
        }
        tail->flags_27c8 &= ~1u;
        tail->dirtyFlags_289c |= 4u;
        ctx->m_depthTestEnable = false;
    }

    if (ctx->m_cullMode != 1) {
        tail->flags_2790 = (tail->flags_2790 & ~4u) | 2u;
        tail->dirtyFlags_289c |= 1u;
        ctx->m_cullMode = 1;
    }

    KtDx11RtStackEntry* rt = NULL;
    ctx->SetClipPlaneMask(0);

    void* vs = ctx->m_savedVertexShader;
    if (vs == NULL) {
        vs = ctx->m_default2DVS;
    }
    KtDx11ContextBase_SetVS(ctx, vs);
    KtDx11ContextBase_SetPS(ctx, ctx->m_default2DPS[ctx->m_fixedPsMode]);

    if (ctx->m_indexBuffer != ctx->m_quadIB) {
        tail->dirtyFlags_289c |= 8u;
        ctx->m_indexBuffer = ctx->m_quadIB;
    }

    if (ctx->m_vertexShader == ctx->m_default2DVS) {
        if (ctx->m_rtStackTop >= 0) {
            rt = &ctx->m_rtStack[ctx->m_rtStackTop];
        }
        const KtRect* vp = rt->viewports;
        __declspec(align(16)) KtFloat4 v;
        v.x = (ctx->m_2dScaleX + ctx->m_2dScaleX) / static_cast<float>(vp->w);
        v.y = (ctx->m_2dScaleY * -2.0f) / static_cast<float>(vp->h);
        v.z = -1.0f;
        v.w = 1.0f;

        uint32_t param0 = ctx->m_2dViewportCBParam;
        uint32_t slot0 = param0 >> 28;
        uint32_t off0 = param0 & 0xffffu;
        *reinterpret_cast<KtFloat4*>(ctx->m_cbShadowBufs[0][slot0] + off0) = v;
        ctx->m_cbDirtyMask[0] |= static_cast<uint32_t>(1 << slot0);

        uint32_t param1 = ctx->m_2dFactorCBParam;
        uint32_t slot1 = param1 >> 28;
        uint32_t off1 = param1 & 0xffffu;
        *reinterpret_cast<KtFloat4*>(ctx->m_cbShadowBufs[0][slot1] + off1) = ctx->m_2dFactor;
        ctx->m_cbDirtyMask[0] |= static_cast<uint32_t>(1 << slot1);
    }

    if (ctx->m_hullShader != NULL) {
        ctx->m_d3dCtx->HSSetShader(NULL, NULL, 0);
    }
    if (ctx->m_domainShader != NULL) {
        ctx->m_d3dCtx->DSSetShader(NULL, NULL, 0);
    }
    if (ctx->m_geometryShader != NULL) {
        ctx->m_d3dCtx->GSSetShader(NULL, NULL, 0);
    }

    ctx->m_in2DBatch = 1;
    return true;
}

// FUNCTION: KTGL 0x1402cb3e0
bool KtDx11ContextBase_BeginFrame(KtDx11ContextBase* ctx) {
    reinterpret_cast<KtDx11ContextTailView*>(ctx)->frameBegun_2a98 = 1;
    return true;
}

// FUNCTION: KTGL 0x1402cb3f0
bool KtDx11ContextBase_BeginPipelineStats(KtDx11ContextBase* ctx, uint32_t idx) {
    KtDx11QueryPool* pool = &ctx->m_psPools[ctx->m_curFrameSlot];
    if ((pool->flags[idx] & 1) != 0) {
        return false;
    }
    ctx->m_d3dCtx->Begin(pool->queries[idx]);
    pool->flags[idx] |= 1;
    return true;
}

// FUNCTION: KTGL 0x1402cb470
void KtDx11ContextBase_FuncCB470(KtDx11ContextBase* ctx, uint32_t val) {
    int32_t stage = static_cast<int32_t>(val);
    uint32_t prev = ctx->m_srvDirty[stage];
    ctx->m_srvDirty[stage] = prev + 1;
    if (prev == 0) {
        ctx->m_samplerDirty[stage] = 0;
    }
}

bool KtDx11ContextBase_BeginEventV(KtDx11ContextBase* ctx, uint32_t color, const char* fmt, va_list ap);

// FUNCTION: KTGL 0x1402cb4a0
bool KtDx11ContextBase_BeginEventFmt(KtDx11ContextBase* ctx, uint32_t color, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    bool ret = KtDx11ContextBase_BeginEventV(ctx, color, fmt, ap);
    va_end(ap);
    return ret;
}

// FUNCTION: KTGL 0x1402cb4d0
bool KtDx11ContextBase_BeginEventFmtNoColor(KtDx11ContextBase* ctx, const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    bool ret = KtDx11ContextBase_BeginEventV(ctx, 0, fmt, ap);
    va_end(ap);
    return ret;
}

// FUNCTION: KTGL 0x1402cb500
__declspec(noinline) bool KtDx11ContextBase_BeginEventImpl(KtDx11ContextBase* ctx, uint32_t color, const char* name) {
    KtDx11ContextTailView* tail = reinterpret_cast<KtDx11ContextTailView*>(ctx);
    if (!tail->pixEventEnabled) {
        return false;
    }
    if (ctx->m_batchVertCount != 0) {
        ctx->Flush2DBatch();
    }
    wchar_t wbuf[0x400];
    MultiByteToWideChar(CP_ACP, 0, name, -1, wbuf, 0x400);
    if (tail->pixAnnotator != NULL) {
        tail->pixAnnotator->BeginEvent(wbuf);
    } else {
        uint32_t swapped = (color & 0xFF00FF00u) | ((color & 0xFFu) << 16) | ((color >> 16) & 0xFFu);
        tail->pixBeginEventFn(swapped, wbuf);
    }
    return true;
}

// FUNCTION: KTGL 0x1402cb5f0
__declspec(noinline) bool KtDx11ContextBase_BeginEventV(KtDx11ContextBase* ctx, uint32_t color, const char* fmt, va_list ap) {
    if (!ctx->m_pixEventEnabled) {
        return false;
    }
    char buf[0x400];
    vsprintf_s(buf, sizeof(buf), fmt, ap);
    return KtDx11ContextBase_BeginEventImpl(ctx, color, buf);
}

static __forceinline bool KtDx11ValidateRTStackPush_Inline(KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount) {
    if (rtCount > 0) {
        KtDx11Surface* rt0 = rts[0];
        uint32_t w = rt0->m_width;
        uint32_t h = rt0->m_height;
        int32_t arr = rt0->m_arraySize;
        uint32_t flag = rt0->m_depthClipFlag;
        int32_t i = 1;
        if (i < rtCount) {
            KtDx11Surface** p = rts + 1;
            do {
                KtDx11Surface* rt = *p;
                if (rt->m_width != w || rt->m_height != h || rt->m_arraySize != arr || rt->m_depthClipFlag != flag) {
                    return false;
                }
                ++i;
                ++p;
            } while (i < rtCount);
        }
        if (ds != NULL) {
            if (ds->m_width != w || ds->m_height != h || ds->m_arraySize != arr || ds->m_depthClipFlag != flag) {
                return false;
            }
        }
    }
    return true;
}

static __forceinline void KtDx11RtStackEntry_SetupInline(KtDx11RtStackEntry* entry, KtDx11Surface** rts,
                                                         KtDx11Surface* ds, int32_t count, bool useSurfaceRects) {
    entry->rtCount = count;
    for (int32_t i = 0; i < count; ++i) {
        entry->rtSurfaces[i] = rts[i];
    }
    entry->dsSurface = ds;
    KtDx11Surface* primary = (count > 0) ? rts[0] : ds;
    entry->primarySurface = primary;
    if (useSurfaceRects) {
        entry->scissorRects = reinterpret_cast<KtRect*>(primary->m_clearParam1);
        entry->viewports = reinterpret_cast<KtRect*>(primary->m_clearParam0);
    } else {
        entry->scissorRects = entry->localScissors;
        entry->viewports = entry->localViewports;
    }
    entry->vpCount = 1;
}

static __forceinline KtDx11RtStackEntry* KtDx11PushRenderTarget_Inline(KtDx11ContextBase* ctx,
                                                                       KtDx11Surface** rts, KtDx11Surface* ds,
                                                                       int32_t rtCount) {
    if (ctx->m_rtStackTop >= ctx->m_rtStackCapacity - 1) {
        return NULL;
    }
    if (!KtDx11ValidateRTStackPush_Inline(rts, ds, rtCount)) {
        return NULL;
    }
    KtDx11RtStackEntry* entry = &ctx->m_rtStack[++ctx->m_rtStackTop];
    KtDx11RtStackEntry_SetupInline(entry, rts, ds, rtCount, *reinterpret_cast<const bool*>(&ctx->m_isDeferred));
    return entry;
}

static __forceinline bool KtDx11PushRTsAndDSBase_Inline(KtDx11ContextBase* ctx, KtDx11Surface** rts,
                                                        KtDx11Surface* ds, int32_t rtCount, bool resetVp,
                                                        uint32_t clearFlags, uint32_t clearColor,
                                                        float clearDepth, uint32_t clearStencil) {
    KtDx11RtStackEntry* entry = KtDx11PushRenderTarget_Inline(ctx, rts, ds, rtCount);
    if (entry == NULL) {
        return false;
    }
    KtDx11ContextBase_BindRenderTargets(ctx);
    if (ctx->m_depthBiasEnable) {
        KtDx11ContextBase_ApplyClipPlane(ctx);
        reinterpret_cast<KtDx11ContextTailView*>(ctx)->dirtyFlags_289c |= 1u;
    }
    if (resetVp) {
        entry->viewports[0].x = 0;
        entry->viewports[0].y = 0;
        entry->viewports[0].w = static_cast<int32_t>(entry->primarySurface->m_width);
        entry->viewports[0].h = static_cast<int32_t>(entry->primarySurface->m_height);
        entry->scissorRects[0] = entry->viewports[0];
        entry->vpCount = 1u;
    }
    KtDx11ContextBase_SetViewports(ctx, entry->vpCount, entry->viewports);
    KtDx11ContextBase_SetScissorRects(ctx, entry->vpCount, entry->scissorRects);
    KtDx11ContextBase_ClearTarget(ctx, clearFlags, clearColor, clearDepth, clearStencil);
    return true;
}

// FUNCTION: KTGL 0x1402cb6a0
bool KtDx11ContextBase_BeginSceneImpl(KtDx11ContextBase* ctx, uint32_t flags, uint32_t color,
                                      float depth, uint32_t stencil) {
    KtDx11Device* dev = g_ktglDx11Device;
    if (ctx->m_cs != NULL) {
        ctx->m_cs->Lock();
    }
    ctx->m_ownerThreadId = GetCurrentThreadId();
    if (ctx->m_isDeferred != 0) {
        KtDx11Device_BeginFrameStats(g_ktglDx11Device);
    }
    KtDx11Surface* bb = dev->m_backBuffer;
    KtDx11Surface* ds = dev->m_depthBuffer;
    if (KtDx11PushRTsAndDSBase_Inline(ctx, &bb, ds, 1, true, flags, color, depth, stencil)) {
        return true;
    }
    if (ctx->m_cs != NULL) {
        ctx->m_cs->Unlock();
    }
    return false;
}

// FUNCTION: KTGL 0x1402cb900
bool KtDx11ContextBase_PushRTsOnly(KtDx11ContextBase* ctx, KtDx11Surface** rts, int32_t rtCount,
                                   bool resetVp, uint32_t clearFlags, uint32_t clearColor) {
    KtDx11RtStackEntry* cur = (ctx->m_rtStackTop >= 0) ? &ctx->m_rtStack[ctx->m_rtStackTop] : NULL;
    KtDx11Surface* localRts[8];
    for (int32_t i = 0; i < rtCount; ++i) {
        if (rts != NULL && rts[i] != NULL) {
            localRts[i] = rts[i];
        } else {
            localRts[i] = cur->rtSurfaces[i];
        }
    }
    return KtDx11PushRTsAndDSBase_Inline(ctx, localRts, NULL, rtCount, resetVp, clearFlags, clearColor, 1.0f, 0);
}

// FUNCTION: KTGL 0x1402cbc00
bool KtDx11ContextBase_PushRTsAndDS(KtDx11ContextBase* ctx, KtDx11Surface** rts, KtDx11Surface* ds,
                                    int32_t rtCount, bool resetVp, uint32_t clearFlags,
                                    uint32_t clearColor, float clearDepth, uint32_t clearStencil) {
    KtDx11RtStackEntry* cur = (ctx->m_rtStackTop >= 0) ? &ctx->m_rtStack[ctx->m_rtStackTop] : NULL;
    KtDx11Surface* localRts[8];
    for (int32_t i = 0; i < rtCount; ++i) {
        if (rts != NULL && rts[i] != NULL) {
            localRts[i] = rts[i];
        } else {
            localRts[i] = cur->rtSurfaces[i];
        }
    }
    if (ds == NULL) {
        ds = cur->dsSurface;
    }
    return KtDx11PushRTsAndDSBase_Inline(ctx, localRts, ds, rtCount, resetVp, clearFlags, clearColor, clearDepth, clearStencil);
}

// FUNCTION: KTGL 0x1402cbf70
bool KtDx11ContextBase_PushDSOnly(KtDx11ContextBase* ctx, KtDx11Surface* ds, bool resetVp,
                                  uint32_t clearFlags, float clearDepth, uint32_t clearStencil) {
    KtDx11RtStackEntry* cur = (ctx->m_rtStackTop >= 0) ? &ctx->m_rtStack[ctx->m_rtStackTop] : NULL;
    if (ds == NULL) {
        ds = cur->dsSurface;
    }
    return KtDx11ContextBase_PushRTsAndDS_Impl(ctx, NULL, ds, 0, resetVp, clearFlags, 0, clearDepth, clearStencil);
}

// Link-bridge shims matching `void` extern declarations in `ktgl_dx11_cmd_internal.h` (lines 431-435)
void KtDx11ContextBase_Begin2DBatch(KtDx11ContextBase* ctx) {
    KtDx11ContextBase_Begin2DImpl(ctx);
}
void KtDx11ContextBase_BeginEvent(KtDx11ContextBase* ctx, uint32_t color, const char* name) {
    KtDx11ContextBase_BeginEventImpl(ctx, color, name);
}
void KtDx11ContextBase_BeginScene(KtDx11ContextBase* ctx, uint32_t flags, uint32_t color,
                                  float depth, uint32_t stencil) {
    KtDx11ContextBase_BeginSceneImpl(ctx, flags, color, depth, stencil);
}

// ============================================================================
// KtFsManager public facade wrappers (0x1402b5ef0, 0x1402b6100 .. 0x1402b62f0): a TU apart from their
// KtFsFileReader callers (ktgl_thread_input.cpp), which call them out of line as in the original
// ============================================================================

// FUNCTION: KTGL 0x1402b5ef0
int32_t KtFsManager::Close(void** pHandle, uint8_t flag) {
    return reinterpret_cast<KtFsCore*>(this)->Close(pHandle, flag);
}

// FUNCTION: KTGL 0x1402b6100
uint64_t KtFsManagerExt::GetPosition(void* handle) {
    return reinterpret_cast<KtFsCore*>(this)->GetPosition(handle);
}

// FUNCTION: KTGL 0x1402b6110
int32_t KtFsManager::GetPriority(void* handle) {
    return reinterpret_cast<KtFsCore*>(this)->GetPriority(handle);
}

// FUNCTION: KTGL 0x1402b6120
uint64_t KtFsManager::GetFileSize(void* handle) {
    return reinterpret_cast<KtFsCore*>(this)->GetFileSize(handle);
}

// FUNCTION: KTGL 0x1402b61d0
int32_t KtFsManager::Open(const char* path, uint32_t a3, uint32_t a4,
                          void** outHandle, void* a6, bool a7) {
    return reinterpret_cast<KtFsCore*>(this)->OpenA(path, a3, a4, outHandle, a6, a7);
}

// FUNCTION: KTGL 0x1402b61f0
int32_t KtFsManagerExt::OpenSub(void* parentHandle, uint64_t offset,
                                uint64_t size, uint32_t flags, uint32_t mode, void** outHandle) {
    return reinterpret_cast<KtFsCore*>(this)->OpenSub(parentHandle, offset, size, flags, mode, outHandle);
}

// FUNCTION: KTGL 0x1402b6220
int32_t KtFsManagerExt::ReadSequential(void* handle, void* dst,
                                       uint64_t size, uint64_t* outRead, bool async) {
    return reinterpret_cast<KtFsCore*>(this)->ReadSequential(handle, dst, size, outRead, async);
}

// FUNCTION: KTGL 0x1402b6240
int32_t KtFsManager::Read(void* handle, uint64_t offset, void* dst,
                          uint64_t size, uint64_t* outRead, bool async) {
    return reinterpret_cast<KtFsCore*>(this)->Read(handle, offset, dst, size, outRead, async);
}

// FUNCTION: KTGL 0x1402b62c0
int32_t KtFsManagerExt::Seek(void* handle, int64_t offset,
                             uint32_t origin, uint64_t* outPos, bool async) {
    return reinterpret_cast<KtFsCore*>(this)->Seek(handle, offset, origin, outPos, async);
}

// FUNCTION: KTGL 0x1402b62f0
void KtFsManager::SetPriority(void* handle, uint32_t prio) {
    reinterpret_cast<KtFsCore*>(this)->SetPriority(handle, prio);
}
