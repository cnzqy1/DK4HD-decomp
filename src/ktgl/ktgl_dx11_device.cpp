#include "ktgl_dx11_dev_internal.h"
#include <d3d10.h>
#include <dwmapi.h>
#include <stdarg.h>
#include <stdio.h>
#include <float.h>
#include <math.h>

__forceinline uint64_t KtGetPerfCounter() {
    return static_cast<uint64_t>(KtglContext::GetTime());
}

// ============================================================================
// Default Callbacks, Resource Destroyers & Deferred Release Queue (0x1402f3480 .. 0x1402f4400)
// ============================================================================

static __forceinline bool KtIsDepthFormatDev(int32_t fmt) {
    uint64_t lo = (fmt < 64) ? (1ULL << fmt) : 0ULL;
    uint64_t hi = (fmt < 64) ? 0ULL : (1ULL << (fmt - 64));
    return ((lo & 0x0001800180380020ULL) != 0) || ((hi & 0x020070000000CC00ULL) != 0);
}

#pragma pack(push, 4)
struct KtDx11CheckFormatParam {
    union {
        const void* p0;
        struct {
            uint32_t type;      // +0x00
            uint32_t width;     // +0x04
        };
    };
    uint32_t height;            // +0x08
    uint32_t arraySize;         // +0x0C
    uint32_t mips;              // +0x10
    int32_t  ktFmt;             // +0x14
    uint32_t unk18;             // +0x18
    uint32_t msaaMode;          // +0x1C
    uint32_t colorSpace;        // +0x20
    bool     flag24;            // +0x24
    bool     flag25;            // +0x25
    bool     flag26;            // +0x26
    uint8_t  pad27;             // +0x27
};
#pragma pack(pop)
static_assert(sizeof(KtDx11CheckFormatParam) == 0x28, "KtDx11CheckFormatParam size");

struct KtDeferredReleaseEntry {
    int32_t type;               // +0x00
    int32_t pad_04;             // +0x04
    void*   ptr;                // +0x08
};
static_assert(sizeof(KtDeferredReleaseEntry) == 16, "KtDeferredReleaseEntry size");

// FUNCTION: KTGL 0x1402f3480
HRESULT KtDx11DefaultCreateTex2D(
    ID3D11Texture2D** outTex, const KtDx11Tex2DCreateHookParam* param, void* user)
{
    (void)user;
    return param->device->CreateTexture2D(&param->desc, param->initData, outTex);
}

// FUNCTION: KTGL 0x1402f34a0
int32_t KtDx11DefaultCheckFormat(uint8_t* outFlag, const void* paramVoid, void* user) {
    (void)user;
    const KtDx11CheckFormatParam* p = (const KtDx11CheckFormatParam*)paramVoid;
    if (!p->flag24 && p->flag25 && KtIsDepthFormatDev(p->ktFmt)) {
        if (p->type == 0 || p->type == 3) {
            *outFlag = 1;
        }
    }
    return 0;
}

// FUNCTION: KTGL 0x1402f3520
int32_t KtDx11DefaultGetFormatInfo(KtDx11FormatInfo* outInfo, const uint32_t* pKtFmt, void* user) {
    (void)user;
    outInfo->texFmt = g_ktglTexResFmtTable[(int32_t)*pKtFmt];
    outInfo->srvFmt0 = g_ktglSrvFmtTable[(int32_t)*pKtFmt].fmt0;
    outInfo->srvFmt1 = g_ktglSrvFmtTable[(int32_t)*pKtFmt].fmt1;
    outInfo->rtvFmt0 = g_ktglRtvFmtTable[(int32_t)*pKtFmt].fmt0;
    outInfo->rtvFmt1 = g_ktglRtvFmtTable[(int32_t)*pKtFmt].fmt1;
    outInfo->uavFmt = g_ktglSrvFmtTable[(int32_t)*pKtFmt].fmt0;
    return 0;
}

// FUNCTION: KTGL 0x1402f35a0
void KtDx11Device::DestroyVertexBufferWrapper(KtDx11VertexBufferWrapper* p) {
    if (p->m_usage == 1) {
        _InterlockedExchangeAdd64(&m_dynamicBufMemBytes, -(int64_t)((uint64_t)p->m_count * 24));
    } else {
        _InterlockedExchangeAdd64(&m_staticBufMemBytes, -(int64_t)((uint64_t)p->m_count * 24));
    }
    p->~KtDx11VertexBufferWrapper();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3610
__declspec(noinline) void KtDx11Device::DestroyBuffer(KtDx11Buffer* p) {
    if (!p->m_isAlias) {
        if (p->m_usage != 1) {
            _InterlockedExchangeAdd64(&m_dynamicBufMemBytes, -(int64_t)p->m_byteSize);
        } else {
            _InterlockedExchangeAdd64(&m_staticBufMemBytes, -(int64_t)p->m_byteSize);
        }
    }
    p->~KtDx11Buffer();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3690
void KtDx11Device::DestroyConstantBuffer(KtDx11ConstantBuffer* p) {
    _InterlockedExchangeAdd64(&m_dynamicBufMemBytes, -(int64_t)p->m_byteSize);
    p->~KtDx11ConstantBuffer();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f36f0
__declspec(noinline) void KtDx11Device::DestroyTextureCube(KtDx11TextureCube* p) {
    if (!p->m_isClone) {
        if (p->m_unk68 || p->m_rts != NULL) {
            _InterlockedExchangeAdd64(&m_dynamicTexMemBytes, -(int64_t)p->CalcMemSize());
        } else {
            _InterlockedExchangeAdd64(&m_staticTexMemBytes, -(int64_t)p->CalcMemSize());
        }
    }
    p->~KtDx11TextureCube();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3780
void KtDx11Device::DestroyDeferredContext(KtDx11ContextBase* p) {
    p->~KtDx11ContextBase();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f37d0
void KtDx11Device::DestroyDevice() {
    EnterCriticalSection(&g_ktgl->refCountLock);
    ID3D11Device* d3dDev = m_d3dDevice;
    IDXGISwapChain* swapChain = m_swapChain;
    HMODULE d3dMod = (HMODULE)m_unk3310;
    KtAllocator64* alloc = g_ktglDx11Device->m_allocator;

    Shutdown();

    if (m_unk32E8) {
        reinterpret_cast<KtSyncRefObject*>(m_unk32E8)->ReleaseSyncInline();
        m_unk32E8 = 0;
    }
    if (m_inputSigLock) {
        m_inputSigLock->ReleaseSyncInline();
        m_inputSigLock = NULL;
    }
    if (m_releaseQueue->data) {
        KtDeferredReleaseQueue* q = m_releaseQueue;
        if (q->data) {
            q->alloc->Free(q->data);
        }
        q->data = NULL;
        q->count = 0;
        q->capacity = 0;
    }
    if (m_unk30B0) {
        HWND hwnd = m_initParam.hwnd ? m_initParam.hwnd : (HWND)m_synParam.field_00;
        SetWindowLongPtrA(hwnd, GWLP_WNDPROC, (LONG_PTR)m_unk30B0);
    }

    this->~KtDx11Device();

    if (swapChain) {
        swapChain->SetFullscreenState(FALSE, NULL);
        swapChain->Release();
    }
    if (d3dDev) {
        d3dDev->Release();
    }
    if (d3dMod) {
        FreeLibrary(d3dMod);
    }
    alloc->Free(this);
    g_ktglDx11Device = NULL;
    LeaveCriticalSection(&g_ktgl->refCountLock);
    reinterpret_cast<KtSyncRefObject*>(g_ktgl)->ReleaseSyncInline();
}

// FUNCTION: KTGL 0x1402f3a70
void KtDx11Device::DestroyShaderCS(KtDx11ComputeShader* p) {
    _InterlockedExchangeAdd64(&m_shaderMemBytes, -(int64_t)(uint64_t)p->m_bytecodeSize);
    p->~KtDx11ComputeShader();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3ad0
void KtDx11Device::DestroyShaderDS(KtDx11DomainShader* p) {
    _InterlockedExchangeAdd64(&m_shaderMemBytes, -(int64_t)(uint64_t)p->m_bytecodeSize);
    p->~KtDx11DomainShader();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3b30
void KtDx11Device::DestroyShaderGS(KtDx11GeometryShader* p) {
    _InterlockedExchangeAdd64(&m_shaderMemBytes, -(int64_t)(uint64_t)p->m_bytecodeSize);
    p->~KtDx11GeometryShader();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3b90
void KtDx11Device::DestroyShaderHS(KtDx11HullShader* p) {
    _InterlockedExchangeAdd64(&m_shaderMemBytes, -(int64_t)(uint64_t)p->m_bytecodeSize);
    p->~KtDx11HullShader();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3bf0
void KtDx11Device::DestroyShaderPS(KtDx11PixelShader* p) {
    _InterlockedExchangeAdd64(&m_shaderMemBytes, -(int64_t)(uint64_t)p->m_bytecodeSize);
    p->~KtDx11PixelShader();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3c50
void KtDx11Device::DestroyShaderVS(KtDx11VertexShader* p) {
    _InterlockedExchangeAdd64(&m_shaderMemBytes, -(int64_t)(uint64_t)p->m_bytecodeSize);
    p->~KtDx11VertexShader();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3cb0
__declspec(noinline) void KtDx11Device::DestroyIndexBuffer(KtDx11IndexBuffer* p) {
    if (p->m_isDynamic) {
        uint32_t bytes = ((p->m_dxgiFormat == DXGI_FORMAT_R16_UINT) ? 2u : 4u) * p->m_count;
        _InterlockedExchangeAdd64(&m_dynamicBufMemBytes, -(int64_t)(uint64_t)bytes);
    } else {
        uint32_t bytes = ((p->m_dxgiFormat == DXGI_FORMAT_R16_UINT) ? 2u : 4u) * p->m_count;
        _InterlockedExchangeAdd64(&m_staticBufMemBytes, -(int64_t)(uint64_t)bytes);
    }
    p->~KtDx11IndexBuffer();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3d40
__declspec(noinline) void KtDx11Device::DestroyInputSignature(KtDx11InputSignature* p) {
    KtCriticalSectionObj* lock = m_inputSigLock;
    lock->Lock();
    KtDx11InputSignature* cur = m_inputSigList;
    KtDx11InputSignature* prev = NULL;
    while (cur) {
        if (cur == p) {
            if (prev) {
                prev->m_next = p->m_next;
            } else {
                m_inputSigList = p->m_next;
            }
            break;
        }
        prev = cur;
        cur = cur->m_next;
    }
    lock->Unlock();
    p->~KtDx11InputSignature();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3e00
void KtDx11Device::DestroyRenderTarget(KtDx11RenderTarget* p) {
    if (p->m_owned) {
        p->m_refCount = 1;
        return;
    }
    _InterlockedExchangeAdd64(&m_dynamicTexMemBytes, -(int64_t)p->CalcMemSize());
    p->~KtDx11RenderTarget();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3e80
void KtDx11Device::DestroyTextureGroup(KtDx11TextureGroup* p) {
    if (p->m_memSize != 0) {
        _InterlockedExchangeAdd64(&m_staticTexMemBytes, -(int64_t)p->m_memSize);
    }
    p->~KtDx11TextureGroup();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3ee0
void KtDx11Device::DestroyTextureGroupData(KtDx11TextureGroupData* p) {
    p->~KtDx11TextureGroupData();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3f30
__declspec(noinline) void KtDx11Device::DestroyTexture2D(KtDx11Texture2D* p) {
    if (!p->m_isClone) {
        if (p->m_unk70 || p->m_rts != NULL || p->m_uavArray != NULL) {
            _InterlockedExchangeAdd64(&m_dynamicTexMemBytes, -(int64_t)p->CalcMemSize());
        } else {
            _InterlockedExchangeAdd64(&m_staticTexMemBytes, -(int64_t)p->CalcMemSize());
        }
    }
    p->~KtDx11Texture2D();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f3fd0
__declspec(noinline) void KtDx11Device::DestroyVertexDecl(KtDx11VertexDecl* p) {
    KtCriticalSectionObj* lock = m_inputSigLock;
    lock->Lock();
    if (p->m_refCount > 0) {
        lock->Unlock();
        return;
    }
    KtDx11VertexDecl* cur = (KtDx11VertexDecl*)m_unk30E8;
    KtDx11VertexDecl* prev = NULL;
    while (cur) {
        if (cur == p) {
            if (prev) {
                prev->m_next = p->m_next;
            } else {
                m_unk30E8 = p->m_next;
            }
            break;
        }
        prev = cur;
        cur = cur->m_next;
    }
    for (KtDx11InputSignature* sig = m_inputSigList; sig != NULL; sig = sig->m_next) {
        sig->RemoveCacheEntry(p);
    }
    lock->Unlock();
    p->~KtDx11VertexDecl();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f40f0
void KtDx11Device::DestroyVertexBuffer(KtDx11VertexBuffer* p) {
    if (!p->m_allowStreamOut) {
        if (p->m_isDynamic) {
            _InterlockedExchangeAdd64(&m_dynamicBufMemBytes, -(int64_t)p->m_byteSize);
        } else {
            _InterlockedExchangeAdd64(&m_staticBufMemBytes, -(int64_t)p->m_byteSize);
        }
    }
    p->~KtDx11VertexBuffer();
    m_allocator->Free(p);
}

// FUNCTION: KTGL 0x1402f4170
__declspec(noinline) void KtDx11Device::DestroyTexture3D(KtDx11Texture3D* p) {
    if (p->m_unk68 || p->m_uavArray != NULL) {
        _InterlockedExchangeAdd64(&m_dynamicTexMemBytes, -(int64_t)p->CalcMemSize());
    } else {
        _InterlockedExchangeAdd64(&m_staticTexMemBytes, -(int64_t)p->CalcMemSize());
    }
    p->~KtDx11Texture3D();
    m_allocator->Free(p);
}

static __forceinline void EraseReleaseQueueAt(KtDeferredReleaseQueue* q, size_t idx) {
    uint64_t n = q->count;
    if (idx < n) {
        q->count = n - 1;
        memmove((KtDeferredReleaseEntry*)q->data + idx,
                (KtDeferredReleaseEntry*)q->data + idx + 1,
                (n - idx) * sizeof(KtDeferredReleaseEntry) - sizeof(KtDeferredReleaseEntry));
    }
}

// FUNCTION: KTGL 0x1402f4200
void KtDx11Device::FlushDeferredReleaseQueue() {
    while (m_releaseQueue->count != 0) {
        KtDeferredReleaseEntry e = ((KtDeferredReleaseEntry*)m_releaseQueue->data)[0];
        EraseReleaseQueueAt(m_releaseQueue, 0);
        switch (e.type) {
        case 0:
            DestroyTexture2D((KtDx11Texture2D*)e.ptr);
            break;
        case 1:
            DestroyTextureCube((KtDx11TextureCube*)e.ptr);
            break;
        case 2:
            DestroyTexture3D((KtDx11Texture3D*)e.ptr);
            break;
        case 3:
            DestroyTextureGroup((KtDx11TextureGroup*)e.ptr);
            break;
        case 4:
            DestroyTextureGroupData((KtDx11TextureGroupData*)e.ptr);
            break;
        case 5:
            DestroyRenderTarget((KtDx11RenderTarget*)e.ptr);
            break;
        case 6:
            DestroyShaderCS((KtDx11ComputeShader*)e.ptr);
            break;
        case 7:
            DestroyShaderDS((KtDx11DomainShader*)e.ptr);
            break;
        case 8:
            DestroyShaderGS((KtDx11GeometryShader*)e.ptr);
            break;
        case 9:
            DestroyShaderHS((KtDx11HullShader*)e.ptr);
            break;
        case 10:
            DestroyShaderPS((KtDx11PixelShader*)e.ptr);
            break;
        case 11:
            DestroyShaderVS((KtDx11VertexShader*)e.ptr);
            break;
        case 12:
            DestroyVertexBuffer((KtDx11VertexBuffer*)e.ptr);
            break;
        case 13:
            DestroyIndexBuffer((KtDx11IndexBuffer*)e.ptr);
            break;
        case 14:
            DestroyVertexDecl((KtDx11VertexDecl*)e.ptr);
            break;
        case 15:
            DestroyInputSignature((KtDx11InputSignature*)e.ptr);
            break;
        case 16:
            DestroyVertexBufferWrapper((KtDx11VertexBufferWrapper*)e.ptr);
            break;
        case 17:
            DestroyBuffer((KtDx11Buffer*)e.ptr);
            break;
        case 18:
            DestroyConstantBuffer((KtDx11ConstantBuffer*)e.ptr);
            break;
        default:
            break;
        }
    }
}

// ============================================================================
// KtDx11Device Queue, Format Checks, G1T, Present, Shutdown, WndProc
// (0x1402f5a40 .. 0x1402f8aad)
// ============================================================================

static __forceinline uint8_t KtIsCompressedFormatDev(uint32_t fmt) {
    uint64_t lo = (fmt < 64u) ? (1ULL << fmt) : 0ULL;
    uint64_t hi = (fmt < 64u) ? 0ULL : (1ULL << (fmt - 64u));
    return (((lo & 0x00000000000701C0ULL) != 0) || ((hi & 0x0000007FFFCF0180ULL) != 0)) ? 1 : 0;
}

// FUNCTION: KTGL 0x1402f5a40
void KtDx11Device::EnqueueDeferredRelease(int32_t type, void* ptr) {
    KtDeferredReleaseQueue* q = m_releaseQueue;
    KtDeferredReleaseEntry entry;
    entry.type = type;
    entry.ptr = ptr;
    int32_t need = (int32_t)q->count - (int32_t)q->capacity + 1;
    if (need > 0) {
        int64_t grow = ((int64_t)need + 63) & ~63LL;
        q->data = q->alloc->Realloc(
            q->data,
            (size_t)((q->capacity + (uint64_t)grow) * sizeof(KtDeferredReleaseEntry)),
            KtAllocHint(5, NULL));
        q->capacity += (uint64_t)grow;
    }
    ((KtDeferredReleaseEntry*)q->data)[q->count] = entry;
    q->count++;
}

// FUNCTION: KTGL 0x1402f5bc0
__declspec(noinline) bool KtDx11Device::ResizeStageConstantBuffer(int32_t stage, uint32_t slot, uint32_t newSize) {
    KtDx11ContextBase* ctx = m_contextListHead;
    uint32_t oldSize = m_cbufSizes[stage][slot];
    while (ctx) {
        if (!ctx->ResizeConstantBuffer((uint32_t)stage, slot, oldSize, newSize)) {
            return false;
        }
        ctx = ctx->m_next;
    }
    m_cbufSizes[stage][slot] = newSize;
    return true;
}

// FUNCTION: KTGL 0x1402f5c80
KtDx11InputSignature* KtDx11Device::FindInputSignature(ID3D11ShaderReflection* refl) {
    for (KtDx11InputSignature* sig = m_inputSigList; sig != NULL; sig = sig->m_next) {
        if (sig->Matches(refl)) {
            return sig;
        }
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402f5d20
bool KtDx11Device::LoadD3D9PerfMarkers(void** outBegin, void** outEnd) {
    if (m_unk3310 == 0) {
        HMODULE mod = LoadLibraryA("d3d9.dll");
        m_unk3310 = (uint64_t)mod;
        if (!mod) {
            return false;
        }
        m_unk3318 = (uint64_t)GetProcAddress(mod, "D3DPERF_BeginEvent");
        m_unk3320 = (uint64_t)GetProcAddress((HMODULE)m_unk3310, "D3DPERF_EndEvent");
    }
    *outBegin = (void*)m_unk3318;
    *outEnd = (void*)m_unk3320;
    return true;
}

// FUNCTION: KTGL 0x1402f5df0
__declspec(noinline) uint32_t KtDx11Device::AdjustG1TMipLevels(
    KtG1tTexHeader* hdr, uint32_t skipMips, uint32_t maxMipLog2, KtG1tExtHeader* extHdr)
{
    uint32_t i = 0;
    uint32_t dropped = 0;
    for (; i < skipMips; ++i) {
        if (hdr->mipCount <= 1) {
            break;
        }
        if (hdr->widthPow > 0) {
            hdr->widthPow--;
        }
        if (hdr->heightPow > 0) {
            hdr->heightPow--;
        }
        if (hdr->unk24 > 0) {
            hdr->unk24--;
        }
        if (extHdr) {
            if (extHdr->width > 1) {
                extHdr->width >>= 1;
            }
            if (extHdr->height > 1) {
                extHdr->height >>= 1;
            }
        }
        dropped++;
        hdr->mipCount--;
    }

    if (maxMipLog2 < 0x7FFFFFFFu) {
        uint32_t maxDimLog2;
        if (extHdr) {
            uint32_t maxDim = (extHdr->width >= extHdr->height) ? extHdr->width : extHdr->height;
            maxDimLog2 = 0;
            while ((1u << maxDimLog2) < maxDim) {
                maxDimLog2++;
            }
        } else {
            uint32_t hp = hdr->heightPow;
            uint32_t wp = hdr->widthPow;
            maxDimLog2 = hp;
            if (wp >= hp) {
                maxDimLog2 = wp;
            }
        }

        if (maxDimLog2 > maxMipLog2) {
            uint32_t extra = maxDimLog2 - maxMipLog2;
            uint32_t maxDrop = hdr->mipCount - 1;
            if (extra > maxDrop) {
                extra = maxDrop;
            }
            hdr->mipCount -= extra;
            hdr->widthPow = (hdr->widthPow > extra) ? (hdr->widthPow - extra) : 0;
            hdr->heightPow = (hdr->heightPow > extra) ? (hdr->heightPow - extra) : 0;
            hdr->unk24 = (hdr->unk24 > extra) ? (hdr->unk24 - extra) : 0;
            if (extHdr) {
                uint32_t w = extHdr->width >> extra;
                extHdr->width = (w >= 1u) ? w : 1u;
                uint32_t h = extHdr->height >> extra;
                extHdr->height = (h >= 1u) ? h : 1u;
            }
            return dropped + extra;
        }
    }
    return dropped;
}

// FUNCTION: KTGL 0x1402f6090
void KtDx11Device::Destroy() {
    DestroyDevice();
}

// FUNCTION: KTGL 0x1402f60e0
bool KtDx11Device::CheckRenderTargetSupport(
    int32_t type, int32_t ktFmt, int32_t msaaMode, int32_t viewIdx)
{
    switch (type) {
    case 0:
    case 3:
        break;
    case 1:
    case 2:
    case 4:
        if (msaaMode != 0) {
            return false;
        }
        break;
    default:
        return false;
    }
    if (CheckFormatSupport(type, ktFmt)) {
        DXGI_FORMAT dxgiFmt = (DXGI_FORMAT)(&g_ktglRtvFmtTable[ktFmt].fmt0)[viewIdx];
        if (dxgiFmt != DXGI_FORMAT_UNKNOWN) {
            UINT numQuality;
            if (SUCCEEDED(m_d3dDevice->CheckMultisampleQualityLevels(
                    dxgiFmt, g_ktglMsaaSampleCounts[msaaMode], &numQuality))
                && numQuality != 0) {
                return true;
            }
        }
    }
    return false;
}

static __forceinline ID3D11Texture2D* KtCallCreateTex2D(
    KtDx11Device* dev, const D3D11_TEXTURE2D_DESC* desc, const D3D11_SUBRESOURCE_DATA* initData)
{
    KtDx11Tex2DCreateHookParam param;
    param.device = dev->m_d3dDevice;
    param.desc = *desc;
    param.initData = initData;

    ID3D11Texture2D* tex;
    HRESULT hr = dev->m_createTex2DFn(&tex, &param, dev->m_cbUser2);
    if (FAILED(hr)) {
        dev->NotifyError(hr);
        return NULL;
    }
    return tex;
}

// FUNCTION: KTGL 0x1402f61b0
bool KtDx11Device::CheckTexture2DSupport(int8_t ktFmt, int8_t srvFmt) {
    KtDx11FormatInfo fmtInfo;
    GetFormatInfo(&fmtInfo, (uint32_t)(int32_t)ktFmt);
    if (fmtInfo.texFmt != DXGI_FORMAT_UNKNOWN) {
        D3D11_TEXTURE2D_DESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.Width = 32;
        desc.Height = 32;
        desc.MipLevels = 1;
        desc.ArraySize = 1;
        desc.Format = (DXGI_FORMAT)fmtInfo.texFmt;
        desc.SampleDesc.Count = g_ktglMsaaSampleCounts[0];
        desc.SampleDesc.Quality = m_msaaQuality[0];
        desc.Usage = D3D11_USAGE_DEFAULT;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        desc.CPUAccessFlags = 0;
        desc.MiscFlags = 0;

        ID3D11Texture2D* tex = KtCallCreateTex2D(this, &desc, NULL);
        if (tex) {
            ID3D11ShaderResourceView* srv = CreateTex2DSRV(
                tex, (DXGI_FORMAT)g_ktglSrvFmtTable[(int32_t)srvFmt].fmt0, 0, 1, false);
            tex->Release();
            if (!srv) {
                return false;
            }
            srv->Release();
            return true;
        }
    }
    return false;
}

// FUNCTION: KTGL 0x1402f63a0
bool KtDx11Device::CheckMsaaSupport(int32_t ktFmt, int32_t msaaMode, int32_t viewIdx) {
    DXGI_FORMAT dxgiFmt = (DXGI_FORMAT)((const uint32_t*)g_ktglRtvFmtTable)[(int64_t)ktFmt * 2 + (int64_t)viewIdx];
    if (dxgiFmt == DXGI_FORMAT_UNKNOWN) {
        return false;
    }
    UINT numQuality;
    return (SUCCEEDED(m_d3dDevice->CheckMultisampleQualityLevels(
        dxgiFmt, g_ktglMsaaSampleCounts[msaaMode], &numQuality)) && numQuality != 0) ? true : false;
}

// FUNCTION: KTGL 0x1402f6420
__declspec(noinline) bool KtDx11Device::CheckFormatSupport(int32_t type, int32_t ktFmt) {
    DXGI_FORMAT dxgiFmt = (DXGI_FORMAT)g_ktglSrvFmtTable[ktFmt].fmt0;
    if (dxgiFmt == DXGI_FORMAT_UNKNOWN) {
        return false;
    }
    UINT support;
    if (FAILED(m_d3dDevice->CheckFormatSupport(dxgiFmt, &support))) {
        return false;
    }
    UINT mask = 0;
    switch (type) {
    case 0:
    case 3:
        mask = 0x20;
        break;
    case 1:
    case 4:
        mask = 0x80;
        break;
    case 2:
        mask = 0x40;
        break;
    default:
        break;
    }
    return (support & mask) != 0;
}

// FUNCTION: KTGL 0x1402f64f0
bool KtDx11Device::LoadG1TMips(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub,
    D3D11_SUBRESOURCE_DATA* outSubs, const KtG1tTexHeader* texHdr,
    const KtG1tExtHeader* extHdr, uint32_t* pSliceBase)
{
    KtAllocator64* alloc = m_initParam.tempAlloc;
    if (!alloc) {
        alloc = m_allocator;
    }

    bool failed = false;
    int32_t arraySlices = (int32_t)extHdr->u8.sliceCnt;
    uint32_t fmt = texHdr->format;
    bool isBc = KtIsCompressedFormatDev(fmt) != 0;
    uint32_t pitchUnit = g_ktglFmtBppTable[fmt] >> (isBc ? 1 : 3);

    int32_t skipW = (int32_t)extHdr->width;
    int32_t skipH = (int32_t)extHdr->height;
    uint8_t skippedMips = sub->bfDroppedMips;
    for (uint32_t i = 0; i < skippedMips; ++i) {
        int64_t alignedW = isBc ? ((int64_t)(skipW + 3) & ~3LL) : (int64_t)skipW;
        int32_t sliceBytes = (int32_t)alignedW * (int32_t)pitchUnit * skipH;
        if (isBc) {
            sliceBytes >>= 2;
        }
        reader->Skip((uint64_t)(int64_t)(sliceBytes * arraySlices));
        if (skipW > 1) {
            skipW /= 2;
        }
        if (skipH > 1) {
            skipH /= 2;
        }
    }

    uint32_t mipCount = sub->bfMipCount;
    int32_t w = (int32_t)sub->width;
    int32_t h = (int32_t)sub->height;
    for (uint32_t mip = 0; mip < mipCount; ++mip) {
        for (int32_t s = 0; s < arraySlices; ++s) {
            int64_t alignedW = isBc ? ((int64_t)(w + 3) & ~3LL) : (int64_t)w;
            uint32_t rowPitch = (uint32_t)((int32_t)alignedW * (int32_t)pitchUnit);
            uint64_t sliceBytes;
            if (isBc) {
                uint64_t alignedH = (uint64_t)((int64_t)(h + 3) & ~3LL);
                sliceBytes = (alignedH * rowPitch) >> 2;
            } else {
                sliceBytes = (uint32_t)(rowPitch * h);
            }
            void* mem = alloc->Alloc(sliceBytes, KtAllocHint(5, NULL));
            if (!mem) {
                failed = true;
                break;
            }
            if (sliceBytes != reader->Read(mem, 0, sliceBytes)) {
                failed = true;
                break;
            }
            D3D11_SUBRESOURCE_DATA* dst = &outSubs[(*pSliceBase + (uint32_t)s) * mipCount + mip];
            dst->pSysMem = mem;
            dst->SysMemPitch = rowPitch;
        }
        if (w > 1) {
            w /= 2;
        }
        if (h > 1) {
            h /= 2;
        }
    }
    *pSliceBase += (uint32_t)arraySlices;
    return !failed;
}

// FUNCTION: KTGL 0x1402f68a0
void KtDx11Device::Present(const KtDx11PresentParam* param) {
    uint64_t t0 = KtGetPerfCounter();
    KickCmdBuffer(true);

    uint32_t bufIdx = m_curBufIdx;
    ExecuteCmdLists(m_cmdListRings[bufIdx].writeIdx, true, &m_waitTicks);

    m_chunkCountPrev = m_chunkCountCur;
    m_chunkCountCur = 0;

    uint32_t usedBytes = m_synParam.cmdCfg.field_08 * m_wrapCountPrev
        + (uint32_t)((((uint32_t*)m_cmdBufCur - m_fenceBufs[bufIdx]) * 4));
    m_cmdBufUsedCur = usedBytes;
    m_cmdBufUsedMax = (m_cmdBufUsedMax >= usedBytes) ? m_cmdBufUsedMax : usedBytes;

    ResetForNextFrame(0);
    FlushDeferredReleaseQueue();

    if (!param) {
        param = &m_initParam.present;
    }
    if (m_lock) {
        m_lock->Lock();
    }
    m_d3dCtx->Flush();
    if (param->flag) {
        if (param->swapChain) {
            param->swapChain->Present(0, 0);
        } else if (m_swapChain) {
            m_swapChain->Present(0, DXGI_PRESENT_TEST);
        }
    } else if (m_swapChain) {
        m_swapChain->Present(m_displayParam.syncInterval, 0);
    }
    if (m_lock) {
        m_lock->Unlock();
    }

    uint64_t t1 = KtGetPerfCounter();
    m_unk32E0 = t1 - t0;
    float frameMs = (float)(t0 - m_unk32F0) * 1000.0f / (float)g_ktgl->qpcFreq;
    *(float*)&m_unk32F8 = frameMs;
    m_unk32F0 = KtGetPerfCounter();
}

// FUNCTION: KTGL 0x1402f6ac0
bool KtDx11Device::ReadG1TFileHeader(KtFileReaderDx11* reader, KtG1tFileHeader* outHeader) {
    if (reader->Read(outHeader, 0, 0x14) != 0x14) {
        return false;
    }
    if (outHeader->magic != 0x47315447u) {
        return false;
    }
    uint32_t ver = outHeader->version;
    if (ver == 0x30303530u) {
    } else if (ver == 0x30303430u) {
    } else if (ver == 0x30303330u) {
    } else if (ver == 0x30303230u) {
    } else if (ver >= 0x30303630u && ver <= 0x30303634u) {
    } else {
        return false;
    }

    if (ver >= 0x30303530u) {
        if (reader->Read(&outHeader->platform, 0, 8) != 8) {
            return false;
        }
        if (outHeader->platform != 0 && outHeader->platform != 10) {
            return false;
        }
        uint64_t skipBytes = (uint64_t)outHeader->headerSize - 0x1C;
        if (skipBytes != 0) {
            reader->Skip(skipBytes);
        }
    } else {
        uint64_t skipBytes = (uint64_t)outHeader->headerSize - 0x14;
        outHeader->extraSize = 0;
        if (skipBytes != 0) {
            reader->Skip(skipBytes);
        }
    }
    return true;
}

// FUNCTION: KTGL 0x1402f7980
bool KtDx11Device::SetBackBufferColorSpace(int32_t colorSpace) {
    if ((int32_t)m_backBufferRT->m_unk60 != colorSpace) {
        WaitCmdFence(InsertCmdFence());
    }
    WaitGpuFence(InsertGpuFence());

    if (m_backBufferRT) {
        m_backBufferRT->ReleaseNoRet();
        m_backBufferRT = NULL;
    }
    if (m_unk30C0) {
        ((KtDx11Texture2D*)m_unk30C0)->ReleaseNoRet();
        m_unk30C0 = NULL;
    }
    if (m_unk30D8) {
        ((KtDx11RenderTarget*)m_unk30D8)->ReleaseNoRet();
        m_unk30D8 = NULL;
    }

    int32_t w = (int32_t)m_synParam.field_6C;
    if (w <= 0) {
        w = (int32_t)m_displayParam.width;
    }
    int32_t h = (int32_t)m_synParam.field_70;
    if (h <= 0) {
        h = (int32_t)m_displayParam.height;
    }

    DXGI_FORMAT fmt = (DXGI_FORMAT)(&g_ktglRtvFmtTable[(int32_t)m_displayParam.field_0C].fmt0)[colorSpace];
    HRESULT hr = m_swapChain->ResizeBuffers(
        m_displayParam.bufferCount, (UINT)w, (UINT)h, fmt, m_synParam.field_68);
    if (FAILED(hr)) {
        NotifyError(hr);
        return false;
    }

    ID3D11Texture2D* backBuf = NULL;
    hr = m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backBuf);
    if (FAILED(hr)) {
        NotifyError(hr);
        return false;
    }

    m_unk30D8 = CreateBackBufferRT(
        (uint32_t)w, (uint32_t)h, m_displayParam.field_0C,
        m_displayParam.field_1C, (uint32_t)colorSpace, backBuf);
    if (backBuf) {
        backBuf->Release();
        backBuf = NULL;
    }
    if (!m_unk30D8) {
        return false;
    }

    if ((int32_t)m_displayParam.width == w && (int32_t)m_displayParam.height == h && !m_synParam.field_3E) {
        m_backBufferRT = (KtDx11RenderTarget*)m_unk30D8;
        m_backBufferRT->AddRefNoLock();
    } else {
        uint32_t rtMsaa = m_displayParam.field_1C;
        uint32_t rtFmt = m_displayParam.field_0C;
        uint32_t rtH = m_displayParam.height;
        m_unk30C0 = CreateRenderTargetTex2D(
            m_displayParam.width, rtH, 1,
            rtFmt, rtMsaa, (uint32_t)colorSpace,
            false, 0, false, m_checkFormatFn, m_cbUser1);
        if (!m_unk30C0) {
            return false;
        }
        m_backBufferRT = ((KtDx11Texture2D*)m_unk30C0)->m_rts;
        m_backBufferRT->AddRefNoLock();
    }
    m_displayParam.field_2C = (uint32_t)colorSpace;
    return true;
}

// FUNCTION: KTGL 0x1402f7e20
void KtDx11Device::SetDefaultTexture(KtSyncRefObject* tex) {
    if (tex) {
        tex->AddRefSyncInline();
    }
    if (m_unk32E8) {
        reinterpret_cast<KtSyncRefObject*>(m_unk32E8)->ReleaseSyncInline();
    }
    m_unk32E8 = (uint64_t)tex;
}

// FUNCTION: KTGL 0x1402f7f00
bool KtDx11SetGamma(KtDx11Device** pDev, float gamma) {
    IDXGIOutput* out;
    HRESULT hr = (*pDev)->m_swapChain->GetContainingOutput(&out);
    if (SUCCEEDED(hr)) {
        DXGI_GAMMA_CONTROL_CAPABILITIES caps;
        hr = out->GetGammaControlCapabilities(&caps);
        if (SUCCEEDED(hr)) {
            DXGI_GAMMA_CONTROL ctrl = { { 1.0f } };
            ctrl.Scale.Blue = 1.0f;
            ctrl.Scale.Green = 1.0f;
            ctrl.Scale.Red = 1.0f;
            ctrl.Offset.Green = 0.0f;
            ctrl.Offset.Blue = 0.0f;
            ctrl.Offset.Red = 0.0f;
            uint32_t numPts = caps.NumGammaControlPoints;
            for (uint32_t i = 0; i < numPts; ++i) {
                float v = powf((float)i / (float)(numPts - 1), gamma);
                ctrl.GammaCurve[i].Red = v;
                ctrl.GammaCurve[i].Green = v;
                ctrl.GammaCurve[i].Blue = v;
            }
            hr = out->SetGammaControl(&ctrl);
        }
        out->Release();
    }
    (*pDev)->m_gamma = gamma;
    return (hr < 0) ? false : true;
}

// FUNCTION: KTGL 0x1402f82c0
void KtDx11Device::Shutdown() {
    for (KtDx11ContextBase* ctx = m_contextListHead; ctx != NULL; ctx = ctx->m_next) {
        ctx->ShutdownContext();
    }
    if (m_unk3100) {
        ((KtRefObject*)m_unk3100)->ReleaseNoRet();
        m_unk3100 = NULL;
    }
    m_unk3108 = NULL;

    KtRefObject** arr = (KtRefObject**)&m_unk3110;
    for (int i = 0; i < 10; ++i) {
        if (arr[i]) {
            arr[i]->ReleaseNoRet();
            arr[i] = NULL;
        }
    }
    if (m_unk3160) {
        ((KtSyncRefObject*)m_unk3160)->ReleaseSyncInline();
        m_unk3160 = NULL;
    }
    if (m_unk3168) {
        ((IUnknown*)m_unk3168)->Release();
        m_unk3168 = NULL;
    }
    if (m_gpuQueries) {
        for (uint32_t i = 0; i < m_synParam.field_08; ++i) {
            if (m_gpuQueries[i].beginQuery) {
                m_gpuQueries[i].beginQuery->Release();
                m_gpuQueries[i].beginQuery = NULL;
            }
            if (m_gpuQueries[i].endQuery) {
                m_gpuQueries[i].endQuery->Release();
                m_gpuQueries[i].endQuery = NULL;
            }
            if (m_gpuQueries[i].disjointQuery) {
                m_gpuQueries[i].disjointQuery->Release();
                m_gpuQueries[i].disjointQuery = NULL;
            }
        }
        m_allocator->Free(m_gpuQueries);
        m_gpuQueries = NULL;
    }
    if (m_backBufferRT) {
        m_backBufferRT->ReleaseNoRet();
        m_backBufferRT = NULL;
    }
    if (m_unk30C0) {
        ((KtRefObject*)m_unk30C0)->ReleaseNoRet();
        m_unk30C0 = NULL;
    }
    if (m_depthStencilRT) {
        m_depthStencilRT->ReleaseNoRet();
        m_depthStencilRT = NULL;
    }
    if (m_unk30D0) {
        ((KtRefObject*)m_unk30D0)->ReleaseNoRet();
        m_unk30D0 = NULL;
    }
    if (m_unk30D8) {
        ((KtRefObject*)m_unk30D8)->ReleaseNoRet();
        m_unk30D8 = NULL;
    }
    if (m_unk3088) {
        ((IUnknown*)m_unk3088)->Release();
        m_unk3088 = NULL;
    }
    FlushDeferredReleaseQueue();
}

// FUNCTION: KTGL 0x1402f85e0
void KtDx11Device::BlitOffscreenToBackBuffer() {
    if (!m_unk30C0 || m_backBufferRT == (KtDx11RenderTarget*)m_unk30D8) {
        return;
    }
    if (!PushRTsOnly((KtDx11RenderTarget**)&m_unk30D8, 1, true, 0, 0)) {
        return;
    }
    if (Begin2D()) {
        if (m_unk1C0) {
            *(uint32_t*)m_cmdBufCur = 0x0Bu;
            m_cmdBufCur += 4;
            m_unk1C0 = 0;
        }
        if (m_unk1BE) {
            *(uint32_t*)m_cmdBufCur = 0x17u;
            m_cmdBufCur += 4;
            m_unk1BE = 0;
        }

        int32_t rtW = (int32_t)m_displayParam.width;
        int32_t rtH = (int32_t)m_displayParam.height;
        float rtAspect = (float)rtW / (float)rtH;
        int32_t winW = ((int32_t)m_synParam.field_6C > 0) ? (int32_t)m_synParam.field_6C : rtW;
        int32_t winH = ((int32_t)m_synParam.field_70 > 0) ? (int32_t)m_synParam.field_70 : rtH;
        float winAspect = (float)winW / (float)winH;

        float dstRect[4];
        float* r = dstRect;
        if (winAspect >= rtAspect) {
            float sw = (float)winH * rtAspect;
            float x0 = ((float)winW - sw) * 0.5f;
            r[3] = (float)winH;
            r[1] = 0.0f;
            r[0] = x0;
            r[2] = x0 + sw;
        } else {
            float sh = (float)winW / rtAspect;
            float y0 = ((float)winH - sh) * 0.5f;
            r[2] = (float)winW;
            r[0] = 0.0f;
            r[1] = y0;
            r[3] = y0 + sh;
        }

        float uv[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
        KtColor color;
        if (m_unk30E0) {
            color.r = 0; color.g = 0; color.b = 0; color.a = 0;
            Set2DShader(0, NULL);
            int32_t bar[4];
            bar[0] = 0;
            bar[1] = 0;
            if (winAspect >= rtAspect) {
                bar[2] = (int32_t)ceilf(dstRect[0]);
                bar[3] = winH;
                DrawQuadI(bar, uv, color, 0.0f);
                bar[0] = (int32_t)dstRect[2];
                bar[2] = winW;
                DrawQuadI(bar, uv, color, 0.0f);
            } else {
                bar[2] = winW;
                bar[3] = (int32_t)ceilf(dstRect[1]);
                DrawQuadI(bar, uv, color, 0.0f);
                bar[1] = (int32_t)dstRect[3];
                bar[3] = winH;
                DrawQuadI(bar, uv, color, 0.0f);
            }
        }

        color.r = 255; color.g = 255; color.b = 255; color.a = 255;
        Set2DShader(5, m_gammaPS);
        uint32_t paramHandle = m_gammaPS->FindUniform("gamma");
        float gammaVal = m_synParam.field_3C ? m_gamma : 1.0f;
        uint32_t* pCmd = (uint32_t*)m_cmdBufCur;
        pCmd[0] = 0x10039u;
        pCmd[1] = paramHandle;
        memcpy(&pCmd[2], &gammaVal, sizeof(float));
        m_cmdBufCur += 12;

        SetTextureCmd(4, 0, &((KtDx11Texture2D*)m_unk30C0)->m_data);
        DrawQuadF(r, uv, color, 0.0f);
        End2D();
    }
    PopRenderTargetCmd(0);
}

// FUNCTION: KTGL 0x1402f8a00
LRESULT CALLBACK KtDx11Device::WndProcHook(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    KtDx11Device* dev = g_ktglDx11Device;
    if (msg == WM_ACTIVATEAPP && (dev->m_initParam.wndFlags & 1) && !dev->m_synParam.field_3C) {
        if (LOWORD(wParam) == 0) {
            ShowWindow(hwnd, SW_MINIMIZE);
        } else {
            ShowWindow(hwnd, SW_RESTORE);
            dev->m_swapChain->SetFullscreenState(TRUE, (IDXGIOutput*)dev->m_unk3088);
        }
    }
    return CallWindowProcA((WNDPROC)dev->m_unk30B0, hwnd, msg, wParam, lParam);
}

// ============================================================================
// KtDx11Device G1T Loading, Tex2D/3D, UAV, VertexDecl, VertexBuffer
// (0x1402f17b0 .. 0x1402f33b1)
// ============================================================================

// FUNCTION: KTGL 0x1402f17b0
__declspec(noinline) KtDx11TextureGroup* KtDx11Device::LoadTextureGroupFromG1T(
    KtFileReaderDx11* reader, uint32_t skipMips, uint32_t maxMipLog2)
{
    KtG1tFileHeader fileHdr;
    if (!ReadG1TFileHeader(reader, &fileHdr)) {
        return NULL;
    }
    int64_t skipBytes = (int64_t)fileHdr.numTextures * 4;
    if (skipBytes != 0) {
        reader->Skip((uint64_t)skipBytes);
    }
    KtDx11TextureGroup* group = AllocTextureGroup(
        (uint32_t)fileHdr.numTextures, (uint32_t)fileHdr.numTextures, fileHdr.extraSize);
    if (!group) {
        return NULL;
    }
    if (!LoadTextureGroupBody(group, NULL, reader, skipMips, maxMipLog2, &fileHdr, 3, NULL)) {
        group->ReleaseNoRet();
        return NULL;
    }
    return group;
}

// FUNCTION: KTGL 0x1402f18f0
KtDx11TextureGroup* KtDx11Device::LoadTextureGroupInto(
    KtDx11TextureGroup* group, KtFileReaderDx11* reader)
{
    if (!group) {
        return NULL;
    }
    KtG1tFileHeader fileHdr;
    if (!ReadG1TFileHeader(reader, &fileHdr)) {
        return NULL;
    }
    int64_t skipBytes = (int64_t)fileHdr.numTextures * 4;
    if (skipBytes != 0) {
        reader->Skip((uint64_t)skipBytes);
    }
    if (!LoadTextureGroupBody(group, NULL, reader, 0, 0x7FFFFFFFu, &fileHdr, 2, NULL)) {
        if (group) {
            group->ReleaseNoRet();
        }
        return NULL;
    }
    return group;
}

// FUNCTION: KTGL 0x1402f1a00
__declspec(noinline) bool KtDx11Device::LoadTextureGroupBody(
    KtDx11TextureGroup* group, const uint32_t* offsets, KtFileReaderDx11* reader,
    uint32_t skipMips, uint32_t maxMipLog2, const KtG1tFileHeader* fileHdr,
    uint32_t loadFlags, uint32_t* outLoadedCount)
{
    uint32_t localCount;
    uint32_t* pCount = outLoadedCount ? outLoadedCount : &localCount;
    *pCount = 0;

    uint8_t* extraCur = NULL;
    if (loadFlags & 2u) {
        if (fileHdr->extraSize > 0) {
            extraCur = (uint8_t*)group->m_data->GetExtraData();
            if (reader->Read(extraCur, 0, fileHdr->extraSize) != fileHdr->extraSize) {
                return false;
            }
        }
    } else {
        if (fileHdr->extraSize != 0) {
            if (reader->Skip(fileHdr->extraSize) != fileHdr->extraSize) {
                return false;
            }
        }
    }

    int32_t numTex = fileHdr->numTextures;
    uint64_t totalMem = 0;
    for (int32_t i = 0; i < numTex; ++i) {
        KtDx11TextureSubData* sub = &group->m_data->m_entries[i];
        KtG1tTexHeader texHdr;
        if (reader->Read(&texHdr, 0, 8) != 8) {
            return false;
        }
        uint32_t hdrBytes = 8;

        KtG1tExtHeader extHdr;
        extHdr.size = 0xC;
        extHdr.f4 = 0.0f;
        extHdr.u8.raw = 0;
        extHdr.width = 1u << texHdr.widthPow;
        extHdr.height = 1u << texHdr.heightPow;

        if ((texHdr.extFlags & 0xF0000000u) != 0 && fileHdr->version >= 0x30303630u) {
            if (reader->Read(&extHdr, 0, 0xC) != 0xC) {
                return false;
            }
            if (extHdr.size > 0xC) {
                size_t rem = (size_t)extHdr.size - 0xC;
                if (reader->Read(&extHdr.width, 0, rem) != rem) {
                    return false;
                }
            }
            hdrBytes = extHdr.size + 8;
        }

        if (offsets && (int32_t)i < fileHdr->numTextures - 1) {
            uint32_t delta = offsets[i + 1] - offsets[i] - hdrBytes;
            reader->Skip(delta);
        }

        bool ok = true;
        switch (texHdr.type) {
        case 0:
            ok = LoadG1T2D(reader, sub, &texHdr, &extHdr, skipMips, maxMipLog2, loadFlags);
            break;
        case 1:
            ok = LoadG1TCubeSingle(reader, sub, &texHdr, &extHdr, skipMips, maxMipLog2, loadFlags);
            break;
        case 2:
            ok = LoadG1T3D(reader, sub, &texHdr, &extHdr, skipMips, maxMipLog2, loadFlags);
            break;
        case 3:
            ok = LoadG1T2DArray(reader, sub, &texHdr, &extHdr, skipMips, maxMipLog2, loadFlags);
            break;
        case 4:
            ok = LoadG1TCubeArray(reader, sub, &texHdr, &extHdr, skipMips, maxMipLog2, loadFlags);
            break;
        default:
            break;
        }

        if (!ok) {
            return false;
        }
        if (loadFlags & 2u) {
            totalMem += sub->CalcMemSize();
        }
        if (extraCur && texHdr.numChunks > 0) {
            sub->unk28 = extraCur;
            for (uint32_t c = 1; c < texHdr.numChunks; ++c) {
                uint8_t nDwords = extraCur[2];
                extraCur[3] = 0;
                extraCur += (size_t)nDwords * 4 + 4;
            }
            uint8_t nDwords = extraCur[2];
            extraCur[3] = 1;
            extraCur += (size_t)nDwords * 4 + 4;
        }
        (*pCount)++;
    }

    if (loadFlags & 2u) {
        if (group->m_memSize != 0) {
            _InterlockedExchangeAdd64(&m_staticTexMemBytes, -(int64_t)group->m_memSize);
        }
        group->m_memSize = totalMem;
        _InterlockedExchangeAdd64(&m_staticTexMemBytes, (int64_t)totalMem);
    }
    return true;
}

// FUNCTION: KTGL 0x1402f20b0
__declspec(noinline) KtDx11TextureGroupData* KtDx11Device::AllocTextureGroupData(
    uint32_t count, uint32_t extraBytes)
{
    size_t sz = KtDx11TextureGroupData::CalcSize(count, extraBytes);
    void* mem = m_allocator->Alloc2(sz, KtAllocHint(5, NULL));
    if (!mem) {
        return NULL;
    }
    KtDx11TextureGroupData* data = new (mem) KtDx11TextureGroupData(count);
    data->AddRefNoLock();
    return data;
}

// FUNCTION: KTGL 0x1402f2130
KtDx11TextureGroup** KtDx11Device::LoadTextureGroupHeaderOnlyDefault(
    KtDx11TextureGroup** outGroup, KtFileReaderDx11* reader)
{
    LoadTextureGroupHeaderOnly(outGroup, reader, 0, 0x7FFFFFFFu);
    return outGroup;
}

// FUNCTION: KTGL 0x1402f2160
__declspec(noinline) KtDx11TextureGroup** KtDx11Device::LoadTextureGroupHeaderOnly(
    KtDx11TextureGroup** outGroup, KtFileReaderDx11* reader,
    uint32_t skipMips, uint32_t maxMipLog2)
{
    *outGroup = NULL;
    KtG1tFileHeader fileHdr;
    if (!ReadG1TFileHeader(reader, &fileHdr)) {
        return outGroup;
    }
    KtDx11TextureGroup* group = AllocTextureGroup(
        (uint32_t)fileHdr.numTextures, (uint32_t)fileHdr.numTextures, fileHdr.extraSize);
    if (!group) {
        return outGroup;
    }

    int32_t n = fileHdr.numTextures;
    size_t offsetBytes = (size_t)(int64_t)n * 4;
    uint32_t* offsets = (uint32_t*)(&group->m_data->m_entries[n]) - (n + 1);
    if (offsetBytes != 0) {
        if (reader->Read(offsets, 0, offsetBytes) != offsetBytes) {
            group->ReleaseNoRet();
            return outGroup;
        }
    }

    uint32_t loadedCount = 0;
    if (!LoadTextureGroupBody(group, offsets, reader, skipMips, maxMipLog2, &fileHdr, 1, &loadedCount)) {
        KtDx11TextureGroupData* data = group->m_data;
        int32_t lc = (int32_t)loadedCount;
        memset(&data->m_entries[lc], 0,
               (size_t)(int64_t)(int32_t)(data->m_count - lc) * sizeof(KtDx11TextureSubData));
        group->ReleaseNoRet();
        return outGroup;
    }

    *outGroup = group;
    return outGroup;
}

// FUNCTION: KTGL 0x1402f2350
__declspec(noinline) KtDx11TextureGroup* KtDx11Device::AllocTextureGroup(
    uint32_t count, uint32_t dataCount, uint32_t extraBytes)
{
    KtDx11TextureGroupData* data = NULL;
    if (dataCount != 0) {
        data = AllocTextureGroupData(dataCount, extraBytes);
        if (!data) {
            return NULL;
        }
    }
    size_t sz = KtDx11TextureGroup::CalcSize(count);
    void* mem = m_allocator->Alloc2(sz, KtAllocHint(5, NULL));
    if (!mem) {
        if (data) {
            data->ReleaseNoRet();
        }
        return NULL;
    }
    KtDx11TextureGroup* group = new (mem) KtDx11TextureGroup(count, data);
    group->AddRefNoLock();
    group->InitPointers();
    return group;
}

// FUNCTION: KTGL 0x1402f2430
KtDx11Texture2D* KtDx11Device::CreateTexture2DSimple(
    uint32_t w, uint32_t h, uint32_t mips, uint32_t fmt, uint32_t usage)
{
    return CreateTexture2D(w, h, mips, fmt, usage, false, 0);
}

// FUNCTION: KTGL 0x1402f2470
KtDx11Texture2D* KtDx11Device::CreateTexture2DArraySimple(
    uint32_t w, uint32_t h, uint32_t arraySize, uint32_t mips, uint32_t fmt, uint32_t usage)
{
    return CreateTexture2D(w, h, mips, fmt, usage, false, arraySize);
}

// FUNCTION: KTGL 0x1402f24b0
__declspec(noinline) KtDx11Texture2D* KtDx11Device::CreateTexture2D(
    uint32_t w, uint32_t h, uint32_t mips, uint32_t fmt, uint32_t usage, bool uav, uint32_t arraySize)
{
    KtDx11FormatInfo fmtInfo;
    GetFormatInfo(&fmtInfo, fmt);

    bool isDynamic = (usage == 1);
    uint32_t cpuAccess = (usage == 1) ? D3D11_CPU_ACCESS_WRITE : 0;
    uint32_t d3dUsage = (usage == 1) ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
    uint32_t bindFlags = !uav ? D3D11_BIND_SHADER_RESOURCE : (D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS);

    ID3D11Texture2D* tex = CreateD3DTexture2DRaw(
        w, h, mips, (DXGI_FORMAT)fmtInfo.texFmt, fmt, 0,
        bindFlags, d3dUsage, cpuAccess, NULL, arraySize, 0);
    if (!tex) {
        return NULL;
    }

    ID3D11ShaderResourceView* srv0 = NULL;
    ID3D11ShaderResourceView* srv1 = NULL;
    bool isArray = (arraySize != 0);
    bool dualSrv = (m_initParam.flags & 1u) != 0;
    srv0 = CreateTex2DSRV(tex, (DXGI_FORMAT)fmtInfo.srvFmt0, 0, mips, isArray);
    if (!srv0) {
        tex->Release();
        return NULL;
    }
    if (dualSrv) {
        srv1 = CreateTex2DSRV(tex, (DXGI_FORMAT)fmtInfo.srvFmt1, 0, mips, isArray);
    }

    ID3D11UnorderedAccessView* uav0 = NULL;
    if (uav) {
        uav0 = CreateTex2DUAVRaw(tex, (DXGI_FORMAT)fmtInfo.uavFmt, 0, arraySize);
        if (!uav0) {
            srv0->Release();
            if (srv1) {
                srv1->Release();
            }
            tex->Release();
            return NULL;
        }
    }

    uint32_t effArray = (arraySize >= 1u) ? arraySize : 1u;
    size_t extraBytes = (size_t)(effArray * mips) * 16;
    size_t uavArrBytes = uav ? ((size_t)(int64_t)(int32_t)mips * 8) : 0;
    void* mem = m_allocator->Alloc2(sizeof(KtDx11Texture2D) + extraBytes + uavArrBytes, KtAllocHint(5, NULL));
    if (!mem) {
        if (uav0) {
            uav0->Release();
        }
        tex->Release();
        if (srv1) {
            srv1->Release();
        }
        srv0->Release();
        return NULL;
    }

    uint8_t* extraPtr = (uint8_t*)mem + sizeof(KtDx11Texture2D);
    KtDx11Texture2D* obj = new (mem) KtDx11Texture2D(
        tex, srv0, srv1, reinterpret_cast<ID3D11Resource*>(uav0),
        w, h, fmt,
        static_cast<int32_t>(mips), 0, reinterpret_cast<KtDx11StagingSlot*>(extraPtr),
        isDynamic, arraySize);
    obj->AddRefNoLock();

    if (uav) {
        ID3D11UnorderedAccessView** uavArr = (ID3D11UnorderedAccessView**)(extraPtr + extraBytes);
        obj->m_uavArray = uavArr;
        uavArr[0] = uav0;
        uav0->AddRef();
        for (int32_t i = 1; i < (int32_t)mips; ++i) {
            uavArr[i] = CreateTex2DUAVRaw(tex, (DXGI_FORMAT)fmtInfo.uavFmt, (uint32_t)i, arraySize);
            if (!uavArr[i]) {
                obj->ReleaseNoRet();
                return NULL;
            }
        }
    }

    if (usage == 1 || uav) {
        _InterlockedExchangeAdd64(&m_dynamicTexMemBytes, (int64_t)obj->CalcMemSize());
    } else {
        _InterlockedExchangeAdd64(&m_staticTexMemBytes, (int64_t)obj->CalcMemSize());
    }
    return obj;
}

// FUNCTION: KTGL 0x1402f2920
__declspec(noinline) ID3D11UnorderedAccessView* KtDx11Device::CreateTex2DUAVRaw(
    ID3D11Texture2D* tex, DXGI_FORMAT fmt, uint32_t mipSlice, uint32_t arraySize)
{
    D3D11_UNORDERED_ACCESS_VIEW_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.Format = fmt;
    if (arraySize == 0) {
        desc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
        desc.Texture2D.MipSlice = mipSlice;
    } else {
        desc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2DARRAY;
        desc.Texture2DArray.MipSlice = mipSlice;
        desc.Texture2DArray.FirstArraySlice = 0;
        desc.Texture2DArray.ArraySize = arraySize;
    }
    ID3D11UnorderedAccessView* uav;
    HRESULT hr = m_d3dDevice->CreateUnorderedAccessView(tex, &desc, &uav);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return uav;
}

// FUNCTION: KTGL 0x1402f29e0
ID3D11UnorderedAccessView* KtDx11Device::CreateTex2DUAV(
    ID3D11Texture2D* tex, uint32_t ktFmt, uint32_t mipSlice, uint32_t arraySize)
{
    KtDx11FormatInfo fmtInfo;
    GetFormatInfo(&fmtInfo, ktFmt);
    return CreateTex2DUAVRaw(tex, (DXGI_FORMAT)fmtInfo.uavFmt, mipSlice, arraySize);
}

// FUNCTION: KTGL 0x1402f2a70
__declspec(noinline) ID3D11UnorderedAccessView* KtDx11Device::CreateTex3DUAV(
    ID3D11Texture3D* tex, int32_t ktFmt, uint32_t mipSlice, uint32_t firstWSlice, uint32_t wSize)
{
    D3D11_UNORDERED_ACCESS_VIEW_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.Format = (DXGI_FORMAT)g_ktglSrvFmtTable[ktFmt].fmt0;
    desc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE3D;
    desc.Texture3D.MipSlice = mipSlice;
    desc.Texture3D.FirstWSlice = firstWSlice;
    desc.Texture3D.WSize = wSize;
    ID3D11UnorderedAccessView* uav;
    HRESULT hr = m_d3dDevice->CreateUnorderedAccessView(tex, &desc, &uav);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return uav;
}

// FUNCTION: KTGL 0x1402f2b20
__declspec(noinline) KtDx11VertexDecl* KtDx11Device::CreateVertexDecl(
    const KtDx11VertexElem* elems, uint32_t count)
{
    if (count > 32u) {
        return NULL;
    }
    uint32_t hash = KtDx11VertexDecl::CalcHash(elems, count);
    {
        KtCriticalSectionObj* lock = m_inputSigLock;
        lock->Lock();
        for (KtDx11VertexDecl* cur = (KtDx11VertexDecl*)m_unk30E8; cur != NULL; cur = cur->m_next) {
            if (cur->m_hash == hash && cur->m_numElems == count
                && memcmp(cur->m_elems, elems, (size_t)count * sizeof(KtDx11VertexElem)) == 0) {
                cur->AddRefSyncInline();
                lock->Unlock();
                return cur;
            }
        }
        lock->Unlock();
    }

    size_t sz = KtDx11VertexDecl::CalcSize(count);
    void* mem = m_allocator->Alloc2(sz, KtAllocHint(5, NULL));
    if (!mem) {
        return NULL;
    }
    KtDx11VertexDecl* decl = new (mem) KtDx11VertexDecl(elems, count, hash);
    decl->AddRefSync();

    KtCriticalSectionObj* lock2 = m_inputSigLock;
    lock2->Lock();
    decl->m_next = (KtDx11VertexDecl*)m_unk30E8;
    m_unk30E8 = decl;
    lock2->Unlock();
    return decl;
}

// FUNCTION: KTGL 0x1402f2ce0
KtDx11VertexDecl* KtDx11Device::ExtendVertexDecl(
    const KtDx11VertexDecl* base, const KtDx11VertexElem* extra, uint32_t extraCount)
{
    uint32_t total = base->m_numElems + extraCount;
    if (total > 32u) {
        return NULL;
    }
    KtDx11VertexElem combined[32];
    memcpy(combined, base->m_elems, (size_t)base->m_numElems * sizeof(KtDx11VertexElem));
    memcpy(combined + base->m_numElems, extra, (size_t)extraCount * sizeof(KtDx11VertexElem));
    return CreateVertexDecl(combined, total);
}

// FUNCTION: KTGL 0x1402f2db0
KtDx11VertexBuffer* KtDx11Device::CreateVertexBufferSimple(
    const void* initData, size_t byteSize, uint32_t usage)
{
    return CreateVertexBuffer(initData, byteSize, usage, false);
}

// FUNCTION: KTGL 0x1402f2dd0
__declspec(noinline) KtDx11VertexBuffer* KtDx11Device::WrapD3DVertexBuffer(
    ID3D11Buffer* buf, uint64_t byteSize, bool isDynamic, bool allowStreamOut)
{
    void* mem = m_allocator->Alloc2(sizeof(KtDx11VertexBuffer), KtAllocHint(5, NULL));
    if (!mem) {
        return NULL;
    }
    KtDx11VertexBuffer* vb = new (mem) KtDx11VertexBuffer(buf, byteSize, isDynamic, allowStreamOut);
    vb->AddRefNoLock();
    buf->AddRef();
    if (!allowStreamOut) {
        if (isDynamic) {
            _InterlockedExchangeAdd64(&m_dynamicBufMemBytes, (int64_t)byteSize);
        } else {
            _InterlockedExchangeAdd64(&m_staticBufMemBytes, (int64_t)byteSize);
        }
    }
    return vb;
}

// FUNCTION: KTGL 0x1402f2ed0
__declspec(noinline) KtDx11VertexBuffer* KtDx11Device::CreateVertexBuffer(
    const void* initData, size_t byteSize, uint32_t usage, bool allowStreamOut)
{
    if (usage > 1u) {
        return NULL;
    }
    bool isDynamic = (usage == 1u);

    D3D11_BUFFER_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.ByteWidth = (UINT)byteSize;
    desc.Usage = (usage == 1u) ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
    desc.BindFlags = !allowStreamOut ? D3D11_BIND_VERTEX_BUFFER : (D3D11_BIND_VERTEX_BUFFER | D3D11_BIND_STREAM_OUTPUT);
    desc.CPUAccessFlags = (usage == 1u) ? D3D11_CPU_ACCESS_WRITE : 0;
    desc.MiscFlags = 0;

    D3D11_SUBRESOURCE_DATA subData;
    memset(&subData, 0, sizeof(subData));
    subData.pSysMem = initData;

    ID3D11Buffer* buf;
    HRESULT hr = m_d3dDevice->CreateBuffer(&desc, initData ? &subData : NULL, &buf);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    KtDx11VertexBuffer* vb = WrapD3DVertexBuffer(buf, byteSize, isDynamic, false);
    buf->Release();
    return vb;
}

// FUNCTION: KTGL 0x1402f3040
KtDx11Texture3D* KtDx11Device::CreateTexture3DSimple(
    uint32_t w, uint32_t h, uint32_t d, uint32_t mips, uint32_t fmt, uint32_t usage)
{
    return CreateTexture3D(w, h, d, mips, fmt, usage, false);
}

// FUNCTION: KTGL 0x1402f3080
__declspec(noinline) KtDx11Texture3D* KtDx11Device::CreateTexture3D(
    uint32_t w, uint32_t h, uint32_t d, uint32_t mips, uint32_t fmt, uint32_t usage, bool uav)
{
    bool isDynamic = (usage == 1u);
    ID3D11Texture3D* tex = CreateD3DTexture3D(w, h, d, mips, (int32_t)fmt, 0, 0, NULL, uav);
    if (!tex) {
        return NULL;
    }

    bool dualSrv = (m_initParam.flags & 1u) != 0;
    ID3D11ShaderResourceView* srv1 = NULL;
    ID3D11ShaderResourceView* srv0 = CreateTex3DSRV(tex, (int32_t)fmt, 0, mips);
    if (!srv0) {
        tex->Release();
        return NULL;
    }
    if (dualSrv) {
        srv1 = CreateTex3DSRV(tex, (int32_t)fmt, 1, mips);
    }

    ID3D11UnorderedAccessView* uav0 = NULL;
    if (uav) {
        uav0 = CreateTex3DUAV(tex, (int32_t)fmt, 0, 0, d);
        if (!uav0) {
            tex->Release();
            srv0->Release();
            if (srv1) {
                srv1->Release();
            }
            return NULL;
        }
    }

    size_t extraBytes = (size_t)(int64_t)(int32_t)mips * 16;
    size_t uavArrBytes = uav ? ((size_t)(int64_t)(int32_t)mips * 8) : 0;
    void* mem = m_allocator->Alloc2(sizeof(KtDx11Texture3D) + extraBytes + uavArrBytes, KtAllocHint(5, NULL));
    if (!mem) {
        tex->Release();
        srv0->Release();
        if (srv1) {
            srv1->Release();
        }
        if (uav0) {
            uav0->Release();
        }
        return NULL;
    }

    uint8_t* extraPtr = (uint8_t*)mem + sizeof(KtDx11Texture3D);
    KtDx11Texture3D* obj = new (mem) KtDx11Texture3D(
        tex, srv0, srv1, reinterpret_cast<ID3D11Resource*>(uav0),
        w, h, d,
        fmt, static_cast<int32_t>(mips), 0,
        reinterpret_cast<KtDx11StagingSlot*>(extraPtr), isDynamic);
    obj->AddRefNoLock();

    if (uav) {
        ID3D11UnorderedAccessView** uavArr = (ID3D11UnorderedAccessView**)(extraPtr + extraBytes);
        obj->m_uavArray = uavArr;
        uavArr[0] = uav0;
        uav0->AddRef();
        uint32_t curD = d;
        for (int32_t i = 1; i < (int32_t)mips; ++i) {
            if (curD > 1u) {
                curD >>= 1;
            }
            uavArr[i] = CreateTex3DUAV(tex, (int32_t)fmt, (uint32_t)i, 0, curD);
            if (!uavArr[i]) {
                obj->ReleaseNoRet();
                return NULL;
            }
        }
    }

    if (usage == 1u || uav) {
        _InterlockedExchangeAdd64(&m_dynamicTexMemBytes, (int64_t)obj->CalcMemSize());
    } else {
        _InterlockedExchangeAdd64(&m_staticTexMemBytes, (int64_t)obj->CalcMemSize());
    }
    return obj;
}

// ============================================================================
// KtDx11Device RenderTarget, Sampler, SRV, StructuredBuf, SwapChain
// (0x1402ec560 .. 0x1402ee58b)
// ============================================================================

// FUNCTION: KTGL 0x1402ec560
KtDx11Texture2D* KtDx11Device::CreateRenderTargetTex2DSimple(
    uint32_t width, uint32_t height, uint32_t mips, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace)
{
    return CreateRenderTargetTex2D(
        width, height, mips, fmt, msaaMode, colorSpace, false, 0, false, m_checkFormatFn, m_cbUser1);
}

// FUNCTION: KTGL 0x1402ec5d0
KtDx11Texture2D* KtDx11Device::CreateRenderTargetTex2DArraySimple(
    uint32_t width, uint32_t height, uint32_t arraySize, uint32_t mips,
    uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace, bool perSlice)
{
    return CreateRenderTargetTex2D(
        width, height, mips, fmt, msaaMode, colorSpace, false, arraySize, perSlice, m_checkFormatFn, m_cbUser1);
}

// FUNCTION: KTGL 0x1402ec650
KtDx11Texture2D* KtDx11Device::CreateRenderTargetTex2DEx(
    uint32_t width, uint32_t height, uint32_t mips, uint32_t fmt,
    uint32_t msaaMode, uint32_t colorSpace, bool uav, uint32_t arraySize, bool perSlice)
{
    return CreateRenderTargetTex2D(
        width, height, mips, fmt, msaaMode, colorSpace, uav, arraySize, perSlice, m_checkFormatFn, m_cbUser1);
}

// FUNCTION: KTGL 0x1402ec6e0
__declspec(noinline) KtDx11Texture2D* KtDx11Device::CreateRenderTargetTex2D(
    uint32_t width, uint32_t height, uint32_t mips, uint32_t fmt,
    uint32_t msaaMode, uint32_t colorSpace, bool uav, uint32_t arraySize,
    bool perSlice, KtDx11CheckFormatFn checkFn, void* checkUser)
{
    KtDx11CheckFormatParam chk;
    chk.type = arraySize ? 3u : 0u;
    chk.width = width;
    chk.height = height;
    uint32_t effArray = (arraySize >= 1u) ? arraySize : 1u;
    chk.arraySize = effArray;
    chk.mips = mips;
    chk.ktFmt = (int32_t)fmt;
    chk.unk18 = 0;
    chk.msaaMode = msaaMode;
    chk.colorSpace = colorSpace;
    chk.flag24 = false;
    chk.flag25 = true;
    chk.flag26 = uav;

    uint8_t separateSrv = 0;
    checkFn(&separateSrv, &chk, checkUser);

    KtDx11FormatInfo fmtInfo;
    GetFormatInfo(&fmtInfo, fmt);
    DXGI_FORMAT rtvFmt = (DXGI_FORMAT)((colorSpace == 0) ? fmtInfo.rtvFmt0 : fmtInfo.rtvFmt1);

    ID3D11Texture2D* rtTex = CreateD3D2DRenderTargetTex(
        width, height, mips, (DXGI_FORMAT)fmtInfo.texFmt, fmt, msaaMode, uav, arraySize);
    if (!rtTex) {
        return NULL;
    }

    ID3D11Texture2D* srvTex = rtTex;
    ID3D11Texture2D* resolveTex = NULL;
    if (KtIsDepthFormatDev((int32_t)fmt) && separateSrv) {
        uint32_t bindFlags = uav ? (D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS) : D3D11_BIND_SHADER_RESOURCE;
        srvTex = CreateD3DTexture2DRaw(
            width, height, mips, (DXGI_FORMAT)fmtInfo.texFmt, fmt, 0,
            bindFlags, D3D11_USAGE_DEFAULT, 0, NULL, arraySize, 0);
        resolveTex = srvTex;
        srvTex->AddRef();
    } else {
        rtTex->AddRef();
    }

    bool isArray = (arraySize != 0);
    bool dualSrv = (m_initParam.flags & 1u) != 0;
    ID3D11ShaderResourceView* srv0 = NULL;
    ID3D11ShaderResourceView* srv1 = NULL;
    if (dualSrv || colorSpace == 0) {
        srv0 = CreateTex2DSRV(srvTex, (DXGI_FORMAT)fmtInfo.srvFmt0, 0, mips, isArray);
        if (!srv0) {
            srvTex->Release();
            if (rtTex) {
                rtTex->Release();
            }
            if (resolveTex) {
                resolveTex->Release();
            }
            return NULL;
        }
    }
    if (dualSrv || colorSpace == 1) {
        srv1 = CreateTex2DSRV(srvTex, (DXGI_FORMAT)fmtInfo.srvFmt1, 0, mips, isArray);
    }

    DXGI_FORMAT stencilFmt = DXGI_FORMAT_UNKNOWN;
    if (fmt == 5u || fmt == 0x13u) {
        stencilFmt = DXGI_FORMAT_X24_TYPELESS_G8_UINT;
    } else if (fmt == 0x6Cu || fmt == 0x6Du) {
        stencilFmt = DXGI_FORMAT_X32_TYPELESS_G8X24_UINT;
    }

    ID3D11UnorderedAccessView* uav0 = NULL;
    if (uav) {
        uav0 = CreateTex2DUAVRaw(srvTex, (DXGI_FORMAT)fmtInfo.uavFmt, 0, arraySize);
        if (!uav0) {
            if (srv0) {
                srv0->Release();
            }
            if (srv1) {
                srv1->Release();
            }
            srvTex->Release();
            if (rtTex) {
                rtTex->Release();
            }
            if (resolveTex) {
                resolveTex->Release();
            }
            return NULL;
        }
    }

    size_t extraBytes = (size_t)(effArray * mips) * 16;
    uint32_t rtGroups = (perSlice ? effArray : 0u) + 1u;
    size_t rtBytes = (size_t)(rtGroups * mips) * sizeof(KtDx11RenderTarget);
    size_t uavArrBytes = uav ? ((size_t)(int64_t)(int32_t)mips * 8) : 0;
    void* mem = m_allocator->Alloc2(sizeof(KtDx11Texture2D) + extraBytes + rtBytes + uavArrBytes, KtAllocHint(5, NULL));
    if (!mem) {
        if (uav0) {
            uav0->Release();
        }
        if (srv0) {
            srv0->Release();
        }
        if (srv1) {
            srv1->Release();
        }
        srvTex->Release();
        if (rtTex) {
            rtTex->Release();
        }
        return NULL;
    }

    uint8_t* extraPtr = (uint8_t*)mem + sizeof(KtDx11Texture2D);
    KtDx11Texture2D* obj = new (mem) KtDx11Texture2D(
        srvTex, srv0, srv1, reinterpret_cast<ID3D11Resource*>(uav0),
        width, height, fmt,
        static_cast<int32_t>(mips), colorSpace,
        reinterpret_cast<KtDx11StagingSlot*>(extraPtr), false, arraySize);
    obj->AddRefNoLock();

    KtDx11RenderTarget* rts = (KtDx11RenderTarget*)(extraPtr + extraBytes);
    int32_t curW = (int32_t)width;
    int32_t curH = (int32_t)height;
    for (int32_t mip = 0; mip < (int32_t)mips; ++mip) {
        ID3D11ShaderResourceView* stencilSrv = NULL;
        if (stencilFmt != DXGI_FORMAT_UNKNOWN) {
            stencilSrv = CreateTex2DSRV(srvTex, stencilFmt, (uint32_t)mip, 1, isArray);
        }
        void* view = CreateTex2DRTVOrDSV(rtTex, rtvFmt, (int32_t)fmt, (uint32_t)mip, 0, arraySize);
        if (!view || (stencilFmt != DXGI_FORMAT_UNKNOWN && !stencilSrv)) {
            if (stencilSrv) {
                stencilSrv->Release();
            }
            for (int32_t j = 0; j < mip; ++j) {
                rts[j].~KtDx11RenderTarget();
            }
            obj->ReleaseNoRet();
            if (rtTex) {
                rtTex->Release();
            }
            if (resolveTex) {
                resolveTex->Release();
            }
            return NULL;
        }
        KtDx11RenderTarget* rt = new (&rts[mip]) KtDx11RenderTarget(
            rtTex, view, (uint32_t)curW, (uint32_t)curH, fmt, msaaMode, colorSpace,
            (uint32_t)mip, true, 0, arraySize,
            (ID3D11ShaderResourceView*)resolveTex, (ID3D11UnorderedAccessView*)stencilSrv);
        rtTex->AddRef();
        if (resolveTex) {
            resolveTex->AddRef();
        }
        rt->AddRefNoLock();
        if (mips == 1u && arraySize == 0u && mip == 0) {
            ID3D11ShaderResourceView* chosenSrv = (colorSpace == 0) ? srv0 : srv1;
            rt->m_unk38 = chosenSrv;
            if (chosenSrv) {
                chosenSrv->AddRef();
            }
        }
        rt->m_unk40 = (uint8_t)colorSpace;
        rt->m_unk41 = (uint8_t)mip;
        if (curW > 1) {
            curW /= 2;
        }
        if (curH > 1) {
            curH /= 2;
        }
    }

    if (perSlice) {
        uint32_t rtIdx = mips;
        uint32_t subresBase = 0;
        for (uint32_t s = 0; s < effArray; ++s) {
            int32_t sw = (int32_t)width;
            int32_t sh = (int32_t)height;
            for (int32_t mip = 0; mip < (int32_t)mips; ++mip) {
                void* view = CreateTex2DRTVOrDSV(rtTex, rtvFmt, (int32_t)fmt, (uint32_t)mip, s, 1);
                if (!view) {
                    for (uint32_t j = 0; j < rtIdx; ++j) {
                        rts[j].~KtDx11RenderTarget();
                    }
                    obj->ReleaseNoRet();
                    if (rtTex) {
                        rtTex->Release();
                    }
                    if (resolveTex) {
                        resolveTex->Release();
                    }
                    return NULL;
                }
                KtDx11RenderTarget* rt = new (&rts[rtIdx]) KtDx11RenderTarget(
                    rtTex, view, (uint32_t)sw, (uint32_t)sh, fmt, msaaMode, colorSpace,
                    subresBase + (uint32_t)mip, true, s, 1,
                    (ID3D11ShaderResourceView*)resolveTex, NULL);
                rtTex->AddRef();
                if (resolveTex) {
                    resolveTex->AddRef();
                }
                rt->AddRefNoLock();
                if (sw > 1) {
                    sw /= 2;
                }
                if (sh > 1) {
                    sh /= 2;
                }
                rtIdx++;
            }
            subresBase += mips;
        }
    }

    obj->m_rts = rts;
    obj->m_hasPerSliceRts = perSlice ? 1 : 0;
    if (rtTex) {
        rtTex->Release();
    }
    if (resolveTex) {
        resolveTex->Release();
    }

    if (uav) {
        ID3D11UnorderedAccessView** uavArr = (ID3D11UnorderedAccessView**)((uint8_t*)rts + rtBytes);
        obj->m_uavArray = uavArr;
        uavArr[0] = uav0;
        uav0->AddRef();
        ID3D11UnorderedAccessView** pUav = &uavArr[1];
        for (int32_t i = 1; i < (int32_t)mips; ++i, ++pUav) {
            D3D11_UNORDERED_ACCESS_VIEW_DESC udesc;
            memset(&udesc, 0, sizeof(udesc));
            udesc.Format = (DXGI_FORMAT)fmtInfo.uavFmt;
            if (arraySize == 0) {
                udesc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2D;
                udesc.Texture2D.MipSlice = (UINT)i;
            } else {
                udesc.ViewDimension = D3D11_UAV_DIMENSION_TEXTURE2DARRAY;
                udesc.Texture2DArray.MipSlice = (UINT)i;
                udesc.Texture2DArray.FirstArraySlice = 0;
                udesc.Texture2DArray.ArraySize = arraySize;
            }
            ID3D11UnorderedAccessView* uavMip = NULL;
            HRESULT hr = m_d3dDevice->CreateUnorderedAccessView(srvTex, &udesc, &uavMip);
            if (FAILED(hr)) {
                NotifyError(hr);
                *pUav = NULL;
                obj->ReleaseNoRet();
                return NULL;
            }
            *pUav = uavMip;
            if (!uavMip) {
                obj->ReleaseNoRet();
                return NULL;
            }
        }
    }

    _InterlockedExchangeAdd64(&m_dynamicTexMemBytes, (int64_t)obj->CalcMemSize());
    return obj;
}

// FUNCTION: KTGL 0x1402ed310
KtDx11Texture2D* KtDx11Device::CreateRenderTargetTex2DUavSimple(
    uint32_t width, uint32_t height, uint32_t mips, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace)
{
    return CreateRenderTargetTex2D(
        width, height, mips, fmt, msaaMode, colorSpace, true, 0, false, m_checkFormatFn, m_cbUser1);
}

// FUNCTION: KTGL 0x1402ed380
KtDx11Texture2D* KtDx11Device::CreateRenderTargetTex2DArrayUavSimple(
    uint32_t width, uint32_t height, uint32_t arraySize, uint32_t mips,
    uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace, bool perSlice)
{
    return CreateRenderTargetTex2D(
        width, height, mips, fmt, msaaMode, colorSpace, true, arraySize, perSlice, m_checkFormatFn, m_cbUser1);
}

// FUNCTION: KTGL 0x1402ed400
KtDx11Texture2D* KtDx11Device::CreateTexture2DUavSimple(
    uint32_t w, uint32_t h, uint32_t mips, uint32_t fmt, uint32_t usage)
{
    return CreateTexture2D(w, h, mips, fmt, usage, true, 0);
}

// FUNCTION: KTGL 0x1402ed440
KtDx11Texture2D* KtDx11Device::CreateTexture2DArrayUavSimple(
    uint32_t w, uint32_t h, uint32_t arraySize, uint32_t mips, uint32_t fmt, uint32_t usage)
{
    return CreateTexture2D(w, h, mips, fmt, usage, true, arraySize);
}

// FUNCTION: KTGL 0x1402ed480
KtDx11Texture3D* KtDx11Device::CreateTexture3DUavSimple(
    uint32_t w, uint32_t h, uint32_t d, uint32_t mips, uint32_t fmt, uint32_t usage)
{
    return CreateTexture3D(w, h, d, mips, fmt, usage, true);
}

struct KtDx11SamplerKey {
    uint16_t bits0;     // +0x00
    uint16_t bits2;     // +0x02
    float    mipLodBias;// +0x04
};
static_assert(sizeof(KtDx11SamplerKey) == 8, "KtDx11SamplerKey size");

// min/max as macros: the original evaluates the key's min-LOD expression twice (no local) and keeps
// MinLOD in a register for the MaxLOD compare; `a <= b` also fixes the NaN branch direction (jb).
#define KT_SAMPLER_LOD_MIN(a, b) (((a) <= (b)) ? (a) : (b))
#define KT_SAMPLER_LOD_MAX(a, b) (((a) <= (b)) ? (b) : (a))

// FUNCTION: KTGL 0x1402ed4c0
ID3D11SamplerState* KtDx11Device::CreateSamplerState(const void* keyVoid) {
    const KtDx11SamplerKey* key = (const KtDx11SamplerKey*)keyVoid;
    D3D11_SAMPLER_DESC desc;
    memset(&desc, 0, sizeof(desc));

    float maxLod;
    desc.Filter = (D3D11_FILTER)KtDx11MapFilter(
        (key->bits0 >> 10) & 3u, (key->bits0 >> 12) & 3u, key->bits0 >> 14, &maxLod,
        ((key->bits2 >> 3) & 1u) != 0);

    desc.AddressU = (D3D11_TEXTURE_ADDRESS_MODE)g_ktglAddrModeTable[key->bits0 & 3u];
    desc.AddressV = (D3D11_TEXTURE_ADDRESS_MODE)g_ktglAddrModeTable[(key->bits0 >> 2) & 3u];
    desc.AddressW = (D3D11_TEXTURE_ADDRESS_MODE)g_ktglAddrModeTable[(key->bits0 >> 4) & 3u];
    desc.MipLODBias = key->mipLodBias;
    desc.MaxAnisotropy = g_ktglAnisoTable[key->bits2 & 7u];
    desc.ComparisonFunc = (D3D11_COMPARISON_FUNC)g_ktglCmpFuncTable[(key->bits2 >> 4) & 7u];
    desc.BorderColor[0] = 0.0f;
    desc.BorderColor[1] = 0.0f;
    desc.BorderColor[2] = 0.0f;
    desc.BorderColor[3] = 0.0f;
    desc.MinLOD = KT_SAMPLER_LOD_MIN((float)((key->bits0 >> 6) & 0xFu), maxLod);
    desc.MaxLOD = KT_SAMPLER_LOD_MAX(desc.MinLOD, maxLod);

    ID3D11SamplerState* state;
    HRESULT hr = m_d3dDevice->CreateSamplerState(&desc, &state);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return state;
}

// FUNCTION: KTGL 0x1402ed6b0
__declspec(noinline) ID3D11ShaderResourceView* KtDx11Device::CreateTex2DSRV(
    ID3D11Texture2D* tex, DXGI_FORMAT fmt, uint32_t mostDetailedMip, uint32_t mipLevels, bool isArray)
{
    if (fmt == DXGI_FORMAT_UNKNOWN) {
        return NULL;
    }
    D3D11_TEXTURE2D_DESC tdesc;
    tex->GetDesc(&tdesc);

    D3D11_SHADER_RESOURCE_VIEW_DESC sdesc;
    memset(&sdesc, 0, sizeof(sdesc));
    sdesc.Format = fmt;
    if (!isArray) {
        if (tdesc.SampleDesc.Count == 1) {
            sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            sdesc.Texture2D.MostDetailedMip = mostDetailedMip;
            sdesc.Texture2D.MipLevels = mipLevels;
        } else {
            sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DMS;
        }
    } else {
        if (tdesc.SampleDesc.Count == 1) {
            sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
            sdesc.Texture2DArray.MostDetailedMip = mostDetailedMip;
            sdesc.Texture2DArray.MipLevels = mipLevels;
            sdesc.Texture2DArray.FirstArraySlice = 0;
            sdesc.Texture2DArray.ArraySize = tdesc.ArraySize;
        } else {
            sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DMSARRAY;
            sdesc.Texture2DMSArray.FirstArraySlice = 0;
            sdesc.Texture2DMSArray.ArraySize = tdesc.ArraySize;
        }
    }

    ID3D11ShaderResourceView* srv;
    HRESULT hr = m_d3dDevice->CreateShaderResourceView(tex, &sdesc, &srv);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return srv;
}

// FUNCTION: KTGL 0x1402ed7f0
ID3D11ShaderResourceView* KtDx11Device::CreateTex2DSRVByKtFmt(
    ID3D11Texture2D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels, bool isArray)
{
    DXGI_FORMAT fmt = (DXGI_FORMAT)(&g_ktglSrvFmtTable[ktFmt].fmt0)[viewIdx];
    return CreateTex2DSRV(tex, fmt, 0, mipLevels, isArray);
}

// FUNCTION: KTGL 0x1402ed820
__declspec(noinline) ID3D11ShaderResourceView* KtDx11Device::CreateTexCubeSRV(
    ID3D11Texture2D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels, bool isCubeArray)
{
    D3D11_TEXTURE2D_DESC tdesc;
    tex->GetDesc(&tdesc);

    D3D11_SHADER_RESOURCE_VIEW_DESC sdesc;
    memset(&sdesc, 0, sizeof(sdesc));
    sdesc.Format = (DXGI_FORMAT)(&g_ktglSrvFmtTable[ktFmt].fmt0)[viewIdx];
    if (sdesc.Format == DXGI_FORMAT_UNKNOWN) {
        return NULL;
    }
    if (!isCubeArray) {
        sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBE;
        sdesc.TextureCube.MostDetailedMip = 0;
        sdesc.TextureCube.MipLevels = mipLevels;
    } else {
        sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURECUBEARRAY;
        sdesc.TextureCubeArray.MostDetailedMip = 0;
        sdesc.TextureCubeArray.MipLevels = mipLevels;
        sdesc.TextureCubeArray.First2DArrayFace = 0;
        sdesc.TextureCubeArray.NumCubes = tdesc.ArraySize / 6;
    }

    ID3D11ShaderResourceView* srv;
    HRESULT hr = m_d3dDevice->CreateShaderResourceView(tex, &sdesc, &srv);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return srv;
}

// FUNCTION: KTGL 0x1402ed960
__declspec(noinline) ID3D11ShaderResourceView* KtDx11Device::CreateTex3DSRV(
    ID3D11Texture3D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels)
{
    D3D11_SHADER_RESOURCE_VIEW_DESC sdesc;
    memset(&sdesc, 0, sizeof(sdesc));
    sdesc.Format = (DXGI_FORMAT)(&g_ktglSrvFmtTable[ktFmt].fmt0)[viewIdx];
    sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D;
    sdesc.Texture3D.MostDetailedMip = 0;
    sdesc.Texture3D.MipLevels = mipLevels;
    if (sdesc.Format == DXGI_FORMAT_UNKNOWN) {
        return NULL;
    }
    ID3D11ShaderResourceView* srv;
    HRESULT hr = m_d3dDevice->CreateShaderResourceView(tex, &sdesc, &srv);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return srv;
}

// FUNCTION: KTGL 0x1402eda20
ID3D11ShaderResourceView* KtDx11Device::CreateSubMipSRV(
    ID3D11ShaderResourceView* srcSrv, uint32_t mostDetailedMip, uint32_t maxMip)
{
    D3D11_SHADER_RESOURCE_VIEW_DESC desc;
    srcSrv->GetDesc(&desc);
    uint32_t mipLevels = maxMip - mostDetailedMip + 1;
    switch (desc.ViewDimension) {
    case D3D11_SRV_DIMENSION_TEXTURE1D:
        desc.Texture1D.MostDetailedMip = mostDetailedMip;
        desc.Texture1D.MipLevels = mipLevels;
        break;
    case D3D11_SRV_DIMENSION_TEXTURE1DARRAY:
        desc.Texture1DArray.MostDetailedMip = mostDetailedMip;
        desc.Texture1DArray.MipLevels = mipLevels;
        break;
    case D3D11_SRV_DIMENSION_TEXTURE2D:
        desc.Texture2D.MostDetailedMip = mostDetailedMip;
        desc.Texture2D.MipLevels = mipLevels;
        break;
    case D3D11_SRV_DIMENSION_TEXTURE2DARRAY:
        desc.Texture2DArray.MostDetailedMip = mostDetailedMip;
        desc.Texture2DArray.MipLevels = mipLevels;
        break;
    case D3D11_SRV_DIMENSION_TEXTURE3D:
        desc.Texture3D.MostDetailedMip = mostDetailedMip;
        desc.Texture3D.MipLevels = mipLevels;
        break;
    case D3D11_SRV_DIMENSION_TEXTURECUBE:
        desc.TextureCube.MostDetailedMip = mostDetailedMip;
        desc.TextureCube.MipLevels = mipLevels;
        break;
    case D3D11_SRV_DIMENSION_TEXTURECUBEARRAY:
        desc.TextureCubeArray.MostDetailedMip = mostDetailedMip;
        desc.TextureCubeArray.MipLevels = mipLevels;
        break;
    default:
        return NULL;
    }

    ID3D11Resource* res;
    srcSrv->GetResource(&res);
    ID3D11ShaderResourceView* srv;
    HRESULT hr = m_d3dDevice->CreateShaderResourceView(res, &desc, &srv);
    res->Release();
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return srv;
}

// FUNCTION: KTGL 0x1402edb50
KtDx11VertexBuffer* KtDx11Device::CreateStreamOutVertexBuffer(
    const void* initData, size_t byteSize, uint32_t usage)
{
    return CreateVertexBuffer(initData, byteSize, usage, true);
}

// FUNCTION: KTGL 0x1402edb70
KtDx11Buffer* KtDx11Device::CreateStructuredBuffer(
    const void* initData, size_t byteSize, size_t elemStride, int32_t usageIdx, uint32_t bindFlags)
{
    D3D11_BUFFER_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.ByteWidth = (UINT)byteSize;
    desc.Usage = (D3D11_USAGE)g_ktglBufUsageTable[usageIdx];
    desc.BindFlags = bindFlags;
    desc.CPUAccessFlags = g_ktglBufCpuAccessTable[usageIdx];
    desc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_STRUCTURED;
    desc.StructureByteStride = (UINT)elemStride;

    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
    D3D11_SHADER_RESOURCE_VIEW_DESC* pSrv = NULL;
    if (bindFlags & D3D11_BIND_SHADER_RESOURCE) {
        memset(&srvDesc, 0, sizeof(srvDesc));
        srvDesc.Format = DXGI_FORMAT_UNKNOWN;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
        srvDesc.Buffer.FirstElement = 0;
        srvDesc.Buffer.NumElements = (UINT)(byteSize / elemStride);
        pSrv = &srvDesc;
    }

    D3D11_UNORDERED_ACCESS_VIEW_DESC uavDesc;
    D3D11_UNORDERED_ACCESS_VIEW_DESC* pUav = NULL;
    if (bindFlags & D3D11_BIND_UNORDERED_ACCESS) {
        memset(&uavDesc, 0, sizeof(uavDesc));
        uavDesc.Format = DXGI_FORMAT_UNKNOWN;
        uavDesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        uavDesc.Buffer.FirstElement = 0;
        uavDesc.Buffer.NumElements = (UINT)(byteSize / elemStride);
        uavDesc.Buffer.Flags = 0;
        pUav = &uavDesc;
    }

    return CreateBufferFromDesc(&desc, pSrv, pUav, initData, (uint32_t)usageIdx);
}

// FUNCTION: KTGL 0x1402edcc0
__declspec(noinline) KtDx11RenderTarget* KtDx11Device::CreateBackBufferRT(
    uint32_t width, uint32_t height, uint32_t fmt, uint32_t msaaMode,
    uint32_t colorSpace, ID3D11Texture2D* tex)
{
    KtDx11FormatInfo fmtInfo;
    GetFormatInfo(&fmtInfo, fmt);
    DXGI_FORMAT rtvFmt = (DXGI_FORMAT)((colorSpace == 0) ? fmtInfo.rtvFmt0 : fmtInfo.rtvFmt1);
    void* view = CreateTex2DRTVOrDSV(tex, rtvFmt, (int32_t)fmt, 0, 0, 1);
    if (!view) {
        return NULL;
    }
    KtDx11RenderTarget* rt = CreateRenderTargetWrap(width, height, fmt, msaaMode, colorSpace, tex, view);
    ((IUnknown*)view)->Release();
    return rt;
}

// FUNCTION: KTGL 0x1402edde0
__declspec(noinline) KtDx11RenderTarget* KtDx11Device::CreateRenderTargetWrap(
    uint32_t width, uint32_t height, uint32_t fmt, uint32_t msaaMode,
    uint32_t colorSpace, ID3D11Texture2D* tex, void* view)
{
    void* mem = m_allocator->Alloc2(sizeof(KtDx11RenderTarget), KtAllocHint(5, NULL));
    if (!mem) {
        return NULL;
    }
    KtDx11RenderTarget* rt = new (mem) KtDx11RenderTarget(
        tex, view, width, height, fmt, msaaMode, colorSpace, 0, false, 0, 1, NULL, NULL);
    rt->m_tex->AddRef();
    rt->m_rtv->AddRef();
    rt->AddRefNoLock();
    _InterlockedExchangeAdd64(&m_dynamicTexMemBytes, (int64_t)rt->CalcMemSize());
    return rt;
}

// FUNCTION: KTGL 0x1402edf20
KtDx11RenderTarget* KtDx11Device::CreateRenderTargetMsaa(
    uint32_t width, uint32_t height, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace)
{
    ID3D11Texture2D* tex = CreateD3D2DMsaaTex(width, height, fmt, msaaMode, colorSpace);
    if (!tex) {
        return NULL;
    }
    KtDx11RenderTarget* rt = CreateBackBufferRT(width, height, fmt, msaaMode, colorSpace, tex);
    tex->Release();
    return rt;
}

// FUNCTION: KTGL 0x1402edff0
bool KtDx11Device::CreateSwapChain(const KtDx11DisplayParam* disp) {
    IDXGIDevice1* dxgiDev;
    HRESULT hr = m_d3dDevice->QueryInterface(__uuidof(IDXGIDevice1), (void**)&dxgiDev);
    if (FAILED(hr)) {
        NotifyError(hr);
        return false;
    }

    IDXGIAdapter* adapter;
    hr = dxgiDev->GetAdapter(&adapter);
    if (dxgiDev) {
        dxgiDev->Release();
        dxgiDev = NULL;
    }
    if (FAILED(hr)) {
        NotifyError(hr);
        return false;
    }

    IDXGIFactory* factory;
    hr = adapter->GetParent(__uuidof(IDXGIFactory), (void**)&factory);
    if (FAILED(hr)) {
        NotifyError(hr);
        if (adapter) {
            adapter->Release();
        }
        return false;
    }

    IDXGIOutput* output;
    hr = adapter->EnumOutputs(0, &output);
    if (adapter) {
        adapter->Release();
        adapter = NULL;
    }
    if (FAILED(hr)) {
        if (factory) {
            factory->Release();
            factory = NULL;
        }
        NotifyError(hr);
        return false;
    }

    uint32_t refreshDen = 60;
    uint32_t refreshNum = 1;
    DWM_TIMING_INFO timing;
    memset(&timing, 0, sizeof(timing));
    timing.cbSize = sizeof(timing);
    if (SUCCEEDED(DwmGetCompositionTimingInfo(NULL, &timing))) {
        refreshNum = timing.rateRefresh.uiNumerator;
        refreshDen = timing.rateRefresh.uiDenominator;
    } else {
        DXGI_OUTPUT_DESC outDesc;
        output->GetDesc(&outDesc);
        MONITORINFOEXA monInfo;
        monInfo.cbSize = sizeof(monInfo);
        GetMonitorInfoA(outDesc.Monitor, &monInfo);
        DEVMODEA devMode;
        devMode.dmSize = sizeof(devMode);
        devMode.dmDriverExtra = 0;
        EnumDisplaySettingsA(monInfo.szDevice, ENUM_CURRENT_SETTINGS, &devMode);

        DXGI_MODE_DESC reqMode;
        reqMode.Width = devMode.dmPelsWidth;
        reqMode.Height = devMode.dmPelsHeight;
        int8_t lowFreq = devMode.dmDisplayFrequency < 2;
        reqMode.RefreshRate.Numerator = lowFreq ? 0 : devMode.dmDisplayFrequency;
        reqMode.RefreshRate.Denominator = lowFreq ? 0 : 1;
        reqMode.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        reqMode.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
        reqMode.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;

        DXGI_MODE_DESC matchedMode;
        if (SUCCEEDED(output->FindClosestMatchingMode(&reqMode, &matchedMode, NULL))) {
            refreshNum = matchedMode.RefreshRate.Numerator;
            refreshDen = matchedMode.RefreshRate.Denominator;
        }
    }

    DXGI_FORMAT dxgiFmt = (DXGI_FORMAT)(&g_ktglRtvFmtTable[(int32_t)disp->field_0C].fmt0)[(int32_t)disp->field_2C];
    DXGI_MODE_DESC mode;
    if (m_synParam.field_48 & 1u) {
        mode = *(const DXGI_MODE_DESC*)m_synParam.field_4C;
        mode.Format = dxgiFmt;
        const DXGI_MODE_DESC& m = mode;
        refreshNum = m.RefreshRate.Numerator;
        refreshDen = m.RefreshRate.Denominator;
    } else {
        UINT numModes;
        hr = output->GetDisplayModeList(dxgiFmt, 0, &numModes, NULL);
        if (hr == DXGI_ERROR_NOT_CURRENTLY_AVAILABLE) {
            mode.Width = 0;
            mode.Height = 0;
            mode.Format = dxgiFmt;
            mode.ScanlineOrdering = DXGI_MODE_SCANLINE_ORDER_UNSPECIFIED;
            mode.Scaling = DXGI_MODE_SCALING_UNSPECIFIED;
            mode.RefreshRate.Numerator = refreshNum;
            mode.RefreshRate.Denominator = refreshDen;
        } else if (FAILED(hr)) {
            NotifyError(hr);
            if (output) {
                output->Release();
                output = NULL;
            }
            if (factory) {
                factory->Release();
            }
            return false;
        } else {
            DXGI_MODE_DESC* modes = (DXGI_MODE_DESC*)m_allocator->Alloc(
                (size_t)numModes * sizeof(DXGI_MODE_DESC), KtAllocHint(5, NULL));
            if (!modes) {
                if (output) {
                    output->Release();
                    output = NULL;
                }
                if (factory) {
                    factory->Release();
                }
                return false;
            }
            hr = output->GetDisplayModeList(dxgiFmt, 0, &numModes, modes);
            if (output) {
                output->Release();
                output = NULL;
            }
            if (FAILED(hr)) {
                NotifyError(hr);
                if (factory) {
                    factory->Release();
                    factory = NULL;
                }
                m_allocator->Free(modes);
                return false;
            }
            mode = modes[0];
            m_allocator->Free(modes);
            mode.RefreshRate.Numerator = refreshNum;
            mode.RefreshRate.Denominator = refreshDen;
        }
    }

    DXGI_SWAP_CHAIN_DESC scDesc;
    memset(&scDesc, 0, sizeof(scDesc));
    scDesc.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
    scDesc.BufferDesc = mode;
    scDesc.BufferCount = disp->bufferCount;
    scDesc.OutputWindow = (HWND)m_synParam.field_00;
    scDesc.Windowed = (int8_t)m_synParam.field_3C;
    scDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT | DXGI_USAGE_SHADER_INPUT;
    scDesc.BufferDesc.Width = ((int32_t)m_synParam.field_6C > 0) ? m_synParam.field_6C : disp->width;
    scDesc.BufferDesc.Height = ((int32_t)m_synParam.field_70 > 0) ? m_synParam.field_70 : disp->height;
    scDesc.SampleDesc.Count = g_ktglMsaaSampleCounts[(int32_t)disp->field_1C];
    scDesc.SampleDesc.Quality = m_msaaQuality[(int32_t)disp->field_1C];
    scDesc.Flags = m_synParam.field_68;

    hr = factory->CreateSwapChain(m_d3dDevice, &scDesc, &m_swapChain);
    if (FAILED(hr)) {
        NotifyError(hr);
        if (factory) {
            factory->Release();
        }
        return false;
    }

    factory->MakeWindowAssociation((HWND)m_synParam.field_00, DXGI_MWA_NO_ALT_ENTER);
    if (factory) {
        factory->Release();
    }
    m_refreshRate = (float)refreshNum / (float)refreshDen;
    return true;
}

// ============================================================================
// KtDx11Device G1T Sub-Loaders (Cube/2DArray/2D/3D) & RTV/DSV Helpers
// (0x1402ee700 .. 0x1402f179d)
// ============================================================================

// FUNCTION: KTGL 0x1402ee700
bool KtDx11Device::LoadG1TCubeArray(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub,
    const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr,
    uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags)
{
    if (loadFlags & 1u) {
        if (!InitG1TCubeHeader(reader, sub, *texHdr, extHdr, skipMips, maxMipLog2, loadFlags)) {
            return false;
        }
    }
    if (loadFlags & 2u) {
        if (!LoadG1TCubeData(reader, sub, texHdr, extHdr)) {
            return false;
        }
    }
    return true;
}

// FUNCTION: KTGL 0x1402ee7d0
__declspec(noinline) bool KtDx11Device::LoadG1TCubeData(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub,
    const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr)
{
    KtAllocator64* alloc = m_initParam.tempAlloc;
    if (!alloc) {
        alloc = m_allocator;
    }

    uint32_t subMipCount = (sub->formatAndFlags >> 10) & 0x1Fu;
    uint32_t totalSubs = (uint32_t)sub->arraySize * subMipCount * 6u;
    D3D11_SUBRESOURCE_DATA* subs = (D3D11_SUBRESOURCE_DATA*)alloc->Alloc2(
        (size_t)totalSubs * sizeof(D3D11_SUBRESOURCE_DATA), KtAllocHint(5, NULL));
    if (!subs) {
        return false;
    }

    bool isCubeArray = (extHdr->u8.sliceCnt > 0);
    uint32_t fileCubes = (extHdr->u8.sliceCnt >= 1u) ? extHdr->u8.sliceCnt : 1u;

    bool failed = false;
    uint32_t fmt = texHdr->format;
    bool isBc = KtIsCompressedFormatDev(fmt) != 0;
    uint32_t pitchUnit = g_ktglFmtBppTable[fmt] >> (isBc ? 1 : 3);
    int32_t skipDim = 1 << texHdr->widthPow;
    uint8_t skippedMips = sub->unk38[8];
    for (uint32_t i = 0; i < skippedMips; ++i) {
        int32_t faceBytes = skipDim * (int32_t)pitchUnit * skipDim;
        if (isBc) {
            faceBytes >>= 2;
        }
        reader->Skip((uint32_t)(faceBytes * (int32_t)fileCubes * 6));
        if (skipDim > 1) {
            skipDim /= 2;
        }
    }

    uint32_t mipCount = (sub->formatAndFlags >> 10) & 0x1Fu;
    uint32_t dim = sub->width;
    for (uint32_t mip = 0; mip < mipCount; ++mip) {
        uint32_t rowPitch = dim * pitchUnit;
        uint32_t faceBytes = rowPitch * dim;
        if (isBc) {
            faceBytes >>= 2;
        }
        for (uint32_t c = 0; c < sub->arraySize; ++c) {
            for (uint32_t f = 0; f < 6u; ++f) {
                void* mem = alloc->Alloc(faceBytes, KtAllocHint(5, NULL));
                if (!mem) {
                    failed = true;
                    break;
                }
                if (faceBytes != reader->Read(mem, 0, faceBytes)) {
                    failed = true;
                    break;
                }
                subs[D3D11CalcSubresource(mip, c * 6 + f, mipCount)].pSysMem = mem;
                subs[D3D11CalcSubresource(mip, c * 6 + f, mipCount)].SysMemPitch = rowPitch;
            }
        }
        if (sub->arraySize < fileCubes) {
            reader->Skip((uint64_t)((fileCubes - sub->arraySize) * 6u) * faceBytes);
        }
        if (dim > 1u) {
            dim >>= 1;
        }
    }

    if (!failed) {
        uint16_t flags = sub->formatAndFlags;
        uint32_t ktFmt = flags & 0x7Fu;
        uint32_t srgb = flags >> 15;
        uint32_t mips = (flags >> 10) & 0x1Fu;
        uint32_t w = sub->width;
        uint32_t h = sub->height;
        uint32_t arrFaces = (uint32_t)sub->arraySize * 6u;

        KtDx11FormatInfo fmtInfo;
        GetFormatInfo(&fmtInfo, ktFmt);
        ID3D11Texture2D* tex = CreateD3DTexture2DRaw(
            w, h, mips, (DXGI_FORMAT)fmtInfo.texFmt, ktFmt, 0,
            D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_IMMUTABLE, 0, subs, arrFaces,
            D3D11_RESOURCE_MISC_TEXTURECUBE);
        sub->res = tex;
        if (!tex) {
            failed = true;
        } else {
            bool dualSrv = (m_initParam.flags & 1u) != 0;
            if (dualSrv || srgb == 0) {
                uint32_t m = (sub->formatAndFlags >> 10) & 0x1Fu;
                ID3D11ShaderResourceView* srv0 = CreateTexCubeSRV(tex, (int32_t)ktFmt, 0, m, isCubeArray);
                sub->srv0 = srv0;
                if (!srv0) {
                    if (sub->res) {
                        sub->res->Release();
                        sub->res = NULL;
                    }
                    failed = true;
                }
            }
            if (dualSrv || srgb == 1) {
                uint32_t m = (sub->formatAndFlags >> 10) & 0x1Fu;
                ID3D11ShaderResourceView* srv1 = CreateTexCubeSRV((ID3D11Texture2D*)sub->res, (int32_t)ktFmt, 1, m, isCubeArray);
                sub->srv1 = srv1;
                if (!srv1 && srgb == 1) {
                    failed = true;
                }
            }
        }
    }

    for (uint32_t i = 0; i < totalSubs; ++i) {
        if (subs[i].pSysMem) {
            alloc->Free((void*)subs[i].pSysMem);
            subs[i].pSysMem = NULL;
        }
    }
    alloc->Free(subs);
    return !failed;
}

// FUNCTION: KTGL 0x1402eeee0
__declspec(noinline) bool KtDx11Device::InitG1TCubeHeader(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub, KtG1tTexHeader texHdr,
    const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags)
{
    (void)reader;
    (void)loadFlags;
    sub->bfDroppedMips = (uint8_t)AdjustG1TMipLevels(&texHdr, skipMips, maxMipLog2, NULL);

    uint32_t ef = texHdr.extFlags;
    sub->bfMinFilter = (ef >> 16) & 3u;
    sub->bfMagFilter = (ef >> 12) & 3u;
    sub->bfAddrW = 1u;
    sub->bfAddrV = (ef >> 4) & 3u;
    sub->bfAddrU = ef & 3u;
    sub->bfMipFilter = (texHdr.mipCount > 1u) ? ((ef >> 20) & 0xFu) : 0u;
    sub->bfMinLod = extHdr->u8.lowFlags;
    sub->bfMipLodBias = extHdr->f4;
    sub->bfMaxAniso = (ef >> 24) & 7u;
    sub->bfCmpEnable = 0u;
    sub->bfCmpFunc = 3u;

    sub->bfMipCount = texHdr.mipCount;
    sub->width = (uint16_t)(1u << texHdr.widthPow);
    sub->height = (uint16_t)(1u << texHdr.widthPow);
    sub->arraySize = (uint16_t)extHdr->u8.sliceCnt;
    sub->bfUnknown41 = 0x7Du;

    sub->bfFormat = texHdr.format;
    sub->bfSrgb = extHdr->u8.highFlags;
    sub->bfType = texHdr.type;

    sub->unk28 = NULL;
    sub->res = NULL;
    sub->srv0 = NULL;
    sub->srv1 = NULL;
    sub->uav0 = NULL;
    sub->uav1 = NULL;
    return true;
}

// FUNCTION: KTGL 0x1402ef0f0
bool KtDx11Device::LoadG1TCubeSingle(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub,
    const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr,
    uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags)
{
    if (loadFlags & 1u) {
        if (!InitG1TCubeSingleHeader(reader, sub, *texHdr, extHdr, skipMips, maxMipLog2, loadFlags)) {
            return false;
        }
    }
    if (loadFlags & 2u) {
        if (!LoadG1TCubeSingleData(reader, sub, texHdr)) {
            return false;
        }
    }
    return true;
}

// FUNCTION: KTGL 0x1402ef210
bool KtDx11Device::LoadG1TCubeSingleData(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr)
{
    KtG1tCubeExtHeader zeroExt;
    zeroExt.size = 0xC;
    zeroExt.f4 = 0.0f;
    zeroExt.flags = 0;
    return LoadG1TCubeData(reader, sub, texHdr, (const KtG1tExtHeader*)&zeroExt);
}

// FUNCTION: KTGL 0x1402ef250
bool KtDx11Device::InitG1TCubeSingleHeader(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub, KtG1tTexHeader texHdr,
    const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags)
{
    KtG1tCubeExtHeader cubeExt = *(const KtG1tCubeExtHeader*)extHdr;
    cubeExt.flags = (cubeExt.flags & 0xFFFF001Fu) | 0x10u;
    return InitG1TCubeHeader(reader, sub, texHdr, (const KtG1tExtHeader*)&cubeExt, skipMips, maxMipLog2, loadFlags);
}

// FUNCTION: KTGL 0x1402ef2d0
bool KtDx11Device::LoadG1T2DArray(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub,
    const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr,
    uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags)
{
    if (loadFlags & 1u) {
        if (!InitG1TTextureHeader(reader, sub, *texHdr, *extHdr, skipMips, maxMipLog2, loadFlags)) {
            return false;
        }
    }
    if (loadFlags & 2u) {
        if (!LoadG1T2DArrayData(reader, sub, texHdr, extHdr)) {
            return false;
        }
    }
    return true;
}

// FUNCTION: KTGL 0x1402ef3c0
__declspec(noinline) bool KtDx11Device::LoadG1T2DArrayData(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub,
    const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr)
{
    KtAllocator64* alloc = m_initParam.tempAlloc;
    if (!alloc) {
        alloc = m_allocator;
    }

    uint32_t subMips = (sub->formatAndFlags >> 10) & 0x1Fu;
    uint32_t totalSubs = (uint32_t)sub->arraySize * subMips;
    D3D11_SUBRESOURCE_DATA* subs = (D3D11_SUBRESOURCE_DATA*)alloc->Alloc2(
        (size_t)totalSubs * sizeof(D3D11_SUBRESOURCE_DATA), KtAllocHint(5, NULL));
    if (!subs) {
        return false;
    }

    bool failed = false;
    int32_t arraySize = (int32_t)sub->arraySize;
    uint32_t fmt = texHdr->format;
    bool isBc = KtIsCompressedFormatDev(fmt) != 0;
    uint32_t pitchUnit = g_ktglFmtBppTable[fmt] >> (isBc ? 1 : 3);

    uint32_t fileSlices = extHdr->u8.sliceCnt;
    int32_t skipW = (int32_t)extHdr->width;
    int32_t skipH = (int32_t)extHdr->height;
    uint8_t skippedMips = sub->bfDroppedMips;
    for (uint32_t i = 0; i < skippedMips; ++i) {
        int64_t alignedW = isBc ? ((int64_t)(skipW + 3) & ~3LL) : (int64_t)skipW;
        int32_t sliceBytes = (int32_t)alignedW * (int32_t)pitchUnit * skipH;
        if (isBc) {
            sliceBytes >>= 2;
        }
        reader->Skip((uint64_t)(int64_t)(sliceBytes * (int32_t)fileSlices));
        if (skipW > 1) {
            skipW /= 2;
        }
        if (skipH > 1) {
            skipH /= 2;
        }
    }

    uint32_t mipCount = sub->bfMipCount;
    int32_t w = (int32_t)sub->width;
    int32_t h = (int32_t)sub->height;
    for (uint32_t mip = 0; mip < mipCount; ++mip) {
        for (int32_t s = 0; s < arraySize; ++s) {
            int64_t alignedW = isBc ? ((int64_t)(w + 3) & ~3LL) : (int64_t)w;
            uint32_t rowPitch = (uint32_t)((int32_t)alignedW * (int32_t)pitchUnit);
            uint64_t sliceBytes;
            if (isBc) {
                uint64_t alignedH = (uint64_t)((int64_t)(h + 3) & ~3LL);
                sliceBytes = (alignedH * rowPitch) >> 2;
            } else {
                sliceBytes = (uint32_t)(rowPitch * h);
            }
            void* mem = alloc->Alloc(sliceBytes, KtAllocHint(5, NULL));
            if (!mem) {
                failed = true;
                break;
            }
            if (sliceBytes != reader->Read(mem, 0, sliceBytes)) {
                failed = true;
                break;
            }
            subs[D3D11CalcSubresource(mip, s, mipCount)].pSysMem = mem;
            subs[D3D11CalcSubresource(mip, s, mipCount)].SysMemPitch = rowPitch;
        }
        if (w > 1) {
            w /= 2;
        }
        if (h > 1) {
            h /= 2;
        }
    }

    if (!failed) {
        uint32_t ktFmt = sub->bfFormat;
        uint32_t texW = sub->width;
        uint32_t srgb = sub->bfSrgb;
        uint32_t texH = sub->height;
        uint32_t mips = sub->bfMipCount;

        KtDx11FormatInfo fmtInfo;
        GetFormatInfo(&fmtInfo, ktFmt);
        ID3D11Texture2D* tex = CreateD3DTexture2DRaw(
            texW, texH, mips, (DXGI_FORMAT)fmtInfo.texFmt, ktFmt, 0,
            D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_IMMUTABLE, 0, subs, (uint32_t)arraySize, 0);
        sub->res = tex;
        if (!tex) {
            failed = true;
        } else {
            bool dualSrv = (m_initParam.flags & 1u) != 0;
            if (dualSrv || srgb == 0) {
                uint32_t m = (sub->formatAndFlags >> 10) & 0x1Fu;
                ID3D11ShaderResourceView* srv0 = CreateTex2DSRV(
                    tex, (DXGI_FORMAT)g_ktglSrvFmtTable[ktFmt].fmt0, 0, m, true);
                sub->srv0 = srv0;
                if (!srv0) {
                    if (sub->res) {
                        sub->res->Release();
                        sub->res = NULL;
                    }
                    failed = true;
                }
            }
            if (dualSrv || srgb == 1) {
                uint32_t m = (sub->formatAndFlags >> 10) & 0x1Fu;
                ID3D11ShaderResourceView* srv1 = CreateTex2DSRV(
                    (ID3D11Texture2D*)sub->res, (DXGI_FORMAT)g_ktglSrvFmtTable[ktFmt].fmt1, 0, m, true);
                sub->srv1 = srv1;
                if (!srv1 && srgb == 1) {
                    failed = true;
                }
            }
        }
    }

    for (uint32_t i = 0; i < totalSubs; ++i) {
        if (subs[i].pSysMem) {
            alloc->Free((void*)subs[i].pSysMem);
            subs[i].pSysMem = NULL;
        }
    }
    alloc->Free(subs);
    return !failed;
}

// FUNCTION: KTGL 0x1402efae0
__declspec(noinline) bool KtDx11Device::InitG1TTextureHeader(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub, KtG1tTexHeader texHdr,
    KtG1tExtHeader extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags)
{
    (void)reader;
    (void)loadFlags;
    sub->bfDroppedMips = (uint8_t)AdjustG1TMipLevels(&texHdr, skipMips, maxMipLog2, &extHdr);

    uint32_t ef = texHdr.extFlags;
    sub->bfMinFilter = (ef >> 16) & 3u;
    sub->bfMagFilter = (ef >> 12) & 3u;
    sub->bfAddrW = (ef >> 8) & 3u;
    sub->bfAddrV = (ef >> 4) & 3u;
    sub->bfAddrU = ef & 3u;
    sub->bfMipFilter = (texHdr.mipCount > 1u) ? ((ef >> 20) & 0xFu) : 0u;
    sub->bfMinLod = extHdr.u8.lowFlags;
    sub->bfMipLodBias = extHdr.f4;
    sub->bfMaxAniso = (ef >> 24) & 7u;
    sub->bfCmpEnable = 0u;
    sub->bfCmpFunc = 3u;

    sub->bfMipCount = texHdr.mipCount;
    sub->width = (uint16_t)extHdr.width;
    sub->height = (uint16_t)extHdr.height;
    sub->arraySize = (uint16_t)extHdr.u8.sliceCnt;
    sub->bfUnknown41 = 0x7Du;

    sub->bfFormat = texHdr.format;
    sub->bfSrgb = extHdr.u8.highFlags;
    sub->bfType = texHdr.type;

    sub->unk28 = NULL;
    sub->res = NULL;
    sub->srv0 = NULL;
    sub->srv1 = NULL;
    sub->uav0 = NULL;
    sub->uav1 = NULL;
    return true;
}

// FUNCTION: KTGL 0x1402efd00
bool KtDx11Device::LoadG1T2D(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub,
    const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr,
    uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags)
{
    if (loadFlags & 1u) {
        if (!InitG1T2DHeader(reader, sub, *texHdr, *extHdr, skipMips, maxMipLog2, loadFlags)) {
            return false;
        }
    }
    if (loadFlags & 2u) {
        if (!LoadG1T2DData(reader, sub, texHdr, extHdr)) {
            return false;
        }
    }
    return true;
}

// LoadG1T2DData (0x1402efdf0) has CreateD3DTexture2DRaw (0x1402e96c0) and CreateTex2DSRV (0x1402ed6b0)
// inlined in the original (desc built in a temp and copied into the hook param, early NULL return on
// DXGI_FORMAT_UNKNOWN, SRV desc with isArray folded to false). Both callees are noinline elsewhere, so the
// inlined bodies are reproduced here as local helpers with identical code.
static inline ID3D11Texture2D* KtCreateD3DTexture2DRawInl(
    KtDx11Device* dev, uint32_t width, uint32_t height, uint32_t mips,
    DXGI_FORMAT dxgiFmt, uint32_t ktFmt, int32_t msaaMode,
    uint32_t bindFlags, uint32_t usage, uint32_t cpuAccess,
    const D3D11_SUBRESOURCE_DATA* initData, uint32_t arraySize, uint32_t miscFlags)
{
    (void)ktFmt;
    if (dxgiFmt == DXGI_FORMAT_UNKNOWN) {
        return NULL;
    }
    D3D11_TEXTURE2D_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = mips;
    desc.ArraySize = (arraySize >= 1u) ? arraySize : 1u;
    desc.Format = dxgiFmt;
    desc.SampleDesc.Count = g_ktglMsaaSampleCounts[msaaMode];
    desc.SampleDesc.Quality = dev->m_msaaQuality[msaaMode];
    desc.Usage = (D3D11_USAGE)usage;
    desc.BindFlags = bindFlags;
    desc.CPUAccessFlags = cpuAccess;
    desc.MiscFlags = miscFlags;

    KtDx11Tex2DCreateHookParam param;
    param.device = dev->m_d3dDevice;
    param.desc = desc;
    param.initData = initData;

    ID3D11Texture2D* tex;
    HRESULT hr = dev->m_createTex2DFn(&tex, &param, dev->m_cbUser2);
    if (FAILED(hr)) {
        dev->NotifyError(hr);
        return NULL;
    }
    return tex;
}

static inline ID3D11ShaderResourceView* KtCreateTex2DSRVInl(
    KtDx11Device* dev, ID3D11Texture2D* tex, DXGI_FORMAT fmt, uint32_t mostDetailedMip, uint32_t mipLevels, bool isArray)
{
    if (fmt == DXGI_FORMAT_UNKNOWN) {
        return NULL;
    }
    D3D11_TEXTURE2D_DESC tdesc;
    tex->GetDesc(&tdesc);

    D3D11_SHADER_RESOURCE_VIEW_DESC sdesc;
    memset(&sdesc, 0, sizeof(sdesc));
    sdesc.Format = fmt;
    if (!isArray) {
        if (tdesc.SampleDesc.Count == 1) {
            sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            sdesc.Texture2D.MostDetailedMip = mostDetailedMip;
            sdesc.Texture2D.MipLevels = mipLevels;
        } else {
            sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DMS;
        }
    } else {
        if (tdesc.SampleDesc.Count == 1) {
            sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
            sdesc.Texture2DArray.MostDetailedMip = mostDetailedMip;
            sdesc.Texture2DArray.MipLevels = mipLevels;
            sdesc.Texture2DArray.FirstArraySlice = 0;
            sdesc.Texture2DArray.ArraySize = tdesc.ArraySize;
        } else {
            sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DMSARRAY;
            sdesc.Texture2DMSArray.FirstArraySlice = 0;
            sdesc.Texture2DMSArray.ArraySize = tdesc.ArraySize;
        }
    }

    ID3D11ShaderResourceView* srv;
    HRESULT hr = dev->m_d3dDevice->CreateShaderResourceView(tex, &sdesc, &srv);
    if (FAILED(hr)) {
        dev->NotifyError(hr);
        return NULL;
    }
    return srv;
}

// FUNCTION: KTGL 0x1402efdf0
__declspec(noinline) bool KtDx11Device::LoadG1T2DData(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub,
    const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr)
{
    KtAllocator64* alloc = m_initParam.tempAlloc;
    if (!alloc) {
        alloc = m_allocator;
    }

    uint32_t subMips = sub->bfMipCount;
    D3D11_SUBRESOURCE_DATA* subs = (D3D11_SUBRESOURCE_DATA*)alloc->Alloc2(
        (size_t)subMips * sizeof(D3D11_SUBRESOURCE_DATA), KtAllocHint(5, NULL));
    if (!subs) {
        return false;
    }

    bool failed = false;
    uint32_t fmt = texHdr->format;
    bool isBc = KtIsCompressedFormatDev(fmt) != 0;
    uint32_t pitchUnit = g_ktglFmtBppTable[fmt] >> (isBc ? 1 : 3);

    int32_t skipW = (int32_t)extHdr->width;
    int32_t skipH = (int32_t)extHdr->height;
    uint8_t skippedMips = sub->bfDroppedMips;
    for (uint32_t i = 0; i < skippedMips; ++i) {
        int64_t alignedW = isBc ? ((int64_t)(skipW + 3) & ~3LL) : (int64_t)skipW;
        int32_t sliceBytes = (int32_t)alignedW * (int32_t)pitchUnit * skipH;
        if (isBc) {
            sliceBytes >>= 2;
        }
        reader->Skip((uint64_t)(int64_t)sliceBytes);
        if (skipW > 1) {
            skipW /= 2;
        }
        if (skipH > 1) {
            skipH /= 2;
        }
    }

    int32_t w = (int32_t)sub->width;
    int32_t h = (int32_t)sub->height;
    for (uint32_t mip = 0; mip < sub->bfMipCount; ++mip) {
        int64_t alignedW = isBc ? ((int64_t)(w + 3) & ~3LL) : (int64_t)w;
        uint32_t rowPitch = (uint32_t)((int32_t)alignedW * (int32_t)pitchUnit);
        uint64_t sliceBytes;
        if (isBc) {
            uint64_t alignedH = (uint64_t)((int64_t)(h + 3) & ~3LL);
            sliceBytes = (alignedH * rowPitch) >> 2;
        } else {
            sliceBytes = (uint32_t)(rowPitch * h);
        }
        void* mem = alloc->Alloc(sliceBytes, KtAllocHint(5, NULL));
        if (!mem) {
            failed = true;
            break;
        }
        if (sliceBytes != reader->Read(mem, 0, sliceBytes)) {
            failed = true;
            break;
        }
        D3D11_SUBRESOURCE_DATA* dst = &subs[mip];
        dst->pSysMem = mem;
        dst->SysMemPitch = rowPitch;
        if (w > 1) {
            w /= 2;
        }
        if (h > 1) {
            h /= 2;
        }
    }

    if (!failed) {
        uint32_t ktFmt = sub->bfFormat;
        uint32_t texH = sub->height;
        uint32_t srgb = sub->bfSrgb;
        uint32_t texW = sub->width;
        uint32_t mips = sub->bfMipCount;

        KtDx11FormatInfo fmtInfo;
        GetFormatInfo(&fmtInfo, ktFmt);
        ID3D11Texture2D* tex = KtCreateD3DTexture2DRawInl(this,
            texW, texH, mips, (DXGI_FORMAT)fmtInfo.texFmt, ktFmt, 0,
            D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_IMMUTABLE, 0, subs, 1, 0);
        sub->res = tex;
        if (!tex) {
            failed = true;
        } else {
            bool dualSrv = (m_initParam.flags & 1u) != 0;
            if (dualSrv || srgb == 0) {
                uint32_t m = sub->bfMipCount;
                ID3D11ShaderResourceView* srv0 = KtCreateTex2DSRVInl(this,
                    tex, (DXGI_FORMAT)g_ktglSrvFmtTable[ktFmt].fmt0, 0, m, false);
                sub->srv0 = srv0;
                if (!srv0) {
                    if (sub->res) {
                        sub->res->Release();
                        sub->res = NULL;
                    }
                    failed = true;
                }
            }
            if (dualSrv || srgb == 1) {
                uint32_t m = sub->bfMipCount;
                ID3D11ShaderResourceView* srv1 = KtCreateTex2DSRVInl(this,
                    (ID3D11Texture2D*)sub->res, (DXGI_FORMAT)g_ktglSrvFmtTable[ktFmt].fmt1, 0, m, false);
                sub->srv1 = srv1;
                if (!srv1 && srgb == 1) {
                    failed = true;
                }
            }
        }
    }

    for (uint32_t i = 0; i < subMips; ++i) {
        if (subs[i].pSysMem) {
            alloc->Free((void*)subs[i].pSysMem);
            subs[i].pSysMem = NULL;
        }
    }
    alloc->Free(subs);
    return !failed;
}

// FUNCTION: KTGL 0x1402f05c0
__declspec(noinline) bool KtDx11Device::InitG1T2DHeader(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub, KtG1tTexHeader texHdr,
    KtG1tExtHeader extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags)
{
    (void)reader;
    (void)loadFlags;
    sub->bfDroppedMips = (uint8_t)AdjustG1TMipLevels(&texHdr, skipMips, maxMipLog2, &extHdr);

    uint32_t ef = texHdr.extFlags;
    sub->bfMinFilter = (ef >> 16) & 3u;
    sub->bfMagFilter = (ef >> 12) & 3u;
    sub->bfAddrW = 1u;
    sub->bfAddrV = (ef >> 4) & 3u;
    sub->bfAddrU = ef & 3u;
    sub->bfMipFilter = (texHdr.mipCount > 1u) ? ((ef >> 20) & 0xFu) : 0u;
    sub->bfMinLod = extHdr.u8.lowFlags;
    sub->bfMipLodBias = extHdr.f4;
    sub->bfMaxAniso = (ef >> 24) & 7u;
    sub->bfCmpEnable = 0u;
    sub->bfCmpFunc = 3u;

    sub->bfMipCount = texHdr.mipCount;
    sub->width = (uint16_t)extHdr.width;
    sub->height = (uint16_t)extHdr.height;
    sub->arraySize = 1;
    sub->bfUnknown41 = 0x7Du;

    sub->bfFormat = texHdr.format;
    sub->bfSrgb = extHdr.u8.highFlags;
    sub->bfType = texHdr.type;

    sub->unk28 = NULL;
    sub->res = NULL;
    sub->srv0 = NULL;
    sub->srv1 = NULL;
    sub->uav0 = NULL;
    sub->uav1 = NULL;
    return true;
}

// FUNCTION: KTGL 0x1402f07c0
bool KtDx11Device::LoadG1T3D(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub,
    const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr,
    uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags)
{
    if (loadFlags & 1u) {
        if (!InitG1T3DHeader(reader, sub, *texHdr, extHdr, skipMips, maxMipLog2, loadFlags)) {
            return false;
        }
    }
    if (loadFlags & 2u) {
        if (!LoadG1T3DData(reader, sub, texHdr)) {
            return false;
        }
    }
    return true;
}

// LoadG1T3DData (0x1402f0880) has CreateD3DTexture3D (0x1402ea120) and CreateTex3DSRV (0x1402ed960) inlined in
// the original; reproduced with local helpers carrying the callees' exact bodies.
static inline ID3D11Texture3D* KtCreateD3DTexture3DInl(
    KtDx11Device* dev, uint32_t width, uint32_t height, uint32_t depth, uint32_t mips,
    int32_t ktFmt, uint32_t unused6, uint32_t usage,
    const D3D11_SUBRESOURCE_DATA* initData, bool uav)
{
    (void)unused6;
    DXGI_FORMAT dxgiFmt = (DXGI_FORMAT)g_ktglTexResFmtTable[ktFmt];
    if (dxgiFmt == DXGI_FORMAT_UNKNOWN) {
        return NULL;
    }

    D3D11_TEXTURE3D_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.Width = width;
    desc.Height = height;
    desc.Depth = depth;
    desc.MipLevels = mips;
    desc.Format = dxgiFmt;
    desc.Usage = (D3D11_USAGE)usage;
    desc.BindFlags = !uav ? D3D11_BIND_SHADER_RESOURCE : (D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS);
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;

    ID3D11Texture3D* tex;
    HRESULT hr = dev->m_d3dDevice->CreateTexture3D(&desc, initData, &tex);
    if (FAILED(hr)) {
        dev->NotifyError(hr);
        return NULL;
    }
    return tex;
}

static inline ID3D11ShaderResourceView* KtCreateTex3DSRVInl(
    KtDx11Device* dev, ID3D11Texture3D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels)
{
    D3D11_SHADER_RESOURCE_VIEW_DESC sdesc;
    memset(&sdesc, 0, sizeof(sdesc));
    sdesc.Format = (DXGI_FORMAT)(&g_ktglSrvFmtTable[ktFmt].fmt0)[viewIdx];
    sdesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE3D;
    sdesc.Texture3D.MostDetailedMip = 0;
    sdesc.Texture3D.MipLevels = mipLevels;
    if (sdesc.Format == DXGI_FORMAT_UNKNOWN) {
        return NULL;
    }
    ID3D11ShaderResourceView* srv;
    HRESULT hr = dev->m_d3dDevice->CreateShaderResourceView(tex, &sdesc, &srv);
    if (FAILED(hr)) {
        dev->NotifyError(hr);
        return NULL;
    }
    return srv;
}

// FUNCTION: KTGL 0x1402f0880
__declspec(noinline) bool KtDx11Device::LoadG1T3DData(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr)
{
    KtAllocator64* alloc = m_initParam.tempAlloc;
    if (!alloc) {
        alloc = m_allocator;
    }

    uint32_t subMips = (sub->formatAndFlags >> 10) & 0x1Fu;
    D3D11_SUBRESOURCE_DATA* subs = (D3D11_SUBRESOURCE_DATA*)alloc->Alloc2(
        (size_t)subMips * sizeof(D3D11_SUBRESOURCE_DATA), KtAllocHint(5, NULL));
    if (!subs) {
        return false;
    }

    bool failed = false;
    uint32_t fmt = texHdr->format;
    bool isBc = KtIsCompressedFormatDev(fmt) != 0;
    uint32_t pitchUnit = g_ktglFmtBppTable[fmt] >> (isBc ? 1 : 3);

    int32_t skipW = 1 << texHdr->widthPow;
    int32_t skipH = 1 << texHdr->heightPow;
    int32_t skipD = 1 << texHdr->unk24;
    uint8_t skippedMips = sub->unk38[8];
    for (uint32_t i = 0; i < skippedMips; ++i) {
        int32_t sliceBytes = skipW * (int32_t)pitchUnit * skipH;
        if (isBc) {
            sliceBytes >>= 2;
        }
        reader->Skip((uint64_t)(int64_t)(sliceBytes * skipD));
        if (skipW > 1) {
            skipW /= 2;
        }
        if (skipH > 1) {
            skipH /= 2;
        }
        if (skipD > 1) {
            skipD /= 2;
        }
    }

    uint32_t mipCount = (sub->formatAndFlags >> 10) & 0x1Fu;
    uint32_t w = sub->width;
    uint32_t h = sub->height;
    uint32_t d = sub->arraySize;
    for (uint32_t mip = 0; mip < mipCount; ++mip) {
        uint32_t rowPitch = w * pitchUnit;
        uint32_t slicePitch = rowPitch * h;
        if (isBc) {
            slicePitch >>= 2;
        }
        uint64_t totalBytes = (uint64_t)d * slicePitch;
        void* mem = alloc->Alloc(totalBytes, KtAllocHint(5, NULL));
        if (!mem) {
            failed = true;
            break;
        }
        if (totalBytes != reader->Read(mem, 0, totalBytes)) {
            failed = true;
            break;
        }
        subs[mip].pSysMem = mem;
        subs[mip].SysMemPitch = rowPitch;
        subs[mip].SysMemSlicePitch = slicePitch;
        if (w > 1u) {
            w >>= 1;
        }
        if (h > 1u) {
            h >>= 1;
        }
        if (d > 1u) {
            d >>= 1;
        }
    }

    if (!failed) {
        uint16_t flags = sub->formatAndFlags;
        uint32_t ktFmt = flags & 0x7Fu;
        uint32_t srgb = flags >> 15;
        ID3D11Texture3D* tex = KtCreateD3DTexture3DInl(this,
            sub->width, sub->height, sub->arraySize, (flags >> 10) & 0x1Fu, (int32_t)ktFmt, 0,
            D3D11_USAGE_IMMUTABLE, subs, false);
        sub->res = tex;
        if (!tex) {
            failed = true;
        } else {
            bool dualSrv = (m_initParam.flags & 1u) != 0;
            if (dualSrv || srgb == 0) {
                ID3D11ShaderResourceView* srv0 = KtCreateTex3DSRVInl(this,
                    tex, (int32_t)ktFmt, 0, (sub->formatAndFlags >> 10) & 0x1Fu);
                sub->srv0 = srv0;
                if (!srv0) {
                    if (sub->res) {
                        sub->res->Release();
                        sub->res = NULL;
                    }
                    failed = true;
                }
            }
            if (dualSrv || srgb == 1) {
                ID3D11ShaderResourceView* srv1 = KtCreateTex3DSRVInl(this,
                    (ID3D11Texture3D*)sub->res, (int32_t)ktFmt, 1, (sub->formatAndFlags >> 10) & 0x1Fu);
                sub->srv1 = srv1;
                if (!srv1 && srgb == 1) {
                    failed = true;
                }
            }
        }
    }

    for (uint32_t i = 0; i < subMips; ++i) {
        if (subs[i].pSysMem) {
            alloc->Free((void*)subs[i].pSysMem);
            subs[i].pSysMem = NULL;
        }
    }
    alloc->Free(subs);
    return !failed;
}

// FUNCTION: KTGL 0x1402f0f70
__declspec(noinline) bool KtDx11Device::InitG1T3DHeader(
    KtFileReaderDx11* reader, KtDx11TextureSubData* sub, KtG1tTexHeader texHdr,
    const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags)
{
    (void)reader;
    (void)loadFlags;
    sub->bfDroppedMips = (uint8_t)AdjustG1TMipLevels(&texHdr, skipMips, maxMipLog2, NULL);

    uint32_t ef = texHdr.extFlags;
    sub->bfMinFilter = (ef >> 16) & 3u;
    sub->bfMagFilter = (ef >> 12) & 3u;
    sub->bfAddrW = (ef >> 8) & 3u;
    sub->bfAddrV = (ef >> 4) & 3u;
    sub->bfAddrU = ef & 3u;
    sub->bfMipFilter = (texHdr.mipCount > 1u) ? ((ef >> 20) & 0xFu) : 0u;
    sub->bfMinLod = extHdr->u8.lowFlags;
    sub->bfMipLodBias = extHdr->f4;
    sub->bfMaxAniso = (ef >> 24) & 7u;
    sub->bfCmpEnable = 0u;
    sub->bfCmpFunc = 3u;

    sub->bfMipCount = texHdr.mipCount;
    sub->width = (uint16_t)(1u << texHdr.widthPow);
    sub->height = (uint16_t)(1u << texHdr.heightPow);
    sub->arraySize = (uint16_t)(1u << texHdr.unk24);
    sub->bfUnknown41 = 0x7Du;

    sub->bfFormat = texHdr.format;
    sub->bfSrgb = extHdr->u8.highFlags;
    sub->bfType = texHdr.type;

    sub->unk28 = NULL;
    sub->res = NULL;
    sub->srv0 = NULL;
    sub->srv1 = NULL;
    sub->uav0 = NULL;
    sub->uav1 = NULL;
    return true;
}

// FUNCTION: KTGL 0x1402f11a0
__declspec(noinline) void* KtDx11Device::CreateTex2DRTVOrDSV(
    ID3D11Texture2D* tex, DXGI_FORMAT fmt, int32_t ktFmt,
    uint32_t mipSlice, uint32_t firstArraySlice, uint32_t arraySize)
{
    D3D11_TEXTURE2D_DESC tdesc;
    tex->GetDesc(&tdesc);
    if (tdesc.SampleDesc.Count != 1 && mipSlice != 0) {
        return NULL;
    }

    void* view;
    HRESULT hr;
    if (!KtIsDepthFormatDev(ktFmt)) {
        D3D11_RENDER_TARGET_VIEW_DESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.Format = fmt;
        if (tdesc.ArraySize == 1) {
            if (tdesc.SampleDesc.Count == 1) {
                desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
                desc.Texture2D.MipSlice = mipSlice;
            } else {
                desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DMS;
            }
        } else {
            if (tdesc.SampleDesc.Count == 1) {
                desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
                desc.Texture2DArray.MipSlice = mipSlice;
                desc.Texture2DArray.FirstArraySlice = firstArraySlice;
                desc.Texture2DArray.ArraySize = arraySize;
            } else {
                desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DMSARRAY;
                desc.Texture2DMSArray.FirstArraySlice = firstArraySlice;
                desc.Texture2DMSArray.ArraySize = arraySize;
            }
        }
        hr = m_d3dDevice->CreateRenderTargetView(tex, &desc, (ID3D11RenderTargetView**)&view);
    } else {
        D3D11_DEPTH_STENCIL_VIEW_DESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.Format = fmt;
        desc.Flags = 0;
        if (tdesc.ArraySize == 1) {
            if (tdesc.SampleDesc.Count == 1) {
                desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
                desc.Texture2D.MipSlice = mipSlice;
            } else {
                desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMS;
            }
        } else {
            if (tdesc.SampleDesc.Count == 1) {
                desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
                desc.Texture2DArray.MipSlice = mipSlice;
                desc.Texture2DArray.FirstArraySlice = firstArraySlice;
                desc.Texture2DArray.ArraySize = arraySize;
            } else {
                desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMSARRAY;
                desc.Texture2DMSArray.FirstArraySlice = firstArraySlice;
                desc.Texture2DMSArray.ArraySize = arraySize;
            }
        }
        hr = m_d3dDevice->CreateDepthStencilView(tex, &desc, (ID3D11DepthStencilView**)&view);
    }

    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return view;
}

// FUNCTION: KTGL 0x1402f13e0
void* KtDx11Device::CreateTex2DRTVOrDSVWithLookup(
    ID3D11Texture2D* tex, uint32_t ktFmt, uint32_t colorSpace,
    uint32_t mipSlice, uint32_t firstArraySlice, uint32_t arraySize)
{
    KtDx11FormatInfo fmtInfo;
    GetFormatInfo(&fmtInfo, ktFmt);
    DXGI_FORMAT fmt = (DXGI_FORMAT)((colorSpace == 0) ? fmtInfo.rtvFmt0 : fmtInfo.rtvFmt1);
    return CreateTex2DRTVOrDSV(tex, fmt, (int32_t)ktFmt, mipSlice, firstArraySlice, arraySize);
}

// FUNCTION: KTGL 0x1402f14b0
void* KtDx11Device::CreateCubeFaceRTVOrDSV(
    ID3D11Texture2D* tex, int32_t ktFmt, int32_t viewIdx,
    uint32_t arrayIdx, uint32_t faceIdx, uint32_t mipSlice)
{
    D3D11_TEXTURE2D_DESC tdesc;
    tex->GetDesc(&tdesc);
    if (tdesc.SampleDesc.Count != 1 && mipSlice != 0) {
        return NULL;
    }

    uint32_t firstSlice;
    uint32_t sliceCount;
    if (faceIdx == 6u) {
        firstSlice = arrayIdx * 6u;
        sliceCount = 6u;
    } else {
        firstSlice = arrayIdx * 6u + faceIdx;
        sliceCount = 1u;
    }

    void* view;
    HRESULT hr;
    if (!KtIsDepthFormatDev(ktFmt)) {
        D3D11_RENDER_TARGET_VIEW_DESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.Format = (DXGI_FORMAT)(&g_ktglRtvFmtTable[ktFmt].fmt0)[viewIdx];
        if (tdesc.SampleDesc.Count == 1) {
            desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DARRAY;
            desc.Texture2DArray.MipSlice = mipSlice;
            desc.Texture2DArray.FirstArraySlice = firstSlice;
            desc.Texture2DArray.ArraySize = sliceCount;
        } else {
            desc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2DMSARRAY;
            desc.Texture2DMSArray.FirstArraySlice = firstSlice;
            desc.Texture2DMSArray.ArraySize = sliceCount;
        }
        hr = m_d3dDevice->CreateRenderTargetView(tex, &desc, (ID3D11RenderTargetView**)&view);
    } else {
        D3D11_DEPTH_STENCIL_VIEW_DESC desc;
        memset(&desc, 0, sizeof(desc));
        desc.Format = (DXGI_FORMAT)(&g_ktglRtvFmtTable[ktFmt].fmt0)[viewIdx];
        desc.Flags = 0;
        if (tdesc.SampleDesc.Count == 1) {
            desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DARRAY;
            desc.Texture2DArray.MipSlice = mipSlice;
            desc.Texture2DArray.FirstArraySlice = firstSlice;
            desc.Texture2DArray.ArraySize = sliceCount;
        } else {
            desc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2DMSARRAY;
            desc.Texture2DMSArray.FirstArraySlice = firstSlice;
            desc.Texture2DMSArray.ArraySize = sliceCount;
        }
        hr = m_d3dDevice->CreateDepthStencilView(tex, &desc, (ID3D11DepthStencilView**)&view);
    }

    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return view;
}

// FUNCTION: KTGL 0x1402f16e0
KtDx11TextureGroup* KtDx11Device::AllocTextureGroupEmpty(uint32_t count) {
    size_t sz = KtDx11TextureGroup::CalcSize(count);
    KtDx11TextureGroup* group = NULL;
    void* mem = m_allocator->Alloc2(sz, KtAllocHint(5, NULL));
    if (mem) {
        group = new (mem) KtDx11TextureGroup(count, NULL);
        group->AddRefNoLock();
        group->InitPointers();
    }
    return group;
}

// FUNCTION: KTGL 0x1402f1790
KtDx11TextureGroup* KtDx11Device::LoadTextureGroupFromG1TDefault(KtFileReaderDx11* reader) {
    return LoadTextureGroupFromG1T(reader, 0, 0x7FFFFFFFu);
}

// ============================================================================
// KtDx11Device Debug Overlay, GPU Queries & Initialize
// (0x1402f4480, 0x1402f52b0, 0x1402f6bf0)
// ============================================================================

struct KtHudCanvas {
    KtHudCanvas* PutString(const char* s);       // 0x140300960
    KtHudCanvas* Printf(const char* fmt, ...);   // 0x140300f20
    KtHudCanvas* PutLine(const char* s);         // 0x140301030
    KtHudCanvas* SetColor(uint32_t rgba);        // 0x140301190
};

class KtHudManager {
public:
    void UpdateAndDraw(KtHudCanvas* canvas);     // 0x140300710
};

struct KtDx11EmbeddedShader {
    const void* code;
    size_t size;
};
extern const uint8_t g_ktglDefault2DVS[];            // 0x1405bc350 (size 0x384)
extern const KtDx11EmbeddedShader g_ktglDefault2DPS[10]; // 0x1405bc2b0

// FUNCTION: KTGL 0x1402f4480
void KtDx11Device::DrawDebugOverlay() {
    if (!m_debugFont) {
        return;
    }

    uint64_t now = KtGetPerfCounter();
    uint64_t cpuTicks = now - m_unk32D8;
    m_unk32D8 = now;

    uint32_t totalDraw2D = 0;
    uint32_t totalDraw3D = 0;
    uint32_t totalDispatch = 0;
    for (KtDx11ContextBase* ctx = m_contextListHead; ctx != NULL; ctx = ctx->m_next) {
        totalDraw2D += ctx->m_draw2DCount;
        totalDraw3D += ctx->m_draw3DCount;
        totalDispatch += ctx->m_dispatchCount;
    }

    uint8_t saved1BD = m_state1BD;
    uint8_t saved1BE = m_unk1BE;
    uint8_t saved1DB = m_state1DB;
    uint32_t savedBlend = m_blendFuncs[0];
    void* savedB0 = m_stateB0;
    uint8_t saved1C0 = m_unk1C0;
    uint8_t saved1C8 = m_state1C8;
    uint8_t saved1D0 = m_state1D0;
    uint8_t saved1D9 = m_state1D9;
    uint32_t savedATFunc = m_alphaTestFunc;
    uint32_t savedATRef = m_alphaTestRef;
    uint32_t saved1E4 = m_state1E4;

    if (m_state1BD != 0) {
        *(uint32_t*)m_cmdBufCur = 0x19u;
        m_cmdBufCur += 4;
        m_state1BD = 0;
    }
    if (m_unk1BE != 1) {
        *(uint32_t*)m_cmdBufCur = 0x10017u;
        m_cmdBufCur += 4;
        m_unk1BE = 1;
    }
    if (m_alphaTestFunc != 4 || m_alphaTestRef != 100) {
        *(uint32_t*)m_cmdBufCur = 0x64040018u;
        m_cmdBufCur += 4;
        m_alphaTestFunc = 4;
        m_alphaTestRef = 100;
    }
    if (m_unk1C0 != 1) {
        *(uint32_t*)m_cmdBufCur = 0x100000Bu;
        m_cmdBufCur += 4;
        m_unk1C0 = 1;
    }
    if (m_blendFuncs[0] != 0x554400u) {
        *(uint32_t*)m_cmdBufCur = 0xFF000Au;
        *(uint32_t*)(m_cmdBufCur + 4) = 0x554400u;
        m_cmdBufCur += 8;
        for (int i = 0; i < 8; ++i) {
            m_blendFuncs[i] = 0x554400u;
        }
    }
    if (m_state1C8 != 7 || m_state1D0 != 1) {
        *(uint32_t*)m_cmdBufCur = 0x17000007u;
        m_cmdBufCur += 4;
        m_state1C8 = 7;
        m_state1D0 = 1;
    }
    if (m_state1D9 != 0) {
        *(uint32_t*)m_cmdBufCur = 0x13u;
        m_cmdBufCur += 4;
        m_state1D9 = 0;
    }
    if (m_state1DB != 0) {
        *(uint32_t*)m_cmdBufCur = 0x22u;
        m_cmdBufCur += 4;
        m_state1DB = 0;
    }
    if (m_state1E4 != 4 || m_stateC0 != NULL) {
        *(uint32_t*)m_cmdBufCur = 0x40046u;
        *(uint64_t*)(m_cmdBufCur + 4) = 0;
        m_cmdBufCur += 12;
        m_state1E4 = 4;
        m_stateC0 = NULL;
    }
    if (m_stateB0 != NULL) {
        *(uint32_t*)m_cmdBufCur = 0x47u;
        *(uint64_t*)(m_cmdBufCur + 4) = 0;
        m_cmdBufCur += 12;
        m_stateB0 = NULL;
    }

    if (Begin2D()) {
        ((KtHudCanvas*)m_debugFont)->SetColor(0xAF2FAF2Fu);
        ((KtHudCanvas*)m_debugFont)->PutString("-- KTGL For DX11(x64)[");
        ((KtHudCanvas*)m_debugFont)->SetColor(0xAF5FAFAFu);
        ((KtHudCanvas*)m_debugFont)->Printf("R%s", "2.7.6");
        ((KtHudCanvas*)m_debugFont)->SetColor(0xAF2FAF2Fu);
        ((KtHudCanvas*)m_debugFont)->PutString(":");
        ((KtHudCanvas*)m_debugFont)->SetColor(0xAF5FAFAFu);
        ((KtHudCanvas*)m_debugFont)->Printf("%s", "RTL");
        ((KtHudCanvas*)m_debugFont)->SetColor(0xAF2FAF2Fu);
        ((KtHudCanvas*)m_debugFont)->PutString("] CS[");
        ((KtHudCanvas*)m_debugFont)->SetColor(0xAF5FAFAFu);
        ((KtHudCanvas*)m_debugFont)->Printf("%s", (m_displayParam.field_2C == 1u) ? "sRGB" : "Linear");
        ((KtHudCanvas*)m_debugFont)->SetColor(0xAF2FAF2Fu);
        ((KtHudCanvas*)m_debugFont)->PutLine("] --");
        ((KtHudCanvas*)m_debugFont)->SetColor(0xAFFFFFFFu);

        if ((int32_t)m_unk32D0 >= 1) {
            ((KtHudCanvas*)m_debugFont)->Printf("PU CLCK %6d(%6d)\n", (int32_t)(cpuTicks - m_unk32E0), (int32_t)cpuTicks);
            ((KtHudCanvas*)m_debugFont)->Printf("V  WAIT %6d\n", (int32_t)m_unk32E0);
            uint64_t workTicks = (cpuTicks != 0) ? (cpuTicks - m_unk32E0) : 1ULL;
            double freq = (double)g_ktgl->qpcFreq;
            double fpsNoWait = freq / (double)workTicks;
            double fpsTotal = freq / (double)((cpuTicks != 0) ? cpuTicks : 1ULL);
            ((KtHudCanvas*)m_debugFont)->Printf("FPS     %2.2f(%4.2f)\n", fpsTotal, fpsNoWait);
            ((KtHudCanvas*)m_debugFont)->Printf("DRAW CALL 2D[%d] 3D[%d]\n", totalDraw2D, totalDraw3D);
            ((KtHudCanvas*)m_debugFont)->Printf("DISPATCH %d\n", totalDispatch);

            if ((int32_t)m_unk32D0 >= 2) {
                ((KtHudCanvas*)m_debugFont)->SetColor(0xAF5FAFAFu);
                ((KtHudCanvas*)m_debugFont)->Printf("-- KTGL PLATFORM INFO --\n");
                ((KtHudCanvas*)m_debugFont)->Printf("CPU TIME %.3fms\n", (double)(*(float*)&m_unk32F8));
                ((KtHudCanvas*)m_debugFont)->Printf("GPU TIME %.3fms\n", (double)m_gpuMs);
                ((KtHudCanvas*)m_debugFont)->PutString("Approximate Video Memory Usage:\n");
                ((KtHudCanvas*)m_debugFont)->Printf(" S_Texture    : %10Iu\n", (size_t)m_staticTexMemBytes);
                ((KtHudCanvas*)m_debugFont)->Printf(" D_Texture    : %10Iu\n", (size_t)m_dynamicTexMemBytes);
                ((KtHudCanvas*)m_debugFont)->Printf(" S_Buffer     : %10Iu\n", (size_t)m_staticBufMemBytes);
                ((KtHudCanvas*)m_debugFont)->Printf(" D_Buffer     : %10Iu\n", (size_t)m_dynamicBufMemBytes);
                ((KtHudCanvas*)m_debugFont)->Printf(" Shader       : %10Iu\n", (size_t)m_shaderMemBytes);

                if (m_unk32D4) {
                    ((KtHudCanvas*)m_debugFont)->PutString("Synergistic List Info:\n");
                    float pctScale = 100.0f / (float)m_synParam.cmdCfg.field_08;
                    ((KtHudCanvas*)m_debugFont)->Printf(" Usage        : %d (%.1f%%)\n", m_cmdBufUsedCur, (double)((float)m_cmdBufUsedCur * pctScale));
                    ((KtHudCanvas*)m_debugFont)->Printf(" Usage Peak   : %d (%.1f%%)\n", m_cmdBufUsedMax, (double)((float)m_cmdBufUsedMax * pctScale));
                    ((KtHudCanvas*)m_debugFont)->Printf(" Flush Count  : %d\n", m_kickCountPrev);
                    float waitMs = (float)m_waitTicks * 1000.0f / (float)g_ktgl->qpcFreq;
                    ((KtHudCanvas*)m_debugFont)->Printf(" Wait Finish  : %.3fms\n", (double)waitMs);
                    ((KtHudCanvas*)m_debugFont)->Printf(" Wait Enq     : %d\n", m_stallCountPrev);
                }
                ((KtHudCanvas*)m_debugFont)->PutString("Display List Info:\n");
                ((KtHudCanvas*)m_debugFont)->Printf(" Command List : %d\n", m_chunkCountPrev);
                ((KtHudCanvas*)m_debugFont)->PutString("Number of State Objects:\n");
                ((KtHudCanvas*)m_debugFont)->Printf(" Sampler      : %d\n", m_deferredContexts[m_curBufIdx]->m_samplerCount);
                ((KtHudCanvas*)m_debugFont)->Printf(" Rasterizer   : %d\n", m_deferredContexts[m_curBufIdx]->m_rasterizerCount);
                ((KtHudCanvas*)m_debugFont)->Printf(" Blend        : %d\n", m_deferredContexts[m_curBufIdx]->m_blendCount);
                ((KtHudCanvas*)m_debugFont)->Printf(" DepthStencil : %d\n", m_deferredContexts[m_curBufIdx]->m_depthStencilCount);
            }
        }
        if (m_unk32E8) {
            ((KtHudManager*)m_unk32E8)->UpdateAndDraw((KtHudCanvas*)m_debugFont);
        }
        End2D();
    }

    if (m_state1BD != saved1BD) {
        *(uint32_t*)m_cmdBufCur = ((uint32_t)(int32_t)(int8_t)saved1BD << 16) | 0x19u;
        m_cmdBufCur += 4;
        m_state1BD = saved1BD;
    }
    if (m_unk1BE != saved1BE) {
        *(uint32_t*)m_cmdBufCur = ((uint32_t)(int32_t)(int8_t)saved1BE << 16) | 0x17u;
        m_cmdBufCur += 4;
        m_unk1BE = saved1BE;
    }
    if (m_unk1C0 != saved1C0) {
        *(uint32_t*)m_cmdBufCur = ((uint32_t)(int32_t)(int8_t)saved1C0 << 24) | 0x0Bu;
        m_cmdBufCur += 4;
        m_unk1C0 = saved1C0;
    }
    if (m_blendFuncs[0] != savedBlend) {
        *(uint32_t*)m_cmdBufCur = 0xFF000Au;
        *(uint32_t*)(m_cmdBufCur + 4) = savedBlend;
        m_cmdBufCur += 8;
        for (int i = 0; i < 8; ++i) {
            m_blendFuncs[i] = savedBlend;
        }
    }
    if (m_alphaTestFunc != savedATFunc || m_alphaTestRef != savedATRef) {
        *(uint32_t*)m_cmdBufCur = ((((savedATRef << 8) | savedATFunc) << 16) | 0x18u);
        m_cmdBufCur += 4;
        m_alphaTestFunc = savedATFunc;
        m_alphaTestRef = savedATRef;
    }
    {
        uint8_t rgbMask = (saved1C8 != 0 ? 1 : 0) | (saved1C8 != 0 ? 2 : 0) | (saved1C8 != 0 ? 4 : 0);
        if (m_state1C8 != rgbMask || m_state1D0 != saved1D0) {
            *(uint32_t*)m_cmdBufCur = ((((uint32_t)(int32_t)(int8_t)saved1D0 << 4) | rgbMask) << 24) | 7u;
            m_cmdBufCur += 4;
            m_state1C8 = rgbMask;
            m_state1D0 = saved1D0;
        }
    }
    if (m_state1D9 != saved1D9) {
        *(uint32_t*)m_cmdBufCur = ((uint32_t)(int32_t)(int8_t)saved1D9 << 16) | 0x13u;
        m_cmdBufCur += 4;
        m_state1D9 = saved1D9;
    }
    if (m_state1DB != saved1DB) {
        *(uint32_t*)m_cmdBufCur = ((uint32_t)(int32_t)(int8_t)saved1DB << 16) | 0x22u;
        m_cmdBufCur += 4;
        m_state1DB = saved1DB;
    }
    if (m_state1E4 != saved1E4 || m_stateC0 != NULL) {
        *(uint32_t*)m_cmdBufCur = (saved1E4 << 16) | 0x46u;
        *(uint64_t*)(m_cmdBufCur + 4) = 0;
        m_cmdBufCur += 12;
        m_state1E4 = saved1E4;
        m_stateC0 = NULL;
    }
    if (m_stateB0 != savedB0) {
        uint64_t ptrVal = (uint64_t)savedB0;
        uint32_t* p = (uint32_t*)m_cmdBufCur;
        p[0] = 0x47u;
        p[1] = (uint32_t)ptrVal;
        p[2] = (uint32_t)(ptrVal >> 32);
        m_cmdBufCur += 12;
        m_stateB0 = savedB0;
    }
}

// FUNCTION: KTGL 0x1402f52b0
void KtDx11Device::EndGpuTimestampQueries() {
    ID3D11DeviceContext* d3dCtx = m_d3dCtx;
    KtGpuQueryEntry* q = &m_gpuQueries[m_gpuQueryIdx];
    d3dCtx->End(q->endQuery);
    d3dCtx->End(q->disjointQuery);

    uint32_t nextIdx = (m_gpuQueryIdx + 1u) % m_synParam.field_08;
    m_gpuQueryIdx = nextIdx;
    KtGpuQueryEntry* curQ = &m_gpuQueries[nextIdx];

    HRESULT hr;
    while ((hr = d3dCtx->GetData(curQ->disjointQuery, NULL, 0, 0)) == S_FALSE) {
        Sleep(0);
    }

    bool valid = false;
    uint64_t gpuFreq = 1;
    if (SUCCEEDED(hr)) {
        D3D11_QUERY_DATA_TIMESTAMP_DISJOINT dj;
        if (SUCCEEDED(d3dCtx->GetData(curQ->disjointQuery, &dj, sizeof(dj), 0))) {
            gpuFreq = dj.Frequency;
            valid = (dj.Disjoint == 0);
            if (valid) {
                uint64_t tBegin = 0;
                uint64_t tEnd = 0;
                while (d3dCtx->GetData(curQ->beginQuery, &tBegin, sizeof(tBegin), 0) == S_FALSE) {
                    Sleep(0);
                }
                while (d3dCtx->GetData(curQ->endQuery, &tEnd, sizeof(tEnd), 0) == S_FALSE) {
                    Sleep(0);
                }
                m_gpuMs = (float)(tEnd - tBegin) * 1000.0f / (float)gpuFreq;
            }
        }
    }

    if (!valid) {
        while (d3dCtx->GetData(curQ->beginQuery, NULL, 0, 0) == S_FALSE) {
            Sleep(0);
        }
        while (d3dCtx->GetData(curQ->endQuery, NULL, 0, 0) == S_FALSE) {
            Sleep(0);
        }
    }

    for (KtDx11ContextBase* ctx = m_contextListHead; ctx != NULL; ctx = ctx->m_next) {
        uint32_t frameIdx = (ctx->m_frameId + 1u) % m_synParam.field_08;
        ctx->m_frameId = frameIdx;

        KtTimestampRing* tsRing = &ctx->m_tsRings[frameIdx];
        uint32_t numTs = ctx->m_numTimestamps;
        for (uint32_t i = 0; i < numTs; ++i) {
            uint64_t tsVal = 0;
            if (tsRing->flags[i] != 0) {
                if (valid) {
                    d3dCtx->GetData(tsRing->queries[i], &tsVal, sizeof(tsVal), D3D11_ASYNC_GETDATA_DONOTFLUSH);
                } else {
                    d3dCtx->GetData(tsRing->queries[i], NULL, 0, D3D11_ASYNC_GETDATA_DONOTFLUSH);
                }
                tsRing->flags[i] = 0;
            }
            ctx->m_tsResults[i] = tsVal;
        }
        ctx->m_tsFreq = gpuFreq;

        KtTimestampRing* pipeRing = &ctx->m_pipeRings[ctx->m_frameId];
        uint32_t numPipe = ctx->m_numPipeStats;
        for (uint32_t i = 0; i < numPipe; ++i) {
            D3D11_QUERY_DATA_PIPELINE_STATISTICS stats;
            memset(&stats, 0, sizeof(stats));
            if (pipeRing->flags[i] == 3) {
                if (valid) {
                    d3dCtx->GetData(pipeRing->queries[i], &stats, sizeof(stats), D3D11_ASYNC_GETDATA_DONOTFLUSH);
                } else {
                    d3dCtx->GetData(pipeRing->queries[i], NULL, 0, D3D11_ASYNC_GETDATA_DONOTFLUSH);
                }
                pipeRing->flags[i] = 0;
            }
            ctx->m_pipeResults[i] = stats;
        }
    }

    KtFenceSlot* fslot = &m_fenceSlots[m_frameId];
    uint32_t maxEv = m_maxEventQueries;
    uint32_t cnt = ((uint32_t)fslot->c <= maxEv) ? (uint32_t)fslot->c : maxEv;
    for (uint32_t i = 0; i < cnt; ++i) {
        BOOL dummy;
        ID3D11Query** queries = (ID3D11Query**)fslot->a;
        d3dCtx->GetData(queries[i], &dummy, sizeof(dummy), D3D11_ASYNC_GETDATA_DONOTFLUSH);
    }
    *(uint32_t*)&fslot->c = 0;
}

// FUNCTION: KTGL 0x1402f6bf0
bool KtDx11Device::Initialize(
    const KtDx11DisplayParam* disp, const KtDx11SynergisticParam* syn)
{
    Shutdown();

    KtDx11SynergisticParam prevSyn = m_initParam.syn;
    m_synParam = syn ? *syn : m_initParam.syn;

    if (m_synParam.field_40) {
        ((IUnknown*)m_synParam.field_40)->AddRef();
    }
    if (m_unk3088) {
        ((IUnknown*)m_unk3088)->Release();
    }
    m_unk3088 = (void*)m_synParam.field_40;

    KtDx11DisplayParam localDisp = *disp;
    localDisp.backWidth = localDisp.width;
    localDisp.backHeight = localDisp.height;
    if (localDisp.field_0C != 1u) {
        localDisp.field_0C = 1u;
    }
    if ((int32_t)localDisp.bufferCount < 1) {
        localDisp.bufferCount = 1u;
    }

    if (m_synParam.cmdCfg.field_29) {
        if (!m_initParam.useMtProtect) {
            return false;
        }
        m_synParam.cmdCfg.field_28 = 0;
    }
    if (m_initParam.useMtProtect) {
        m_synParam.field_3D = 0;
    }

    int32_t targetW = ((int32_t)m_synParam.field_6C > 0) ? (int32_t)m_synParam.field_6C : (int32_t)localDisp.width;
    int32_t targetH = ((int32_t)m_synParam.field_70 > 0) ? (int32_t)m_synParam.field_70 : (int32_t)localDisp.height;

    if (m_d3dCtx == NULL) {
        if (m_initParam.externalDev != NULL) {
            if (!m_initParam.externalCtx) {
                return false;
            }
            if (m_initParam.externalCtx->GetType() != D3D11_DEVICE_CONTEXT_IMMEDIATE) {
                return false;
            }
            m_d3dDevice = m_initParam.externalDev;
            m_d3dDevice->AddRef();
            m_d3dCtx = m_initParam.externalCtx;
            m_d3dCtx->AddRef();
        } else {
            D3D_FEATURE_LEVEL defaultLevel = D3D_FEATURE_LEVEL_11_0;
            const D3D_FEATURE_LEVEL* levels = m_initParam.featureLevels;
            UINT numLevels = m_initParam.numFeatureLevels;
            if (!levels || numLevels == 0) {
                levels = &defaultLevel;
                numLevels = 1;
            }
            D3D_DRIVER_TYPE driverType = m_initParam.adapter ? D3D_DRIVER_TYPE_UNKNOWN : D3D_DRIVER_TYPE_HARDWARE;
            D3D_FEATURE_LEVEL outLevel;
            HRESULT hr = D3D11CreateDevice(
                m_initParam.adapter, driverType, NULL, m_initParam.createFlags,
                levels, numLevels, D3D11_SDK_VERSION, &m_d3dDevice, &outLevel, &m_d3dCtx);
            if (FAILED(hr)) {
                NotifyError(hr);
                return false;
            }
            if (m_initParam.useMtProtect) {
                ID3D10Multithread* mt;
                if (FAILED(m_d3dCtx->QueryInterface(__uuidof(ID3D10Multithread), (void**)&mt))) {
                    return false;
                }
                mt->SetMultithreadProtected(TRUE);
                BOOL enabled = mt->GetMultithreadProtected();
                mt->Release();
                if (!enabled) {
                    return false;
                }
            }
        }

        InitMsaaQualityLevels();

        if (m_initParam.externalDev != NULL) {
            if (m_initParam.externalSwapChain != NULL) {
                m_swapChain = m_initParam.externalSwapChain;
                m_swapChain->AddRef();
            }
        } else {
            if (!CreateSwapChain(&localDisp)) {
                if (m_d3dCtx) {
                    m_d3dCtx->Release();
                    m_d3dCtx = NULL;
                }
                if (m_d3dDevice) {
                    m_d3dDevice->Release();
                    m_d3dDevice = NULL;
                }
                return false;
            }
        }

        if (m_initParam.wndFlags & 1u) {
            HWND hwnd = m_initParam.hwnd ? m_initParam.hwnd : (HWND)m_synParam.field_00;
            m_unk30B0 = (void*)GetWindowLongPtrA(hwnd, GWLP_WNDPROC);
            SetWindowLongPtrA(hwnd, GWLP_WNDPROC, (LONG_PTR)&KtDx11Device::WndProcHook);
        }
    } else if (m_swapChain != NULL) {
        DXGI_FORMAT fmt = (DXGI_FORMAT)(&g_ktglRtvFmtTable[(int32_t)localDisp.field_0C].fmt0)[(int32_t)localDisp.field_2C];
        if (m_synParam.field_48 & 1u) {
            DXGI_MODE_DESC* curMode = (DXGI_MODE_DESC*)m_synParam.field_4C;
            const DXGI_MODE_DESC* prevMode = (const DXGI_MODE_DESC*)prevSyn.field_4C;
            curMode->Width = prevMode->Width;
            curMode->Height = prevMode->Height;
            curMode->Format = prevMode->Format;
            if (memcmp(curMode, prevMode, sizeof(DXGI_MODE_DESC)) != 0) {
                curMode->Width = (UINT)targetW;
                curMode->Height = (UINT)targetH;
                curMode->Format = fmt;
                HRESULT hr = m_swapChain->ResizeTarget(curMode);
                if (FAILED(hr)) {
                    NotifyError(hr);
                    return false;
                }
            }
        }
        HRESULT hr = m_swapChain->ResizeBuffers(
            localDisp.bufferCount, (UINT)targetW, (UINT)targetH, fmt, m_synParam.field_68);
        if (FAILED(hr)) {
            NotifyError(hr);
            return false;
        }
        if (m_synParam.field_3C != prevSyn.field_3C) {
            IDXGIOutput* targetOut = m_synParam.field_3C ? NULL : (IDXGIOutput*)m_unk3088;
            hr = m_swapChain->SetFullscreenState(m_synParam.field_3C == 0, targetOut);
            if (FAILED(hr)) {
                NotifyError(hr);
                return false;
            }
        }
    }

    if (m_swapChain != NULL) {
        ID3D11Texture2D* backBuf = NULL;
        HRESULT hr = m_swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&backBuf);
        if (FAILED(hr)) {
            NotifyError(hr);
            return false;
        }
        m_unk30D8 = CreateBackBufferRT(
            (uint32_t)targetW, (uint32_t)targetH, localDisp.field_0C,
            localDisp.field_1C, localDisp.field_2C, backBuf);
        if (backBuf) {
            backBuf->Release();
            backBuf = NULL;
        }
        if ((int32_t)localDisp.width == targetW && (int32_t)localDisp.height == targetH && !m_synParam.field_3E) {
            m_backBufferRT = (KtDx11RenderTarget*)m_unk30D8;
            m_backBufferRT->AddRefNoLock();
        } else {
            m_unk30C0 = CreateRenderTargetTex2DSimple(
                localDisp.width, localDisp.height, 1, localDisp.field_0C,
                localDisp.field_1C, localDisp.field_2C);
            if (!m_unk30C0) {
                return false;
            }
            m_backBufferRT = ((KtDx11Texture2D*)m_unk30C0)->m_rts;
            m_backBufferRT->AddRefNoLock();
        }

        if (m_swapChain != NULL && localDisp.field_10 != 0x7Du) {
            if (localDisp.field_28 != 0) {
                m_unk30D0 = CreateRenderTargetTex2DSimple(
                    localDisp.backWidth, localDisp.backHeight, 1, localDisp.field_10,
                    localDisp.field_1C, 0);
                if (!m_unk30D0) {
                    return false;
                }
                m_depthStencilRT = ((KtDx11Texture2D*)m_unk30D0)->m_rts;
                m_depthStencilRT->AddRefNoLock();
            } else {
                m_depthStencilRT = CreateRenderTargetMsaa(
                    localDisp.backWidth, localDisp.backHeight, localDisp.field_10,
                    localDisp.field_1C, 0);
                if (!m_depthStencilRT) {
                    return false;
                }
            }
        }
    }

    uint32_t qCount = m_synParam.field_08;
    m_gpuQueries = (KtGpuQueryEntry*)m_allocator->Alloc2(
        (size_t)qCount * sizeof(KtGpuQueryEntry), KtAllocHint(5, NULL));
    if (!m_gpuQueries) {
        return false;
    }
    for (uint32_t i = 0; i < qCount; ++i) {
        D3D11_QUERY_DESC qd;
        qd.Query = D3D11_QUERY_TIMESTAMP;
        qd.MiscFlags = 0;
        HRESULT hr = m_d3dDevice->CreateQuery(&qd, &m_gpuQueries[i].beginQuery);
        if (FAILED(hr)) {
            NotifyError(hr);
            return false;
        }
        KtDx11SetDebugNameF(m_gpuQueries[i].beginQuery, "Query[%d].Begin", i);

        hr = m_d3dDevice->CreateQuery(&qd, &m_gpuQueries[i].endQuery);
        if (FAILED(hr)) {
            NotifyError(hr);
            return false;
        }
        KtDx11SetDebugNameF(m_gpuQueries[i].endQuery, "Query[%d].End", i);

        qd.Query = D3D11_QUERY_TIMESTAMP_DISJOINT;
        hr = m_d3dDevice->CreateQuery(&qd, &m_gpuQueries[i].disjointQuery);
        if (FAILED(hr)) {
            NotifyError(hr);
            return false;
        }
        KtDx11SetDebugNameF(m_gpuQueries[i].disjointQuery, "Query[%d].Disjoint", i);
    }

    KtDx11VertexShader* vs = CreateVertexShader(g_ktglDefault2DVS, 0x384);
    m_unk3100 = vs;
    if (!vs) {
        return false;
    }
    uint32_t* p3108 = (uint32_t*)&m_unk3108;
    p3108[0] = vs->FindUniform("ktglViewport");
    p3108[1] = vs->FindUniform("ktglColorScale");

    KtDx11PixelShader** psArr = (KtDx11PixelShader**)&m_unk3110;
    for (uint32_t i = 0; i < 10u; ++i) {
        if (i == 5u) {
            continue;
        }
        psArr[i] = CreatePixelShader(g_ktglDefault2DPS[i].code, g_ktglDefault2DPS[i].size);
        if (!psArr[i]) {
            return false;
        }
    }

    {
        KtDx11VertexElem elems[3] = {
            { 0, 0,  2,  0, 0,  0 },
            { 0, 12, 13, 0, 10, 0 },
            { 0, 16, 1,  0, 5,  0 }
        };
        m_unk3160 = CreateVertexDecl(elems, 3);
    }
    if (!m_unk3160) {
        return false;
    }

    D3D11_SAMPLER_DESC sdesc;
    sdesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sdesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
    sdesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
    sdesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    sdesc.MipLODBias = 0.0f;
    sdesc.MaxAnisotropy = 1;
    sdesc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sdesc.BorderColor[0] = 1.0f;
    sdesc.BorderColor[1] = 1.0f;
    sdesc.BorderColor[2] = 1.0f;
    sdesc.BorderColor[3] = 1.0f;
    sdesc.MinLOD = -FLT_MAX;
    sdesc.MaxLOD = FLT_MAX;
    HRESULT hr = m_d3dDevice->CreateSamplerState(&sdesc, (ID3D11SamplerState**)&m_unk3168);
    if (FAILED(hr)) {
        NotifyError(hr);
        return false;
    }

    for (KtDx11ContextBase* ctx = m_contextListHead; ctx != NULL; ctx = ctx->m_next) {
        if (!ctx->InitContext2(&m_synParam.cmdCfg, this, m_synParam.field_08)) {
            return false;
        }
    }

    for (uint32_t stage = 0; stage < 6u; ++stage) {
        for (uint32_t slot = 0; slot < 14u; ++slot) {
            uint32_t sz = m_cbufSizes[stage][slot];
            if (sz != 0) {
                m_cbufSizes[stage][slot] = 0;
                if (!ResizeStageConstantBuffer((int32_t)stage, slot, sz)) {
                    return false;
                }
            }
        }
    }

    DWM_TIMING_INFO timing;
    memset(&timing, 0, sizeof(timing));
    timing.cbSize = sizeof(timing);
    if (SUCCEEDED(DwmGetCompositionTimingInfo(NULL, &timing))) {
        m_refreshRate = (float)timing.rateRefresh.uiNumerator / (float)timing.rateRefresh.uiDenominator;
    }

    m_displayParam = localDisp;
    m_initParam.syn = m_synParam;
    m_unk32F0 = KtGetPerfCounter();
    return true;
}

