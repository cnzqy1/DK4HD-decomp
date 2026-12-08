#include "ktgl_dx11_dev_internal.h"

// ============================================================================
// KtDx11CmdContext Fence & Texture-Unbind Helpers (0x1402e4220 .. 0x1402e4525)
// ============================================================================

// FUNCTION: KTGL 0x1402e4220
void KtDx11CmdContext::WaitFenceFlush(KtFenceHandle fence) {
    WaitFence(fence, true);
}

// FUNCTION: KTGL 0x1402e4240
__declspec(noinline) bool KtDx11CmdContext::CheckFenceToken(uint64_t token) {
    if (token != 0 && ((uint32_t)(token >> 28) & 0xF) == (m_fenceEpoch & 0xF)) {
        uint32_t* p = m_fenceBufs[m_curBufIdx] + (token & 0x0FFFFFFF);
        uint32_t val = *p;
        if (val == 0xBBBBBBBBu) {
            return true;
        }
        if (val == 0xAAAAAAAAu) {
            if (p >= m_cmdBufBase) {
                KickCmdBuffer(false);
            }
            return false;
        }
    }
    return true;
}

// FUNCTION: KTGL 0x1402e42c0
__declspec(noinline) bool KtDx11CmdContext::WaitFence(KtFenceHandle fence, bool flush) {
    if (IsFenceComplete(fence)) {
        return true;
    }
    uint32_t frameIdx = (uint32_t)fence.frameIdx;
    uint32_t cmdListIdx = (uint32_t)fence.cmdListIdx;
    KtFenceSlot* fslot = &m_fenceSlots[frameIdx];
    uint64_t expectedVal = fslot->a[fence.slotIdx];
    if (frameIdx == m_frameId) {
        if (m_useCmdBuf) {
            CheckFenceToken(fslot->b[fence.slotIdx]);
            return false;
        }
        KtCmdListRing* ring = &m_cmdListRings[m_curBufIdx];
        if ((int32_t)cmdListIdx < ring->writeIdx && (int32_t)cmdListIdx >= ring->readIdx) {
            KtCmdListEntry* entry = &ring->entries[cmdListIdx];
            if (entry->state == 1 && entry->fenceVal == expectedVal) {
                ExecuteCmdLists((int32_t)(cmdListIdx + 1), false, NULL);
                if (flush) {
                    if (m_lock) {
                        m_lock->Lock();
                    }
                    m_d3dCtx->Flush();
                    if (m_lock) {
                        m_lock->Unlock();
                    }
                }
            }
        }
    }
    return false;
}

// FUNCTION: KTGL 0x1402e4430
void KtDx11CmdContext::UnbindTextureOwner(void* owner) {
    for (uint32_t stage = 0; stage < 6; ++stage) {
        uint64_t* smpRow = m_boundSamplers[stage];
        void** texRow = m_boundTextures[stage];
        for (uint32_t slot = 0; slot < 16; ++slot) {
            if (m_boundTextureOwners[stage][slot] == owner) {
                int32_t s = (int32_t)slot;
                if (texRow[s] != NULL || smpRow[s] != (uint64_t)-1) {
                    *(uint32_t*)m_cmdBufCur = (((slot << 8) | stage) << 16) | 0x1E;
                    *(uint64_t*)(m_cmdBufCur + 4) = (uint64_t)-1;
                    *(void**)(m_cmdBufCur + 12) = NULL;
                    m_cmdBufCur += 0x14;
                    smpRow[s] = (uint64_t)-1;
                    texRow[s] = NULL;
                    m_boundTextureOwners[stage][s] = NULL;
                }
            }
        }
    }
}

// ============================================================================
// KtDx11Device Shader Creation Templates (0x1402e4570 .. 0x1402e6213)
// ============================================================================

struct KtAllocHint16 {
    uint16_t category;
    uint16_t flags;
    const char* tag;
    __forceinline KtAllocHint16(uint16_t c, const char* t) : category(c), flags(0), tag(t) {}
};
static_assert(sizeof(KtAllocHint16) == sizeof(KtAllocHint), "KtAllocHint16 size");
#define KT_HINT16(c, t) reinterpret_cast<const KtAllocHint&>(KtAllocHint16((c), (t)))

#define KTGL_CREATE_SHADER_BODY(TShader, TD3DShader) \
    ID3D11ShaderReflection* refl; \
    HRESULT hr = D3DReflect(bytecode, bytecodeSize, IID_ID3D11ShaderReflection, (void**)&refl); \
    if (FAILED(hr)) { \
        if (d3dShader) { \
            d3dShader->Release(); \
        } \
        NotifyError(hr); \
        return NULL; \
    } \
    D3D11_SHADER_DESC shaderDesc; \
    refl->GetDesc(&shaderDesc); \
    uint32_t numCbufs = 0; \
    for (uint32_t i = 0; i < shaderDesc.ConstantBuffers; ++i) { \
        D3D11_SHADER_BUFFER_DESC cbDesc; \
        refl->GetConstantBufferByIndex(i)->GetDesc(&cbDesc); \
        if (cbDesc.Type == D3D_CT_CBUFFER) { \
            ++numCbufs; \
        } \
    } \
    void* mem = m_allocator->AllocAligned( \
        sizeof(TShader) + (size_t)numCbufs * sizeof(KtDx11ShaderCbSlot) + extraSize, \
        16, \
        KT_HINT16(5, NULL)); \
    if (!mem) { \
        if (d3dShader) { \
            d3dShader->Release(); \
        } \
        if (refl) { \
            refl->Release(); \
        } \
        return NULL; \
    } \
    TShader* shader = new (mem) TShader(); \
    uint8_t* extraPtr = (uint8_t*)mem + sizeof(TShader); \
    shader->m_d3dShader = d3dShader; \
    shader->m_reflection = refl; \
    shader->m_cbufs = (KtDx11ShaderCbSlot*)extraPtr; \
    extraPtr += (size_t)numCbufs * sizeof(KtDx11ShaderCbSlot); \
    shader->m_bytecodeSize = (uint32_t)bytecodeSize; \
    shader->m_numCbufs = numCbufs; \
    uint32_t cbIdx = 0; \
    for (uint32_t i = 0; i < shaderDesc.ConstantBuffers; ++i) { \
        D3D11_SHADER_BUFFER_DESC cbDesc; \
        refl->GetConstantBufferByIndex(i)->GetDesc(&cbDesc); \
        if (cbDesc.Type == D3D_CT_CBUFFER) { \
            KtDx11ShaderCbSlot* slot = &shader->m_cbufs[cbIdx]; \
            ++cbIdx; \
            slot->size = (cbDesc.Size + 15) & ~15u; \
            D3D11_BUFFER_DESC bufDesc; \
            memset(&bufDesc, 0, sizeof(bufDesc)); \
            bufDesc.ByteWidth = slot->size; \
            bufDesc.Usage = D3D11_USAGE_DYNAMIC; \
            bufDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER; \
            bufDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE; \
            bufDesc.MiscFlags = 0; \
            hr = m_d3dDevice->CreateBuffer(&bufDesc, NULL, &slot->buffer); \
            if (FAILED(hr)) { \
                NotifyError(hr); \
                for (uint32_t j = 0; j < i; ++j) { \
                    if (shader->m_cbufs[j].buffer) { \
                        shader->m_cbufs[j].buffer->Release(); \
                        shader->m_cbufs[j].buffer = NULL; \
                    } \
                } \
                m_allocator->Free(mem); \
                if (d3dShader) { \
                    d3dShader->Release(); \
                } \
                if (refl) { \
                    refl->Release(); \
                } \
                return NULL; \
            } \
        } \
    } \
    for (uint32_t i = 0, bindCbIdx = 0; i < shaderDesc.BoundResources; ++i) { \
        D3D11_SHADER_INPUT_BIND_DESC bindDesc; \
        refl->GetResourceBindingDesc(i, &bindDesc); \
        if (bindDesc.Type == D3D_SIT_CBUFFER && bindCbIdx < numCbufs) { \
            KtDx11ShaderCbSlot* slot = &shader->m_cbufs[bindCbIdx]; \
            ++bindCbIdx; \
            slot->bindPoint = bindDesc.BindPoint; \
            if (m_cbufSizes[stage][bindDesc.BindPoint] < slot->size) { \
                if (!ResizeStageConstantBuffer(stage, bindDesc.BindPoint, (slot->size + 0x3FFu) & ~0x3FFu)) { \
                    shader->~TShader(); \
                    m_allocator->Free(mem); \
                    return NULL; \
                } \
            } \
        } \
    } \
    shader->AddRefNoLock(); \
    _InterlockedExchangeAdd64(&m_shaderMemBytes, (int64_t)bytecodeSize); \
    if (outExtra) { \
        *outExtra = (extraSize != 0) ? extraPtr : NULL; \
    } \
    return shader

// FUNCTION: KTGL 0x1402e4570
__declspec(noinline) KtDx11ComputeShader* KtDx11Device::CreateShaderCS(
    const void* bytecode, size_t bytecodeSize, ID3D11ComputeShader* d3dShader,
    int32_t stage, size_t extraSize, void** outExtra)
{
    KTGL_CREATE_SHADER_BODY(KtDx11ComputeShader, ID3D11ComputeShader);
}

// FUNCTION: KTGL 0x1402e4a00
__declspec(noinline) KtDx11DomainShader* KtDx11Device::CreateShaderDS(
    const void* bytecode, size_t bytecodeSize, ID3D11DomainShader* d3dShader,
    int32_t stage, size_t extraSize, void** outExtra)
{
    KTGL_CREATE_SHADER_BODY(KtDx11DomainShader, ID3D11DomainShader);
}

// FUNCTION: KTGL 0x1402e4e90
__declspec(noinline) KtDx11GeometryShader* KtDx11Device::CreateShaderGS(
    const void* bytecode, size_t bytecodeSize, ID3D11GeometryShader* d3dShader,
    int32_t stage, size_t extraSize, void** outExtra)
{
    KTGL_CREATE_SHADER_BODY(KtDx11GeometryShader, ID3D11GeometryShader);
}

// FUNCTION: KTGL 0x1402e5320
__declspec(noinline) KtDx11HullShader* KtDx11Device::CreateShaderHS(
    const void* bytecode, size_t bytecodeSize, ID3D11HullShader* d3dShader,
    int32_t stage, size_t extraSize, void** outExtra)
{
    KTGL_CREATE_SHADER_BODY(KtDx11HullShader, ID3D11HullShader);
}

// FUNCTION: KTGL 0x1402e57b0
__declspec(noinline) KtDx11PixelShader* KtDx11Device::CreateShaderPS(
    const void* bytecode, size_t bytecodeSize, ID3D11PixelShader* d3dShader,
    int32_t stage, size_t extraSize, void** outExtra)
{
    KTGL_CREATE_SHADER_BODY(KtDx11PixelShader, ID3D11PixelShader);
}

// FUNCTION: KTGL 0x1402e5c40
__declspec(noinline) KtDx11VertexShader* KtDx11Device::CreateShaderVS(
    const void* bytecode, size_t bytecodeSize, ID3D11VertexShader* d3dShader,
    int32_t stage, size_t extraSize, void** outExtra)
{
    KTGL_CREATE_SHADER_BODY(KtDx11VertexShader, ID3D11VertexShader);
}

template<typename TShader>
__forceinline void KtDx11Device::InitClipPlaneImpl(TShader* shader) {
    uint32_t handle = shader->FindParam(g_ktglClipPlaneName, NULL, 0);
    shader->m_clipPlaneHandle.raw = handle;
    if (handle != 0) {
        shader->m_clipPlaneCount = ((handle & 0x0FFF0000u) <= 0x80000u) ? ((handle >> 16) & 0xFFFu) : 8;
    }
}

// FUNCTION: KTGL 0x1402e60e0
__declspec(noinline) void KtDx11Device::InitClipPlaneDS(KtDx11DomainShader* shader) {
    InitClipPlaneImpl(shader);
}

// FUNCTION: KTGL 0x1402e6150
__declspec(noinline) void KtDx11Device::InitClipPlaneGS(KtDx11GeometryShader* shader) {
    InitClipPlaneImpl(shader);
}

// FUNCTION: KTGL 0x1402e61c0
__declspec(noinline) void KtDx11Device::InitClipPlaneVS(KtDx11VertexShader* shader) {
    InitClipPlaneImpl(shader);
}

// ============================================================================
// KtDx11Device Constructor, SDD, Queries & MSAA (0x1402e62e0 .. 0x1402e6872)
// ============================================================================

// FUNCTION: KTGL 0x1402e62e0
KtDx11Device::KtDx11Device()
    : m_initParam()
    , m_synParam()
    , m_displayParam()
{
    m_allocator = NULL;
    m_lock = NULL;
    m_d3dDevice = NULL;
    m_swapChain = NULL;
    m_unk3088 = NULL;
    m_refreshRate = 0.0f;
    m_gamma = 1.0f;
    m_unk30B0 = NULL;
    m_backBufferRT = NULL;
    m_unk30C0 = NULL;
    m_depthStencilRT = NULL;
    m_unk30D0 = NULL;
    m_unk30D8 = NULL;
    m_unk30E0 = 0;
    m_inputSigList = NULL;
    m_unk30E8 = NULL;
    m_inputSigLock = NULL;
    m_unk3100 = NULL;
    m_unk3108 = NULL;
    m_unk3110 = NULL;
    m_unk3118 = NULL;
    m_unk3120 = NULL;
    m_unk3128 = NULL;
    m_unk3130 = NULL;
    m_unk3138 = NULL;
    m_unk3140 = NULL;
    m_unk3148 = NULL;
    m_unk3150 = NULL;
    m_unk3158 = NULL;
    m_unk3160 = NULL;
    m_unk3168 = NULL;
    m_releaseQueue = NULL;
    m_debugFont = NULL;
    m_unk32D0 = 0;
    m_unk32D4 = 1;
    m_unk32D8 = 0;
    m_unk32E0 = 0;
    m_unk32E8 = 0;
    m_unk32F0 = 0;
    m_unk32F8 = 0;
    m_gpuQueries = NULL;
    m_gpuQueryIdx = 0;
    m_gpuMs = 0.0f;
    m_unk3310 = 0;
    m_unk3318 = 0;
    m_unk3320 = 0;
    m_staticTexMemBytes = 0;
    m_dynamicTexMemBytes = 0;
    m_staticBufMemBytes = 0;
    m_dynamicBufMemBytes = 0;
    m_shaderMemBytes = 0;
    m_msaaQuality[0] = 0;
    m_msaaQuality[1] = 0;
    m_msaaQuality[2] = 0;
    for (int i = 0; i < 6; ++i) {
        for (int j = 0; j < 14; ++j) {
            m_cbufSizes[i][j] = 0;
        }
    }
    m_getFormatInfoFn = KtDx11DefaultGetFormatInfo;
    m_checkFormatFn = KtDx11DefaultCheckFormat;
    m_createTex2DFn = KtDx11DefaultCreateTex2D;
    m_cbUser0 = NULL;
    m_cbUser1 = NULL;
    m_cbUser2 = NULL;
}

// FUNCTION: KTGL 0x1402e6770
void KtDx11Device::BeginGpuTimestampQuery() {
    ID3D11DeviceContext* ctx = m_d3dCtx;
    KtGpuQueryEntry* q = &m_gpuQueries[m_gpuQueryIdx];
    ctx->Begin(q->disjointQuery);
    ctx->End(q->beginQuery);
}

// FUNCTION: KTGL 0x1402e67d0
void KtDx11Device::InitMsaaQualityLevels() {
    for (uint32_t i = 0; i < 3; ++i) {
        uint32_t sampleCount = g_ktglMsaaSampleCounts[(int32_t)i];
        uint32_t minQuality = 0xFFFFFFFFu;
        for (uint32_t fmt = 0; fmt < 125; ++fmt) {
            UINT numQuality;
            if (SUCCEEDED(m_d3dDevice->CheckMultisampleQualityLevels(
                    (DXGI_FORMAT)g_ktglRtvFmtTable[(int32_t)fmt].fmt0, sampleCount, &numQuality))) {
                if (numQuality != 0) {
                    if (minQuality > numQuality - 1) {
                        minQuality = numQuality - 1;
                    }
                }
            }
        }
        m_msaaQuality[i] = minQuality;
    }
}

// ============================================================================
// Texture Cloning, VertexBufferWrapper, BlendState & Buffer Creation (0x1402e68a0 .. 0x1402e8334)
// ============================================================================

// FUNCTION: KTGL 0x1402e68a0
KtDx11TextureCube* KtDx11Device::CloneTextureCube(const KtDx11TextureCube* src) {
    uint32_t fmt = src->m_data.bfFormat;
    uint32_t mips = src->m_data.bfMipCount;
    uint32_t width = src->m_data.width;
    uint32_t arraySize = src->m_data.arraySize;
    uint32_t isDyn = src->m_data.bfSrgb;
    bool unk68 = *(const bool*)&src->m_unk68;
    bool isCubeArray = (src->m_data.bfType == 4);
    KtDx11RenderTarget* srcRts = src->m_rts;

    uint32_t arrayMips = arraySize * mips;
    uint32_t faceMips = arrayMips * 6;
    size_t extraBytes = (size_t)faceMips * 16;
    size_t allocSize = sizeof(KtDx11TextureCube) + extraBytes;
    if (srcRts) {
        allocSize += (size_t)(faceMips + arrayMips) * sizeof(KtDx11RenderTarget);
    }

    void* mem = m_allocator->Alloc2(allocSize, KT_HINT16(5, NULL));
    if (!mem) {
        return NULL;
    }

    void* extraPtr = (uint8_t*)mem + sizeof(KtDx11TextureCube);
    KtDx11TextureCube* dst = new (mem) KtDx11TextureCube(
        NULL, NULL, NULL, width, fmt,
        static_cast<int32_t>(mips), isDyn,
        reinterpret_cast<KtDx11StagingSlot*>(extraPtr), unk68,
        isCubeArray ? static_cast<int32_t>(arraySize) : 0);

    dst->m_data = src->m_data;
    src->m_data.res->AddRef();
    if (src->m_data.srv0) {
        src->m_data.srv0->AddRef();
    }
    if (src->m_data.srv1) {
        src->m_data.srv1->AddRef();
    }
    if (src->m_data.uav0) {
        src->m_data.uav0->AddRef();
    }
    if (src->m_data.uav1) {
        src->m_data.uav1->AddRef();
    }
    dst->AddRefNoLock();
    dst->m_isClone = 1;

    if (srcRts) {
        KtDx11RenderTarget* dstRts = (KtDx11RenderTarget*)((uint8_t*)extraPtr + extraBytes);
        uint32_t rtIdx = 0;
        for (uint32_t a = 0; a < arraySize; ++a) {
            for (uint32_t face = 0; face < 6; ++face) {
                for (uint32_t mip = 0; mip < mips; ++mip) {
                    const KtDx11RenderTarget* s = &src->m_rts[rtIdx];
                    uint32_t rtMsaa = s->m_msaaMode;
                    uint32_t rtUnk60 = s->m_unk60;
                    ID3D11Texture2D* tex = s->m_tex;
                    ID3D11ShaderResourceView* srv = s->m_srv;
                    ID3D11RenderTargetView* rtv = s->m_rtv;
                    ID3D11DepthStencilView* dsv = s->m_dsv;
                    ID3D11UnorderedAccessView* uav = s->m_uav;
                    uint32_t rtW = s->m_width;
                    uint32_t rtSlices = s->m_sliceCount;
                    uint32_t rtArr = s->m_arraySize;
                    KtDx11RenderTarget* d = new (&dstRts[rtIdx]) KtDx11RenderTarget(
                        tex, rtv, rtW, rtW, fmt, rtMsaa, rtUnk60,
                        rtIdx, true, rtSlices, rtArr, srv, uav);
                    memcpy(d->m_block64, s->m_block64, sizeof(d->m_block64));
                    memcpy(d->m_block164, s->m_block164, sizeof(d->m_block164));
                    tex->AddRef();
                    rtv->AddRef();
                    if (srv) {
                        srv->AddRef();
                    }
                    if (dsv) {
                        d->m_dsv = dsv;
                        dsv->AddRef();
                    }
                    if (uav) {
                        uav->AddRef();
                    }
                    d->AddRefNoLock();
                    ++rtIdx;
                }
            }
        }
        for (int32_t a = 0; a < (int32_t)arraySize; ++a) {
            for (int32_t mip = 0; mip < (int32_t)mips; ++mip) {
                const KtDx11RenderTarget* s = &src->m_rts[rtIdx];
                uint32_t rtMsaa = s->m_msaaMode;
                uint32_t rtUnk60 = s->m_unk60;
                ID3D11Texture2D* tex = s->m_tex;
                ID3D11ShaderResourceView* srv = s->m_srv;
                ID3D11RenderTargetView* rtv = s->m_rtv;
                ID3D11DepthStencilView* dsv = s->m_dsv;
                ID3D11UnorderedAccessView* uav = s->m_uav;
                uint32_t rtW = s->m_width;
                uint32_t rtSlices = s->m_sliceCount;
                uint32_t rtArr = s->m_arraySize;
                uint32_t subres = (uint32_t)(mip + a * 6 * dst->m_data.bfMipCount);
                KtDx11RenderTarget* d = new (&dstRts[rtIdx]) KtDx11RenderTarget(
                    tex, rtv, rtW, rtW, fmt, rtMsaa, rtUnk60,
                    subres, true, rtSlices, rtArr, srv, uav);
                memcpy(d->m_block64, s->m_block64, sizeof(d->m_block64));
                memcpy(d->m_block164, s->m_block164, sizeof(d->m_block164));
                tex->AddRef();
                rtv->AddRef();
                if (srv) {
                    srv->AddRef();
                }
                if (dsv) {
                    d->m_dsv = dsv;
                    dsv->AddRef();
                }
                if (uav) {
                    uav->AddRef();
                }
                d->AddRefNoLock();
                ++rtIdx;
            }
        }
        dst->m_rts = dstRts;
    }
    return dst;
}

// FUNCTION: KTGL 0x1402e7080
KtDx11TextureGroup* KtDx11Device::CloneTextureGroup(const KtDx11TextureGroup* src) {
    uint32_t count = src->m_count;
    size_t sz = KtDx11TextureGroup::CalcSize(count);
    void* mem = m_allocator->Alloc2(sz, KtAllocHint(5, NULL));
    if (!mem) {
        return NULL;
    }
    KtDx11TextureGroup* grp = new (mem) KtDx11TextureGroup(count, src->m_data);
    grp->AddRefNoLock();
    if (src->m_data) {
        src->m_data->AddRefNoLock();
    }
    return grp;
}

// FUNCTION: KTGL 0x1402e7130
KtDx11Texture2D* KtDx11Device::CloneTexture2D(const KtDx11Texture2D* src) {
    uint32_t width = src->m_data.width;
    uint32_t height = src->m_data.height;
    uint32_t fmt = src->m_data.bfFormat;
    uint32_t mips = src->m_data.bfMipCount;
    uint32_t arraySize = src->m_data.arraySize;
    uint32_t isDyn = src->m_data.bfSrgb;
    bool unk70 = *(const bool*)&src->m_unk70;
    bool isArray = (src->m_data.bfType == 3);
    KtDx11RenderTarget* srcRts = src->m_rts;
    uint8_t hasPerSlice = src->m_hasPerSliceRts;
    ID3D11UnorderedAccessView* srcUav1 = src->m_data.uav1;

    size_t extraBytes = (size_t)(arraySize * mips) * 16;
    size_t allocSize = sizeof(KtDx11Texture2D) + extraBytes;
    uint32_t rtCount = 0;
    if (srcRts) {
        rtCount = ((hasPerSlice ? arraySize : 0) + 1) * mips;
        allocSize += (size_t)rtCount * sizeof(KtDx11RenderTarget);
    }
    if (srcUav1) {
        allocSize += (size_t)mips * sizeof(ID3D11UnorderedAccessView*);
    }

    void* mem = m_allocator->Alloc2(allocSize, KT_HINT16(5, NULL));
    if (!mem) {
        return NULL;
    }

    void* extraPtr = (uint8_t*)mem + sizeof(KtDx11Texture2D);
    KtDx11Texture2D* dst = new (mem) KtDx11Texture2D(
        NULL, NULL, NULL, NULL, width, height,
        fmt, static_cast<int32_t>(mips), isDyn,
        reinterpret_cast<KtDx11StagingSlot*>(extraPtr), unk70,
        isArray ? arraySize : 0);

    dst->m_data = src->m_data;
    src->m_data.res->AddRef();
    if (src->m_data.srv0) {
        src->m_data.srv0->AddRef();
    }
    if (src->m_data.srv1) {
        src->m_data.srv1->AddRef();
    }
    if (src->m_data.uav0) {
        src->m_data.uav0->AddRef();
    }
    if (src->m_data.uav1) {
        src->m_data.uav1->AddRef();
    }
    dst->AddRefNoLock();
    dst->m_isClone = 1;

    uint8_t* cursor = (uint8_t*)extraPtr + extraBytes;
    if (srcRts) {
        KtDx11RenderTarget* dstRts = (KtDx11RenderTarget*)cursor;
        cursor += (size_t)rtCount * sizeof(KtDx11RenderTarget);
        for (uint32_t i = 0; i < rtCount; ++i) {
            const KtDx11RenderTarget* s = &src->m_rts[i];
            ID3D11Texture2D* tex = s->m_tex;
            ID3D11RenderTargetView* rtv = s->m_rtv;
            uint32_t rtMsaa = s->m_msaaMode;
            uint32_t rtUnk60 = s->m_unk60;
            ID3D11ShaderResourceView* srv = s->m_srv;
            ID3D11DepthStencilView* dsv = s->m_dsv;
            ID3D11UnorderedAccessView* uav = s->m_uav;
            uint32_t rtH = s->m_height;
            uint32_t rtSlices = s->m_sliceCount;
            uint32_t rtArr = s->m_arraySize;
            KtDx11RenderTarget* d = new (&dstRts[i]) KtDx11RenderTarget(
                tex, rtv, s->m_width, rtH, fmt, rtMsaa, rtUnk60,
                i, true, rtSlices, rtArr, srv, uav);
            memcpy(d->m_block64, s->m_block64, sizeof(d->m_block64));
            memcpy(d->m_block164, s->m_block164, sizeof(d->m_block164));
            tex->AddRef();
            rtv->AddRef();
            if (srv) {
                srv->AddRef();
            }
            if (dsv) {
                d->m_dsv = dsv;
                dsv->AddRef();
            }
            if (uav) {
                uav->AddRef();
            }
            d->AddRefNoLock();
        }
        dst->m_hasPerSliceRts = hasPerSlice;
        dst->m_rts = dstRts;
    }
    if (srcUav1) {
        ID3D11UnorderedAccessView** uavArr = (ID3D11UnorderedAccessView**)cursor;
        for (int64_t i = 0; i < (int64_t)mips; ++i) {
            uavArr[i] = src->m_uavArray[i];
            uavArr[i]->AddRef();
        }
        dst->m_uavArray = uavArr;
    }
    return dst;
}

// FUNCTION: KTGL 0x1402e7710
KtDx11VertexBufferWrapper* KtDx11Device::CreateVertexBufferWrapper(
    uint32_t stride, uint32_t count, uint32_t usage)
{
    size_t byteSize = (size_t)count * 24;
    KtDx11VertexBuffer* vb = CreateVertexBuffer(NULL, byteSize, usage, false);
    if (!vb) {
        return NULL;
    }
    void* mem = m_allocator->Alloc2(sizeof(KtDx11VertexBufferWrapper), KtAllocHint(5, NULL));
    if (!mem) {
        vb->ReleaseNoRet();
        return NULL;
    }
    KtDx11VertexBufferWrapper* wrap = new (mem) KtDx11VertexBufferWrapper(stride, count, usage, vb);
    wrap->AddRefNoLock();
    if (usage == 1) {
        _InterlockedExchangeAdd64(&m_dynamicBufMemBytes, (int64_t)byteSize);
    } else {
        _InterlockedExchangeAdd64(&m_staticBufMemBytes, (int64_t)byteSize);
    }
    return wrap;
}

// FUNCTION: KTGL 0x1402e7810
ID3D11BlendState* KtDx11Device::CreateBlendState(const KtDx11BlendKey* key) {
    D3D11_BLEND_DESC desc;
    desc.AlphaToCoverageEnable = key->flagsAndRt0 >> 31;
    desc.IndependentBlendEnable = TRUE;

    desc.RenderTarget[0].SrcBlend = (D3D11_BLEND)g_ktglBlendColorTable[(key->flagsAndRt0 >> 8) & 0xFu];
    desc.RenderTarget[0].DestBlend = (D3D11_BLEND)g_ktglBlendColorTable[(key->flagsAndRt0 >> 12) & 0xFu];
    desc.RenderTarget[0].BlendOp = (D3D11_BLEND_OP)g_ktglBlendOpTable[(key->flagsAndRt0 >> 16) & 7u];
    desc.RenderTarget[0].SrcBlendAlpha = (D3D11_BLEND)g_ktglBlendAlphaTable[(key->flagsAndRt0 >> 19) & 0xFu];
    desc.RenderTarget[0].DestBlendAlpha = (D3D11_BLEND)g_ktglBlendAlphaTable[(key->flagsAndRt0 >> 23) & 0xFu];
    desc.RenderTarget[0].BlendOpAlpha = (D3D11_BLEND_OP)g_ktglBlendOpTable[(key->flagsAndRt0 >> 27) & 7u];

    if (key->flagsAndRt0 & 0x40000000u) {
        for (int i = 0; i < 7; ++i) {
            uint32_t e = key->extraRtBlend[i];
            desc.RenderTarget[i + 1].SrcBlend = (D3D11_BLEND)g_ktglBlendColorTable[(e >> 8) & 0xFu];
            desc.RenderTarget[i + 1].DestBlend = (D3D11_BLEND)g_ktglBlendColorTable[(e >> 16) & 0xFu];
            desc.RenderTarget[i + 1].BlendOp = (D3D11_BLEND_OP)g_ktglBlendOpTable[e & 0xFu];
            desc.RenderTarget[i + 1].SrcBlendAlpha = (D3D11_BLEND)g_ktglBlendAlphaTable[(e >> 12) & 0xFu];
            desc.RenderTarget[i + 1].DestBlendAlpha = (D3D11_BLEND)g_ktglBlendAlphaTable[(e >> 20) & 0xFu];
            desc.RenderTarget[i + 1].BlendOpAlpha = (D3D11_BLEND_OP)g_ktglBlendOpTable[(e >> 4) & 0xFu];
        }
    } else {
        for (int i = 1; i < 8; ++i) {
            desc.RenderTarget[i].SrcBlend = desc.RenderTarget[0].SrcBlend;
            desc.RenderTarget[i].DestBlend = desc.RenderTarget[0].DestBlend;
            desc.RenderTarget[i].BlendOp = desc.RenderTarget[0].BlendOp;
            desc.RenderTarget[i].SrcBlendAlpha = desc.RenderTarget[0].SrcBlendAlpha;
            desc.RenderTarget[i].DestBlendAlpha = desc.RenderTarget[0].DestBlendAlpha;
            desc.RenderTarget[i].BlendOpAlpha = desc.RenderTarget[0].BlendOpAlpha;
        }
    }

    uint32_t writeMasks = key->writeMasks;
    uint32_t enableBits = key->flagsAndRt0 & 0xFFu;
    for (int i = 0; i < 8; ++i) {
        desc.RenderTarget[i].BlendEnable = (enableBits >> i) & 1u;
        desc.RenderTarget[i].RenderTargetWriteMask = (uint8_t)((writeMasks >> (i * 4)) & 0xFu);
    }

    ID3D11BlendState* state = NULL;
    HRESULT hr = m_d3dDevice->CreateBlendState(&desc, &state);
    if (FAILED(hr)) {
        NotifyError(hr);
    }
    return state;
}

// FUNCTION: KTGL 0x1402e7c10
KtDx11Buffer* KtDx11Device::CreateBufferAlias(
    const KtDx11Buffer* src, int32_t fmtIdx, uint32_t bindFlags)
{
    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
    D3D11_SHADER_RESOURCE_VIEW_DESC* pSrv = NULL;
    if (bindFlags & D3D11_BIND_SHADER_RESOURCE) {
        memset(&srvDesc, 0, sizeof(srvDesc));
        srvDesc.Format = (DXGI_FORMAT)g_ktglBufFmtTable[fmtIdx].dxgiFmt;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
        srvDesc.Buffer.FirstElement = 0;
        srvDesc.Buffer.NumElements = (UINT)(src->m_byteSize / g_ktglBufFmtTable[fmtIdx].stride);
        pSrv = &srvDesc;
    }

    D3D11_UNORDERED_ACCESS_VIEW_DESC uavDesc;
    D3D11_UNORDERED_ACCESS_VIEW_DESC* pUav = NULL;
    if (bindFlags & D3D11_BIND_UNORDERED_ACCESS) {
        memset(&uavDesc, 0, sizeof(uavDesc));
        uavDesc.Format = (DXGI_FORMAT)g_ktglBufFmtTable[fmtIdx].dxgiFmt;
        uavDesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        uavDesc.Buffer.FirstElement = 0;
        uavDesc.Buffer.NumElements = (UINT)(src->m_byteSize / g_ktglBufFmtTable[fmtIdx].stride);
        uavDesc.Buffer.Flags = 0;
        pUav = &uavDesc;
    }

    return WrapD3DBuffer(src->m_d3dBuf, src->m_byteSize, src->m_usage, pSrv, pUav, true);
}

// FUNCTION: KTGL 0x1402e7d30
KtDx11Buffer* KtDx11Device::CreateTypedBuffer(
    const void* initData, size_t byteSize, int32_t fmtIdx,
    int32_t usageIdx, uint32_t bindFlags, bool allowIndirect)
{
    D3D11_BUFFER_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.ByteWidth = (UINT)byteSize;
    desc.Usage = (D3D11_USAGE)g_ktglBufUsageTable[usageIdx];
    desc.BindFlags = bindFlags;
    desc.CPUAccessFlags = g_ktglBufCpuAccessTable[usageIdx];
    desc.MiscFlags = 0;
    if (allowIndirect) {
        desc.MiscFlags = D3D11_RESOURCE_MISC_DRAWINDIRECT_ARGS;
    }
    desc.StructureByteStride = 0;

    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
    D3D11_SHADER_RESOURCE_VIEW_DESC* pSrv = NULL;
    if (bindFlags & D3D11_BIND_SHADER_RESOURCE) {
        memset(&srvDesc, 0, sizeof(srvDesc));
        srvDesc.Format = (DXGI_FORMAT)g_ktglBufFmtTable[fmtIdx].dxgiFmt;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFER;
        srvDesc.Buffer.FirstElement = 0;
        srvDesc.Buffer.NumElements = (UINT)(byteSize / g_ktglBufFmtTable[fmtIdx].stride);
        pSrv = &srvDesc;
    }

    D3D11_UNORDERED_ACCESS_VIEW_DESC uavDesc;
    D3D11_UNORDERED_ACCESS_VIEW_DESC* pUav = NULL;
    if (bindFlags & D3D11_BIND_UNORDERED_ACCESS) {
        memset(&uavDesc, 0, sizeof(uavDesc));
        uavDesc.Format = (DXGI_FORMAT)g_ktglBufFmtTable[fmtIdx].dxgiFmt;
        uavDesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        uavDesc.Buffer.FirstElement = 0;
        uavDesc.Buffer.NumElements = (UINT)(byteSize / g_ktglBufFmtTable[fmtIdx].stride);
        uavDesc.Buffer.Flags = 0;
        pUav = &uavDesc;
    }

    return CreateBufferFromDesc(&desc, pSrv, pUav, initData, (uint32_t)usageIdx);
}

// FUNCTION: KTGL 0x1402e7ed0
__declspec(noinline) KtDx11Buffer* KtDx11Device::CreateBufferFromDesc(
    const D3D11_BUFFER_DESC* desc,
    const D3D11_SHADER_RESOURCE_VIEW_DESC* srvDesc,
    const D3D11_UNORDERED_ACCESS_VIEW_DESC* uavDesc,
    const void* initData,
    uint32_t usageIdx)
{
    D3D11_SUBRESOURCE_DATA subData;
    D3D11_SUBRESOURCE_DATA* pSub = NULL;
    if (initData) {
        memset(&subData, 0, sizeof(subData));
        subData.pSysMem = initData;
        pSub = &subData;
    }

    ID3D11Buffer* d3dBuf;
    HRESULT hr = m_d3dDevice->CreateBuffer(desc, pSub, &d3dBuf);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }

    KtDx11Buffer* buf = WrapD3DBuffer(d3dBuf, desc->ByteWidth, usageIdx, srvDesc, uavDesc, false);
    d3dBuf->Release();
    if (buf && (desc->BindFlags & D3D11_BIND_VERTEX_BUFFER)) {
        KtDx11VertexBuffer* vb = WrapD3DVertexBuffer(
            d3dBuf, desc->ByteWidth, desc->Usage == D3D11_USAGE_DYNAMIC, true);
        buf->m_vb = vb;
        if (!vb) {
            buf->ReleaseNoRet();
            buf = NULL;
        }
    }
    return buf;
}

// FUNCTION: KTGL 0x1402e8020
__declspec(noinline) KtDx11Buffer* KtDx11Device::WrapD3DBuffer(
    ID3D11Buffer* d3dBuf,
    uint64_t byteSize,
    uint32_t usageIdx,
    const D3D11_SHADER_RESOURCE_VIEW_DESC* srvDesc,
    const D3D11_UNORDERED_ACCESS_VIEW_DESC* uavDesc,
    bool isAlias)
{
    ID3D11ShaderResourceView* srv = NULL;
    if (srvDesc) {
        HRESULT hr = m_d3dDevice->CreateShaderResourceView(d3dBuf, srvDesc, &srv);
        if (FAILED(hr)) {
            NotifyError(hr);
            return NULL;
        }
    }

    ID3D11UnorderedAccessView* uav = NULL;
    if (uavDesc) {
        HRESULT hr = m_d3dDevice->CreateUnorderedAccessView(d3dBuf, uavDesc, &uav);
        if (FAILED(hr)) {
            NotifyError(hr);
            if (srv) {
                srv->Release();
            }
            return NULL;
        }
    }

    void* mem = m_allocator->Alloc2(sizeof(KtDx11Buffer), KtAllocHint(5, NULL));
    if (!mem) {
        if (uav) {
            uav->Release();
            uav = NULL;
        }
        if (srv) {
            srv->Release();
        }
        return NULL;
    }

    KtDx11Buffer* buf = new (mem) KtDx11Buffer(byteSize, usageIdx, d3dBuf, srv, uav, isAlias);
    d3dBuf->AddRef();
    buf->AddRefNoLock();
    if (!isAlias) {
        if (usageIdx != 1) {
            _InterlockedExchangeAdd64(&m_dynamicBufMemBytes, (int64_t)byteSize);
        } else {
            _InterlockedExchangeAdd64(&m_staticBufMemBytes, (int64_t)byteSize);
        }
    }
    return buf;
}

// FUNCTION: KTGL 0x1402e8220
KtDx11Buffer* KtDx11Device::CreateRawBuffer(
    const void* initData, size_t byteSize, int32_t usageIdx,
    uint32_t bindFlags, bool allowIndirect)
{
    D3D11_BUFFER_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.ByteWidth = (UINT)byteSize;
    desc.Usage = (D3D11_USAGE)g_ktglBufUsageTable[usageIdx];
    desc.BindFlags = bindFlags;
    desc.CPUAccessFlags = g_ktglBufCpuAccessTable[usageIdx];
    desc.StructureByteStride = 0;
    desc.MiscFlags = D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS;
    if (allowIndirect) {
        desc.MiscFlags |= D3D11_RESOURCE_MISC_DRAWINDIRECT_ARGS;
    }

    D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
    D3D11_SHADER_RESOURCE_VIEW_DESC* pSrv = NULL;
    if (bindFlags & D3D11_BIND_SHADER_RESOURCE) {
        memset(&srvDesc, 0, sizeof(srvDesc));
        srvDesc.Format = DXGI_FORMAT_R32_TYPELESS;
        srvDesc.ViewDimension = D3D11_SRV_DIMENSION_BUFFEREX;
        srvDesc.BufferEx.FirstElement = 0;
        srvDesc.BufferEx.NumElements = (UINT)(byteSize >> 2);
        srvDesc.BufferEx.Flags = D3D11_BUFFEREX_SRV_FLAG_RAW;
        pSrv = &srvDesc;
    }

    D3D11_UNORDERED_ACCESS_VIEW_DESC uavDesc;
    D3D11_UNORDERED_ACCESS_VIEW_DESC* pUav = NULL;
    if (bindFlags & D3D11_BIND_UNORDERED_ACCESS) {
        memset(&uavDesc, 0, sizeof(uavDesc));
        uavDesc.Format = DXGI_FORMAT_R32_TYPELESS;
        uavDesc.ViewDimension = D3D11_UAV_DIMENSION_BUFFER;
        uavDesc.Buffer.FirstElement = 0;
        uavDesc.Buffer.NumElements = (UINT)(byteSize >> 2);
        uavDesc.Buffer.Flags = D3D11_BUFFER_UAV_FLAG_RAW;
        pUav = &uavDesc;
    }

    return CreateBufferFromDesc(&desc, pSrv, pUav, initData, (uint32_t)usageIdx);
}

// ============================================================================
// G1T Array Loading, ConstantBuffer, Textures, DeferredCtx, DS State, Device Create (0x1402e8380 .. 0x1402eaf59)
// ============================================================================

static __forceinline bool KtIsCompressedFormat(uint32_t fmt) {
    uint64_t lo = (fmt < 64u) ? (1ULL << fmt) : 0ULL;
    uint64_t hi = (fmt < 64u) ? 0ULL : (1ULL << (fmt - 64u));
    return ((lo & 0x00000000000701C0ULL) != 0) || ((hi & 0x0000007FFFCF0180ULL) != 0);
}

static __forceinline BOOL KtIsDepthFormat(int32_t fmt) {
    uint64_t lo = (fmt < 64) ? (1ULL << fmt) : 0ULL;
    uint64_t hi = (fmt < 64) ? 0ULL : (1ULL << (fmt - 64));
    if ((lo & 0x0001800180380020ULL) != 0 || (hi & 0x020070000000CC00ULL) != 0) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: KTGL 0x1402e8380
KtDx11TextureGroup* KtDx11Device::CreateTextureGroupFromG1T(
    KtFileReaderDx11** readers, uint32_t count)
{
    KtAllocator64* tempAlloc = m_initParam.tempAlloc;
    if (!tempAlloc) {
        tempAlloc = m_allocator;
    }

    uint32_t hdrsSize = count * (uint32_t)sizeof(KtG1tFileHeader);
    uint32_t texHdrsSize = count * (uint32_t)sizeof(uint64_t);
    uint32_t extHdrsSize = count * (uint32_t)sizeof(KtG1tExtHeader);
    uint32_t extraPtrsSize = count * (uint32_t)sizeof(void*);
    void* workBuf = tempAlloc->Alloc(
        (uint32_t)(hdrsSize + texHdrsSize + extHdrsSize + extraPtrsSize),
        KtAllocHint(5, NULL));
    if (!workBuf) {
        return NULL;
    }

    KtG1tFileHeader* fileHdrs = (KtG1tFileHeader*)workBuf;
    KtG1tTexHeader* texHdrs = (KtG1tTexHeader*)((uint8_t*)fileHdrs + hdrsSize);
    KtG1tExtHeader* extHdrs = (KtG1tExtHeader*)((uint8_t*)texHdrs + texHdrsSize);
    uint8_t** extraPtrs = (uint8_t**)((uint8_t*)extHdrs + extHdrsSize);
    memset(extraPtrs, 0, (size_t)count * sizeof(void*));

    KtDx11TextureGroup* result = NULL;
    void* extraBuf = NULL;

    uint32_t totalExtraSize = 0;
    for (uint32_t i = 0; i < count; ++i) {
        if (!ReadG1TFileHeader(readers[i], &fileHdrs[i])) {
            goto cleanup_work;
        }
        if (fileHdrs[i].numTextures != 1) {
            goto cleanup_work;
        }
        totalExtraSize += fileHdrs[i].extraSize;
        size_t skipBytes = (size_t)(int64_t)fileHdrs[i].numTextures * 4;
        if (skipBytes != 0) {
            readers[i]->Skip(skipBytes);
        }
    }

    extraBuf = tempAlloc->Alloc(totalExtraSize, KtAllocHint(5, NULL));
    if (!extraBuf) {
        goto cleanup_extra;
    }

    {
        uint8_t* extraCur = (totalExtraSize != 0) ? (uint8_t*)extraBuf : NULL;
        KtG1tExtHeader mergedExt;
        mergedExt.size = 0xC;
        mergedExt.f4 = 0.0f;
        *(uint32_t*)&mergedExt.u8 = 0;
        mergedExt.width = 0;
        mergedExt.height = 0;
        KtG1tTexHeader mergedTexHdr;
        uint32_t mergedExtraTag = 0;
        uint32_t mergedExtraCount = 0;
        uint32_t mergedExtraBytes = 0;

        for (uint32_t i = 0; i < count; ++i) {
            KtFileReaderDx11* r = readers[i];
            uint8_t* pExtra = NULL;
            if (fileHdrs[i].extraSize != 0) {
                pExtra = extraCur;
                extraCur += fileHdrs[i].extraSize;
                if (r->Read(pExtra, 0, fileHdrs[i].extraSize) != fileHdrs[i].extraSize) {
                    goto cleanup_extra;
                }
            }
            extraPtrs[i] = pExtra;

            if (r->Read(&texHdrs[i], 0, 8) != 8) {
                goto cleanup_extra;
            }
            if (texHdrs[i].type != 3u) {
                goto cleanup_extra;
            }

            KtG1tExtHeader initExt;
            initExt.size = 0xC;
            initExt.f4 = 0.0f;
            *(uint32_t*)&initExt.u8 = 0;
            initExt.width = 0;
            initExt.height = 0;
            extHdrs[i] = initExt;
            extHdrs[i].width = 1u << texHdrs[i].widthPow;
            extHdrs[i].height = 1u << texHdrs[i].heightPow;

            if (texHdrs[i].extFlags >= 0x10000000u && fileHdrs[i].version >= 0x30303630u) {
                if (r->Read(&extHdrs[i], 0, 0xC) != 0xC) {
                    goto cleanup_extra;
                }
                if (extHdrs[i].size < 0xC) {
                    goto cleanup_extra;
                }
                size_t rem = extHdrs[i].size - 0xC;
                if (rem != 0) {
                    uint32_t clamped = (extHdrs[i].size >= 0x14u) ? 0x14u : extHdrs[i].size;
                    size_t toRead = clamped - 0xC;
                    rem -= toRead;
                    if (r->Read(&extHdrs[i].width, 0, toRead) != toRead) {
                        goto cleanup_extra;
                    }
                    if (rem != 0 && r->Skip(rem) != rem) {
                        goto cleanup_extra;
                    }
                }
            }

            uint32_t numChunks = texHdrs[i].numChunks;
            if (numChunks != 0 && pExtra != NULL) {
                uint8_t* p = pExtra;
                for (uint32_t j = 0; j < numChunks; ++j) {
                    if (*(uint16_t*)p == 8 && *(uint32_t*)(p + 4) == 8) {
                        mergedExtraCount += *(uint32_t*)(p + 0xC);
                        if (mergedExtraBytes == 0) {
                            mergedExtraTag = *(uint32_t*)(p + 8);
                            mergedExtraBytes = (uint32_t)*(uint8_t*)(p + 2) * 4u + 4u;
                        } else {
                            mergedExtraBytes += (uint32_t)*(uint8_t*)(p + 2) * 4u - 0xCu;
                        }
                    }
                    *(uint8_t*)(p + 3) = (j == numChunks - 1) ? 1 : 0;
                    p += (size_t)*(uint8_t*)(p + 2) * 4 + 4;
                    numChunks = texHdrs[i].numChunks;
                }
            }

            if (i == 0) {
                mergedExt = extHdrs[0];
                mergedTexHdr = texHdrs[0];
            } else {
                bool texOk = (texHdrs[i].type == mergedTexHdr.type) &&
                             (texHdrs[i].format == mergedTexHdr.format) &&
                             (texHdrs[i].widthPow == mergedTexHdr.widthPow) &&
                             (texHdrs[i].heightPow == mergedTexHdr.heightPow) &&
                             (texHdrs[i].unk24 == mergedTexHdr.unk24);
                bool extOk = (mergedExt.u8.highFlags == extHdrs[i].u8.highFlags) &&
                             (mergedExt.u8.lowFlags == extHdrs[i].u8.lowFlags) &&
                             (mergedExt.f4 == extHdrs[i].f4);
                if (!(texOk && extOk)) {
                    goto cleanup_extra;
                }
                mergedExt.u8.sliceCnt += extHdrs[i].u8.sliceCnt;
            }
        }

        size_t dataSize = KtDx11TextureGroupData::CalcSize(1, mergedExtraBytes);
        void* dataMem = m_allocator->Alloc2(dataSize, KtAllocHint(5, NULL));
        if (!dataMem) {
            goto cleanup_extra;
        }
        KtDx11TextureGroupData* grpData = new (dataMem) KtDx11TextureGroupData(1);
        grpData->AddRefNoLock();

        size_t grpSize = KtDx11TextureGroup::CalcSize(1);
        void* grpMem = m_allocator->Alloc2(grpSize, KtAllocHint(5, NULL));
        if (!grpMem) {
            grpData->ReleaseNoRet();
            goto cleanup_extra;
        }
        KtDx11TextureGroup* grp = new (grpMem) KtDx11TextureGroup(1, grpData);
        grp->AddRefNoLock();
        grp->InitPointers();

        KtDx11TextureSubData* sub = &grp->m_data->m_entries[0];
        if (!InitG1TTextureHeader(0, sub, mergedTexHdr, mergedExt, 0, 0x7FFFFFFF, 0)) {
            goto cleanup_extra;
        }

        uint32_t totalMips = (sub->formatAndFlags >> 10) & 0x1Fu;
        uint32_t totalSubres = totalMips * sub->arraySize;
        D3D11_SUBRESOURCE_DATA* subRes = (D3D11_SUBRESOURCE_DATA*)tempAlloc->Alloc2(
            (size_t)totalSubres * sizeof(D3D11_SUBRESOURCE_DATA), KtAllocHint(5, NULL));
        if (!subRes) {
            goto cleanup_extra;
        }
        memset(subRes, 0, (size_t)totalSubres * sizeof(D3D11_SUBRESOURCE_DATA));

        uint32_t fmt = sub->formatAndFlags & 0x7Fu;
        bool isBc = KtIsCompressedFormat(fmt);
        uint32_t rowShift = isBc ? 1u : 3u;
        uint32_t rowUnit = g_ktglFmtBppTable[fmt] >> rowShift;
        bool readFailed = false;
        uint32_t sliceBase = 0;

        for (uint32_t i = 0; i < count; ++i) {
            KtFileReaderDx11* r = readers[i];
            uint32_t sliceCount = extHdrs[i].u8.sliceCnt;
            uint32_t mips = (sub->formatAndFlags >> 10) & 0x1Fu;
            int32_t w = sub->width;
            int32_t h = sub->height;

            for (uint32_t mip = 0; mip < mips; ++mip) {
                uint32_t subIdx = sliceBase * mips + mip;
                for (int32_t s = 0; s < (int32_t)sliceCount; ++s) {
                    uint32_t rowPitch;
                    if (isBc) {
                        rowPitch = (uint32_t)(((int64_t)(w + 3) & ~3LL) * rowUnit);
                    } else {
                        rowPitch = (uint32_t)((int64_t)w * rowUnit);
                    }
                    size_t sliceBytes;
                    if (isBc) {
                        sliceBytes = ((uint64_t)((int64_t)(h + 3) & ~3LL) * rowPitch) >> 2;
                    } else {
                        sliceBytes = (uint32_t)(rowPitch * h);
                    }
                    void* mipMem = tempAlloc->Alloc(sliceBytes, KtAllocHint(5, NULL));
                    if (!mipMem || r->Read(mipMem, 0, sliceBytes) != sliceBytes) {
                        readFailed = true;
                        break;
                    }
                    subRes[subIdx].pSysMem = mipMem;
                    subRes[subIdx].SysMemPitch = rowPitch;
                    subIdx += mips;
                }
                if (w > 1) {
                    w /= 2;
                }
                if (h > 1) {
                    h /= 2;
                }
            }
            sliceBase += sliceCount;
        }

        if (!readFailed) {
            uint32_t mipLevels = (sub->formatAndFlags >> 10) & 0x1Fu;
            uint32_t isSrgb = sub->formatAndFlags >> 15;
            uint32_t w = sub->width;
            uint32_t h = sub->height;
            uint32_t arr = sub->arraySize;

            KtDx11FormatInfo fmtInfo;
            GetFormatInfo(&fmtInfo, fmt);

            ID3D11Texture2D* tex = CreateD3DTexture2DRaw(
                w, h, mipLevels, (DXGI_FORMAT)fmtInfo.texFmt, fmt,
                0, D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_IMMUTABLE, 0,
                subRes, arr, 0);
            sub->res = tex;
            if (tex) {
                bool flag0 = (m_initParam.flags & 1) != 0;
                if (flag0 || isSrgb == 0) {
                    uint32_t m = (sub->formatAndFlags >> 10) & 0x1Fu;
                    ID3D11ShaderResourceView* srv0 = CreateTex2DSRV(
                        tex, (DXGI_FORMAT)g_ktglSrvFmtTable[fmt].fmt0, 0, m, true);
                    sub->srv0 = srv0;
                    if (!srv0) {
                        if (sub->res) {
                            sub->res->Release();
                            sub->res = NULL;
                        }
                    }
                }
                if (flag0 || isSrgb == 1) {
                    uint32_t m = (sub->formatAndFlags >> 10) & 0x1Fu;
                    sub->srv1 = CreateTex2DSRV(
                        (ID3D11Texture2D*)sub->res, (DXGI_FORMAT)g_ktglSrvFmtTable[fmt].fmt1, 0, m, true);
                }
            }
        }

        for (uint32_t k = 0; k < totalSubres; ++k) {
            if (subRes[k].pSysMem) {
                tempAlloc->Free((void*)subRes[k].pSysMem);
                subRes[k].pSysMem = NULL;
            }
        }

        if (grp->m_memSize != 0) {
            _InterlockedExchangeAdd64(&m_staticTexMemBytes, -(int64_t)grp->m_memSize);
        }
        uint64_t newMemSize = sub->CalcMemSize();
        grp->m_memSize = newMemSize;
        _InterlockedExchangeAdd64(&m_staticTexMemBytes, (int64_t)newMemSize);

        tempAlloc->Free(subRes);

        if (mergedExtraBytes != 0) {
            uint8_t* dstExtra = (uint8_t*)grp->m_data->GetExtraData();
            uint32_t dwordOff = 0;
            for (uint32_t i = 0; i < count; ++i) {
                if (i == 0) {
                    *(uint16_t*)dstExtra = 8;
                    *(uint8_t*)(dstExtra + 3) = 1;
                    *(uint8_t*)(dstExtra + 2) = (uint8_t)((mergedExtraBytes >> 2) - 1);
                    *(uint32_t*)(dstExtra + 4) = 8;
                    *(uint32_t*)(dstExtra + 8) = mergedExtraTag;
                    *(uint32_t*)(dstExtra + 0xC) = mergedExtraCount;
                }
                uint8_t* p = extraPtrs[i];
                while (*(uint8_t*)(p + 3) == 0 && *(uint16_t*)p != 8) {
                }
                if (*(uint16_t*)p == 8 && *(uint32_t*)(p + 4) == 8) {
                    uint32_t payloadDwords = (uint32_t)*(uint8_t*)(p + 2) - 3u;
                    memmove(dstExtra + (size_t)(dwordOff + 4) * 4, p + 0x10, (size_t)payloadDwords * 4);
                    dwordOff += payloadDwords;
                }
            }
        }

        result = grp;
    }

cleanup_extra:
    if (extraBuf) {
        tempAlloc->Free(extraBuf);
    }
cleanup_work:
    if (workBuf) {
        tempAlloc->Free(workBuf);
    }
    return result;
}

// FUNCTION: KTGL 0x1402e9260
KtDx11ConstantBuffer* KtDx11Device::CreateConstantBuffer(const void* initData, size_t byteSize) {
    D3D11_BUFFER_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.ByteWidth = ((UINT)byteSize + 15u) & ~15u;
    desc.Usage = D3D11_USAGE_DYNAMIC;
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    D3D11_SUBRESOURCE_DATA subData;
    memset(&subData, 0, sizeof(subData));
    subData.pSysMem = initData;

    ID3D11Buffer* d3dBuf;
    HRESULT hr = m_d3dDevice->CreateBuffer(&desc, initData ? &subData : NULL, &d3dBuf);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }

    void* mem = m_allocator->Alloc2(sizeof(KtDx11ConstantBuffer) + byteSize, KT_HINT16(5, NULL));
    if (!mem) {
        if (d3dBuf) {
            d3dBuf->Release();
        }
        return NULL;
    }

    KtDx11ConstantBuffer* cb = new (mem) KtDx11ConstantBuffer(byteSize, d3dBuf);
    cb->AddRefNoLock();
    cb->m_shadowData = (uint8_t*)mem + sizeof(KtDx11ConstantBuffer);
    _InterlockedExchangeAdd64(&m_dynamicBufMemBytes, (int64_t)byteSize);
    return cb;
}

// FUNCTION: KTGL 0x1402e93f0
KtDx11TextureCube* KtDx11Device::CreateCubeTextureSimple(
    uint32_t size, uint32_t mips, uint32_t fmt, uint32_t usage)
{
    return CreateCubeTexture(size, 0, mips, fmt, usage);
}

// FUNCTION: KTGL 0x1402e9430
__declspec(noinline) KtDx11TextureCube* KtDx11Device::CreateCubeTexture(
    uint32_t size, int32_t arraySize, uint32_t mips, uint32_t fmt, uint32_t usage)
{
    bool isDynamic = (usage == 1);
    int32_t effArray = (arraySize >= 1) ? arraySize : 1;
    ID3D11Texture2D* tex = CreateD3DTexture2DWithFmtLookup(
        size, size, mips, fmt, 0, 0,
        D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_DEFAULT, 0, NULL,
        (uint32_t)(effArray * 6), D3D11_RESOURCE_MISC_TEXTURECUBE);
    if (!tex) {
        return NULL;
    }

    bool isCubeArray = (arraySize > 0);
    bool flag0 = (m_initParam.flags & 1) != 0;
    ID3D11ShaderResourceView* srv1 = NULL;
    ID3D11ShaderResourceView* srv0 = CreateTexCubeSRV(tex, (int32_t)fmt, 0, mips, isCubeArray);
    if (!srv0) {
        tex->Release();
        return NULL;
    }
    if (flag0) {
        srv1 = CreateTexCubeSRV(tex, (int32_t)fmt, 1, mips, isCubeArray);
    }

    size_t allocSize = sizeof(KtDx11TextureCube) + (size_t)((uint32_t)(effArray * (int32_t)mips) * 6u) * 16;
    void* mem = m_allocator->Alloc2(allocSize, KtAllocHint(5, NULL));
    if (!mem) {
        tex->Release();
        srv0->Release();
        if (srv1) {
            srv1->Release();
        }
        return NULL;
    }

    KtDx11TextureCube* cube = new (mem) KtDx11TextureCube(
        tex, srv0, srv1, size, fmt,
        static_cast<int32_t>(mips), 0,
        reinterpret_cast<KtDx11StagingSlot*>((uint8_t*)mem + sizeof(KtDx11TextureCube)),
        isDynamic, arraySize);
    cube->AddRefNoLock();
    uint64_t memBytes = cube->CalcMemSize();
    if (isDynamic) {
        _InterlockedExchangeAdd64(&m_dynamicTexMemBytes, (int64_t)memBytes);
    } else {
        _InterlockedExchangeAdd64(&m_staticTexMemBytes, (int64_t)memBytes);
    }
    return cube;
}

// FUNCTION: KTGL 0x1402e96c0
__declspec(noinline) ID3D11Texture2D* KtDx11Device::CreateD3DTexture2DRaw(
    uint32_t width, uint32_t height, uint32_t mips,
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
    desc.SampleDesc.Quality = m_msaaQuality[msaaMode];
    desc.Usage = (D3D11_USAGE)usage;
    desc.BindFlags = bindFlags;
    desc.CPUAccessFlags = cpuAccess;
    desc.MiscFlags = miscFlags;

    KtDx11Tex2DCreateHookParam param;
    param.device = m_d3dDevice;
    param.desc = desc;
    param.initData = initData;

    ID3D11Texture2D* tex;
    HRESULT hr = m_createTex2DFn(&tex, &param, m_cbUser2);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return tex;
}

// FUNCTION: KTGL 0x1402e9830
__declspec(noinline) ID3D11Texture2D* KtDx11Device::CreateD3DTexture2DWithFmtLookup(
    uint32_t width, uint32_t height, uint32_t mips,
    uint32_t ktFmt, uint32_t msaaMode, uint32_t unused6,
    uint32_t bindFlags, uint32_t usage, uint32_t cpuAccess,
    const D3D11_SUBRESOURCE_DATA* initData, uint32_t arraySize, uint32_t miscFlags)
{
    (void)unused6;
    KtDx11FormatInfo fmtInfo;
    GetFormatInfo(&fmtInfo, ktFmt);
    return CreateD3DTexture2DRaw(
        width, height, mips, (DXGI_FORMAT)fmtInfo.texFmt, ktFmt,
        msaaMode, bindFlags, usage, cpuAccess, initData, arraySize, miscFlags);
}

// FUNCTION: KTGL 0x1402e9950
ID3D11Texture2D* KtDx11Device::CreateD3DCubeTexSimple(
    uint32_t size, int32_t arraySize, uint32_t mips, uint32_t ktFmt, uint32_t msaaMode)
{
    int32_t effArray = (arraySize >= 1) ? arraySize : 1;
    return CreateD3DTexture2DWithFmtLookup(
        size, size, mips, ktFmt, 0, msaaMode,
        D3D11_BIND_SHADER_RESOURCE, D3D11_USAGE_DEFAULT, 0, NULL,
        (uint32_t)(effArray * 6), D3D11_RESOURCE_MISC_TEXTURECUBE);
}

// FUNCTION: KTGL 0x1402e99d0
__declspec(noinline) ID3D11Texture2D* KtDx11Device::CreateD3DCubeRenderTargetTex(
    uint32_t size, int32_t arraySize, uint32_t mips,
    uint32_t ktFmt, uint32_t msaaMode, uint32_t unk)
{
    uint8_t isDepth = (uint8_t)KtIsDepthFormat((int32_t)ktFmt);
    int32_t effArray = (arraySize >= 1) ? arraySize : 1;
    uint32_t bindFlags = isDepth ? D3D11_BIND_DEPTH_STENCIL : D3D11_BIND_RENDER_TARGET;
    bindFlags |= D3D11_BIND_SHADER_RESOURCE;
    return CreateD3DTexture2DWithFmtLookup(
        size, size, mips, ktFmt, msaaMode, unk,
        bindFlags, D3D11_USAGE_DEFAULT, 0, NULL,
        (uint32_t)(effArray * 6), D3D11_RESOURCE_MISC_TEXTURECUBE);
}

// FUNCTION: KTGL 0x1402e9b00
__declspec(noinline) ID3D11Texture2D* KtDx11Device::CreateD3D2DRenderTargetTex(
    uint32_t width, uint32_t height, uint32_t mips,
    DXGI_FORMAT dxgiFmt, uint32_t ktFmt, uint32_t msaaMode,
    bool uav, uint32_t arraySize)
{
    uint8_t isDepth = (uint8_t)KtIsDepthFormat((int32_t)ktFmt);
    uint32_t bindFlags = isDepth ? D3D11_BIND_DEPTH_STENCIL : D3D11_BIND_RENDER_TARGET;
    bindFlags |= D3D11_BIND_SHADER_RESOURCE;
    if (uav) {
        bindFlags |= D3D11_BIND_UNORDERED_ACCESS;
    }
    return CreateD3DTexture2DRaw(
        width, height, mips, dxgiFmt, ktFmt, msaaMode,
        bindFlags, D3D11_USAGE_DEFAULT, 0, NULL, arraySize, 0);
}

// FUNCTION: KTGL 0x1402e9c20
ID3D11Texture2D* KtDx11Device::CreateD3D2DRenderTargetTexLookup(
    uint32_t width, uint32_t height, uint32_t mips,
    uint32_t ktFmt, uint32_t msaaMode, uint32_t unused6,
    bool uav, uint32_t arraySize)
{
    (void)unused6;
    KtDx11FormatInfo fmtInfo;
    GetFormatInfo(&fmtInfo, ktFmt);
    return CreateD3D2DRenderTargetTex(
        width, height, mips, (DXGI_FORMAT)fmtInfo.texFmt, ktFmt, msaaMode, uav, arraySize);
}

// FUNCTION: KTGL 0x1402e9d00
ID3D11Texture2D* KtDx11Device::CreateD3D2DMsaaTex(
    uint32_t width, uint32_t height, uint32_t ktFmt, int32_t msaaMode, uint32_t colorSpace)
{
    (void)colorSpace;
    uint8_t isDepth = (uint8_t)KtIsDepthFormat((int32_t)ktFmt);
    KtDx11FormatInfo fmtInfo;
    GetFormatInfo(&fmtInfo, ktFmt);
    if (fmtInfo.texFmt == DXGI_FORMAT_UNKNOWN) {
        return NULL;
    }
    D3D11_TEXTURE2D_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.Width = width;
    desc.Height = height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = (DXGI_FORMAT)fmtInfo.texFmt;
    desc.SampleDesc.Count = g_ktglMsaaSampleCounts[msaaMode];
    desc.SampleDesc.Quality = m_msaaQuality[msaaMode];
    desc.Usage = D3D11_USAGE_DEFAULT;
    desc.BindFlags = isDepth ? D3D11_BIND_DEPTH_STENCIL : D3D11_BIND_RENDER_TARGET;
    desc.CPUAccessFlags = 0;
    desc.MiscFlags = 0;

    KtDx11Tex2DCreateHookParam param;
    param.device = m_d3dDevice;
    param.desc = desc;
    param.initData = NULL;

    ID3D11Texture2D* tex;
    HRESULT hr = m_createTex2DFn(&tex, &param, m_cbUser2);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return tex;
}

// FUNCTION: KTGL 0x1402e9f30
ID3D11Texture2D* KtDx11Device::CreateD3D2DTextureRaw(
    uint32_t width, uint32_t height, uint32_t mips,
    DXGI_FORMAT dxgiFmt, uint32_t ktFmt,
    bool dynamic, bool uav, uint32_t arraySize)
{
    uint32_t bindFlags = !uav ? D3D11_BIND_SHADER_RESOURCE : (D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_UNORDERED_ACCESS);
    uint32_t usage = dynamic ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
    uint32_t cpuAccess = dynamic ? D3D11_CPU_ACCESS_WRITE : 0;
    return CreateD3DTexture2DRaw(
        width, height, mips, dxgiFmt, ktFmt, 0,
        bindFlags, usage, cpuAccess, NULL, arraySize, 0);
}

// FUNCTION: KTGL 0x1402e9ff0
ID3D11Texture2D* KtDx11Device::CreateD3D2DTextureLookup(
    uint32_t width, uint32_t height, uint32_t mips,
    uint32_t ktFmt, uint32_t unused5,
    bool dynamic, bool uav, uint32_t arraySize)
{
    (void)unused5;
    KtDx11FormatInfo fmtInfo;
    GetFormatInfo(&fmtInfo, ktFmt);

    return CreateD3D2DTextureRaw(
        width, height, mips, (DXGI_FORMAT)fmtInfo.texFmt, ktFmt, dynamic, uav, arraySize);
}

// FUNCTION: KTGL 0x1402ea120
ID3D11Texture3D* KtDx11Device::CreateD3DTexture3D(
    uint32_t width, uint32_t height, uint32_t depth, uint32_t mips,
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
    HRESULT hr = m_d3dDevice->CreateTexture3D(&desc, initData, &tex);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return tex;
}

// FUNCTION: KTGL 0x1402ea260
KtDx11ContextBase* KtDx11Device::CreateDeferredContext(
    const uint32_t* pCount, void* param2, bool noRegister)
{
    ID3D11DeviceContext* deferredCtx = NULL;
    HRESULT hr = m_d3dDevice->CreateDeferredContext(0, &deferredCtx);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }

    size_t allocSize = sizeof(KtDx11ContextBase) + (size_t)(int64_t)(int32_t)(*pCount) * sizeof(KtDx11RenderTarget);
    void* mem = m_allocator->Alloc2(allocSize, KtAllocHint(5, NULL));
    if (!mem) {
        deferredCtx->Release();
        return NULL;
    }

    KtDx11ContextBase* ctx = new (mem) KtDx11ContextBase();
    ctx->m_d3dCtx = deferredCtx;
    ctx->AddRefSyncInline();

    for (uint32_t stage = 0; stage < 6; ++stage) {
        for (uint32_t slot = 0; slot < 14; ++slot) {
            if (m_cbufSizes[stage][slot] != 0) {
                if (!ctx->ResizeConstantBuffer(stage, slot, 0, m_cbufSizes[stage][slot])) {
                    ctx->ReleaseSyncInline();
                    return NULL;
                }
            }
        }
    }

    if (!ctx->InitContext(pCount, m_allocator, NULL, (uint8_t*)mem + sizeof(KtDx11ContextBase))) {
        ctx->ReleaseSyncInline();
        return NULL;
    }
    if (ctx->InitContext2(param2, this, m_synParam.field_08)) {
        if (!noRegister) {
            KtDx11ContextBase* cur = m_contextListHead;
            while (cur->m_next != NULL) {
                cur = cur->m_next;
            }
            cur->m_next = ctx;
        }
        return ctx;
    }
    ctx->ReleaseSyncInline();
    return NULL;
}

// FUNCTION: KTGL 0x1402ea540
ID3D11DepthStencilState* KtDx11Device::CreateDepthStencilState(const KtDx11DepthStencilKey* key) {
    D3D11_DEPTH_STENCIL_DESC desc;
    uint32_t d = key->depthAndMasks;
    desc.DepthEnable = d & 1u;
    desc.DepthWriteMask = (D3D11_DEPTH_WRITE_MASK)((d >> 1) & 1u);
    desc.DepthFunc = (D3D11_COMPARISON_FUNC)g_ktglCmpFuncTable[(d >> 2) & 7u];
    desc.StencilEnable = (d >> 5) & 1u;
    desc.StencilReadMask = (uint8_t)(d >> 6);
    desc.StencilWriteMask = (uint8_t)(d >> 14);

    uint16_t ff = key->frontFace;
    desc.FrontFace.StencilFailOp = (D3D11_STENCIL_OP)g_ktglStencilOpTable[ff & 7u];
    desc.FrontFace.StencilDepthFailOp = (D3D11_STENCIL_OP)g_ktglStencilOpTable[(ff >> 3) & 7u];
    desc.FrontFace.StencilPassOp = (D3D11_STENCIL_OP)g_ktglStencilOpTable[(ff >> 6) & 7u];
    desc.FrontFace.StencilFunc = (D3D11_COMPARISON_FUNC)g_ktglCmpFuncTable[(ff >> 9) & 7u];

    uint16_t bf = key->backFace;
    desc.BackFace.StencilFailOp = (D3D11_STENCIL_OP)g_ktglStencilOpTable[bf & 7u];
    desc.BackFace.StencilDepthFailOp = (D3D11_STENCIL_OP)g_ktglStencilOpTable[(bf >> 3) & 7u];
    desc.BackFace.StencilPassOp = (D3D11_STENCIL_OP)g_ktglStencilOpTable[(bf >> 6) & 7u];
    desc.BackFace.StencilFunc = (D3D11_COMPARISON_FUNC)g_ktglCmpFuncTable[(bf >> 9) & 7u];

    ID3D11DepthStencilState* state = NULL;
    HRESULT hr = m_d3dDevice->CreateDepthStencilState(&desc, &state);
    if (FAILED(hr)) {
        NotifyError(hr);
    }
    return state;
}

// FUNCTION: KTGL 0x1402ea710
bool KtDx11Device::SyncExternalRenderTargets() {
    if (m_initParam.externalDev && m_swapChain == NULL) {
    ID3D11RenderTargetView* rtv = NULL;
    ID3D11DepthStencilView* dsv = NULL;
    m_d3dCtx->OMGetRenderTargets(1, &rtv, &dsv);
    if (!rtv && !dsv) {
        return false;
    }

    if (m_backBufferRT && m_backBufferRT->m_rtv != rtv) {
        m_backBufferRT->ReleaseNoRet();
        m_backBufferRT = NULL;
    }
    if (m_depthStencilRT && m_depthStencilRT->m_rtv != (ID3D11RenderTargetView*)dsv) {
        m_depthStencilRT->ReleaseNoRet();
        m_depthStencilRT = NULL;
    }

    if (rtv && !m_backBufferRT) {
        D3D11_RENDER_TARGET_VIEW_DESC rtvDesc;
        rtv->GetDesc(&rtvDesc);
        ID3D11Resource* res = NULL;
        rtv->GetResource(&res);
        ID3D11Texture2D* tex = NULL;
        res->QueryInterface(__uuidof(ID3D11Texture2D), (void**)&tex);
        res->Release();
        D3D11_TEXTURE2D_DESC texDesc;
        tex->GetDesc(&texDesc);

        uint32_t ktFmt;
        uint32_t unk;
        switch (rtvDesc.Format) {
        case DXGI_FORMAT_R8G8B8A8_UNORM:
            ktFmt = 0;
            unk = 0;
            break;
        case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
            ktFmt = 0;
            unk = 1;
            break;
        case DXGI_FORMAT_B8G8R8A8_UNORM:
            ktFmt = 1;
            unk = 0;
            break;
        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
            ktFmt = 1;
            unk = 1;
            break;
        default:
            ktFmt = 0;
            unk = 0;
            break;
        }
        m_backBufferRT = CreateRenderTargetWrap(texDesc.Width, texDesc.Height, ktFmt, 0, unk, tex, rtv);
        tex->Release();
        rtv->Release();
        if (!m_backBufferRT) {
            return false;
        }
    }

    if (dsv && !m_depthStencilRT) {
        D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc;
        dsv->GetDesc(&dsvDesc);
        ID3D11Resource* res = NULL;
        dsv->GetResource(&res);
        ID3D11Texture2D* tex = NULL;
        res->QueryInterface(__uuidof(ID3D11Texture2D), (void**)&tex);
        res->Release();
        D3D11_TEXTURE2D_DESC texDesc;
        tex->GetDesc(&texDesc);

        uint32_t ktFmt;
        switch (dsvDesc.Format) {
        case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:
            ktFmt = 0x6C;
            break;
        case DXGI_FORMAT_D32_FLOAT:
            ktFmt = 0x4E;
            break;
        case DXGI_FORMAT_D24_UNORM_S8_UINT:
            ktFmt = 5;
            break;
        case DXGI_FORMAT_D16_UNORM:
            ktFmt = 0x14;
            break;
        default:
            ktFmt = 0x4E;
            break;
        }
        m_depthStencilRT = CreateRenderTargetWrap(texDesc.Width, texDesc.Height, ktFmt, 0, 0, tex, dsv);
        tex->Release();
        dsv->Release();
        if (!m_depthStencilRT) {
            return false;
        }
    }
    }
    return true;
}

// FUNCTION: KTGL 0x1402eaab0
KtDx11Device* KtDx11CreateDevice(void* a1, const KtDx11InitParam* param, KtAllocator* alloc) {
    (void)a1;
    EnterCriticalSection(&g_ktgl->refCountLock);
    if (param && param->existingDev) {
        g_ktglDx11Device = param->existingDev;
        param->existingDev->AddRefSyncInline();
        LeaveCriticalSection(&g_ktgl->refCountLock);
        return g_ktglDx11Device;
    }

    if (!g_ktglDx11Device) {
        KtAllocator64* a = alloc ? KtAsAlloc64(alloc) : KtAsAlloc64(g_ktgl->defaultAllocator);
        if (!a->IsValid()) {
            LeaveCriticalSection(&g_ktgl->refCountLock);
            return NULL;
        }

        KtDx11InitParam initParam;
        if (param) {
            initParam = *param;
        }

        KtCriticalSectionObj* lock1 = KtCreateCriticalSection(g_ktgl);
        if (!lock1) {
            return NULL;
        }
        KtCriticalSectionObj* lock2 = KtCreateCriticalSection(g_ktgl);
        if (!lock2) {
            lock1->ReleaseSyncInline();
            return NULL;
        }

        size_t basePlusRt = sizeof(KtDx11Device) + (size_t)(int64_t)(int32_t)initParam.maxDeferredCtx * sizeof(KtDx11RenderTarget);
        void* mem = a->Alloc2(
            basePlusRt + sizeof(KtDeferredReleaseQueue),
            KtAllocHint(5, NULL));
        if (mem) {
            g_ktglDx11Device = new (mem) KtDx11Device();
            g_ktglDx11Device->m_contextListHead = g_ktglDx11Device;
            g_ktglDx11Device->m_initParam = initParam;
            g_ktglDx11Device->m_synParam = initParam.syn;
            g_ktglDx11Device->m_allocator = a;

            g_ktglDx11Device->m_releaseQueue = new ((uint8_t*)mem + basePlusRt) KtDeferredReleaseQueue();
            g_ktglDx11Device->m_releaseQueue->alloc = a;

            KtDeferredReleaseQueue* q = g_ktglDx11Device->m_releaseQueue;
            if (q->capacity < 0x400) {
                void* d = q->alloc->Realloc(q->data, 0x4000, KtAllocHint(5, NULL));
                if (d) {
                    q->capacity = 0x400;
                    q->data = d;
                }
            }

            g_ktglDx11Device->m_inputSigLock = lock2;
            if (!g_ktglDx11Device->InitContext(&initParam.maxDeferredCtx, a, lock1, (uint8_t*)mem + sizeof(KtDx11Device))) {
                return NULL;
            }
            g_ktglDx11Device->AddRefSync();
            reinterpret_cast<KtSyncRefObject*>(g_ktgl)->AddRefSyncInline();
        } else {
            lock1->ReleaseSyncCall();
            lock2->ReleaseSyncCall();
        }
    } else {
        g_ktglDx11Device->AddRefSyncInline();
    }

    LeaveCriticalSection(&g_ktgl->refCountLock);
    return g_ktglDx11Device;
}

// ============================================================================
// Shader, IndexBuffer, InputSignature & Rasterizer Creation (0x1402eb090 .. 0x1402ebe98)
// ============================================================================

// FUNCTION: KTGL 0x1402eb090
KtDx11ComputeShader* KtDx11Device::CreateComputeShader(const void* bytecode, size_t bytecodeSize) {
    ID3D11ComputeShader* d3dShader;
    HRESULT hr = m_d3dDevice->CreateComputeShader(bytecode, bytecodeSize, NULL, &d3dShader);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    return CreateShaderCS(bytecode, bytecodeSize, d3dShader, 5);
}

// FUNCTION: KTGL 0x1402eb160
KtDx11DomainShader* KtDx11Device::CreateDomainShader(const void* bytecode, size_t bytecodeSize) {
    ID3D11DomainShader* d3dShader;
    HRESULT hr = m_d3dDevice->CreateDomainShader(bytecode, bytecodeSize, NULL, &d3dShader);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    KtDx11DomainShader* shader = CreateShaderDS(bytecode, bytecodeSize, d3dShader, 2);
    if (!shader) {
        return NULL;
    }
    InitClipPlaneImpl(shader);
    return shader;
}

// FUNCTION: KTGL 0x1402eb290
KtDx11GeometryShader* KtDx11Device::CreateGeometryShader(const void* bytecode, size_t bytecodeSize) {
    ID3D11GeometryShader* d3dShader;
    HRESULT hr = m_d3dDevice->CreateGeometryShader(bytecode, bytecodeSize, NULL, &d3dShader);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    KtDx11GeometryShader* shader = CreateShaderGS(bytecode, bytecodeSize, d3dShader, 3);
    if (!shader) {
        return NULL;
    }
    shader->m_pointSizeHandle = shader->FindParamSimple(g_ktglPointSizeName);
    shader->m_pointScaleHandle = shader->FindParamSimple(g_ktglPointScaleName);
    shader->m_pointSpriteHandle = shader->FindParamSimple(g_ktglPointSpriteName);
    InitClipPlaneImpl(shader);
    return shader;
}

// FUNCTION: KTGL 0x1402eb400
KtDx11GeometryShader* KtDx11Device::CreateGeometryShaderWithStreamOutput(
    const void* bytecode,
    size_t bytecodeSize,
    const KtSoDeclEntry* soDecls,
    uint32_t numEntries,
    const uint32_t* strides,
    uint32_t numStrides)
{
    D3D11_SO_DECLARATION_ENTRY entries[512];
    uint32_t rasterizedStream = D3D11_SO_NO_RASTERIZED_STREAM;
    for (uint32_t i = 0; i < numEntries; ++i) {
        uint32_t sem = soDecls[i].semantic;
        entries[i].Stream = soDecls[i].stream;
        entries[i].SemanticName = g_ktglSemanticTableBase[sem].altName;
        if (sem == 0) {
            rasterizedStream = soDecls[i].stream;
        }
        entries[i].SemanticIndex = soDecls[i].semanticIndex;
        entries[i].StartComponent = soDecls[i].startComponent;
        entries[i].ComponentCount = soDecls[i].componentCount;
        entries[i].OutputSlot = soDecls[i].outputSlot;
    }

    ID3D11GeometryShader* d3dShader;
    HRESULT hr = m_d3dDevice->CreateGeometryShaderWithStreamOutput(
        bytecode, bytecodeSize, entries, numEntries,
        strides, numStrides, rasterizedStream, NULL, &d3dShader);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    KtDx11GeometryShader* shader = CreateShaderGS(bytecode, bytecodeSize, d3dShader, 3);
    if (!shader) {
        return NULL;
    }
    shader->m_pointSizeHandle = shader->FindParamSimple(g_ktglPointSizeName);
    shader->m_pointScaleHandle = shader->FindParamSimple(g_ktglPointScaleName);
    shader->m_pointSpriteHandle = shader->FindParamSimple(g_ktglPointSpriteName);
    InitClipPlaneImpl(shader);
    return shader;
}

// FUNCTION: KTGL 0x1402eb660
KtDx11HullShader* KtDx11Device::CreateHullShader(const void* bytecode, size_t bytecodeSize) {
    ID3D11HullShader* d3dShader;
    HRESULT hr = m_d3dDevice->CreateHullShader(bytecode, bytecodeSize, NULL, &d3dShader);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    KtDx11HullShader* shader = CreateShaderHS(bytecode, bytecodeSize, d3dShader, 1);
    if (!shader) {
        return NULL;
    }
    D3D11_SHADER_DESC desc;
    shader->m_reflection->GetDesc(&desc);
    shader->m_outputControlPoints = desc.cControlPoints;
    return shader;
}

// FUNCTION: KTGL 0x1402eb760
KtDx11PixelShader* KtDx11Device::CreatePixelShader(const void* bytecode, size_t bytecodeSize) {
    ID3D11PixelShader* d3dShader;
    HRESULT hr = m_d3dDevice->CreatePixelShader(bytecode, bytecodeSize, NULL, &d3dShader);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    KtDx11PixelShader* shader = CreateShaderPS(bytecode, bytecodeSize, d3dShader, 4);
    if (!shader) {
        return NULL;
    }
    shader->m_alphaTestHandle.raw = shader->FindParam(g_ktglAlphaTestName, NULL, 0);
    return shader;
}

// FUNCTION: KTGL 0x1402eb850
KtDx11VertexShader* KtDx11Device::CreateVertexShader(const void* bytecode, size_t bytecodeSize) {
    ID3D11VertexShader* d3dShader;
    HRESULT hr = m_d3dDevice->CreateVertexShader(bytecode, bytecodeSize, NULL, &d3dShader);
    if (FAILED(hr)) {
        NotifyError(hr);
        return NULL;
    }
    void* bytecodeCopy;
    KtDx11VertexShader* shader = CreateShaderVS(bytecode, bytecodeSize, d3dShader, 0, bytecodeSize, &bytecodeCopy);
    if (!shader) {
        return NULL;
    }
    memmove(bytecodeCopy, bytecode, bytecodeSize);
    shader->m_bytecode = bytecodeCopy;
    shader->m_bytecodeCopySize = (uint32_t)bytecodeSize;

    KtCriticalSectionObj* lock = m_inputSigLock;
    lock->Lock();
    KtDx11InputSignature* sig = m_inputSigList;
    ID3D11ShaderReflection* refl = shader->m_reflection;
    while (sig) {
        if (sig->Matches(refl)) {
            break;
        }
        sig = sig->m_next;
    }
    if (sig) {
        shader->m_inputSig = sig;
        sig->AddRefSync();
    } else {
        KtDx11InputSignature* newSig = CreateInputSignature(shader->m_reflection);
        if (!newSig) {
            shader->ReleaseNoRet();
            lock->Unlock();
            return NULL;
        }
        shader->m_inputSig = newSig;
    }
    lock->Unlock();
    InitClipPlaneVS(shader);
    return shader;
}

// FUNCTION: KTGL 0x1402eba10
KtDx11IndexBuffer* KtDx11Device::CreateIndexBuffer(
    const void* initData, size_t byteSize, int32_t fmtIdx, uint32_t usage)
{
    if (usage > 1) {
        return NULL;
    }
    if (g_ktglIndexDxgiFmt[fmtIdx] == 0) {
        return NULL;
    }
    void* mem = m_allocator->Alloc2(sizeof(KtDx11IndexBuffer), KT_HINT16(5, NULL));
    if (!mem) {
        return NULL;
    }

    bool isDynamic = (usage == 1);
    D3D11_BUFFER_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.ByteWidth = (UINT)byteSize;
    desc.Usage = (usage == 1) ? D3D11_USAGE_DYNAMIC : D3D11_USAGE_DEFAULT;
    desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
    desc.CPUAccessFlags = (usage == 1) ? D3D11_CPU_ACCESS_WRITE : 0;
    desc.MiscFlags = 0;

    D3D11_SUBRESOURCE_DATA subData;
    memset(&subData, 0, sizeof(subData));
    subData.pSysMem = initData;

    ID3D11Buffer* d3dBuf;
    HRESULT hr = m_d3dDevice->CreateBuffer(&desc, initData ? &subData : NULL, &d3dBuf);
    if (FAILED(hr)) {
        NotifyError(hr);
        m_allocator->Free(mem);
        return NULL;
    }

    KtDx11IndexBuffer* ib = new (mem) KtDx11IndexBuffer(d3dBuf, byteSize, fmtIdx, isDynamic);
    ib->AddRefNoLock();
    if (usage == 1) {
        _InterlockedExchangeAdd64(&m_dynamicBufMemBytes, (int64_t)byteSize);
    } else {
        _InterlockedExchangeAdd64(&m_staticBufMemBytes, (int64_t)byteSize);
    }
    return ib;
}

// FUNCTION: KTGL 0x1402ebc20
__declspec(noinline) KtDx11InputSignature* KtDx11Device::CreateInputSignature(ID3D11ShaderReflection* refl) {
    D3D11_SHADER_DESC desc;
    refl->GetDesc(&desc);
    uint32_t numParams = desc.InputParameters;
    size_t sz = KtDx11InputSignature::CalcSize(numParams);
    void* mem = m_allocator->Alloc2(sz, KtAllocHint(5, NULL));
    if (!mem) {
        return NULL;
    }
    KtDx11InputSignature* sig = new (mem) KtDx11InputSignature(numParams, refl, m_allocator);
    sig->AddRefSyncInline();
    sig->m_next = m_inputSigList;
    m_inputSigList = sig;
    return sig;
}

// FUNCTION: KTGL 0x1402ebd30
ID3D11RasterizerState* KtDx11Device::CreateRasterizerState(const KtDx11RasterizerKey* key) {
    D3D11_RASTERIZER_DESC desc;
    desc.FillMode = key->wireframe ? D3D11_FILL_WIREFRAME : D3D11_FILL_SOLID;
    desc.CullMode = (D3D11_CULL_MODE)g_ktglCullModeTable[(int32_t)key->cullMode - 1];
    desc.FrontCounterClockwise = TRUE;
    desc.DepthBias = (key->depthBias * 64) >> 6;
    desc.DepthBiasClamp = 0.0f;
    desc.SlopeScaledDepthBias = key->slopeScaledDepthBias;
    desc.DepthClipEnable = TRUE;
    desc.ScissorEnable = key->scissorEnable;
    desc.MultisampleEnable = key->multisampleEnable;
    desc.AntialiasedLineEnable = key->antialiasedLineEnable;

    ID3D11RasterizerState* state = NULL;
    HRESULT hr = m_d3dDevice->CreateRasterizerState(&desc, &state);
    if (FAILED(hr)) {
        NotifyError(hr);
    }
    return state;
}

// FUNCTION: KTGL 0x1402ebe70
KtDx11TextureCube* KtDx11Device::CreateRenderTargetCubeSimple(
    uint32_t size, uint32_t mips, uint32_t ktFmt, uint32_t msaaMode, uint32_t unk)
{
    return CreateRenderTargetCube(size, 0, mips, ktFmt, msaaMode, unk);
}

// FUNCTION: KTGL 0x1402ebec0
__declspec(noinline) KtDx11TextureCube* KtDx11Device::CreateRenderTargetCube(
    uint32_t size, int32_t arraySize, uint32_t mips,
    uint32_t ktFmt, uint32_t msaaMode, uint32_t unk)
{
    ID3D11Texture2D* tex = CreateD3DCubeRenderTargetTex(size, arraySize, mips, ktFmt, msaaMode, unk);
    if (!tex) {
        return NULL;
    }

    bool flag0 = (m_initParam.flags & 1) != 0;
    ID3D11ShaderResourceView* srv0 = NULL;
    ID3D11ShaderResourceView* srv1 = NULL;
    bool isCubeArray = (arraySize > 0);

    if (flag0 || unk == 0) {
        srv0 = CreateTexCubeSRV(tex, (int32_t)ktFmt, 0, mips, isCubeArray);
        if (!srv0) {
            tex->Release();
            return NULL;
        }
    }
    if (flag0 || unk == 1) {
        srv1 = CreateTexCubeSRV(tex, (int32_t)ktFmt, 1, mips, isCubeArray);
        if (!srv1 && unk == 1) {
            if (srv0) {
                srv0->Release();
            }
            tex->Release();
            return NULL;
        }
    }

    int32_t effArray = (arraySize >= 1) ? arraySize : 1;
    uint32_t arrayMips = (uint32_t)(effArray * (int32_t)mips);
    uint32_t faceMips = arrayMips * 6;
    size_t extraBytes = (size_t)faceMips * 16;
    size_t allocSize = sizeof(KtDx11TextureCube) + extraBytes +
        (size_t)(faceMips + arrayMips) * sizeof(KtDx11RenderTarget);

    void* mem = m_allocator->Alloc2(allocSize, KtAllocHint(5, NULL));
    if (!mem) {
        tex->Release();
        if (srv0) {
            srv0->Release();
        }
        if (srv1) {
            srv1->Release();
        }
        return NULL;
    }

    void* extraPtr = (uint8_t*)mem + sizeof(KtDx11TextureCube);
    KtDx11TextureCube* cube = new (mem) KtDx11TextureCube(
        tex, srv0, srv1, size, ktFmt,
        static_cast<int32_t>(mips), unk,
        reinterpret_cast<KtDx11StagingSlot*>(extraPtr), false, arraySize);
    cube->AddRefNoLock();

    KtDx11RenderTarget* rts = (KtDx11RenderTarget*)((uint8_t*)extraPtr + extraBytes);
    uint32_t rtIdx = 0;
    for (int32_t a = 0; a < effArray; ++a) {
        for (uint32_t face = 0; face < 6; ++face) {
            int32_t mipSize = (int32_t)size;
            for (int32_t mip = 0; mip < (int32_t)mips; ++mip) {
                void* view = CreateCubeFaceRTVOrDSV(tex, (int32_t)ktFmt, (int32_t)unk, (uint32_t)a, face, (uint32_t)mip);
                if (!view) {
                    for (uint32_t k = 0; k < rtIdx; ++k) {
                        rts[k].~KtDx11RenderTarget();
                    }
                    cube->ReleaseNoRet();
                    return NULL;
                }
                KtDx11RenderTarget* rt = new (&rts[rtIdx]) KtDx11RenderTarget(
                    tex, view, (uint32_t)mipSize, (uint32_t)mipSize, ktFmt, msaaMode, unk,
                    rtIdx, true, 0, 1, NULL, NULL);
                tex->AddRef();
                rt->AddRefNoLock();
                if (mipSize > 1) {
                    mipSize /= 2;
                }
                ++rtIdx;
            }
        }
    }
    for (int32_t a = 0; a < effArray; ++a) {
        int32_t mipSize = (int32_t)size;
        for (int32_t mip = 0; mip < (int32_t)mips; ++mip) {
            void* view = CreateCubeFaceRTVOrDSV(tex, (int32_t)ktFmt, (int32_t)unk, (uint32_t)a, 6, (uint32_t)mip);
            if (!view) {
                for (uint32_t k = 0; k < rtIdx; ++k) {
                    rts[k].~KtDx11RenderTarget();
                }
                cube->ReleaseNoRet();
                return NULL;
            }
            uint32_t subres = (uint32_t)(mip + a * 6 * ((cube->m_data.formatAndFlags >> 10) & 0x1F));
            KtDx11RenderTarget* rt = new (&rts[rtIdx]) KtDx11RenderTarget(
                tex, view, (uint32_t)mipSize, (uint32_t)mipSize, ktFmt, msaaMode, unk,
                subres, true, 0, 6, NULL, NULL);
            tex->AddRef();
            rt->AddRefNoLock();
            if (mipSize > 1) {
                mipSize /= 2;
            }
            ++rtIdx;
        }
    }

    cube->m_rts = rts;
    _InterlockedExchangeAdd64(&m_dynamicTexMemBytes, (int64_t)cube->CalcMemSize());
    return cube;
}
