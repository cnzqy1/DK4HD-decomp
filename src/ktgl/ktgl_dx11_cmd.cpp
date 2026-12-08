#include "ktgl_dx11_cmd_internal.h"
#include <float.h>
#include <emmintrin.h>

// ============================================================================
// Helper Macros / Inlines for Command Stream Packing
// ============================================================================

static __forceinline void KtWritePtr(uint32_t* dst, const void* ptr) {
    uint64_t v = (uint64_t)ptr;
    dst[0] = (uint32_t)v;
    dst[1] = (uint32_t)(v >> 32);
}

static __forceinline uint32_t KtFloatToU32(float val) {
    return *(const uint32_t*)&val;
}

static __forceinline void KtWriteF32(uint32_t* dst, float val) {
    *dst = *(const uint32_t*)&val;
}

static __forceinline void KtWriteCmdZeroPtr(uint32_t* dst) {
    *(void**)dst = NULL;
}

static __forceinline void KtWriteU32(uint32_t* dst, uint32_t val) {
    *dst = val;
}

static __forceinline uint64_t KtReadU64(const uint32_t* src) {
    return ((uint64_t)src[1] << 32) | (uint64_t)src[0];
}

static __forceinline void KtReportError(KtDx11ContextBase* ctx, HRESULT hr) {
    if (ctx->GetDevice()->m_errorHandler) {
        HRESULT localHr = hr;
        ctx->GetDevice()->m_errorHandler->OnError(localHr);
    }
}

// ============================================================================
// Part 1: KtDx11ContextBase (`0x1402cc000 .. 0x1402dbe0f`, 157 functions)
// ============================================================================

typedef void (STDMETHODCALLTYPE ID3D11DeviceContext::*KtSetSrvFn)(UINT, UINT, ID3D11ShaderResourceView* const*);
typedef void (STDMETHODCALLTYPE ID3D11DeviceContext::*KtSetSamplerFn)(UINT, UINT, ID3D11SamplerState* const*);
typedef void (STDMETHODCALLTYPE ID3D11DeviceContext::*KtSetCBFn)(UINT, UINT, ID3D11Buffer* const*);

static const KtSetSrvFn s_ktSetSrvFns[6] = {
    &ID3D11DeviceContext::VSSetShaderResources,
    &ID3D11DeviceContext::HSSetShaderResources,
    &ID3D11DeviceContext::DSSetShaderResources,
    &ID3D11DeviceContext::GSSetShaderResources,
    &ID3D11DeviceContext::PSSetShaderResources,
    &ID3D11DeviceContext::CSSetShaderResources,
};

static const KtSetSamplerFn s_ktSetSamplerFns[6] = {
    &ID3D11DeviceContext::VSSetSamplers,
    &ID3D11DeviceContext::HSSetSamplers,
    &ID3D11DeviceContext::DSSetSamplers,
    &ID3D11DeviceContext::GSSetSamplers,
    &ID3D11DeviceContext::PSSetSamplers,
    &ID3D11DeviceContext::CSSetSamplers,
};

static const KtSetCBFn s_ktSetCBFns[6] = {
    &ID3D11DeviceContext::VSSetConstantBuffers,
    &ID3D11DeviceContext::HSSetConstantBuffers,
    &ID3D11DeviceContext::DSSetConstantBuffers,
    &ID3D11DeviceContext::GSSetConstantBuffers,
    &ID3D11DeviceContext::PSSetConstantBuffers,
    &ID3D11DeviceContext::CSSetConstantBuffers,
};

extern const int32_t g_ktglFillModeTable[3]; // 0x1405bffe0
static const D3D11_PRIMITIVE_TOPOLOGY s_ktPrimTopoTable[9] = {
    D3D11_PRIMITIVE_TOPOLOGY_POINTLIST,
    D3D11_PRIMITIVE_TOPOLOGY_LINELIST,
    D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP,
    D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST,
    D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP,
    D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED,
    D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED,
    D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED,
    D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED,
};

union KtDx11SamplerKeyView {
    uint64_t raw;
    struct {
        uint16_t minFilter : 2;
        uint16_t magFilter : 2;
        uint16_t mipFilter : 2;
        uint16_t maxAnisotropy : 4;
        uint16_t addrU : 2;
        uint16_t addrV : 2;
        uint16_t addrW : 2;
        uint16_t borderColor : 3;
        uint16_t pad19 : 13;
        float mipLodBias;
    };
};
static_assert(sizeof(KtDx11SamplerKeyView) == 8, "KtDx11SamplerKeyView size");

static __forceinline uint32_t KtPackBlendFunc(uint32_t func) {
    uint32_t v = ((func & 0x70) << 7) | (func & 7);
    v = (v << 9) | (func & 0xf000);
    v = (v << 4) | (func & 0xf00000);
    v = (v << 3) | ((func >> 4) & 0xf000);
    v |= (func & 0xf00);
    return v;
}

// ============================================================================
// Part 1C-2: KtDx11ContextBase (0x1402cc000 .. 0x1402cee4f, 12 functions)
// ============================================================================

struct KtDx11FmtPair {
    uint32_t fmt[2];
};

struct KtDx11ReadbackWriter {
    virtual ~KtDx11ReadbackWriter() {}
    virtual void vfunc_08() = 0;
    virtual void WriteByte(uint8_t val) = 0;                                // +0x10
    virtual void Write(const void* data, uint32_t offset, size_t size) = 0; // +0x18
};

extern const KtDx11FmtPair g_ktglSrvFmtTable[];    // 0x1405bf260
extern const uint32_t g_ktglTexResFmtTable[];      // 0x1405bfa60
bool KtDx11ContextBase_Begin2DImpl(KtDx11ContextBase* ctx); // 0x1402cb0b0

// FUNCTION: KTGL 0x1402cc000
bool KtDx11ContextBase::PushRTsAndDSBase(
    KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount, bool resetVp,
    uint32_t clearFlags, uint32_t clearColor, float clearDepth, uint32_t clearStencil) {
    KtDx11RtStackEntry* entry = PushRenderTarget(rts, ds, rtCount);
    if (entry == NULL) {
        return false;
    }
    ApplyRenderTargets();
    if (m_depthBiasEnable) {
        UpdateDepthBias();
        m_stateDirty |= 1u;
    }
    if (resetVp) {
        entry->viewports[0].x = 0;
        entry->viewports[0].y = 0;
        entry->viewports[0].w = static_cast<int32_t>(entry->primarySurface->m_width);
        entry->viewports[0].h = static_cast<int32_t>(entry->primarySurface->m_height);
        entry->scissorRects[0] = entry->viewports[0];
        entry->vpCount = 1u;
    }
    ApplyViewports(entry->vpCount, entry->viewports);
    ApplyScissorRects(entry->vpCount, entry->scissorRects);
    ClearTargets(clearFlags, clearColor, clearDepth, clearStencil);
    return true;
}

// FUNCTION: KTGL 0x1402cc110
void KtDx11ContextBase::UpdateAlphaTestConst() {
    if (!m_alphaTestEnable) {
        m_alphaTestRefFloat = -FLT_MAX;
        return;
    }
    uint32_t ref = m_alphaTestRef;
    switch (static_cast<int32_t>(m_alphaTestFunc)) {
    case 0:
        m_alphaTestRefFloat = FLT_MAX;
        return;
    case 1:
        m_alphaTestRefFloat = -FLT_MAX;
        return;
    case 2:
        if (ref == 255u) {
            m_alphaTestRefFloat = 1.0f;
            return;
        }
        m_alphaTestRefFloat = -FLT_MAX;
        return;
    case 3:
        m_alphaTestRefFloat = -FLT_MAX;
        return;
    case 4:
        m_alphaTestRefFloat = (static_cast<float>(static_cast<int32_t>(ref)) + 0.1f) * (1.0f / 255.0f);
        return;
    case 5:
        if (ref == 0u) {
            m_alphaTestRefFloat = 0.1f * (1.0f / 255.0f);
            return;
        }
        m_alphaTestRefFloat = -FLT_MAX;
        return;
    case 6:
        m_alphaTestRefFloat = static_cast<float>(static_cast<int32_t>(ref)) * (1.0f / 255.0f);
        return;
    case 7:
        m_alphaTestRefFloat = -FLT_MAX;
        return;
    default:
        m_alphaTestRefFloat = -FLT_MAX;
        return;
    }
}

static const __m128 s_ktZeroVec4 = { 0.0f, 0.0f, 0.0f, 0.0f };

// FUNCTION: KTGL 0x1402cc220
void KtDx11ContextBase::UpdateClipPlanesConst() {
    uint32_t mask = m_clipPlaneMask;
    __m128 zero = s_ktZeroVec4;
    if ((mask & 0xfu) == 0) {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[0]), _mm_castps_si128(zero));
    } else {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[0]), _mm_castps_si128(_mm_load_ps(m_clipPlanes[0])));
    }
    mask >>= 4;
    if ((mask & 0xfu) == 0) {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[1]), _mm_castps_si128(zero));
    } else {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[1]), _mm_castps_si128(_mm_load_ps(m_clipPlanes[1])));
    }
    mask >>= 4;
    if ((mask & 0xfu) == 0) {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[2]), _mm_castps_si128(zero));
    } else {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[2]), _mm_castps_si128(_mm_load_ps(m_clipPlanes[2])));
    }
    mask >>= 4;
    if ((mask & 0xfu) == 0) {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[3]), _mm_castps_si128(zero));
    } else {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[3]), _mm_castps_si128(_mm_load_ps(m_clipPlanes[3])));
    }
    mask >>= 4;
    if ((mask & 0xfu) == 0) {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[4]), _mm_castps_si128(zero));
    } else {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[4]), _mm_castps_si128(_mm_load_ps(m_clipPlanes[4])));
    }
    mask >>= 4;
    if ((mask & 0xfu) == 0) {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[5]), _mm_castps_si128(zero));
    } else {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[5]), _mm_castps_si128(_mm_load_ps(m_clipPlanes[5])));
    }
    mask >>= 4;
    if ((mask & 0xfu) == 0) {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[6]), _mm_castps_si128(zero));
    } else {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[6]), _mm_castps_si128(_mm_load_ps(m_clipPlanes[6])));
    }
    if ((mask & 0xfffffff0u) == 0) {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[7]), _mm_castps_si128(zero));
    } else {
        _mm_store_si128(reinterpret_cast<__m128i*>(m_clipPlanesActive[7]), _mm_castps_si128(_mm_load_ps(m_clipPlanes[7])));
    }
}

// FUNCTION: KTGL 0x1402cc370
void KtDx11ContextBase::UpdateDepthBias() {
    KtDx11RtStackEntry* entry = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtDx11Surface* ds = entry->dsSurface;
    uint32_t* rsLo = reinterpret_cast<uint32_t*>(&m_rsKey);
    float* rsSlope = reinterpret_cast<float*>(rsLo + 1);
    if (m_depthBiasEnable && ds != NULL) {
        int32_t depthBias = 0;
        float bias = m_slopeScaledDepthBias;
        switch (static_cast<int32_t>(ds->m_format)) {
        case 5:
        case 19:
            depthBias = static_cast<int32_t>(bias * 16777215.0f);
            break;
        case 20:
        case 21:
            depthBias = static_cast<int32_t>(bias * 65535.0f);
            break;
        case 78:
        case 79:
        case 108:
        case 109:
            depthBias = static_cast<int32_t>(bias * 16777216.0f);
            break;
        default:
            break;
        }
        *rsLo &= 0x3fu;
        uint32_t slope = *reinterpret_cast<uint32_t*>(&m_depthBias);
        *rsLo |= (static_cast<uint32_t>(depthBias) << 6);
        rsLo[1] = slope;
    } else {
        *rsLo &= 0x3fu;
        *rsSlope = 0.0f;
    }
}

// FUNCTION: KTGL 0x1402cc4f0
int64_t KtDx11ContextBase::ReadbackSurface(void* dstPtr, int32_t rtIdx, uint32_t rowPitch) {
    if (!m_isDeferred) {
        return 0;
    }
    KtDx11RtStackEntry* entry = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtDx11Surface* surf = (entry != NULL && rtIdx < entry->rtCount) ? entry->rtSurfaces[rtIdx] : NULL;
    if (surf == NULL) {
        return 0;
    }
    ID3D11Device* d3dDev = g_ktglDx11Device->m_d3dDevice;
    D3D11_TEXTURE2D_DESC desc;
    memset(&desc, 0, sizeof(desc));
    desc.Width = surf->m_width;
    desc.Height = surf->m_height;
    desc.MipLevels = 1;
    desc.ArraySize = 1;
    desc.Format = static_cast<DXGI_FORMAT>(g_ktglTexResFmtTable[static_cast<int32_t>(surf->m_format)]);
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = D3D11_USAGE_STAGING;
    desc.BindFlags = 0;
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    desc.MiscFlags = 0;

    ID3D11Texture2D* staging;
    HRESULT hr = d3dDev->CreateTexture2D(&desc, NULL, &staging);
    if (FAILED(hr)) {
        KtDx11ErrorHandler* err = g_ktglDx11Device->m_errorHandler;
        if (err != NULL) {
            HRESULT localHr = hr;
            err->OnError(localHr);
        }
        return 0;
    }
    m_d3dCtx->CopySubresourceRegion(staging, 0, 0, 0, 0, surf->m_resource, surf->m_subresource, NULL);

    D3D11_MAPPED_SUBRESOURCE mapped;
    hr = m_d3dCtx->Map(staging, 0, D3D11_MAP_READ, 0, &mapped);
    if (FAILED(hr)) {
        KtDx11ErrorHandler* err = g_ktglDx11Device->m_errorHandler;
        if (err != NULL) {
            HRESULT localHr = hr;
            err->OnError(localHr);
        }
        if (staging != NULL) {
            staging->Release();
        }
        return 0;
    }

    KtDx11ReadbackWriter* writer = reinterpret_cast<KtDx11ReadbackWriter*>(dstPtr);
    size_t copyBytes = (mapped.RowPitch <= rowPitch) ? mapped.RowPitch : rowPitch;
    size_t padBytes = rowPitch - copyBytes;
    int32_t height = static_cast<int32_t>(surf->m_height);
    const uint8_t* src = reinterpret_cast<const uint8_t*>(mapped.pData);
    for (int32_t y = 0; y < height; ++y) {
        writer->Write(src, 0, copyBytes);
        for (size_t p = 0; p < padBytes; ++p) {
            writer->WriteByte(0);
        }
        src += mapped.RowPitch;
    }
    m_d3dCtx->Unmap(staging, 0);
    if (staging != NULL) {
        staging->Release();
    }
    return static_cast<int64_t>(static_cast<int32_t>(rowPitch * static_cast<uint32_t>(height)));
}

// FUNCTION: KTGL 0x1402cc840
void KtDx11ContextBase::BindShaderCBs(uint32_t stage, KtDx11ShaderBase* shader) {
    int32_t st = static_cast<int32_t>(stage);
    uint32_t count = shader->m_cbBindingCount;
    for (uint32_t i = 0; i < count; ++i) {
        if (shader->m_cbBindings[i].size > m_cbSizes[st][i]) {
            m_cbDirtyMask[st] |= (1 << i);
        }
    }
}

// FUNCTION: KTGL 0x1402cc8d0
bool KtDx11ContextBase::ValidateRTStackPush(KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount) {
    if (rtCount > 0) {
        KtDx11Surface* rt0 = rts[0];
        uint32_t w = rt0->m_width;
        uint32_t h = rt0->m_height;
        int32_t arr = rt0->m_arraySize;
        uint32_t flag = rt0->m_depthClipFlag;
        KtDx11Surface** p = rts + 1;
        for (int32_t i = 1; i < rtCount; ++i, ++p) {
            KtDx11Surface* rt = *p;
            if (rt->m_width != w || rt->m_height != h || rt->m_arraySize != arr || rt->m_depthClipFlag != flag) {
                return false;
            }
        }
        if (ds != NULL) {
            if (ds->m_width != w || ds->m_height != h || ds->m_arraySize != arr || ds->m_depthClipFlag != flag) {
                return false;
            }
        }
    }
    return true;
}

// FUNCTION: KTGL 0x1402cc990
bool KtDx11ContextBase::ResetAllBindings() {
    if (m_rtStackTop >= 0) {
        return false;
    }
    if (m_savedVertexShader != NULL) {
        m_savedVertexShader = NULL;
        if (m_in2DBatch) {
            SetVertexShader(m_default2DVS);
            KtDx11RtStackEntry* entry = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
            Update2DViewportConst(entry->viewports);
            {
                uint32_t param = m_2dFactorCBParam;
                uint32_t slot = param >> 28;
                size_t off = param & 0xffffu;
                *reinterpret_cast<KtFloat4*>(m_cbShadowBufs[0][slot] + off) = m_2dFactor;
                m_cbDirtyMask[0] |= (1 << slot);
            }
        }
    }
    if (m_fixedPsMode != 0) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_fixedPsMode = 0;
    }
    if (m_pixelShaderOverride != NULL) {
        m_pixelShaderOverride = NULL;
        m_default2DPS[5] = NULL;
        if (m_in2DBatch) {
            SetPixelShader(m_default2DPS[0]);
        }
    }
    if (m_pixelShader != NULL) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_d3dCtx->PSSetShader(NULL, NULL, 0);
        m_pixelShader = NULL;
    }
    if (m_vertexShader != NULL) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_d3dCtx->VSSetShader(NULL, NULL, 0);
        m_vertexShader = NULL;
    }
    if (m_geometryShader != NULL) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_geometryShader = NULL;
        m_d3dCtx->GSSetShader(NULL, NULL, 0);
    }
    if (m_hullShader != NULL) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_hullShader = NULL;
        m_d3dCtx->HSSetShader(NULL, NULL, 0);
    }
    if (m_domainShader != NULL) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_domainShader = NULL;
        m_d3dCtx->DSSetShader(NULL, NULL, 0);
    }
    if (m_computeShader != NULL) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_computeShader = NULL;
        m_d3dCtx->CSSetShader(NULL, NULL, 0);
    }
    if (m_inputLayout != NULL) {
        m_inputLayout = NULL;
        m_d3dCtx->IASetIndexBuffer(NULL, DXGI_FORMAT_R32_UINT, 0);
    }
    for (uint32_t i = 0; i < 16u; ++i) {
        int32_t slot = static_cast<int32_t>(i);
        if (m_srvs[4][slot] != NULL) {
            if (m_batchVertCount != NULL) {
                Flush2DBatch();
            }
        }
        if (m_d3dCtx != NULL) {
            ID3D11ShaderResourceView* nullSrv = NULL;
            (m_d3dCtx->*s_ktSetSrvFns[4])(i, 1, &nullSrv);
            (m_d3dCtx->*s_ktSetSamplerFns[4])(i, 1, &m_defaultSampler);
        }
        m_srvs[4][slot] = NULL;
        m_samplerKeys[4][slot] = 0xffffffffffffffffull;
    }
    if (m_indexBuffer != NULL) {
        m_stateDirty |= 8u;
        m_indexBuffer = NULL;
    }
    for (uint32_t i = 0; i < 32u; ++i) {
        SetVertexBuffer(i, NULL, 0, 0, 1);
    }
    return true;
}

struct KtColor4 {
    KtColor c0, c1, c2, c3;
};

// Body of DrawQuadBase (0x1402d1580); the original also inlines it into ClearTargets.
static __forceinline void KtDrawQuadImpl(KtDx11ContextBase* ctx, const float* pos, const float* uv, KtColor color, float z) {
    float p[8];
    float t[8];
    KtColor4 c;
    p[0] = p[4] = pos[0];
    p[2] = p[6] = pos[2];
    p[1] = p[3] = pos[1];
    p[5] = p[7] = pos[3];
    t[0] = t[4] = uv[0];
    t[2] = t[6] = uv[2];
    t[1] = t[3] = uv[1];
    t[5] = t[7] = uv[3];
    c.c3 = color; c.c1 = color; c.c2 = color; c.c0 = color;
    ctx->DrawQuad4CBase(p, t, &c.c0, z);
}

// FUNCTION: KTGL 0x1402ccd80
void KtDx11ContextBase::ClearTargets(uint32_t flags, uint32_t color, float depth, uint32_t stencil) {
    if ((flags & 0x3fu) == 0) {
        return;
    }
    KtDx11RtStackEntry* entry = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtRect* vp = entry->viewports;
    KtRect rect = *vp;
    if (m_scissorEnable) {
        KtRect sc = *entry->scissorRects;
        if (sc.x > rect.x) {
            rect.w -= sc.x - rect.x;
            rect.x = sc.x;
        }
        if (sc.y > rect.y) {
            rect.h -= sc.y - rect.y;
            rect.y = sc.y;
        }
        rect.w = (rect.w <= sc.w) ? rect.w : sc.w;
        rect.h = (rect.h <= sc.h) ? rect.h : sc.h;
    }
    if (rect.w == 0 || rect.h == 0) {
        return;
    }
    KtDx11Surface* primary = entry->primarySurface;
    if (rect.x == 0 && rect.y == 0 && rect.w == static_cast<int32_t>(primary->m_width) && rect.h == static_cast<int32_t>(primary->m_height)) {
        if ((flags & 0xfu) != 0 && entry->rtCount > 0) {
            float clearCol[4];
            clearCol[0] = static_cast<float>(color & 0xffu) * (1.0f / 255.0f);
            clearCol[1] = static_cast<float>((color >> 8) & 0xffu) * (1.0f / 255.0f);
            clearCol[2] = static_cast<float>((color >> 16) & 0xffu) * (1.0f / 255.0f);
            clearCol[3] = static_cast<float>((color >> 24) & 0xffu) * (1.0f / 255.0f);
            for (int32_t i = 0; i < entry->rtCount; ++i) {
                m_d3dCtx->ClearRenderTargetView(
                    reinterpret_cast<ID3D11RenderTargetView*>(entry->rtSurfaces[i]->m_view), clearCol);
            }
        }
        if ((flags & 0x30u) != 0 && entry->dsSurface != NULL) {
            UINT clearFlags = 0;
            if ((flags & 0x10u) != 0) {
                clearFlags |= D3D11_CLEAR_DEPTH;
            }
            if ((flags & 0x20u) != 0) {
                clearFlags |= D3D11_CLEAR_STENCIL;
            }
            m_d3dCtx->ClearDepthStencilView(
                reinterpret_cast<ID3D11DepthStencilView*>(entry->dsSurface->m_view),
                clearFlags, depth, static_cast<UINT8>(stencil));
        }
        return;
    }

    uint8_t wasIn2D = m_in2DBatch;
    KtDx11VertexShader* savedVS = NULL;
    KtDx11PixelShader* savedPS = NULL;
    __m128 savedCb0 = _mm_setzero_ps();
    __m128 savedCb4 = _mm_setzero_ps();
    if (!wasIn2D) {
        savedVS = m_vertexShader;
        savedPS = m_pixelShader;
        savedCb0 = _mm_loadu_ps(reinterpret_cast<const float*>(m_cbShadowBufs[0][0]));
        savedCb4 = _mm_loadu_ps(reinterpret_cast<const float*>(m_cbShadowBufs[4][0]));
        if (!KtDx11ContextBase_Begin2DImpl(this)) {
            return;
        }
    }

    KtDx11PixelShader* savedPsOverride = m_pixelShaderOverride;
    int32_t savedFixedPs = m_fixedPsMode;
    bool savedDepthTest = m_depthTestEnable;
    uint32_t savedDepthFunc = m_depthFunc;
    bool savedDepthWrite = m_depthWriteEnable;
    bool savedStencilEnable = m_stencilEnable;
    uint32_t savedStencilF0 = m_stencilFront[0];
    uint32_t savedStencilF1 = m_stencilFront[1];
    uint32_t savedStencilF2 = m_stencilFront[2];
    uint32_t savedStencilB0 = m_stencilBack[0];
    uint32_t savedStencilB1 = m_stencilBack[1];
    uint32_t savedStencilB2 = m_stencilBack[2];
    uint32_t savedStencilRef = m_stencilRef;
    bool savedAlphaTest = m_alphaTestEnable;
    bool savedBlend0 = m_blendEnable[0];

    if (savedFixedPs != 0) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_fixedPsMode = 0;
    }
    if (m_pixelShaderOverride != NULL) {
        m_pixelShaderOverride = NULL;
        m_default2DPS[5] = NULL;
        if (m_in2DBatch) {
            SetPixelShader(m_default2DPS[0]);
        }
    }
    SetAlphaTestEnable(false);
    if (m_blendEnable[0]) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_blendEnable[0] = false;
        ((uint8_t*)&m_bsKey.flags)[0] &= ~1;
        m_stateDirty |= 2u;
    }

    if ((flags & 0x10u) != 0) {
        SetDepthFunc(7);
        if (m_depthWriteEnable != true) {
            if (m_batchVertCount != NULL) {
                Flush2DBatch();
            }
            m_dsKey.flags |= 2u;
            m_stateDirty |= 4u;
            m_depthWriteEnable = true;
        }
        if (m_depthTestEnable != true) {
            if (m_batchVertCount != NULL) {
                Flush2DBatch();
            }
            m_dsKey.flags |= 1u;
            m_depthTestEnable = true;
            m_stateDirty |= 4u;
        }
    } else {
        if (m_depthTestEnable) {
            if (m_batchVertCount != NULL) {
                Flush2DBatch();
            }
            m_dsKey.flags &= ~1u;
            m_depthTestEnable = false;
            m_stateDirty |= 4u;
        }
    }

    if ((flags & 0x20u) != 0) {
        SetStencilFront(7, stencil, 0xff);
        SetStencilBack(0, 0, 2);
        SetStencilRef(0xff);
        if (m_stencilEnable != true) {
            if (m_batchVertCount != NULL) {
                Flush2DBatch();
            }
            m_dsKey.flags |= 0x20u;
            m_stencilEnable = true;
            m_stateDirty |= 4u;
        }
    } else {
        if (m_stencilEnable) {
            if (m_batchVertCount != NULL) {
                Flush2DBatch();
            }
            m_dsKey.flags &= ~0x20u;
            m_stencilEnable = false;
            m_stateDirty |= 4u;
        }
    }

    int32_t vpW = vp->w;
    int32_t vpH = vp->h;
    int32_t quadPos[4] = { 0, 0, vpW, vpH };
    float quadUv[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
    KtColor quadCol;
    reinterpret_cast<uint8_t*>(&quadCol)[0] = static_cast<uint8_t>(color);
    reinterpret_cast<uint8_t*>(&quadCol)[1] = static_cast<uint8_t>(color >> 8);
    reinterpret_cast<uint8_t*>(&quadCol)[2] = static_cast<uint8_t>(color >> 16);
    reinterpret_cast<uint8_t*>(&quadCol)[3] = static_cast<uint8_t>(color >> 24);
    DrawQuadIBase(quadPos, quadUv, quadCol, depth);

    if (entry->rtCount > 1) {
        if (m_depthTestEnable) {
            if (m_batchVertCount != NULL) {
                Flush2DBatch();
            }
            m_dsKey.flags &= ~1u;
            m_stateDirty |= 4u;
            m_depthTestEnable = false;
        }
        if (m_stencilEnable) {
            if (m_batchVertCount != NULL) {
                Flush2DBatch();
            }
            m_dsKey.flags &= ~0x20u;
            m_stateDirty |= 4u;
            m_stencilEnable = false;
        }
        for (int32_t i = 1; i < entry->rtCount; ++i) {
            m_d3dCtx->OMSetRenderTargets(1, reinterpret_cast<ID3D11RenderTargetView* const*>(&entry->rtSurfaces[i]->m_view), NULL);
            float qpos[4] = { 0.0f, 0.0f, static_cast<float>(vpW), static_cast<float>(vpH) };
            float quv[4] = { 0.0f, 0.0f, 1.0f, 1.0f };
            KtDrawQuadImpl(this, qpos, quv, quadCol, depth);
        }
        ApplyRenderTargets();
    }

    SetFixedPixelShader(savedFixedPs, savedPsOverride);
    if (m_depthTestEnable != savedDepthTest) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_dsKey.flags = (m_dsKey.flags & ~1u) | (savedDepthTest ? 1u : 0u);
        m_depthTestEnable = savedDepthTest;
        m_stateDirty |= 4u;
    }
    if (m_depthFunc != savedDepthFunc) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_dsKey.flags = (m_dsKey.flags & ~0x1cu) | ((savedDepthFunc & 7u) << 2);
        m_depthFunc = savedDepthFunc;
        m_stateDirty |= 4u;
    }
    if (m_depthWriteEnable != savedDepthWrite) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_dsKey.flags = (m_dsKey.flags & ~2u) | (savedDepthWrite ? 2u : 0u);
        m_depthWriteEnable = savedDepthWrite;
        m_stateDirty |= 4u;
    }
    if (m_stencilEnable != savedStencilEnable) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_dsKey.flags = (m_dsKey.flags & ~0x20u) | (savedStencilEnable ? 0x20u : 0u);
        m_stencilEnable = savedStencilEnable;
        m_stateDirty |= 4u;
    }
    SetStencilFront(savedStencilF0, savedStencilF1, savedStencilF2);
    SetStencilBack(savedStencilB0, savedStencilB1, savedStencilB2);
    if (m_stencilRef != savedStencilRef) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_dsKey.flags = (m_dsKey.flags & 0xffc03fffu) | ((savedStencilRef & 0xffu) << 14);
        m_stateDirty |= 4u;
        m_stencilRef = savedStencilRef;
    }
    SetAlphaTestEnable(savedAlphaTest);
    SetBlendEnable(0, savedBlend0);
    if (!wasIn2D) {
        End2DBatch();
        SetVertexShader(savedVS);
        SetPixelShader(savedPS);
        _mm_storeu_ps(reinterpret_cast<float*>(m_cbShadowBufs[0][0]), savedCb0);
        _mm_storeu_ps(reinterpret_cast<float*>(m_cbShadowBufs[4][0]), savedCb4);
    }
}

// FUNCTION: KTGL 0x1402cd870
void KtDx11ContextBase::CopyResourceBase(void* dst, void* src) {
    m_d3dCtx->CopyResource(
        reinterpret_cast<KtDx11StructuredBuffer*>(dst)->m_d3dBuf,
        reinterpret_cast<KtDx11StructuredBuffer*>(src)->m_d3dBuf);
}

// FUNCTION: KTGL 0x1402cd890
void KtDx11ContextBase::CopyRenderTargetBase(
    int32_t rtIdx, const KtRect* srcRect, KtDx11Surface* dstSurf, const KtRect* dstRect) {
    KtDx11RtStackEntry* top = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtDx11Surface* srcSurf = (top != NULL && rtIdx < top->rtCount) ? top->rtSurfaces[rtIdx] : NULL;
    if (m_batchVertCount != NULL) {
        Flush2DBatch();
    }
    KtRect defaultSrc;
    if (srcRect == NULL) {
        defaultSrc.x = 0;
        defaultSrc.y = 0;
        defaultSrc.w = static_cast<int32_t>(srcSurf->m_width);
        defaultSrc.h = static_cast<int32_t>(srcSurf->m_height);
        srcRect = &defaultSrc;
    }
    KtRect defaultDst;
    if (dstRect == NULL) {
        defaultDst.x = 0;
        defaultDst.y = 0;
        defaultDst.w = static_cast<int32_t>(dstSurf->m_width);
        defaultDst.h = static_cast<int32_t>(dstSurf->m_height);
        dstRect = &defaultDst;
    }
    int32_t srcW = srcRect->w - srcRect->x;
    int32_t srcH = srcRect->h - srcRect->y;
    int32_t dstW = dstRect->w - dstRect->x;
    int32_t dstH = dstRect->h - dstRect->y;
    int32_t srcSrgb = srcSurf->m_isSrgb;
    if (srcW == dstW && srcH == dstH && srcSurf->m_format == dstSurf->m_format && srcSrgb == dstSurf->m_isSrgb) {
        D3D11_BOX box;
        box.left = static_cast<UINT>(srcRect->x);
        box.top = static_cast<UINT>(srcRect->y);
        box.front = 0;
        box.right = static_cast<UINT>(srcRect->w);
        box.bottom = static_cast<UINT>(srcRect->h);
        box.back = 1;
        m_d3dCtx->CopySubresourceRegion(
            dstSurf->m_resource, dstSurf->m_subresource,
            static_cast<UINT>(dstRect->x), static_cast<UINT>(dstRect->y), 0,
            srcSurf->m_resource, srcSurf->m_subresource, &box);
        return;
    }

    if (srcSurf->m_copySrv != NULL && srcSurf->m_copySrvSrgb != srcSrgb) {
        srcSurf->m_copySrv->Release();
        srcSurf->m_copySrv = NULL;
    }
    if (srcSurf->m_copySrv == NULL) {
        D3D11_RENDER_TARGET_VIEW_DESC rtvDesc;
        reinterpret_cast<ID3D11RenderTargetView*>(srcSurf->m_view)->GetDesc(&rtvDesc);
        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
        memset(&srvDesc, 0, sizeof(srvDesc));
        uint8_t isArray = 0;
        srvDesc.Format = static_cast<DXGI_FORMAT>(g_ktglSrvFmtTable[srcSurf->m_format].fmt[srcSrgb]);
        switch (rtvDesc.ViewDimension) {
        case D3D11_RTV_DIMENSION_TEXTURE2D:
            srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            srvDesc.Texture2D.MostDetailedMip = rtvDesc.Texture2D.MipSlice;
            srvDesc.Texture2D.MipLevels = 1;
            break;
        case D3D11_RTV_DIMENSION_TEXTURE2DARRAY:
            srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
            srvDesc.Texture2DArray.MostDetailedMip = rtvDesc.Texture2DArray.MipSlice;
            srvDesc.Texture2DArray.MipLevels = 1;
            srvDesc.Texture2DArray.FirstArraySlice = rtvDesc.Texture2DArray.FirstArraySlice;
            srvDesc.Texture2DArray.ArraySize = 1;
            isArray = 1;
            break;
        default:
            return;
        }
        HRESULT hr = g_ktglDx11Device->m_d3dDevice->CreateShaderResourceView(srcSurf->m_resource, &srvDesc, &srcSurf->m_copySrv);
        if (FAILED(hr)) {
            KtDx11ErrorHandler* err = g_ktglDx11Device->m_errorHandler;
            if (err != NULL) {
                HRESULT localHr = hr;
                err->OnError(localHr);
            }
            return;
        }
        srcSurf->m_copySrvIsArray = isArray;
        srcSurf->m_copySrvSrgb = static_cast<uint8_t>(srcSrgb);
    }

    uint16_t filter = (srcW == dstW && srcH == dstH) ? 0u : 1u;
    KtDx11Texture tmpTex;
    tmpTex.m_samplerKey = 0;
    uint16_t* sk = reinterpret_cast<uint16_t*>(&tmpTex.m_samplerKey);
    sk[0] = static_cast<uint16_t>(((((filter & 3u) << 2) | (filter & 3u)) << 10) | 0x15u);
    sk[1] = static_cast<uint16_t>((sk[1] & 0xffb0u) | 0x30u);
    tmpTex.m_flags &= 0x7fffu;
    tmpTex.m_srv = srcSurf->m_copySrv;

    uint8_t wasIn2D = m_in2DBatch;
    KtDx11VertexShader* savedVS = NULL;
    KtDx11PixelShader* savedPS = NULL;
    if (wasIn2D) {
        End2DBatch();
    } else {
        savedVS = m_vertexShader;
        savedPS = m_pixelShader;
    }

    KtViewportDesc savedVp;
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    savedVp.x = cur->viewports[0].x;
    savedVp.y = cur->viewports[0].y;
    savedVp.w = cur->viewports[0].w;
    savedVp.h = cur->viewports[0].h;
    savedVp.minDepth = m_vpMinDepth[0];
    savedVp.maxDepth = m_vpMaxDepth[0];
    cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtRect savedScissor = cur->scissorRects[0];
    cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (dstSurf == NULL) {
        dstSurf = cur->rtSurfaces[0];
    }
    if (m_rtStackTop < m_rtStackCapacity - 1) {
        ++m_rtStackTop;
        KtDx11RtStackEntry* next = &m_rtStack[m_rtStackTop];
        next->rtCount = 1;
        next->rtSurfaces[0] = dstSurf;
        next->dsSurface = NULL;
        next->primarySurface = dstSurf;
        if (m_isDeferred) {
            next->scissorRects = reinterpret_cast<KtRect*>(dstSurf->m_clearParam1);
            next->viewports = reinterpret_cast<KtRect*>(dstSurf->m_clearParam0);
        } else {
            next->scissorRects = next->localScissors;
            next->viewports = next->localViewports;
        }
        next->vpCount = 1;
        ApplyRenderTargets();
        if (m_depthBiasEnable) {
            UpdateDepthBias();
            m_stateDirty |= 1u;
        }
        next->viewports[0].x = 0;
        next->viewports[0].y = 0;
        next->viewports[0].w = static_cast<int32_t>(next->primarySurface->m_width);
        next->viewports[0].h = static_cast<int32_t>(next->primarySurface->m_height);
        next->scissorRects[0] = next->viewports[0];
        next->vpCount = 1;
        ApplyViewports(1, next->viewports);
        ApplyScissorRects(next->vpCount, next->scissorRects);
        ClearTargets(0, 0, 1.0f, 0);

        __m128 savedCb0a = _mm_loadu_ps(reinterpret_cast<const float*>(m_cbShadowBufs[0][0]));
        __m128 savedCb0b = _mm_loadu_ps(reinterpret_cast<const float*>(m_cbShadowBufs[0][0] + 0x10));
        __m128 savedCb4 = _mm_loadu_ps(reinterpret_cast<const float*>(m_cbShadowBufs[4][0]));
        if (KtDx11ContextBase_Begin2DImpl(this)) {
            int32_t savedFixedPs = m_fixedPsMode;
            ID3D11ShaderResourceView* savedSrv0 = m_srvs[4][0];
            uint64_t savedSamp0 = m_samplerKeys[4][0];
            KtDx11VertexShader* saved2DVS = m_savedVertexShader;
            KtDx11PixelShader* saved2DPS = m_pixelShaderOverride;
            bool savedBlend0 = m_blendEnable[0];
            bool savedAlphaTest = m_alphaTestEnable;

            SetTexture(4, 0, &tmpTex);
            if (m_savedVertexShader != NULL) {
                m_savedVertexShader = NULL;
                if (m_in2DBatch) {
                    SetVertexShader(m_default2DVS);
                    KtDx11RtStackEntry* e = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
                    Update2DViewportConst(e->viewports);
                    uint32_t param = m_2dFactorCBParam;
                    uint32_t slot = param >> 28;
                    uint32_t off = param & 0xffffu;
                    *reinterpret_cast<KtFloat4*>(m_cbShadowBufs[0][slot] + off) = m_2dFactor;
                    m_cbDirtyMask[0] |= (1u << slot);
                }
            }
            if (srcSurf->m_copySrvIsArray) {
                SetFixedPixelShader(5, m_default2DPS[6]);
            } else {
                if (m_fixedPsMode != 3) {
                    if (m_batchVertCount != NULL) {
                        Flush2DBatch();
                    }
                    m_fixedPsMode = 3;
                }
                if (m_pixelShaderOverride != NULL) {
                    m_pixelShaderOverride = NULL;
                    m_default2DPS[5] = NULL;
                    if (m_in2DBatch) {
                        SetPixelShader(m_default2DPS[3]);
                    }
                }
            }
            if (m_blendEnable[0]) {
                if (m_batchVertCount != NULL) {
                    Flush2DBatch();
                }
                m_blendEnable[0] = false;
                ((uint8_t*)&m_bsKey.flags)[0] &= ~1;
                m_stateDirty |= 2u;
            }
            SetAlphaTestEnable(false);

            float invW = 1.0f / static_cast<float>(static_cast<int32_t>(srcSurf->m_width));
            float invH = 1.0f / static_cast<float>(static_cast<int32_t>(srcSurf->m_height));
            float uv[4];
            uv[0] = static_cast<float>(srcRect->x) * invW;
            uv[1] = static_cast<float>(srcRect->y) * invH;
            uv[2] = static_cast<float>(srcRect->w) * invW;
            uv[3] = static_cast<float>(srcRect->h) * invH;
            DrawQuadIBase(&dstRect->x, uv, KtColor(0xffffffffu), 0.0f);

            if (savedSrv0 != NULL) {
                tmpTex.m_samplerKey = savedSamp0;
                tmpTex.m_srv = savedSrv0;
                SetTexture(4, 0, &tmpTex);
            } else {
                SetTexture(4, 0, NULL);
            }
            SetSavedVertexShader(saved2DVS);
            SetFixedPixelShader(savedFixedPs, saved2DPS);
            SetBlendEnable(0, savedBlend0);
            SetAlphaTestEnable(savedAlphaTest);
            End2DBatch();
        }
        _mm_storeu_ps(reinterpret_cast<float*>(m_cbShadowBufs[0][0]), savedCb0a);
        _mm_storeu_ps(reinterpret_cast<float*>(m_cbShadowBufs[0][0] + 0x10), savedCb0b);
        _mm_storeu_ps(reinterpret_cast<float*>(m_cbShadowBufs[4][0]), savedCb4);
        PopRenderTargetImpl(1);
        SetViewport(&savedVp);
        KtDx11RtStackEntry* curAfter = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        curAfter->scissorRects[0] = savedScissor;
        ApplyScissorRects(curAfter->vpCount, curAfter->scissorRects);
    }

    if (wasIn2D) {
        KtDx11ContextBase_Begin2DImpl(this);
    } else {
        SetVertexShader(savedVS);
        SetPixelShader(savedPS);
    }
}

// FUNCTION: KTGL 0x1402ce330
void KtDx11ContextBase::CopyDepthTargetBase(
    const KtRect* srcRect, KtDx11Surface* dstSurf, const KtRect* dstRect) {
    KtDx11RtStackEntry* top = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtDx11Surface* srcSurf = (top != NULL) ? top->dsSurface : NULL;
    if (m_batchVertCount != NULL) {
        Flush2DBatch();
    }
    KtRect defaultSrc;
    if (srcRect == NULL) {
        defaultSrc.x = 0;
        defaultSrc.y = 0;
        defaultSrc.w = static_cast<int32_t>(srcSurf->m_width);
        defaultSrc.h = static_cast<int32_t>(srcSurf->m_height);
        srcRect = &defaultSrc;
    }
    KtRect defaultDst;
    if (dstRect == NULL) {
        defaultDst.x = 0;
        defaultDst.y = 0;
        defaultDst.w = static_cast<int32_t>(dstSurf->m_width);
        defaultDst.h = static_cast<int32_t>(dstSurf->m_height);
        dstRect = &defaultDst;
    }
    int32_t srcW = srcRect->w - srcRect->x;
    int32_t srcH = srcRect->h - srcRect->y;
    int32_t dstW = dstRect->w - dstRect->x;
    int32_t dstH = dstRect->h - dstRect->y;
    if (srcRect->x == 0 && srcW == static_cast<int32_t>(srcSurf->m_width) &&
        srcRect->y == 0 && srcH == static_cast<int32_t>(srcSurf->m_height) &&
        dstRect->x == 0 && dstW == static_cast<int32_t>(dstSurf->m_width) &&
        dstRect->y == 0 && dstH == static_cast<int32_t>(dstSurf->m_height) &&
        srcW == dstW && srcH == dstH && srcSurf->m_format == dstSurf->m_format) {
        m_d3dCtx->CopySubresourceRegion(
            dstSurf->m_resource, dstSurf->m_subresource, 0, 0, 0,
            srcSurf->m_resource, srcSurf->m_subresource, NULL);
        if (dstSurf->m_resolveTex != NULL) {
            m_d3dCtx->CopySubresourceRegion(
                dstSurf->m_resolveTex, dstSurf->m_subresource, 0, 0, 0,
                srcSurf->m_resource, srcSurf->m_subresource, NULL);
        }
        return;
    }

    if (srcSurf->m_copySrv == NULL) {
        D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc;
        reinterpret_cast<ID3D11DepthStencilView*>(srcSurf->m_view)->GetDesc(&dsvDesc);
        D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc;
        memset(&srvDesc, 0, sizeof(srvDesc));
        uint8_t isArray = 0;
        srvDesc.Format = static_cast<DXGI_FORMAT>(g_ktglSrvFmtTable[srcSurf->m_format].fmt[0]);
        switch (dsvDesc.ViewDimension) {
        case D3D11_DSV_DIMENSION_TEXTURE2D:
            srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
            srvDesc.Texture2D.MostDetailedMip = dsvDesc.Texture2D.MipSlice;
            srvDesc.Texture2D.MipLevels = 1;
            break;
        case D3D11_DSV_DIMENSION_TEXTURE2DARRAY:
            srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2DARRAY;
            srvDesc.Texture2DArray.MostDetailedMip = dsvDesc.Texture2DArray.MipSlice;
            srvDesc.Texture2DArray.MipLevels = 1;
            srvDesc.Texture2DArray.FirstArraySlice = dsvDesc.Texture2DArray.FirstArraySlice;
            srvDesc.Texture2DArray.ArraySize = 1;
            isArray = 1;
            break;
        default:
            return;
        }
        HRESULT hr = g_ktglDx11Device->m_d3dDevice->CreateShaderResourceView(srcSurf->m_resource, &srvDesc, &srcSurf->m_copySrv);
        if (FAILED(hr)) {
            KtDx11ErrorHandler* err = g_ktglDx11Device->m_errorHandler;
            if (err != NULL) {
                HRESULT localHr = hr;
                err->OnError(localHr);
            }
            return;
        }
        srcSurf->m_copySrvIsArray = isArray;
        srcSurf->m_copySrvSrgb = 0;
    }

    uint16_t filter = (srcW == dstW && srcH == dstH) ? 0u : 1u;
    KtDx11Texture tmpTex;
    tmpTex.m_samplerKey = 0;
    uint16_t* sk = reinterpret_cast<uint16_t*>(&tmpTex.m_samplerKey);
    sk[0] = static_cast<uint16_t>(((((filter & 3u) << 2) | (filter & 3u)) << 10) | 0x15u);
    sk[1] = static_cast<uint16_t>((sk[1] & 0xffb0u) | 0x30u);
    tmpTex.m_flags &= 0x7fffu;
    tmpTex.m_srv = srcSurf->m_copySrv;

    uint8_t wasIn2D = m_in2DBatch;
    KtDx11VertexShader* savedVS = NULL;
    KtDx11PixelShader* savedPS = NULL;
    if (wasIn2D) {
        End2DBatch();
    } else {
        savedVS = m_vertexShader;
        savedPS = m_pixelShader;
    }

    KtDx11RtStackEntry* tmpEntry = PushRenderTarget(NULL, srcSurf, 0);
    if (tmpEntry != NULL) {
        ApplyRenderTargets();
        if (m_depthBiasEnable) {
            UpdateDepthBias();
            m_stateDirty |= 1u;
        }
        ApplyViewports(tmpEntry->vpCount, tmpEntry->viewports);
        ApplyScissorRects(tmpEntry->vpCount, tmpEntry->scissorRects);
        ClearTargets(0, 0, 1.0f, 0);
    }
    PopRenderTargetImpl(0x40000000u);

    KtViewportDesc savedVp;
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    savedVp.x = cur->viewports[0].x;
    savedVp.y = cur->viewports[0].y;
    savedVp.w = cur->viewports[0].w;
    savedVp.h = cur->viewports[0].h;
    savedVp.minDepth = m_vpMinDepth[0];
    savedVp.maxDepth = m_vpMaxDepth[0];
    cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtRect savedScissor = cur->scissorRects[0];
    cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (dstSurf == NULL) {
        dstSurf = cur->dsSurface;
    }
    KtDx11RtStackEntry* next = PushRenderTarget(NULL, dstSurf, 0);
    if (next != NULL) {
        ApplyRenderTargets();
        if (m_depthBiasEnable) {
            UpdateDepthBias();
            m_stateDirty |= 1u;
        }
        next->viewports[0].x = 0;
        next->viewports[0].y = 0;
        next->viewports[0].w = static_cast<int32_t>(next->primarySurface->m_width);
        next->viewports[0].h = static_cast<int32_t>(next->primarySurface->m_height);
        next->scissorRects[0] = next->viewports[0];
        next->vpCount = 1;
        ApplyViewports(1, next->viewports);
        ApplyScissorRects(next->vpCount, next->scissorRects);
        ClearTargets(0, 0, 1.0f, 0);

        __m128 savedCb0a = _mm_loadu_ps(reinterpret_cast<const float*>(m_cbShadowBufs[0][0]));
        __m128 savedCb0b = _mm_loadu_ps(reinterpret_cast<const float*>(m_cbShadowBufs[0][0] + 0x10));
        __m128 savedCb4 = _mm_loadu_ps(reinterpret_cast<const float*>(m_cbShadowBufs[4][0]));
        if (KtDx11ContextBase_Begin2DImpl(this)) {
            KtDx11PixelShader* saved2DPS = m_pixelShaderOverride;
            ID3D11ShaderResourceView* savedSrv0 = m_srvs[4][0];
            uint64_t savedSamp0 = m_samplerKeys[4][0];
            KtDx11VertexShader* saved2DVS = m_savedVertexShader;
            int32_t savedFixedPs = m_fixedPsMode;
            bool savedDepthWrite = m_depthWriteEnable;
            uint32_t savedDepthFunc = m_depthFunc;

            SetTexture(4, 0, &tmpTex);
            if (m_savedVertexShader != NULL) {
                m_savedVertexShader = NULL;
                if (m_in2DBatch) {
                    SetVertexShader(m_default2DVS);
                    KtDx11RtStackEntry* e = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
                    Update2DViewportConst(e->viewports);
                    uint32_t param = m_2dFactorCBParam;
                    uint32_t slot = param >> 28;
                    uint32_t off = param & 0xffffu;
                    *reinterpret_cast<KtFloat4*>(m_cbShadowBufs[0][slot] + off) = m_2dFactor;
                    m_cbDirtyMask[0] |= (1u << slot);
                }
            }
            SetFixedPixelShader(5, srcSurf->m_copySrvIsArray ? m_default2DPS[8] : m_default2DPS[7]);
            if (!m_depthTestEnable) {
                if (m_batchVertCount != NULL) {
                    Flush2DBatch();
                }
                m_dsKey.flags |= 1u;
                m_stateDirty |= 4u;
                m_depthTestEnable = true;
            }
            if (!m_depthWriteEnable) {
                if (m_batchVertCount != NULL) {
                    Flush2DBatch();
                }
                m_dsKey.flags |= 2u;
                m_stateDirty |= 4u;
                m_depthWriteEnable = true;
            }
            if (m_depthFunc != 7u) {
                if (m_batchVertCount != NULL) {
                    Flush2DBatch();
                }
                m_dsKey.flags |= 0x1cu;
                m_stateDirty |= 4u;
                m_depthFunc = 7u;
            }

            float invW = 1.0f / static_cast<float>(static_cast<int32_t>(srcSurf->m_width));
            float invH = 1.0f / static_cast<float>(static_cast<int32_t>(srcSurf->m_height));
            float uv[4];
            uv[0] = static_cast<float>(srcRect->x) * invW;
            uv[1] = static_cast<float>(srcRect->y) * invH;
            uv[2] = static_cast<float>(srcRect->w) * invW;
            uv[3] = static_cast<float>(srcRect->h) * invH;
            DrawQuadIBase(&dstRect->x, uv, KtColor(0xffffffffu), 0.0f);

            if (savedSrv0 != NULL) {
                tmpTex.m_samplerKey = savedSamp0;
                tmpTex.m_srv = savedSrv0;
                SetTexture(4, 0, &tmpTex);
            } else {
                SetTexture(4, 0, NULL);
            }
            SetSavedVertexShader(saved2DVS);
            SetFixedPixelShader(savedFixedPs, saved2DPS);
            SetDepthWriteEnable(savedDepthWrite);
            SetDepthFunc(savedDepthFunc);
            End2DBatch();
        }
        _mm_storeu_ps(reinterpret_cast<float*>(m_cbShadowBufs[0][0]), savedCb0a);
        _mm_storeu_ps(reinterpret_cast<float*>(m_cbShadowBufs[0][0] + 0x10), savedCb0b);
        _mm_storeu_ps(reinterpret_cast<float*>(m_cbShadowBufs[4][0]), savedCb4);
        PopRenderTargetImpl(0x40000000u);
        SetViewport(&savedVp);
        KtDx11RtStackEntry* curAfter = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        curAfter->scissorRects[0] = savedScissor;
        ApplyScissorRects(curAfter->vpCount, curAfter->scissorRects);
    }

    if (wasIn2D) {
        KtDx11ContextBase_Begin2DImpl(this);
    } else {
        SetVertexShader(savedVS);
        SetPixelShader(savedPS);
    }
}

// ============================================================================
// Part 1B: B-Tree State Map Cache (24 template funcs + 4 GetOrCreate wrappers)
// Exact struct & symbol compatibility with ktgl_fs.cpp (0x1402c9c10..0x1402ca2b0)
// ============================================================================

struct KtDx11StateEntry16 {
    IUnknown* obj;
    uint64_t key;
};
static_assert(sizeof(KtDx11StateEntry16) == 0x10, "KtDx11StateEntry16 size");

struct KtDx11BlendMapKey {
    union {
        uint64_t raw;
        struct {
            uint32_t colorMask;
            uint32_t flags;
        };
    };
    const uint32_t* rtFuncsPtr;
};

struct KtDx11StateEntry24 {
    IUnknown* obj;
    KtDx11BlendMapKey key;
};
static_assert(sizeof(KtDx11StateEntry24) == 0x18, "KtDx11StateEntry24 size");

struct KtDx11StateNode16 {
    KtDx11StateEntry16 entries[18];         // +0x000
    KtDx11StateNode16* children[19];        // +0x120
    uint32_t count;                         // +0x1B8
    uint32_t pad_1BC;                       // +0x1BC
};
static_assert(sizeof(KtDx11StateNode16) == 0x1C0, "KtDx11StateNode16 size");

struct KtDx11StateNode24 {
    KtDx11StateEntry24 entries[18];         // +0x000
    KtDx11StateNode24* children[19];        // +0x1B0
    uint32_t count;                         // +0x248
    uint32_t pad_24C;                       // +0x24C
};
static_assert(sizeof(KtDx11StateNode24) == 0x250, "KtDx11StateNode24 size");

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

struct KtDx11BTreeBlockHdr {
    void* mem;
    KtDx11BTreeBlockHdr* next;
};

struct KtDx11StateMapLayout16 {
    KtDx11StateNode16* root;                // +0x00
    KtDx11StateNode16* freeList;            // +0x08
    KtDx11BTreeBlockHdr* blockList;         // +0x10
    KtDx11Allocator* allocator;             // +0x18
    uint32_t totalNodes;                    // +0x20
    uint32_t freeCount;                     // +0x24
    uint32_t count;                         // +0x28
    uint32_t pad_2C;                        // +0x2C
};

struct KtDx11StateMapLayout24 {
    KtDx11StateNode24* root;                // +0x00
    KtDx11StateNode24* freeList;            // +0x08
    KtDx11BTreeBlockHdr* blockList;         // +0x10
    KtDx11Allocator* allocator;             // +0x18
    uint32_t totalNodes;                    // +0x20
    uint32_t freeCount;                     // +0x24
    uint32_t count;                         // +0x28
    uint32_t pad_2C;                        // +0x2C
};

template <typename EntryT>
struct KtDx11BTreeFindCtx {
    const EntryT* key;
};

template <typename EntryT, typename MapT>
struct KtDx11BTreeInsertCtx {
    const EntryT* key;
    MapT* map;
    uint32_t inserted;
    uint32_t pad;
    EntryT* existing;
};

// Clear helpers defined in ktgl_fs.cpp
void KtDx11ContextBase_ClearSamplerMap(KtDx11ContextBase* ctx, KtDx11StateMapLayout16* map); // 0x1402c9c10
void KtDx11ContextBase_ClearRsMap(KtDx11ContextBase* ctx, KtDx11StateMapLayout24* map);      // 0x1402c9e40 (Blend)
void KtDx11ContextBase_ClearBsMap(KtDx11ContextBase* ctx, KtDx11StateMapLayout16* map);      // 0x1402ca080 (DS)
void KtDx11ContextBase_ClearDsMap(KtDx11ContextBase* ctx, KtDx11StateMapLayout16* map);      // 0x1402ca2b0 (RS)

static __forceinline bool KtLessEntry16(const KtDx11StateEntry16& a, const KtDx11StateEntry16& b) {
    return a.key < b.key;
}

static __forceinline bool KtEqualEntry16(const KtDx11StateEntry16& a, const KtDx11StateEntry16& b) {
    return a.key == b.key;
}

static __forceinline bool KtGreaterEntry16(const KtDx11StateEntry16& a, const KtDx11StateEntry16& b) {
    return a.key > b.key;
}

static __forceinline intptr_t KtCompareEntry24(const KtDx11StateEntry24& a, const KtDx11StateEntry24& b) {
    if (a.key.raw != b.key.raw) {
        int32_t r = (a.key.raw > b.key.raw) ? 1 : ((a.key.raw < b.key.raw) ? -1 : 0);
        return static_cast<intptr_t>(r);
    }
    if ((a.key.flags & 0x40000000u) != 0) {
        const uint32_t* pa = a.key.rtFuncsPtr;
        const uint32_t* pb = b.key.rtFuncsPtr;
        int32_t diff = 0;
        for (uint32_t i = 0; i < 7; ++i) {
            diff = static_cast<int32_t>(pa[i] - pb[i]);
            if (diff != 0) {
                break;
            }
        }
        return static_cast<intptr_t>(diff);
    }
    return 0;
}

static __forceinline bool KtLessEntry24(const KtDx11StateEntry24& a, const KtDx11StateEntry24& b) {
    return KtCompareEntry24(a, b) < 0;
}

static __forceinline bool KtEqualEntry24(const KtDx11StateEntry24& a, const KtDx11StateEntry24& b) {
    return KtCompareEntry24(a, b) == 0;
}

static __forceinline bool KtGreaterEntry24(const KtDx11StateEntry24& a, const KtDx11StateEntry24& b) {
    return KtCompareEntry24(a, b) > 0;
}

static __forceinline void KtDx11StateNode16_InsertFront(KtDx11StateNode16* node, KtDx11StateNode16* child,
                                                       const KtDx11StateEntry16* entry) {
    node->children[node->count + 1] = node->children[node->count];
    for (uint32_t i = node->count; i != 0; --i) {
        node->entries[i] = node->entries[i - 1];
        node->children[i] = node->children[i - 1];
    }
    ++node->count;
    node->entries[0] = *entry;
    node->children[0] = child;
}

// Out-of-line copy of the same node helper for the 24-byte map (defined in ktgl_fs.cpp, 0x1402cafd0).
void KtDx11StateNode24_InsertFront(KtDx11StateNode24* node, KtDx11StateNode24* child, const KtDx11StateEntry24* entry);

template <typename NodeT, typename CollectT, bool (*SelfFn)(NodeT*, CollectT*, uint32_t)>
static __forceinline bool KtBTree_CollectImpl(NodeT* node, CollectT* col, uint32_t idx) {
    while (true) {
        for (; idx < node->count; ++idx) {
            if (node->children[idx] != NULL) {
                if (SelfFn(node->children[idx], col, 0)) {
                    return true;
                }
            }
            col->buf[col->count] = node->entries[idx];
            ++col->count;
            if (col->count >= col->cap) {
                return true;
            }
        }
        node = node->children[node->count];
        if (node == NULL) {
            return false;
        }
        idx = 0;
    }
}

template <typename NodeT, typename MapT>
static __forceinline bool KtBTree_AllocBlockImpl(MapT* map, uint32_t maxEntries, size_t extraBytes, void** outExtra) {
    uint32_t nodeCount = (maxEntries + 8u) / 9u + 4u;
    size_t allocSize = (extraBytes + sizeof(KtDx11BTreeBlockHdr)) + static_cast<size_t>(nodeCount) * sizeof(NodeT);
    void* mem = map->allocator->Alloc2(allocSize, KtAllocHint(1, NULL));
    if (mem == NULL) {
        return false;
    }
    uint32_t linkCount = nodeCount - 1u;
    NodeT* head = reinterpret_cast<NodeT*>(mem);
    NodeT* cur = head;
    for (uint32_t i = 0; i < linkCount; ++i) {
        cur->children[0] = cur + 1;
        cur = cur + 1;
    }
    cur->children[0] = map->freeList;
    map->freeList = head;
    KtDx11BTreeBlockHdr* hdr = reinterpret_cast<KtDx11BTreeBlockHdr*>(cur + 1);
    hdr->mem = head;
    hdr->next = map->blockList;
    map->blockList = hdr;
    if (extraBytes != 0 && outExtra != NULL) {
        *outExtra = hdr + 1;
    }
    map->totalNodes += nodeCount;
    map->freeCount += nodeCount;
    return true;
}

template <typename NodeT, typename MapT, bool (*AllocBlockFn)(MapT*, uint32_t, size_t, void**)>
static __forceinline bool KtBTree_InitImpl(
    MapT* map, KtDx11Allocator* alloc, uint32_t maxEntries, size_t extraBytes, void** outExtra) {
    KtDx11BTreeBlockHdr* blk = map->blockList;
    if (blk != NULL) {
        while (blk != NULL) {
            KtDx11BTreeBlockHdr* next = blk->next;
            map->allocator->Free(blk->mem);
            blk = next;
        }
        map->blockList = NULL;
        map->freeList = NULL;
        map->allocator = NULL;
        map->totalNodes = 0;
        map->freeCount = 0;
        map->root = NULL;
        map->count = 0;
    }
    map->allocator = alloc;
    if (!AllocBlockFn(map, maxEntries, extraBytes, outExtra)) {
        return false;
    }
    NodeT* root = map->freeList;
    map->freeList = root->children[0];
    root->children[0] = NULL;
    --map->freeCount;
    map->root = root;
    return true;
}

template <typename NodeT, typename EntryT,
          bool (*LessFn)(const EntryT&, const EntryT&),
          bool (*EqualFn)(const EntryT&, const EntryT&)>
static __forceinline EntryT* KtBTree_FindImpl(NodeT* node, KtDx11BTreeFindCtx<EntryT>* ctx) {
    while (true) {
        uint32_t n = node->count;
        for (uint32_t i = 0; i < n; ++i) {
            if (LessFn(*ctx->key, node->entries[i])) {
                node = node->children[i];
                goto next_node;
            }
            if (EqualFn(*ctx->key, node->entries[i])) {
                return &node->entries[i];
            }
        }
        node = node->children[n];
    next_node:
        if (node == NULL) {
            return NULL;
        }
    }
}

template <typename NodeT, typename EntryT,
          bool (*LessFn)(const EntryT&, const EntryT&),
          bool (*EqualFn)(const EntryT&, const EntryT&),
          EntryT* (*RecurFn)(NodeT*, KtDx11BTreeFindCtx<EntryT>*)>
static __forceinline EntryT* KtBTree_FindRootInline(NodeT* node, KtDx11BTreeFindCtx<EntryT>* ctx) {
    uint32_t n = node->count;
    for (uint32_t i = 0; i < n; ++i) {
        if (LessFn(*ctx->key, node->entries[i])) {
            NodeT* child = node->children[i];
            return (child != NULL) ? RecurFn(child, ctx) : NULL;
        }
        if (EqualFn(*ctx->key, node->entries[i])) {
            return &node->entries[i];
        }
    }
    NodeT* child = node->children[n];
    return (child != NULL) ? RecurFn(child, ctx) : NULL;
}

template <typename NodeT, typename EntryT, typename MapT,
          bool (*LessFn)(const EntryT&, const EntryT&),
          bool (*EqualFn)(const EntryT&, const EntryT&),
          bool (*GreaterFn)(const EntryT&, const EntryT&),
          bool (*SelfFn)(NodeT*, KtDx11BTreeInsertCtx<EntryT, MapT>*)>
static __forceinline bool KtBTree_InsertImpl(NodeT* node, KtDx11BTreeInsertCtx<EntryT, MapT>* ctx) {
    uint32_t i = 0;
    uint32_t n = node->count;
    for (; i < n; ++i) {
        if (LessFn(*ctx->key, node->entries[i])) {
            break;
        }
        if (EqualFn(*ctx->key, node->entries[i])) {
            ctx->existing = &node->entries[i];
            return true;
        }
    }
    NodeT* child = node->children[i];
    if (child != NULL) {
        if (SelfFn(child, ctx)) {
            return true;
        }
    } else {
        const EntryT* key = ctx->key;
        MapT* map = ctx->map;
        child = map->freeList;
        map->freeList = child->children[0];
        child->children[0] = NULL;
        --map->freeCount;
        child->entries[0] = *key;
        child->count = 1;
        ctx->inserted = 1;
    }

    if (node->count < 18u) {
        int32_t j = static_cast<int32_t>(node->count);
        node->count = static_cast<uint32_t>(j + 1);
        node->children[j + 1] = node->children[j];
        --j;
        while (j >= 0 && GreaterFn(node->entries[j], child->entries[0])) {
            node->entries[j + 1] = node->entries[j];
            node->children[j + 1] = node->children[j];
            --j;
        }
        ++j;
        node->entries[j] = child->entries[0];
        node->children[j] = child->children[0];
        node->children[j + 1] = child->children[1];

        MapT* map = ctx->map;
        child->children[1] = NULL;
        child->count = 0;
        child->children[0] = map->freeList;
        ++map->freeCount;
        map->freeList = child;
        return true;
    }

    EntryT insEntry = child->entries[0];
    NodeT* insLeft = child->children[0];
    NodeT* insRight = child->children[1];

    MapT* map = ctx->map;
    NodeT* left = map->freeList;
    map->freeList = left->children[0];
    left->children[0] = NULL;
    --map->freeCount;

    for (uint32_t k = 0; k < 9u; ++k) {
        if (k < i) {
            left->entries[k] = node->entries[k];
            left->children[k] = node->children[k];
            node->children[k] = NULL;
        } else if (k > i) {
            left->entries[k] = node->entries[k - 1];
            left->children[k + 1] = node->children[k];
            node->children[k] = NULL;
        }
    }
    for (uint32_t k = 0; k < 9u; ++k) {
        uint32_t s = k + 10u;
        if (s < i) {
            child->entries[k] = node->entries[s];
            child->children[k] = node->children[s];
            node->children[s] = NULL;
        } else if (s > i) {
            child->entries[k] = node->entries[s - 1];
            child->children[k + 1] = node->children[s];
            node->children[s] = NULL;
        }
    }

    if (i < 9u) {
        left->entries[i] = insEntry;
        left->children[i] = insLeft;
        left->children[i + 1] = insRight;
        node->entries[0] = node->entries[8];
        child->children[0] = node->children[9];
        node->children[9] = NULL;
        node->children[i] = NULL;
    } else if (i > 9u) {
        NodeT** slot = &node->children[i];
        i -= 10u;
        child->entries[i] = insEntry;
        child->children[i] = insLeft;
        child->children[i + 1u] = insRight;
        node->entries[0] = node->entries[9];
        left->children[9] = node->children[9];
        node->children[9] = NULL;
        *slot = NULL;
    } else {
        node->entries[0] = insEntry;
        left->children[9] = insLeft;
        child->children[0] = insRight;
        node->children[9] = NULL;
    }

    node->children[0] = left;
    node->children[1] = child;
    left->count = 9;
    child->count = 9;
    node->count = 1;
    return false;
}

template <typename NodeT, typename EntryT, typename MapT,
          bool (*LessFn)(const EntryT&, const EntryT&),
          bool (*EqualFn)(const EntryT&, const EntryT&),
          void (*InsertFrontFn)(NodeT*, NodeT*, const EntryT*),
          bool (*SelfFn)(NodeT*, void*, KtDx11StateEraseCtx*)>
static __forceinline bool KtBTree_EraseImpl(NodeT* node, void* entryPtr, KtDx11StateEraseCtx* ctx) {
    const EntryT* entry = reinterpret_cast<const EntryT*>(entryPtr);
    uint32_t i = 0;
    uint32_t n = node->count;
    for (; i < n; ++i) {
        if (LessFn(*entry, node->entries[i])) {
            NodeT* child = node->children[i];
            if (child == NULL) {
                return false;
            }
            if (SelfFn(child, entryPtr, ctx)) {
                return true;
            }
            goto rebalance;
        }
        if (EqualFn(*entry, node->entries[i])) {
            if (node->children[0] != NULL) {
                NodeT* rightChild = node->children[i + 1];
                NodeT* succ = rightChild;
                while (succ->children[0] != NULL) {
                    succ = succ->children[0];
                }
                node->entries[i] = succ->entries[0];
                if (SelfFn(rightChild, &node->entries[i], ctx)) {
                    return true;
                }
                ++i;
                goto rebalance;
            } else {
                --node->count;
                for (uint32_t j = i; j < node->count; ++j) {
                    node->entries[j] = node->entries[j + 1];
                    node->children[j + 1] = node->children[j + 2];
                }
                ctx->erased = 1;
                return node->count >= 9u;
            }
        }
    }
    if (node->children[n] == NULL) {
        return true;
    }
    if (SelfFn(node->children[n], entryPtr, ctx)) {
        return true;
    }

rebalance:
    int32_t leftDonor = -1;
    for (uint32_t d = i; d != 0; --d) {
        if (node->children[d - 1]->count > 9u) {
            leftDonor = static_cast<int32_t>(d - 1);
            break;
        }
    }
    int32_t rightDonor = -1;
    for (uint32_t d = i; d < node->count; ++d) {
        if (node->children[d + 1]->count > 9u) {
            rightDonor = static_cast<int32_t>(d + 1);
            break;
        }
    }

    uint32_t distLeft = i - static_cast<uint32_t>(leftDonor);
    uint32_t distRight = static_cast<uint32_t>(rightDonor) - i;
    if (leftDonor != -1 && (rightDonor == -1 || distLeft < distRight)) {
        while (i > static_cast<uint32_t>(leftDonor)) {
            InsertFrontFn(node->children[i], node->children[i - 1]->children[node->children[i - 1]->count],
                          &node->entries[i - 1]);
            NodeT* src = node->children[i - 1];
            src->children[src->count] = NULL;
            --src->count;
            node->entries[i - 1] = src->entries[src->count];
            --i;
        }
        return true;
    }
    if (rightDonor != -1 && (leftDonor == -1 || distLeft >= distRight)) {
        while (i < static_cast<uint32_t>(rightDonor)) {
            NodeT* dst = node->children[i];
            NodeT* movedChild = node->children[i + 1]->children[0];
            dst->entries[dst->count] = node->entries[i];
            ++dst->count;
            dst->children[dst->count] = movedChild;
            NodeT* src = node->children[i + 1];
            node->entries[i] = src->entries[0];
            for (uint32_t k = 1; k < src->count; ++k) {
                src->entries[k - 1] = src->entries[k];
                src->children[k - 1] = src->children[k];
            }
            src->children[src->count - 1] = src->children[src->count];
            src->children[src->count] = NULL;
            --src->count;
            ++i;
        }
        return true;
    }

    if (i == node->count) {
        i = node->count - 1;
    }
    uint32_t base = node->children[i]->count;
    node->children[i]->entries[base] = node->entries[i];
    --node->count;
    uint32_t rcount = node->children[i + 1]->count;
    for (uint32_t k = 0; k < rcount; ++k) {
        node->children[i]->entries[base + 1 + k] = node->children[i + 1]->entries[k];
        node->children[i]->children[base + 1 + k] = node->children[i + 1]->children[k];
        node->children[i + 1]->children[k] = NULL;
    }
    node->children[i]->children[18] = node->children[i + 1]->children[rcount];
    node->children[i + 1]->children[rcount] = NULL;
    node->children[i]->count = 18;

    MapT* map = reinterpret_cast<MapT*>(ctx->map);
    NodeT* right = node->children[i + 1];
    right->children[1] = NULL;
    right->count = 0;
    right->children[0] = map->freeList;
    ++map->freeCount;
    map->freeList = right;

    for (; i < node->count; ++i) {
        node->entries[i] = node->entries[i + 1];
        node->children[i + 1] = node->children[i + 2];
    }
    node->children[node->count + 1] = NULL;
    return node->count >= 9u;
}

// FUNCTION: KTGL 0x1402cee50
bool KtDx11BTree16_CollectA(KtDx11StateNode16* node, KtDx11StateCollect16* col, uint32_t idx) {
    return KtBTree_CollectImpl<KtDx11StateNode16, KtDx11StateCollect16, KtDx11BTree16_CollectA>(node, col, idx);
}

// FUNCTION: KTGL 0x1402cef30
bool KtDx11BTree24_Collect(KtDx11StateNode24* node, KtDx11StateCollect24* col, uint32_t idx) {
    return KtBTree_CollectImpl<KtDx11StateNode24, KtDx11StateCollect24, KtDx11BTree24_Collect>(node, col, idx);
}

// FUNCTION: KTGL 0x1402cf020
bool KtDx11BTree16_CollectB(KtDx11StateNode16* node, KtDx11StateCollect16* col, uint32_t idx) {
    return KtBTree_CollectImpl<KtDx11StateNode16, KtDx11StateCollect16, KtDx11BTree16_CollectB>(node, col, idx);
}

// FUNCTION: KTGL 0x1402cf100
bool KtDx11BTree16_CollectC(KtDx11StateNode16* node, KtDx11StateCollect16* col, uint32_t idx) {
    return KtBTree_CollectImpl<KtDx11StateNode16, KtDx11StateCollect16, KtDx11BTree16_CollectC>(node, col, idx);
}

// FUNCTION: KTGL 0x1402cf510
bool KtDx11BTree16_EraseA(KtDx11StateNode16* node, void* entry, KtDx11StateEraseCtx* ctx) {
    return KtBTree_EraseImpl<KtDx11StateNode16, KtDx11StateEntry16, KtDx11StateMapLayout16, KtLessEntry16, KtEqualEntry16, KtDx11StateNode16_InsertFront, KtDx11BTree16_EraseA>(node, entry, ctx);
}

// FUNCTION: KTGL 0x1402cfc50
bool KtDx11BTree24_Erase(KtDx11StateNode24* node, void* entry, KtDx11StateEraseCtx* ctx) {
    return KtBTree_EraseImpl<KtDx11StateNode24, KtDx11StateEntry24, KtDx11StateMapLayout24, KtLessEntry24, KtEqualEntry24, KtDx11StateNode24_InsertFront, KtDx11BTree24_Erase>(node, entry, ctx);
}

// FUNCTION: KTGL 0x1402d04f0
bool KtDx11BTree16_EraseB(KtDx11StateNode16* node, void* entry, KtDx11StateEraseCtx* ctx) {
    return KtBTree_EraseImpl<KtDx11StateNode16, KtDx11StateEntry16, KtDx11StateMapLayout16, KtLessEntry16, KtEqualEntry16, KtDx11StateNode16_InsertFront, KtDx11BTree16_EraseB>(node, entry, ctx);
}

// FUNCTION: KTGL 0x1402d0c30
bool KtDx11BTree16_EraseC(KtDx11StateNode16* node, void* entry, KtDx11StateEraseCtx* ctx) {
    return KtBTree_EraseImpl<KtDx11StateNode16, KtDx11StateEntry16, KtDx11StateMapLayout16, KtLessEntry16, KtEqualEntry16, KtDx11StateNode16_InsertFront, KtDx11BTree16_EraseC>(node, entry, ctx);
}

// FUNCTION: KTGL 0x1402d3830
bool KtDx11BTree16_AllocBlockA(KtDx11StateMapLayout16* map, uint32_t maxEntries, size_t extraBytes, void** outExtra) {
    return KtBTree_AllocBlockImpl<KtDx11StateNode16, KtDx11StateMapLayout16>(map, maxEntries, extraBytes, outExtra);
}

// FUNCTION: KTGL 0x1402d3940
bool KtDx11BTree24_AllocBlock(KtDx11StateMapLayout24* map, uint32_t maxEntries, size_t extraBytes, void** outExtra) {
    return KtBTree_AllocBlockImpl<KtDx11StateNode24, KtDx11StateMapLayout24>(map, maxEntries, extraBytes, outExtra);
}

// FUNCTION: KTGL 0x1402d3a50
bool KtDx11BTree16_AllocBlockB(KtDx11StateMapLayout16* map, uint32_t maxEntries, size_t extraBytes, void** outExtra) {
    return KtBTree_AllocBlockImpl<KtDx11StateNode16, KtDx11StateMapLayout16>(map, maxEntries, extraBytes, outExtra);
}

// FUNCTION: KTGL 0x1402d3b60
bool KtDx11BTree16_AllocBlockC(KtDx11StateMapLayout16* map, uint32_t maxEntries, size_t extraBytes, void** outExtra) {
    return KtBTree_AllocBlockImpl<KtDx11StateNode16, KtDx11StateMapLayout16>(map, maxEntries, extraBytes, outExtra);
}

// FUNCTION: KTGL 0x1402d49c0
bool KtDx11BTree16_InitA(KtDx11StateMapLayout16* map, KtDx11Allocator* alloc, uint32_t maxEntries, size_t extraBytes, void** outExtra) {
    return KtBTree_InitImpl<KtDx11StateNode16, KtDx11StateMapLayout16, KtDx11BTree16_AllocBlockA>(map, alloc, maxEntries, extraBytes, outExtra);
}

// FUNCTION: KTGL 0x1402d4ac0
bool KtDx11BTree24_Init(KtDx11StateMapLayout24* map, KtDx11Allocator* alloc, uint32_t maxEntries, size_t extraBytes, void** outExtra) {
    return KtBTree_InitImpl<KtDx11StateNode24, KtDx11StateMapLayout24, KtDx11BTree24_AllocBlock>(map, alloc, maxEntries, extraBytes, outExtra);
}

// FUNCTION: KTGL 0x1402d4bc0
bool KtDx11BTree16_InitB(KtDx11StateMapLayout16* map, KtDx11Allocator* alloc, uint32_t maxEntries, size_t extraBytes, void** outExtra) {
    return KtBTree_InitImpl<KtDx11StateNode16, KtDx11StateMapLayout16, KtDx11BTree16_AllocBlockB>(map, alloc, maxEntries, extraBytes, outExtra);
}

// FUNCTION: KTGL 0x1402d4cc0
bool KtDx11BTree16_InitC(KtDx11StateMapLayout16* map, KtDx11Allocator* alloc, uint32_t maxEntries, size_t extraBytes, void** outExtra) {
    return KtBTree_InitImpl<KtDx11StateNode16, KtDx11StateMapLayout16, KtDx11BTree16_AllocBlockC>(map, alloc, maxEntries, extraBytes, outExtra);
}

// FUNCTION: KTGL 0x1402d4f30
bool KtDx11BTree16_InsertA(KtDx11StateNode16* node, KtDx11BTreeInsertCtx<KtDx11StateEntry16, KtDx11StateMapLayout16>* ctx) {
    return KtBTree_InsertImpl<KtDx11StateNode16, KtDx11StateEntry16, KtDx11StateMapLayout16, KtLessEntry16, KtEqualEntry16, KtGreaterEntry16, KtDx11BTree16_InsertA>(node, ctx);
}

// FUNCTION: KTGL 0x1402d5400
bool KtDx11BTree24_Insert(KtDx11StateNode24* node, KtDx11BTreeInsertCtx<KtDx11StateEntry24, KtDx11StateMapLayout24>* ctx) {
    return KtBTree_InsertImpl<KtDx11StateNode24, KtDx11StateEntry24, KtDx11StateMapLayout24, KtLessEntry24, KtEqualEntry24, KtGreaterEntry24, KtDx11BTree24_Insert>(node, ctx);
}

// FUNCTION: KTGL 0x1402d5ad0
bool KtDx11BTree16_InsertB(KtDx11StateNode16* node, KtDx11BTreeInsertCtx<KtDx11StateEntry16, KtDx11StateMapLayout16>* ctx) {
    return KtBTree_InsertImpl<KtDx11StateNode16, KtDx11StateEntry16, KtDx11StateMapLayout16, KtLessEntry16, KtEqualEntry16, KtGreaterEntry16, KtDx11BTree16_InsertB>(node, ctx);
}

// FUNCTION: KTGL 0x1402d5fa0
bool KtDx11BTree16_InsertC(KtDx11StateNode16* node, KtDx11BTreeInsertCtx<KtDx11StateEntry16, KtDx11StateMapLayout16>* ctx) {
    return KtBTree_InsertImpl<KtDx11StateNode16, KtDx11StateEntry16, KtDx11StateMapLayout16, KtLessEntry16, KtEqualEntry16, KtGreaterEntry16, KtDx11BTree16_InsertC>(node, ctx);
}

// FUNCTION: KTGL 0x1402d7ec0
__declspec(noinline) KtDx11StateEntry16* KtDx11BTree16_FindA(KtDx11StateNode16* node, KtDx11BTreeFindCtx<KtDx11StateEntry16>* ctx) {
    return KtBTree_FindImpl<KtDx11StateNode16, KtDx11StateEntry16, KtLessEntry16, KtEqualEntry16>(node, ctx);
}

// FUNCTION: KTGL 0x1402d7f50
__declspec(noinline) KtDx11StateEntry24* KtDx11BTree24_Find(KtDx11StateNode24* node, KtDx11BTreeFindCtx<KtDx11StateEntry24>* ctx) {
    return KtBTree_FindImpl<KtDx11StateNode24, KtDx11StateEntry24, KtLessEntry24, KtEqualEntry24>(node, ctx);
}

// FUNCTION: KTGL 0x1402d80f0
__declspec(noinline) KtDx11StateEntry16* KtDx11BTree16_FindB(KtDx11StateNode16* node, KtDx11BTreeFindCtx<KtDx11StateEntry16>* ctx) {
    return KtBTree_FindImpl<KtDx11StateNode16, KtDx11StateEntry16, KtLessEntry16, KtEqualEntry16>(node, ctx);
}

// FUNCTION: KTGL 0x1402d8180
__declspec(noinline) KtDx11StateEntry16* KtDx11BTree16_FindC(KtDx11StateNode16* node, KtDx11BTreeFindCtx<KtDx11StateEntry16>* ctx) {
    return KtBTree_FindImpl<KtDx11StateNode16, KtDx11StateEntry16, KtLessEntry16, KtEqualEntry16>(node, ctx);
}

// FUNCTION: KTGL 0x1402d3c70
ID3D11BlendState* KtDx11ContextBase::GetOrCreateBlendState(const KtDx11BlendKey* key) {
    KtDx11StateMapLayout24* map = reinterpret_cast<KtDx11StateMapLayout24*>(&m_bsMap);
    KtDx11StateEntry24 tmp;
    memcpy(&tmp.key, key, 16);
    KtDx11BTreeFindCtx<KtDx11StateEntry24> fctx;
    fctx.key = &tmp;
    KtDx11StateEntry24* found = KtDx11BTree24_Find(map->root, &fctx);
    if (found != NULL) {
        tmp = *found;
        return reinterpret_cast<ID3D11BlendState*>(tmp.obj);
    }
    if (m_bsMap.m_count >= m_ctxDesc.bsCacheMax) {
        KtDx11ContextBase_ClearRsMap(this, map);
        m_field_2940 = 0;
    }
    ID3D11BlendState* st = KtDx11Device_CreateBlendState(g_ktglDx11Device, key);
    if (st == NULL) {
        return NULL;
    }
    tmp.obj = st;
    uint32_t idx = m_field_2940;
    uint32_t* dst = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(m_field_2938) + static_cast<size_t>(idx) * 0x1c);
    tmp.key.rtFuncsPtr = dst;
    m_field_2940 = idx + 1;
    memcpy(dst, m_bsKey.rtFuncs, sizeof(m_bsKey.rtFuncs));
    KtDx11BTreeInsertCtx<KtDx11StateEntry24, KtDx11StateMapLayout24> ictx;
    ictx.key = &tmp;
    ictx.map = map;
    ictx.inserted = 0;
    ictx.existing = NULL;
    KtDx11BTree24_Insert(map->root, &ictx);
    map->count += ictx.inserted;
    if (ictx.inserted == 0) {
        st->Release();
        return NULL;
    }
    return st;
}

// FUNCTION: KTGL 0x1402d3e20
ID3D11DepthStencilState* KtDx11ContextBase::GetOrCreateDepthStencilState(const KtDx11DepthStencilKey* key) {
    KtDx11StateMapLayout16* map = reinterpret_cast<KtDx11StateMapLayout16*>(&m_dsMap);
    KtDx11StateEntry16 tmp;
    tmp.key = *reinterpret_cast<const uint64_t*>(key);
    KtDx11BTreeFindCtx<KtDx11StateEntry16> fctx;
    fctx.key = &tmp;
    KtDx11StateEntry16* found = KtBTree_FindRootInline<KtDx11StateNode16, KtDx11StateEntry16, KtLessEntry16, KtEqualEntry16, KtDx11BTree16_FindB>(map->root, &fctx);
    if (found != NULL) {
        return reinterpret_cast<ID3D11DepthStencilState*>(found->obj);
    }
    if (m_dsMap.m_count >= m_ctxDesc.dsCacheMax) {
        KtDx11ContextBase_ClearBsMap(this, map);
    }
    ID3D11DepthStencilState* st = KtDx11Device_CreateDepthStencilState(g_ktglDx11Device, key);
    if (st != NULL) {
        tmp.obj = st;
        KtDx11BTreeInsertCtx<KtDx11StateEntry16, KtDx11StateMapLayout16> ictx;
        ictx.key = &tmp;
        ictx.map = map;
        ictx.inserted = 0;
        ictx.existing = NULL;
        KtDx11BTree16_InsertB(map->root, &ictx);
        map->count += ictx.inserted;
        if (ictx.inserted == 0) {
            st->Release();
            return NULL;
        }
    }
    return st;
}

// FUNCTION: KTGL 0x1402d3fa0
ID3D11RasterizerState* KtDx11ContextBase::GetOrCreateRasterizerState(const uint64_t* key) {
    KtDx11StateMapLayout16* map = reinterpret_cast<KtDx11StateMapLayout16*>(&m_rsMap);
    KtDx11StateEntry16 tmp;
    tmp.key = *key;
    KtDx11BTreeFindCtx<KtDx11StateEntry16> fctx;
    fctx.key = &tmp;
    KtDx11StateEntry16* found = KtBTree_FindRootInline<KtDx11StateNode16, KtDx11StateEntry16, KtLessEntry16, KtEqualEntry16, KtDx11BTree16_FindC>(map->root, &fctx);
    if (found != NULL) {
        return reinterpret_cast<ID3D11RasterizerState*>(found->obj);
    }
    if (m_rsMap.m_count >= m_ctxDesc.rsCacheMax) {
        KtDx11ContextBase_ClearDsMap(this, map);
    }
    ID3D11RasterizerState* st = KtDx11Device_CreateRasterizerState(g_ktglDx11Device, key);
    if (st != NULL) {
        tmp.obj = st;
        KtDx11BTreeInsertCtx<KtDx11StateEntry16, KtDx11StateMapLayout16> ictx;
        ictx.key = &tmp;
        ictx.map = map;
        ictx.inserted = 0;
        ictx.existing = NULL;
        KtDx11BTree16_InsertC(map->root, &ictx);
        map->count += ictx.inserted;
        if (ictx.inserted == 0) {
            st->Release();
            return NULL;
        }
    }
    return st;
}

// FUNCTION: KTGL 0x1402d4120
ID3D11SamplerState* KtDx11ContextBase::GetOrCreateSamplerState(const uint64_t* key) {
    KtDx11StateMapLayout16* map = reinterpret_cast<KtDx11StateMapLayout16*>(&m_samplerMap);
    KtDx11StateEntry16 tmp;
    tmp.key = *key;
    KtDx11BTreeFindCtx<KtDx11StateEntry16> fctx;
    fctx.key = &tmp;
    KtDx11StateEntry16* found = KtBTree_FindRootInline<KtDx11StateNode16, KtDx11StateEntry16, KtLessEntry16, KtEqualEntry16, KtDx11BTree16_FindA>(map->root, &fctx);
    if (found != NULL) {
        return reinterpret_cast<ID3D11SamplerState*>(found->obj);
    }
    if (m_samplerMap.m_count >= m_ctxDesc.samplerCacheMax) {
        KtDx11ContextBase_ClearSamplerMap(this, map);
    }
    ID3D11SamplerState* st = KtDx11Device_CreateSamplerState(g_ktglDx11Device, key);
    if (st != NULL) {
        KtDx11StateEntry16 insEntry;
        insEntry.obj = st;
        insEntry.key = *key;
        KtDx11BTreeInsertCtx<KtDx11StateEntry16, KtDx11StateMapLayout16> ictx;
        ictx.key = &insEntry;
        ictx.map = map;
        ictx.inserted = 0;
        ictx.existing = NULL;
        KtDx11BTree16_InsertA(map->root, &ictx);
        map->count += ictx.inserted;
        if (ictx.inserted == 0) {
            st->Release();
            return NULL;
        }
    }
    return st;
}

union KtCBParamBits {
    uint32_t raw;
    struct {
        uint32_t off : 16;
        uint32_t pad : 12;
        uint32_t slot : 4;
    };
};

static __forceinline void KtWriteStageCBFloat(KtDx11ContextBase* ctx, int32_t stage, uint32_t param, float val) {
    uint32_t slot = param >> 28;
    uint32_t off = param & 0xffff;
    *(float*)(ctx->m_cbShadowBufs[stage][slot] + off) = val;
    ctx->m_cbDirtyMask[stage] |= (uint32_t)(1 << slot);
}

static __forceinline void KtWriteStageCBFloat(KtDx11ContextBase* ctx, int32_t stage, const uint32_t* paramPtr, float val) {
    const KtCBParamBits* p = reinterpret_cast<const KtCBParamBits*>(paramPtr);
    uint32_t slot = p->slot;
    uint32_t off = p->off;
    *(float*)(ctx->m_cbShadowBufs[stage][slot] + off) = val;
    ctx->m_cbDirtyMask[stage] |= (uint32_t)(1 << slot);
}

static __forceinline void KtWriteStageCBU32(KtDx11ContextBase* ctx, int32_t stage, uint32_t param, uint32_t val) {
    uint32_t slot = param >> 28;
    uint32_t off = param & 0xffff;
    *(uint32_t*)(ctx->m_cbShadowBufs[stage][slot] + off) = val;
    ctx->m_cbDirtyMask[stage] |= (uint32_t)(1 << slot);
}

struct KtDx11Batch2DVertex {
    float x;
    float y;
    float z;
    uint32_t color;
    float u;
    float v;
};
static_assert(sizeof(KtDx11Batch2DVertex) == 0x18, "KtDx11Batch2DVertex size");

struct KtDx11Draw2DArg {
    uint8_t pad_00[0x10];
    KtDx11VertexBuffer* vb;      // +0x10
    uint8_t pad_18[0x0c];
    uint32_t primType;           // +0x24
};

// FUNCTION: KTGL 0x1402cf1e0
bool KtDx11ContextBase::CreateQuadListIB(uint32_t quadCount) {
    if (m_quadListIB != NULL) {
        m_quadListIB->ReleaseNoRet();
        m_quadListIB = NULL;
    }
    m_quadListMax = 0;
    size_t byteSize = static_cast<size_t>(quadCount * 6u) * 2u;
    KtDx11Device* dev = g_ktglDx11Device;
    KtDx11Allocator* alloc = dev->m_allocator;
    uint16_t* buf = reinterpret_cast<uint16_t*>(alloc->Alloc(byteSize, KtAllocHint(5, NULL)));
    if (buf == NULL) {
        return false;
    }
    uint32_t idx = 0;
    for (uint32_t i = 0; i < quadCount; ++i) {
        uint16_t base = static_cast<uint16_t>(i << 2);
        buf[idx + 0] = base;
        buf[idx + 1] = static_cast<uint16_t>(base + 1u);
        buf[idx + 2] = static_cast<uint16_t>(base + 2u);
        buf[idx + 3] = base;
        buf[idx + 4] = static_cast<uint16_t>(base + 2u);
        buf[idx + 5] = static_cast<uint16_t>(base + 3u);
        idx += 6u;
    }
    m_quadListIB = KtDx11Device_CreateIndexBuffer(dev, buf, byteSize, 1, 0);
    alloc->Free(buf);
    if (m_quadListIB == NULL) {
        return false;
    }
    m_quadListMax = quadCount;
    return true;
}

// FUNCTION: KTGL 0x1402cf390
bool KtDx11ContextBase::CreateTriFanIB(uint32_t vertCount) {
    if (m_triFanIB != NULL) {
        m_triFanIB->ReleaseNoRet();
        m_triFanIB = NULL;
    }
    m_triFanMax = 0;
    uint32_t triCount = vertCount - 2u;
    size_t byteSize = static_cast<size_t>(triCount * 3u) * 2u;
    KtDx11Device* dev = g_ktglDx11Device;
    KtDx11Allocator* alloc = dev->m_allocator;
    uint16_t* buf = reinterpret_cast<uint16_t*>(alloc->Alloc(byteSize, KtAllocHint(5, NULL)));
    if (buf == NULL) {
        return false;
    }
    uint32_t idx = 0;
    for (uint32_t i = 0; i < triCount; ++i) {
        buf[idx + 0] = 0;
        buf[idx + 1] = static_cast<uint16_t>(i + 1u);
        buf[idx + 2] = static_cast<uint16_t>(i + 2u);
        idx += 3u;
    }
    m_triFanIB = KtDx11Device_CreateIndexBuffer(dev, buf, byteSize, 1, 0);
    alloc->Free(buf);
    if (m_triFanIB == NULL) {
        return false;
    }
    m_triFanMax = vertCount;
    return true;
}

// FUNCTION: KTGL 0x1402d1370
void KtDx11ContextBase::Dispatch(uint32_t x, uint32_t y, uint32_t z) {
    if (m_cbDirtyMask[5] != 0) {
        FlushStageCBs(5, m_computeShader);
    }
    m_d3dCtx->Dispatch(x, y, z);
    ++m_curStatVerts;
}

// FUNCTION: KTGL 0x1402d1400
void KtDx11ContextBase::DrawLineBase(float x0, float y0, float x1, float y1, KtColor color, float z) {
    uint32_t cur = m_dynVBCur;
    uint32_t limit = m_dynVBMaxVerts - 2u;
    if (cur > limit || m_batchPrimType != 1u) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_batchPrimType = 1u;
        if (cur > limit) {
            m_dynVBStart = 0;
            m_dynIBStart = 0;
            m_dynVBCur = 0;
            m_dynIBCur = 0;
        }
    }
    if (m_batchVertCount == NULL) {
        if (!MapDynamicBuffers()) {
            return;
        }
    }
    KtDx11Batch2DVertex* v = reinterpret_cast<KtDx11Batch2DVertex*>(m_batchVertCount) + m_dynVBCur;
    v[0].x = x0 + 0.5f;
    v[0].y = y0 + 0.5f;
    v[0].z = z;
    v[0].color = color.rgba;
    v[1].x = x1 + 0.5f;
    v[1].y = y1 + 0.5f;
    v[1].z = z;
    v[1].color = color.rgba;
    m_dynVBCur += 2u;
}

struct KtFloat8 {
    float v0, v1, v2, v3, v4, v5, v6, v7;
};

// FUNCTION: KTGL 0x1402d1580
void KtDx11ContextBase::DrawQuadBase(const float* pos, const float* uv, KtColor color, float z) {
    KtDrawQuadImpl(this, pos, uv, color, z);
}

// FUNCTION: KTGL 0x1402d1670
void KtDx11ContextBase::DrawQuad8Base(const float* pos, const float* uv, KtColor color, float z) {
    KtColor4 c;
    c.c3 = color; c.c1 = color; c.c2 = color; c.c0 = color;
    DrawQuad4CBase(pos, uv, &c.c0, z);
}

// FUNCTION: KTGL 0x1402d16b0
void KtDx11ContextBase::DrawQuadIBase(const int32_t* pos, const float* uv, KtColor color, float z) {
    float p[8];
    float t[8];
    KtColor4 c;
    p[0] = p[4] = static_cast<float>(pos[0]);
    p[2] = p[6] = static_cast<float>(pos[2]);
    p[1] = p[3] = static_cast<float>(pos[1]);
    p[5] = p[7] = static_cast<float>(pos[3]);
    t[0] = t[4] = uv[0];
    t[2] = t[6] = uv[2];
    t[1] = t[3] = uv[1];
    t[5] = t[7] = uv[3];
    c.c3 = color; c.c1 = color; c.c2 = color; c.c0 = color;
    DrawQuad4CBase(p, t, &c.c0, z);
}

// FUNCTION: KTGL 0x1402d17b0
void KtDx11ContextBase::DrawQuad4CIBase(const int32_t* pos, const float* uv, const KtColor* colors, float z) {
    float p[8] = {
        static_cast<float>(pos[0]), static_cast<float>(pos[1]),
        static_cast<float>(pos[2]), static_cast<float>(pos[3]),
        static_cast<float>(pos[4]), static_cast<float>(pos[5]),
        static_cast<float>(pos[6]), static_cast<float>(pos[7])
    };
    DrawQuad4CBase(p, uv, colors, z);
}

// FUNCTION: KTGL 0x1402d1860
void KtDx11ContextBase::DrawQuad8IBase(const int32_t* pos, const float* uv, KtColor color, float z) {
    KtColor4 c;
    float p[8] = {
        static_cast<float>(pos[0]), static_cast<float>(pos[1]),
        static_cast<float>(pos[2]), static_cast<float>(pos[3]),
        static_cast<float>(pos[4]), static_cast<float>(pos[5]),
        static_cast<float>(pos[6]), static_cast<float>(pos[7])
    };
    c.c3 = color; c.c1 = color; c.c2 = color; c.c0 = color;
    DrawQuad4CBase(p, uv, &c.c0, z);
}

// FUNCTION: KTGL 0x1402d1930
void KtDx11ContextBase::DrawQuad4CBase(const float* pos, const float* uv, const KtColor* colors, float z) {
    bool overflow = (m_dynVBCur > m_dynVBMaxVerts - 4u) || (m_dynIBCur > m_dynIBMaxIndices - 6u);
    if (overflow || m_batchPrimType != 3u) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_batchPrimType = 3u;
        if (overflow) {
            m_dynVBStart = 0;
            m_dynIBStart = 0;
            m_dynVBCur = 0;
            m_dynIBCur = 0;
        }
    }
    if (m_batchVertCount == NULL) {
        if (!MapDynamicBuffers()) {
            return;
        }
    }
    KtDx11Batch2DVertex* v = reinterpret_cast<KtDx11Batch2DVertex*>(m_batchVertCount) + m_dynVBCur;
    v[0].x = pos[0]; v[0].y = pos[1]; v[0].z = z; v[0].color = colors[0].rgba; v[0].u = uv[0]; v[0].v = uv[1];
    v[1].x = pos[4]; v[1].y = pos[5]; v[1].z = z; v[1].color = colors[2].rgba; v[1].u = uv[4]; v[1].v = uv[5];
    v[2].x = pos[6]; v[2].y = pos[7]; v[2].z = z; v[2].color = colors[3].rgba; v[2].u = uv[6]; v[2].v = uv[7];
    v[3].x = pos[2]; v[3].y = pos[3]; v[3].z = z; v[3].color = colors[1].rgba; v[3].u = uv[2]; v[3].v = uv[3];

    uint16_t* ib = reinterpret_cast<uint16_t*>(m_mappedIB) + m_dynIBCur;
    uint16_t base = static_cast<uint16_t>(m_dynVBCur);
    ib[0] = base;
    ib[1] = static_cast<uint16_t>(base + 1u);
    ib[2] = static_cast<uint16_t>(base + 2u);
    ib[3] = base;
    ib[4] = static_cast<uint16_t>(base + 2u);
    ib[5] = static_cast<uint16_t>(base + 3u);
    m_dynVBCur += 4u;
    m_dynIBCur += 6u;
}

// FUNCTION: KTGL 0x1402d1b80
void KtDx11ContextBase::Draw2DBatchCmd(void* argPtr, uint32_t startVert, uint32_t vertCount) {
    KtDx11Draw2DArg* arg = reinterpret_cast<KtDx11Draw2DArg*>(argPtr);
    if (m_batchVertCount != NULL) {
        Flush2DBatch();
    }
    SetVertexBuffer(0, arg->vb, 0x18, 0, 1);
    uint32_t primType = arg->primType;
    if (primType == 6u) {
        uint32_t quadCount = vertCount >> 2;
        if (quadCount > m_quadListMax) {
            if (!CreateQuadListIB(quadCount)) {
                return;
            }
        }
        KtDx11IndexBuffer* ib = m_quadListIB;
        uint32_t idxCount = quadCount * 6u;
        if (m_inputLayout != ib) {
            m_inputLayout = ib;
            if (ib != NULL) {
                m_d3dCtx->IASetIndexBuffer(ib->m_d3dBuf, ib->m_format, 0);
            } else {
                m_d3dCtx->IASetIndexBuffer(NULL, DXGI_FORMAT_R32_UINT, 0);
            }
        }
        if (PrepareDraw(3)) {
            m_d3dCtx->DrawIndexed(idxCount, 0, 0);
            ++m_curStatDrawCalls;
        }
    } else if (primType == 5u) {
        if (vertCount > m_triFanMax) {
            if (!CreateTriFanIB(vertCount)) {
                return;
            }
        }
        KtDx11IndexBuffer* ib = m_triFanIB;
        uint32_t idxCount = vertCount * 3u - 6u;
        if (m_inputLayout != ib) {
            m_inputLayout = ib;
            if (ib != NULL) {
                m_d3dCtx->IASetIndexBuffer(ib->m_d3dBuf, ib->m_format, 0);
            } else {
                m_d3dCtx->IASetIndexBuffer(NULL, DXGI_FORMAT_R32_UINT, 0);
            }
        }
        if (PrepareDraw(3)) {
            m_d3dCtx->DrawIndexed(idxCount, 0, 0);
            ++m_curStatDrawCalls;
        }
    } else if (primType == 8u) {
        return;
    } else {
        if (primType == 7u) {
            primType = 4u;
            vertCount &= ~3u;
        }
        if (PrepareDraw(primType)) {
            m_d3dCtx->Draw(vertCount, startVert);
            ++m_curStatDrawCalls;
        }
    }
    ++m_curStatPrims;
    --m_curStatDrawCalls;
}

// FUNCTION: KTGL 0x1402d1d70
void KtDx11ContextBase::DrawTri3CBase(const float* pos, const float* uv, const KtColor* colors, float z) {
    DrawTri3CFBase(pos, uv, colors, z);
}

// FUNCTION: KTGL 0x1402d1d80
void KtDx11ContextBase::DrawTriBase(const float* pos, const float* uv, KtColor color, float z) {
    KtColor c[3];
    c[0] = c[1] = c[2] = color;
    DrawTri3CFBase(pos, uv, c, z);
}

// FUNCTION: KTGL 0x1402d1de0
void KtDx11ContextBase::DrawTri3CIBase(const int32_t* pos, const float* uv, const KtColor* colors, float z) {
    float p[6];
#pragma loop(no_vector)
    for (int i = 0; i < 6; ++i) {
        p[i] = static_cast<float>(pos[i]);
    }
    DrawTri3CFBase(p, uv, colors, z);
}

// FUNCTION: KTGL 0x1402d1ea0
void KtDx11ContextBase::DrawTriIBase(const int32_t* pos, const float* uv, KtColor color, float z) {
    KtColor c[3];
    float p[6];
#pragma loop(no_vector)
    for (int i = 0; i < 6; ++i) {
        p[i] = static_cast<float>(pos[i]);
    }
    c[0] = c[1] = c[2] = color;
    DrawTri3CFBase(p, uv, c, z);
}

// FUNCTION: KTGL 0x1402d1f70
void KtDx11ContextBase::DrawTri3CFBase(const float* pos, const float* uv, const KtColor* colors, float z) {
    bool overflow = (m_dynVBCur > m_dynVBMaxVerts - 3u) || (m_dynIBCur > m_dynIBMaxIndices - 3u);
    if (overflow || m_batchPrimType != 3u) {
        if (m_batchVertCount != NULL) {
            Flush2DBatch();
        }
        m_batchPrimType = 3u;
        if (overflow) {
            m_dynVBStart = 0;
            m_dynIBStart = 0;
            m_dynVBCur = 0;
            m_dynIBCur = 0;
        }
    }
    if (m_batchVertCount == NULL) {
        if (!MapDynamicBuffers()) {
            return;
        }
    }
    KtDx11Batch2DVertex* v = reinterpret_cast<KtDx11Batch2DVertex*>(m_batchVertCount) + m_dynVBCur;
    v[0].x = pos[0]; v[0].y = pos[1]; v[0].z = z; v[0].color = colors[0].rgba; v[0].u = uv[0]; v[0].v = uv[1];
    v[1].x = pos[2]; v[1].y = pos[3]; v[1].z = z; v[1].color = colors[1].rgba; v[1].u = uv[2]; v[1].v = uv[3];
    v[2].x = pos[4]; v[2].y = pos[5]; v[2].z = z; v[2].color = colors[2].rgba; v[2].u = uv[4]; v[2].v = uv[5];

    uint16_t* ib = reinterpret_cast<uint16_t*>(m_mappedIB) + m_dynIBCur;
    uint16_t base = static_cast<uint16_t>(m_dynVBCur);
    ib[0] = base;
    ib[1] = static_cast<uint16_t>(base + 1u);
    ib[2] = static_cast<uint16_t>(base + 2u);
    m_dynVBCur += 3u;
    m_dynIBCur += 3u;
}

// FUNCTION: KTGL 0x1402d2170
void KtDx11ContextBase::DrawAuto2(uint32_t primType) {
    if (PrepareDraw(primType)) {
        m_d3dCtx->DrawAuto();
        ++m_curStatDrawCalls;
    }
}

// FUNCTION: KTGL 0x1402d21b0
void KtDx11ContextBase::DrawIndexed(uint32_t primType, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t startIdx, uint32_t idxCount) {
    if (PrepareDraw(primType)) {
        m_d3dCtx->DrawIndexed(idxCount, startIdx, 0);
        ++m_curStatDrawCalls;
    }
}

// FUNCTION: KTGL 0x1402d2200
void KtDx11ContextBase::DrawIndexedInstanced(uint32_t primType, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t startIdx, uint32_t idxCount, uint32_t instCount) {
    if (PrepareDraw(primType)) {
        m_d3dCtx->DrawIndexedInstanced(idxCount, instCount, startIdx, 0, 0);
        ++m_curStatDrawCalls;
    }
}

// FUNCTION: KTGL 0x1402d2260
void KtDx11ContextBase::DrawAuto(uint32_t primType, uint32_t instCount) {
    if (PrepareDraw(primType)) {
        m_d3dCtx->DrawIndexedInstanced(m_inputLayout->m_indexCount, instCount, 0, 0, 0);
        ++m_curStatDrawCalls;
    }
}

// FUNCTION: KTGL 0x1402d22d0
void KtDx11ContextBase::DrawIndexedInstancedIndirect(uint32_t primType, void* buf, uint32_t offset) {
    if (PrepareDraw(primType)) {
        m_d3dCtx->DrawIndexedInstancedIndirect(((KtDx11StructuredBuffer*)buf)->m_d3dBuf, offset);
        ++m_curStatDrawCalls;
    }
}

// FUNCTION: KTGL 0x1402d2330
void KtDx11ContextBase::Draw(uint32_t primType, uint32_t startVert, uint32_t vertCount) {
    if (PrepareDraw(primType)) {
        m_d3dCtx->Draw(vertCount, startVert);
        ++m_curStatDrawCalls;
    }
}

// FUNCTION: KTGL 0x1402d2390
void KtDx11ContextBase::DrawInstanced(uint32_t primType, uint32_t vCount, uint32_t iCount, uint32_t vStart, uint32_t iStart) {
    if (PrepareDraw(primType)) {
        m_d3dCtx->DrawInstanced(vCount, iCount, vStart, iStart);
        ++m_curStatDrawCalls;
    }
}

// FUNCTION: KTGL 0x1402d2400
void KtDx11ContextBase::DrawInstancedIndirect(uint32_t primType, void* buf, uint32_t offset) {
    if (PrepareDraw(primType)) {
        m_d3dCtx->DrawInstancedIndirect(((KtDx11StructuredBuffer*)buf)->m_d3dBuf, offset);
        ++m_curStatDrawCalls;
    }
}

// FUNCTION: KTGL 0x1402d2460
void KtDx11ContextBase::DrawUserPrimitivesBase(uint32_t primType, uint32_t count, const void* verts, uint32_t stride) {
    size_t totalBytes = count * stride;
    uint32_t neededVerts = (uint32_t)((totalBytes + 23) / 24);
    if (neededVerts > m_dynVBMaxVerts) {
        return;
    }
    if (m_dynVBStart + neededVerts > m_dynVBMaxVerts) {
        m_dynVBStart = 0;
    }
    D3D11_MAPPED_SUBRESOURCE mapped;
    ID3D11Buffer* vb = m_dynVB->m_d3dBuf;
    D3D11_MAP mapType = (m_dynVBStart != 0) ? D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD;
    HRESULT hr = m_d3dCtx->Map(vb, 0, mapType, 0, &mapped);
    if (FAILED(hr)) {
        KtDx11ErrorHandler* err = g_ktglDx11Device->m_errorHandler;
        if (err) {
            HRESULT localHr = hr;
            err->OnError(localHr);
        }
        return;
    }
    uint32_t byteOff = m_dynVBStart * 24;
    memmove((uint8_t*)mapped.pData + byteOff, verts, totalBytes);
    m_d3dCtx->Unmap(vb, 0);
    m_dynVBStart += neededVerts;
    m_dynVBCur = m_dynVBStart;
    SetVertexBuffer(0, m_dynVB, stride, byteOff, 1);
    if (PrepareDraw(primType)) {
        m_d3dCtx->Draw(count, 0);
        ++m_curStatDrawCalls;
    }
}

// FUNCTION: KTGL 0x1402d2650
void KtDx11ContextBase::SetBlendEnable(int32_t rtIdx, bool enable) {
    uint32_t idx = (uint32_t)rtIdx;
    if (m_blendEnable[idx] == enable) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_blendEnable[idx] = enable;
    uint32_t mask = m_bsKey.flags & 0xffu;
    if (enable) {
        mask |= (1u << idx);
    } else {
        mask &= ~(1u << idx);
    }
    m_stateDirty |= 2;
    ((uint8_t*)&m_bsKey.flags)[0] = (uint8_t)mask;
}

// FUNCTION: KTGL 0x1402d26f0
void KtDx11ContextBase::SetAlphaTestEnable(bool enable) {
    if (m_alphaTestEnable == enable) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_alphaTestEnable = enable;
    UpdateAlphaTestConst();
    if (m_pixelShader && m_pixelShader->m_alphaTestCBParam) {
        KtWriteStageCBFloat(this, 4, &m_pixelShader->m_alphaTestCBParam, m_alphaTestRefFloat);
    }
}

// FUNCTION: KTGL 0x1402d2790
void KtDx11ContextBase::SetAlphaToCoverageEnable(bool enable) {
    if ((!(m_bsKey.flags & 0x80000000u)) == (!enable)) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_bsKey.flags &= 0x7fffffffu;
    m_bsKey.flags |= ((uint32_t)(enable ? 1u : 0u) << 31);
    m_stateDirty |= 2;
}

// FUNCTION: KTGL 0x1402d2830
void KtDx11ContextBase::SetMultisampleEnable(bool enable) {
    if ((!(*(uint32_t*)&m_rsKey & 0x20u)) == (!enable)) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    *(uint32_t*)&m_rsKey &= 0xffffffdfu;
    *(uint32_t*)&m_rsKey |= (enable ? 0x20u : 0u);
    m_stateDirty |= 1;
}

// FUNCTION: KTGL 0x1402d28b0
void KtDx11ContextBase::SetClipPlaneMask(uint32_t mask) {
    if (mask == m_clipPlaneMask) {
        return;
    }
    m_clipPlaneMask = mask;
    UpdateClipPlanesConst();
    if (m_vertexShader && m_vertexShader->m_clipPlaneCount > 0) {
        KtDx11ContextBase_FlushVS(this, m_vertexShader, 0);
    }
    if (m_domainShader && m_domainShader->m_clipPlaneCount > 0) {
        KtDx11ContextBase_FlushDS(this, m_domainShader, 2);
    }
    if (m_geometryShader && m_geometryShader->m_clipPlaneCount > 0) {
        KtDx11ContextBase_FlushGS(this, m_geometryShader, 3);
    }
}

// FUNCTION: KTGL 0x1402d2950
void KtDx11ContextBase::SetDepthBiasEnable(bool enable) {
    if (m_depthBiasEnable == enable) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_depthBiasEnable = enable;
    UpdateDepthBias();
    m_stateDirty |= 1;
}

// FUNCTION: KTGL 0x1402d29b0
void KtDx11ContextBase::SetDepthClipEnable(bool enable) {
    if (m_depthClipEnable == enable) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    *(uint32_t*)&m_rsKey &= 0xffffffef;
    m_depthClipEnable = enable;
    *(uint32_t*)&m_rsKey |= (enable ? 0x10u : 0u);
    m_stateDirty |= 1;
}

// FUNCTION: KTGL 0x1402d2a20
bool KtDx11ContextBase::SetPixEnabled(bool enable) {
    if (m_pixEventEnabled == (uint8_t)enable) {
        return true;
    }
    if (enable && !m_annotation && !m_pixBeginEvent) {
        if (!KtDx11Device_InitPixFunctions(g_ktglDx11Device, &m_pixBeginEvent, &m_pixEndEvent)) {
            return false;
        }
    }
    m_pixEventEnabled = enable;
    return true;
}

// FUNCTION: KTGL 0x1402d2ab0
void KtDx11ContextBase::SetColorWriteMaskRGB(int32_t rtIdx, uint8_t rgb, bool a) {
    SetColorWriteMask(rtIdx, rgb, rgb, rgb, a);
}

// FUNCTION: KTGL 0x1402d2ae0
void KtDx11ContextBase::SetColorWriteMask(int32_t rtIdx, uint8_t r, uint8_t g, uint8_t b, bool a) {
    uint32_t idx = (uint32_t)rtIdx;
    uint8_t rgb = (uint8_t)((r ? 1 : 0) | (g ? 2 : 0) | (b ? 4 : 0));
    if (m_colorWriteRGB[idx] == rgb && m_colorWriteAlpha[idx] == a) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_colorWriteAlpha[idx] = a;
    m_colorWriteRGB[idx] = rgb;
    uint32_t shift = idx * 4u;
    uint32_t val = (uint32_t)rgb | (a ? 8u : 0u);
    m_bsKey.colorMask = (m_bsKey.colorMask & ~(0xfu << shift)) | (val << shift);
    m_stateDirty |= 2;
}

// FUNCTION: KTGL 0x1402d2be0
void KtDx11ContextBase::SetDepthWriteEnable(bool enable) {
    if (m_depthWriteEnable == enable) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_dsKey.flags &= 0xfffffffd;
    m_depthWriteEnable = enable;
    m_dsKey.flags |= (enable ? 2u : 0u);
    m_stateDirty |= 4;
}

// FUNCTION: KTGL 0x1402d2c50
void KtDx11ContextBase::SetScissorEnable(bool enable) {
    if (m_scissorEnable == enable) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    *(uint32_t*)&m_rsKey &= 0xfffffff7;
    m_scissorEnable = enable;
    *(uint32_t*)&m_rsKey |= (enable ? 8u : 0u);
    m_stateDirty |= 1;
}

// FUNCTION: KTGL 0x1402d2cc0
void KtDx11ContextBase::SetStencilEnable(bool enable) {
    if (m_stencilEnable == enable) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_dsKey.flags &= 0xffffffdf;
    m_stencilEnable = enable;
    m_dsKey.flags |= (enable ? 0x20u : 0u);
    m_stateDirty |= 4;
}

// FUNCTION: KTGL 0x1402d2d30
void KtDx11ContextBase::SetDepthTestEnable(bool enable) {
    if (m_depthTestEnable == enable) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_dsKey.flags &= 0xfffffffe;
    m_depthTestEnable = enable;
    m_dsKey.flags |= (enable ? 1u : 0u);
    m_stateDirty |= 4;
}

// FUNCTION: KTGL 0x1402d2da0
void KtDx11ContextBase::End2DBatch() {
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_in2DBatch = 0;
    bool depthTest = m_saved2DDepthTest;
    if (m_depthTestEnable != depthTest) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        m_dsKey.flags &= 0xfffffffe;
        m_depthTestEnable = depthTest;
        m_dsKey.flags |= (depthTest ? 1u : 0u);
        m_stateDirty |= 4;
    }
    uint32_t cull = m_saved2DCullMode;
    if (m_cullMode != cull) {
        *(uint32_t*)&m_rsKey &= 0xfffffff9;
        m_cullMode = cull;
        *(uint32_t*)&m_rsKey |= ((cull & 3) << 1);
        m_stateDirty |= 1;
    }
    SetClipPlaneMask(m_saved2DClipPlaneMask);
    KtDx11VertexBuffer* vb0 = m_saved2DVB0;
    uint32_t vbOff = m_saved2DVB0Offset;
    uint32_t vbFlag = vb0 ? vb0->m_inputSlotFlag : 1u;
    SetVertexBuffer(0, vb0, m_saved2DVB0Stride, vbOff, vbFlag);
    m_saved2DVB0 = NULL;
    void* ib = m_saved2DIB;
    if (m_indexBuffer != ib) {
        m_stateDirty |= 8;
        m_indexBuffer = ib;
    }
    m_saved2DIB = NULL;
    KtDx11IndexBuffer* il = m_saved2DInputLayout;
    if (m_inputLayout != il) {
        m_inputLayout = il;
        if (il) {
            m_d3dCtx->IASetIndexBuffer(il->m_d3dBuf, il->m_format, 0);
        } else {
            m_d3dCtx->IASetIndexBuffer(NULL, DXGI_FORMAT_R32_UINT, 0);
        }
    }
    m_saved2DInputLayout = NULL;
    if (m_vertexShader) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        m_d3dCtx->VSSetShader(NULL, NULL, 0);
        m_vertexShader = NULL;
    }
    if (m_pixelShader) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        m_d3dCtx->PSSetShader(NULL, NULL, 0);
        m_pixelShader = NULL;
    }
    if (m_hullShader) {
        m_d3dCtx->HSSetShader((ID3D11HullShader*)m_hullShader->m_d3dShader, NULL, 0);
    }
    if (m_domainShader) {
        m_d3dCtx->DSSetShader((ID3D11DomainShader*)m_domainShader->m_d3dShader, NULL, 0);
    }
    if (m_geometryShader) {
        m_d3dCtx->GSSetShader((ID3D11GeometryShader*)m_geometryShader->m_d3dShader, NULL, 0);
    }
}

// FUNCTION: KTGL 0x1402d3060
void KtDx11ContextBase::DispatchIndirectOrSync(uint32_t /*flags*/) {
    m_field_2a98 = 0;
}

// FUNCTION: KTGL 0x1402d3070
bool KtDx11ContextBase::EndPipelineStatsBase(uint32_t idx) {
    KtDx11QueryPool* pool = &m_psPools[m_curFrameSlot];
    if ((pool->flags[idx] & 1) == 0) {
        return false;
    }
    if ((pool->flags[idx] & 2) != 0) {
        return false;
    }
    m_d3dCtx->End(pool->queries[idx]);
    pool->flags[idx] |= 2;
    return true;
}

// FUNCTION: KTGL 0x1402d30f0
void KtDx11ContextBase::FuncD30F0(uint32_t stage) {
    int32_t st = static_cast<int32_t>(stage);
    if (--m_srvDirty[st] != 0) {
        return;
    }
    uint64_t* keys = m_samplerKeys[st];
    KtSetSamplerFn fn = s_ktSetSamplerFns[st];
    for (uint32_t i = 0; i < 16; ++i) {
        uint32_t mask = m_samplerDirty[st];
        if (!mask) {
            break;
        }
        uint32_t bit = 1u << i;
        if (mask & bit) {
            ID3D11SamplerState* smp = GetOrCreateSamplerState(&keys[i]);
            (m_d3dCtx->*fn)(i, 1, &smp);
            m_samplerDirty[st] &= ~bit;
        }
    }
}

// FUNCTION: KTGL 0x1402d31e0
void KtDx11ContextBase::EndEvent() {
    if (!m_pixEventEnabled) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    if (m_annotation) {
        m_annotation->EndEvent();
    } else {
        m_pixEndEvent();
    }
}

// FUNCTION: KTGL 0x1402d3250
void KtDx11ContextBase::EndSceneBase(uint32_t flags) {
    if (m_isDeferred) {
        KtDx11Device_DrawStatsOverlay(g_ktglDx11Device);
        KtDx11Device_UpscalePass(g_ktglDx11Device);
    }
    PopRenderTargetImpl(flags);
    for (uint32_t s = 0; s < 6; ++s) {
        for (uint32_t i = 0; i < 16; ++i) {
            int32_t st = static_cast<int32_t>(s);
            int32_t sl = static_cast<int32_t>(i);
            KtSetSrvFn srvFn = s_ktSetSrvFns[st];
            KtSetSamplerFn smpFn = s_ktSetSamplerFns[st];
            ID3D11ShaderResourceView** srvRow = m_srvs[st];
            uint64_t* smpRow = m_samplerKeys[st];
            if (srvRow[sl] && m_batchVertCount) {
                Flush2DBatch();
            }
            if (m_d3dCtx) {
                ID3D11ShaderResourceView* nullSrv = NULL;
                (m_d3dCtx->*srvFn)(i, 1, &nullSrv);
                (m_d3dCtx->*smpFn)(i, 1, &m_defaultSampler);
            }
            srvRow[sl] = NULL;
            smpRow[sl] = (uint64_t)-1;
        }
    }
    m_statDrawCalls = m_curStatDrawCalls;
    m_statPrims = m_curStatPrims;
    m_statVerts = m_curStatVerts;
    m_curStatDrawCalls = 0;
    m_curStatPrims = 0;
    m_curStatVerts = 0;
    if (m_isDeferred) {
        KtDx11Device_EndFrameQueries(g_ktglDx11Device);
    }
    if (!m_isDeferred) {
        ClearCachedBindings();
        m_stateDirty |= 7;
    }
    if (m_cs) {
        m_cs->Unlock();
    }
}

// FUNCTION: KTGL 0x1402d3480
void KtDx11ContextBase::PopRenderTargetBase(uint32_t flags) {
    PopRenderTargetImpl(flags);
}

// FUNCTION: KTGL 0x1402d3490
void KtDx11ContextBase::PopRenderTargetImpl(uint32_t flags) {
    if (flags & 0x40000000) {
        KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
        KtDx11Surface* ds = cur->dsSurface;
        if (ds && ds->m_resolveTex) {
            ID3D11Texture2D* dstTex = ds->m_resolveTex;
            ID3D11Resource* srcRes = ds->m_resource;
            if (ds->m_arraySize > 1) {
                D3D11_TEXTURE2D_DESC desc;
                dstTex->GetDesc(&desc);
                for (int32_t i = 0; i < ds->m_arraySize; ++i) {
                    uint32_t sub = i * desc.MipLevels + ds->m_subresource;
                    m_d3dCtx->CopySubresourceRegion(dstTex, sub, 0, 0, 0, srcRes, sub, NULL);
                }
            } else {
                m_d3dCtx->CopySubresourceRegion(dstTex, ds->m_subresource, 0, 0, 0, srcRes, ds->m_subresource, NULL);
            }
        }
    }
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    for (int32_t i = 0; i < cur->rtCount; ++i) {
        cur->rtSurfaces[i] = NULL;
    }
    cur->rtCount = 0;
    cur->dsSurface = NULL;
    cur->primarySurface = NULL;
    if (--m_rtStackTop >= 0) {
        ApplyRenderTargets();
        KtDx11RtStackEntry* prev = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
        prev->vpCount = 1;
        KtDx11RtStackEntry* top = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
        ApplyViewports(top->vpCount, top->viewports);
        ApplyScissorRects(top->vpCount, top->scissorRects);
    }
}

// FUNCTION: KTGL 0x1402d42b0
void KtDx11ContextBase::Flush2DBatch() {
    ID3D11DeviceContext* d3dCtx = m_d3dCtx;
    KtDx11VertexBuffer* vb = m_dynVB;
    KtDx11IndexBuffer* ib = m_dynIB;
    d3dCtx->Unmap(vb->m_d3dBuf, 0);
    d3dCtx->Unmap(ib->m_d3dBuf, 0);
    m_batchVertCount = NULL;
    m_mappedIB = NULL;
    SetVertexBuffer(0, vb, 24, 0, 1);
    if (m_inputLayout != ib) {
        m_inputLayout = ib;
        m_d3dCtx->IASetIndexBuffer(ib->m_d3dBuf, ib->m_format, 0);
    }
    if (m_batchPrimType == 1) {
        int32_t savedMode = m_fixedPsMode;
        KtDx11PixelShader* savedPs = m_pixelShaderOverride;
        if (m_fixedPsMode != 0) {
            if (m_batchVertCount) {
                Flush2DBatch();
            }
            m_fixedPsMode = 0;
        }
        if (m_pixelShaderOverride != savedPs) {
            m_pixelShaderOverride = savedPs;
            m_default2DPS[5] = savedPs;
        }
        if (m_in2DBatch) {
            SetPixelShader(m_default2DPS[0]);
        }
        uint32_t start = m_dynVBStart;
        uint32_t count = m_dynVBCur - start;
        if (PrepareDraw(1)) {
            m_d3dCtx->Draw(count, start);
            ++m_curStatDrawCalls;
        }
        SetFixedPixelShader(savedMode, m_pixelShaderOverride);
    } else {
        uint32_t start = m_dynIBStart;
        uint32_t count = m_dynIBCur - start;
        if (PrepareDraw(m_batchPrimType)) {
            m_d3dCtx->DrawIndexed(count, start, 0);
            ++m_curStatDrawCalls;
        }
    }
    ++m_curStatPrims;
    --m_curStatDrawCalls;
    m_dynVBStart = m_dynVBCur;
    m_dynIBStart = m_dynIBCur;
}

// FUNCTION: KTGL 0x1402d44e0
void KtDx11ContextBase::FlushStageCBs(int32_t stage, KtDx11ShaderBase* shader) {
    uint32_t count = shader->m_cbBindingCount;
    uint32_t* dirtyPtr = &m_cbDirtyMask[stage];
    uint32_t dirty = *dirtyPtr;
    for (uint32_t i = 0; i < count; ++i) {
        KtDx11ShaderCBBinding* b = &shader->m_cbBindings[i];
        uint32_t slot = b->slot;
        if (dirty & (1u << slot)) {
            D3D11_MAPPED_SUBRESOURCE mapped;
            ID3D11Buffer* buf = b->d3dBuf;
            m_d3dCtx->Map(buf, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
            memmove(mapped.pData, m_cbShadowBufs[stage][slot], b->size);
            m_d3dCtx->Unmap(buf, 0);
            if (m_d3dCBs[stage][slot] != buf) {
                (m_d3dCtx->*s_ktSetCBFns[stage])(slot, 1, &buf);
                m_d3dCBs[stage][slot] = buf;
                m_cbSizes[stage][slot] = b->size;
            }
        }
    }
    *dirtyPtr = 0;
}

// FUNCTION: KTGL 0x1402d4740
KtDx11Surface* KtDx11ContextBase::GetCurrentDepthSurface() {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (cur) {
        return cur->dsSurface;
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402d47d0
KtDx11Device* KtDx11ContextBase::GetDevice() {
    return g_ktglDx11Device;
}

// FUNCTION: KTGL 0x1402d4920
KtViewportDesc* KtDx11ContextBase::GetCurrentViewport(KtViewportDesc* outVp) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtRect* vp = cur->viewports;
    outVp->x = vp->x;
    outVp->y = vp->y;
    outVp->w = vp->w;
    outVp->h = vp->h;
    outVp->minDepth = m_vpMinDepth[0];
    outVp->maxDepth = m_vpMaxDepth[0];
    return outVp;
}

// FUNCTION: KTGL 0x1402d6470
void KtDx11ContextBase::Destroy() {
    if (!m_isDeferred) {
        KtDx11Device_DestroyContext(g_ktglDx11Device, this);
    }
}

// FUNCTION: KTGL 0x1402d6490
bool KtDx11ContextBase::MapDynamicBuffers() {
    ID3D11DeviceContext* d3dCtx = m_d3dCtx;
    ID3D11Buffer* vb = m_dynVB->m_d3dBuf;
    ID3D11Buffer* ib = m_dynIB->m_d3dBuf;
    D3D11_MAPPED_SUBRESOURCE mappedVB;
    D3D11_MAPPED_SUBRESOURCE mappedIB;
    HRESULT hrVB = d3dCtx->Map(vb, 0, (m_dynVBStart != 0) ? D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD, 0, &mappedVB);
    HRESULT hrIB = d3dCtx->Map(ib, 0, (m_dynIBStart != 0) ? D3D11_MAP_WRITE_NO_OVERWRITE : D3D11_MAP_WRITE_DISCARD, 0, &mappedIB);
    if (SUCCEEDED(hrVB) && SUCCEEDED(hrIB)) {
        m_batchVertCount = mappedVB.pData;
        m_mappedIB = mappedIB.pData;
        return true;
    }
    if (SUCCEEDED(hrVB)) {
        d3dCtx->Unmap(vb, 0);
    }
    if (SUCCEEDED(hrIB)) {
        d3dCtx->Unmap(ib, 0);
    }
    return false;
}

// FUNCTION: KTGL 0x1402d65d0
void KtDx11ContextBase::SetSamplerBorderColor(uint32_t stage, uint32_t color) {
    size_t st = (size_t)(int32_t)stage;
    if (m_srvDirty[st]++ == 0) {
        m_samplerDirty[st] = 0;
    }
    KtDx11SamplerKeyView* keys = (KtDx11SamplerKeyView*)m_samplerKeys[st];
    for (int32_t i = 0; i < 16; ++i) {
        if (keys[i].raw != (uint64_t)-1 && keys[i].borderColor != color) {
            keys[i].borderColor = color;
            m_samplerDirty[st] |= (1 << i);
        }
    }
    FuncD30F0(stage);
}

// FUNCTION: KTGL 0x1402d66a0
void KtDx11ContextBase::SetSamplerMaxAnisotropy(uint32_t stage, uint32_t aniso) {
    size_t st = (size_t)(int32_t)stage;
    if (m_srvDirty[st]++ == 0) {
        m_samplerDirty[st] = 0;
    }
    KtDx11SamplerKeyView* keys = (KtDx11SamplerKeyView*)m_samplerKeys[st];
    for (int32_t i = 0; i < 16; ++i) {
        if (keys[i].raw != (uint64_t)-1 && keys[i].maxAnisotropy != aniso) {
            keys[i].maxAnisotropy = aniso;
            m_samplerDirty[st] |= (1 << i);
        }
    }
    FuncD30F0(stage);
}

// FUNCTION: KTGL 0x1402d6780
void KtDx11ContextBase::SetSamplerMipLodBias(uint32_t stage, float bias) {
    size_t st = (size_t)(int32_t)stage;
    if (m_srvDirty[st]++ == 0) {
        m_samplerDirty[st] = 0;
    }
    KtDx11SamplerKeyView* keys = (KtDx11SamplerKeyView*)m_samplerKeys[st];
    for (uint32_t i = 0; i < 16; ++i) {
        KtDx11SamplerKeyView& k = keys[i];
        if (k.raw != (uint64_t)-1 && k.mipLodBias != bias) {
            k.mipLodBias = bias;
            m_samplerDirty[st] |= (1 << i);
        }
    }
    FuncD30F0(stage);
}

// FUNCTION: KTGL 0x1402d68a0
void KtDx11ContextBase::SetSamplerFilter(uint32_t stage, uint32_t minF, uint32_t magF, uint32_t mipF) {
    size_t st = (size_t)(int32_t)stage;
    if (m_srvDirty[st]++ == 0) {
        m_samplerDirty[st] = 0;
    }
    KtDx11SamplerKeyView* keys = (KtDx11SamplerKeyView*)m_samplerKeys[st];
    for (int32_t i = 0; i < 16; ++i) {
        if (keys[i].raw != (uint64_t)-1) {
            if (keys[i].minFilter != minF || keys[i].magFilter != magF || keys[i].mipFilter != mipF) {
                uint16_t w = *(uint16_t*)&keys[i].raw;
                w = (uint16_t)((w & 0xffc0) | (((((mipF & 3) << 2) | (magF & 3)) << 2) | (minF & 3)));
                *(uint16_t*)&keys[i].raw = w;
                m_samplerDirty[st] |= (1 << i);
            }
        }
    }
    FuncD30F0(stage);
}

// FUNCTION: KTGL 0x1402d69e0
void KtDx11ContextBase::SetSamplerAddress(uint32_t stage, uint32_t u, uint32_t v, uint32_t w) {
    size_t st = (size_t)(int32_t)stage;
    if (m_srvDirty[st]++ == 0) {
        m_samplerDirty[st] = 0;
    }
    KtDx11SamplerKeyView* keys = (KtDx11SamplerKeyView*)m_samplerKeys[st];
    for (int32_t i = 0; i < 16; ++i) {
        if (keys[i].raw != (uint64_t)-1) {
            if (keys[i].addrU != u || keys[i].addrV != v || keys[i].addrW != w) {
                uint16_t val = *(uint16_t*)&keys[i].raw;
                val = (uint16_t)((val & 0x03ff) | (((((w << 2) | (v & 3)) << 2) | (u & 3)) << 10));
                *(uint16_t*)&keys[i].raw = val;
                m_samplerDirty[st] |= (1 << i);
            }
        }
    }
    FuncD30F0(stage);
}

// FUNCTION: KTGL 0x1402d6b20
void KtDx11ContextBase::PopRenderTarget() {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    for (int32_t i = 0; i < cur->rtCount; ++i) {
        cur->rtSurfaces[i] = NULL;
    }
    cur->rtCount = 0;
    cur->dsSurface = NULL;
    cur->primarySurface = NULL;
    --m_rtStackTop;
}

// FUNCTION: KTGL 0x1402d6b90
bool KtDx11ContextBase::PrepareDraw(uint32_t primType) {
    ID3D11DeviceContext* d3dCtx = m_d3dCtx;
    KtDx11VertexShader* vs = m_vertexShader;
    int32_t pt = static_cast<int32_t>(primType);
    if (pt != m_primTopology) {
        D3D11_PRIMITIVE_TOPOLOGY topo;
        if (pt == 8) {
            topo = (D3D11_PRIMITIVE_TOPOLOGY)(m_field_2898 + 32);
        } else {
            topo = s_ktPrimTopoTable[pt];
        }
        if (topo == D3D11_PRIMITIVE_TOPOLOGY_UNDEFINED) {
            return false;
        }
        d3dCtx->IASetPrimitiveTopology(topo);
        m_primTopology = pt;
    }
    if (m_stateDirty != 0) {
        if (m_stateDirty & 8) {
            ID3D11InputLayout* il = KtDx11GetInputLayout(vs->m_inputSig, m_indexBuffer, vs, m_vbInputFlags, g_ktglDx11Device->m_inputLayoutCache);
            if (!il) {
                return false;
            }
            d3dCtx->IASetInputLayout(il);
            m_stateDirty &= ~8u;
        }
        if (m_stateDirty & 1) {
            ID3D11RasterizerState* rs = GetOrCreateRasterizerState(&m_rsKey);
            d3dCtx->RSSetState(rs);
            m_stateDirty &= ~1u;
        }
        if (m_stateDirty & 2) {
            ID3D11BlendState* bs = GetOrCreateBlendState(&m_bsKey);
            d3dCtx->OMSetBlendState(bs, NULL, 0xffffffff);
            m_stateDirty &= ~2u;
        }
        if (m_stateDirty & 4) {
            ID3D11DepthStencilState* ds = GetOrCreateDepthStencilState(&m_dsKey);
            d3dCtx->OMSetDepthStencilState(ds, m_stencilFront[1]);
            m_stateDirty &= ~4u;
        }
    }
    if (m_cbDirtyMask[0]) {
        FlushStageCBs(0, m_vertexShader);
    }
    if (m_hullShader && m_cbDirtyMask[1]) {
        FlushStageCBs(1, m_hullShader);
    }
    if (m_domainShader && m_cbDirtyMask[2]) {
        FlushStageCBs(2, m_domainShader);
    }
    if (m_geometryShader && m_cbDirtyMask[3]) {
        FlushStageCBs(3, m_geometryShader);
    }
    if (m_pixelShader && m_cbDirtyMask[4]) {
        FlushStageCBs(4, m_pixelShader);
    }
    return true;
}

// FUNCTION: KTGL 0x1402d6e30
KtDx11RtStackEntry* KtDx11ContextBase::PushRenderTarget(KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount) {
    if (m_rtStackTop >= m_rtStackCapacity - 1) {
        return NULL;
    }
    if (!ValidateRTStackPush(rts, ds, rtCount)) {
        return NULL;
    }
    KtDx11RtStackEntry* entry = &m_rtStack[++m_rtStackTop];
    entry->Setup(rts, ds, rtCount, *reinterpret_cast<const bool*>(&m_isDeferred));
    return entry;
}

// FUNCTION: KTGL 0x1402d8210
void KtDx11ContextBase::Set2DFactor(const KtFloat4* factor) {
    if (m_2dFactor.x == factor->x && m_2dFactor.y == factor->y &&
        m_2dFactor.z == factor->z && m_2dFactor.w == factor->w) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    __declspec(align(16)) struct KtFloat4Aligned { float v[4]; };
    KtFloat4Aligned val = *reinterpret_cast<const KtFloat4Aligned*>(factor);
    *reinterpret_cast<KtFloat4Aligned*>(&m_2dFactor) = val;
    if (m_in2DBatch && m_vertexShader == m_default2DVS) {
        uint32_t param = m_2dFactorCBParam;
        uint32_t slot = param >> 28;
        uint32_t off = param & 0xffff;
        memcpy(m_cbShadowBufs[0][slot] + off, &val, 16);
        m_cbDirtyMask[0] |= (uint32_t)(1 << slot);
    }
}

// FUNCTION: KTGL 0x1402d8300
void KtDx11ContextBase::SetSavedVertexShader(void* vs) {
    if (m_savedVertexShader == (KtDx11VertexShader*)vs) {
        return;
    }
    m_savedVertexShader = (KtDx11VertexShader*)vs;
    if (!m_in2DBatch) {
        return;
    }
    SetVertexShader(vs ? vs : (void*)m_default2DVS);
    if (!vs) {
        KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
        Update2DViewportConst(cur->viewports);
        uint32_t param = m_2dFactorCBParam;
        uint32_t slot = param >> 28;
        uint32_t off = param & 0xffff;
        *(KtFloat4*)(m_cbShadowBufs[0][slot] + off) = m_2dFactor;
        m_cbDirtyMask[0] |= (uint32_t)(1 << slot);
    }
}

// FUNCTION: KTGL 0x1402d83d0
void KtDx11ContextBase::Set2DDepthRange(float a, float b) {
    if (m_2dScaleX == a && m_2dScaleY == b) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_2dScaleX = a;
    m_2dScaleY = b;
    if (m_in2DBatch && m_vertexShader == m_default2DVS) {
        KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
        Update2DViewportConst(cur->viewports);
    }
}

// FUNCTION: KTGL 0x1402d84b0
void KtDx11ContextBase::SetFixedPixelShader(int32_t mode, void* ps) {
    if (m_fixedPsMode != mode) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        m_fixedPsMode = mode;
    }
    if (m_pixelShaderOverride != (KtDx11PixelShader*)ps) {
        if (mode == 5 && m_batchVertCount) {
            Flush2DBatch();
        }
        m_pixelShaderOverride = (KtDx11PixelShader*)ps;
        m_default2DPS[5] = (KtDx11PixelShader*)ps;
    }
    if (m_in2DBatch) {
        SetPixelShader(m_default2DPS[mode]);
    }
}

// FUNCTION: KTGL 0x1402d8560
void KtDx11ContextBase::Update2DViewportConst(const KtRect* vp) {
    __declspec(align(16)) KtFloat4 v;
    v.x = (m_2dScaleX + m_2dScaleX) / (float)vp->w;
    v.y = (m_2dScaleY * -2.0f) / (float)vp->h;
    v.z = -1.0f;
    v.w = 1.0f;
    uint32_t param = m_2dViewportCBParam;
    uint32_t slot = param >> 28;
    uint32_t off = param & 0xffff;
    *(KtFloat4*)(m_cbShadowBufs[0][slot] + off) = v;
    m_cbDirtyMask[0] |= (uint32_t)(1 << slot);
}

// FUNCTION: KTGL 0x1402d8620
void KtDx11ContextBase::SetBlendFuncAll(uint32_t func) {
    if (m_blendFunc[0] == func) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_blendFunc[0] = func;
    uint32_t packed = KtPackBlendFunc(func);
    m_bsKey.flags = packed | (m_bsKey.flags & 0xc00000ffu);
    m_bsKey.flags &= ~0x40000000u;
    for (int i = 0; i < 7; ++i) {
        m_blendFunc[i + 1] = func;
        m_bsKey.rtFuncs[i] = func;
    }
    m_stateDirty |= 2;
}

// FUNCTION: KTGL 0x1402d8710
void KtDx11ContextBase::SetBlendFunc(int32_t rtIdx, uint32_t func) {
    uint32_t idx = (uint32_t)rtIdx;
    uint32_t* funcs = m_blendFunc;
    if ((funcs[idx] & 0x7fffffff) == func) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    if (idx == 0) {
        m_bsKey.flags = (m_bsKey.flags & 0xc00000ff) | KtPackBlendFunc(func);
    } else {
        m_bsKey.rtFuncs[idx - 1] = func;
    }
    funcs[idx] = func;
    funcs[0] &= 0x7fffffff;
    m_bsKey.flags &= 0xbfffffff;
    for (uint32_t i = 0; i < 8u; ++i) {
        if (funcs[i] != func) {
            funcs[0] |= 0x80000000;
            m_bsKey.flags |= 0x40000000;
            break;
        }
    }
    m_stateDirty |= 2;
}

// FUNCTION: KTGL 0x1402d8860
void KtDx11ContextBase::SetAlphaTestFunc(uint32_t func, uint32_t ref) {
    if (m_alphaTestFunc == func && m_alphaTestRef == ref) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_alphaTestFunc = func;
    m_alphaTestRef = ref;
    UpdateAlphaTestConst();
    if (m_pixelShader && m_pixelShader->m_alphaTestCBParam) {
        KtWriteStageCBFloat(this, 4, &m_pixelShader->m_alphaTestCBParam, m_alphaTestRefFloat);
    }
}

// FUNCTION: KTGL 0x1402d8920
void KtDx11RtStackEntry::Setup(KtDx11Surface** rts, KtDx11Surface* ds, int32_t count, bool useSurfaceRects) {
    rtCount = count;
    for (int32_t i = 0; i < count; ++i) {
        rtSurfaces[i] = rts[i];
    }
    dsSurface = ds;
    KtDx11Surface* primary = (count > 0) ? rts[0] : ds;
    primarySurface = primary;
    vpCount = 1;
    if (useSurfaceRects) {
        scissorRects = (KtRect*)primary->m_clearParam1;
        viewports = (KtRect*)primary->m_clearParam0;
    } else {
        scissorRects = localScissors;
        viewports = localViewports;
    }
}

// FUNCTION: KTGL 0x1402d89d0
void KtDx11ContextBase::SetStructuredBuffer(uint32_t stage, uint32_t slot, void* buf) {
    int32_t st = static_cast<int32_t>(stage);
    int32_t sl = static_cast<int32_t>(slot);
    KtSetSrvFn fn = s_ktSetSrvFns[st];
    ID3D11ShaderResourceView** row = m_srvs[st];
    ID3D11ShaderResourceView* srv = buf ? ((KtDx11StructuredBuffer*)buf)->m_srv : NULL;
    if (row[sl] == srv) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    (m_d3dCtx->*fn)(slot, 1, &srv);
    row[sl] = srv;
}

// FUNCTION: KTGL 0x1402d8a90
void KtDx11ContextBase::SetComputeUav(uint32_t slot, void* uav) {
    size_t sl = (size_t)(int32_t)slot;
    if (m_csUavs[sl] == (ID3D11UnorderedAccessView*)uav) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_csUavs[sl] = (ID3D11UnorderedAccessView*)uav;
    m_d3dCtx->CSSetUnorderedAccessViews(slot, 1, reinterpret_cast<ID3D11UnorderedAccessView**>(&uav), NULL);
}

// FUNCTION: KTGL 0x1402d8b30
void KtDx11ContextBase::SetClipPlane(int32_t idx, const float* plane) {
    struct __declspec(align(16)) KtFloat4A {
        float x, y, z, w;
    };
    KtFloat4A* dst = reinterpret_cast<KtFloat4A*>(m_clipPlanes[idx]);
    if (plane[0] == dst->x &&
        plane[1] == dst->y &&
        plane[2] == dst->z &&
        plane[3] == dst->w) {
        return;
    }
    *dst = *reinterpret_cast<const KtFloat4A*>(plane);
    UpdateClipPlanesConst();
    if (m_vertexShader && m_vertexShader->m_clipPlaneCount > (uint32_t)idx) {
        KtDx11ContextBase_FlushVS(this, m_vertexShader, 0);
    }
    if (m_domainShader && m_domainShader->m_clipPlaneCount > (uint32_t)idx) {
        KtDx11ContextBase_FlushDS(this, m_domainShader, 2);
    }
    if (m_geometryShader && m_geometryShader->m_clipPlaneCount > (uint32_t)idx) {
        KtDx11ContextBase_FlushGS(this, m_geometryShader, 3);
    }
}

// FUNCTION: KTGL 0x1402d8c30
void KtDx11ContextBase::SetConstantBuffer(uint32_t stage, uint32_t slot, KtDx11ConstantBuffer* cb) {
    int32_t st = static_cast<int32_t>(stage);
    int32_t sl = static_cast<int32_t>(slot);
    ID3D11Buffer* raw = cb ? cb->m_d3dBuf : NULL;
    ID3D11Buffer* buf = raw;
    if (m_d3dCBs[st][sl] == raw) {
        return;
    }
    (m_d3dCtx->*s_ktSetCBFns[st])(sl, 1, &buf);
    m_d3dCBs[st][sl] = buf;
    m_cbSizes[st][sl] = cb ? (uint32_t)cb->m_size : 0u;
    m_cbDirtyMask[st] &= ~(1 << sl);
}

// FUNCTION: KTGL 0x1402d8d10
void KtDx11ContextBase::SetCullMode(uint32_t mode) {
    if (m_cullMode == mode) {
        return;
    }
    *(uint32_t*)&m_rsKey &= 0xfffffff9;
    m_cullMode = mode;
    *(uint32_t*)&m_rsKey |= ((mode & 3) << 1);
    m_stateDirty |= 1;
}

// FUNCTION: KTGL 0x1402d8d50
void KtDx11ContextBase::SetDepthBias(float bias, float slope) {
    if (m_depthBias == bias && m_slopeScaledDepthBias == slope) {
        return;
    }
    m_depthBias = bias;
    m_slopeScaledDepthBias = slope;
    if (m_depthBiasEnable) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        UpdateDepthBias();
        m_stateDirty |= 1;
    }
}

// FUNCTION: KTGL 0x1402d8dd0
void KtDx11ContextBase::SetFillMode(uint32_t mode) {
    if (m_fillMode == mode) {
        return;
    }
    if (g_ktglFillModeTable[(int32_t)(mode - 1)] < 0) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    *(uint32_t*)&m_rsKey &= 0xfffffffe;
    m_fillMode = mode;
    *(uint32_t*)&m_rsKey |= (mode != 3 ? 1u : 0u);
    m_stateDirty |= 1;
}

// FUNCTION: KTGL 0x1402d8e50
void KtDx11ContextBase::SetComputeShader(void* csPtr) {
    KtDx11ComputeShader* cs = (KtDx11ComputeShader*)csPtr;
    if (m_computeShader == cs) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_computeShader = cs;
    m_d3dCtx->CSSetShader(cs ? (ID3D11ComputeShader*)cs->m_d3dShader : NULL, NULL, 0);
    if (cs) {
        BindShaderCBs(5, cs);
    }
}

// FUNCTION: KTGL 0x1402d8ee0
void KtDx11ContextBase::SetDomainShader(void* dsPtr) {
    KtDx11DomainShader* ds = (KtDx11DomainShader*)dsPtr;
    if (m_domainShader == ds) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_domainShader = ds;
    m_d3dCtx->DSSetShader(ds ? (ID3D11DomainShader*)ds->m_d3dShader : NULL, NULL, 0);
    if (ds) {
        if (ds->m_clipPlaneCount > 0) {
            KtDx11ContextBase_FlushDS(this, ds, 2);
        }
        BindShaderCBs(2, ds);
    }
}

// FUNCTION: KTGL 0x1402d8f90
void KtDx11ContextBase::SetGeometryShader(void* gsPtr) {
    KtDx11GeometryShader* gs = (KtDx11GeometryShader*)gsPtr;
    if (m_geometryShader == gs) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_geometryShader = gs;
    m_d3dCtx->GSSetShader(gs ? (ID3D11GeometryShader*)gs->m_d3dShader : NULL, NULL, 0);
    if (gs) {
        if (gs->m_pointSizeCBParam) {
            KtWriteStageCBFloat(this, 3, gs->m_pointSizeCBParam, m_pointSize);
        }
        if (gs->m_pointSpriteModeCBParam) {
            KtWriteStageCBU32(this, 3, gs->m_pointSpriteModeCBParam, m_pointSpriteMode);
        }
        if (gs->m_invViewportCBParam) {
            KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
            if (cur) {
                KtRect* vp = cur->viewports;
                uint32_t param = gs->m_invViewportCBParam;
                uint32_t slot = param >> 28;
                uint32_t off = param & 0xffff;
                float inv[2];
                inv[0] = 1.0f / (float)vp->w;
                inv[1] = 1.0f / (float)vp->h;
                *(uint64_t*)(m_cbShadowBufs[3][slot] + off) = *(uint64_t*)inv;
                m_cbDirtyMask[3] |= (uint32_t)(1 << slot);
            }
        }
        if (gs->m_clipPlaneCount > 0) {
            KtDx11ContextBase_FlushGS(this, gs, 3);
        }
        BindShaderCBs(3, gs);
    }
}

// FUNCTION: KTGL 0x1402d9160
void KtDx11ContextBase::SetHullShader(void* hsPtr) {
    KtDx11HullShader* hs = (KtDx11HullShader*)hsPtr;
    if (m_hullShader == hs) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_hullShader = hs;
    m_d3dCtx->HSSetShader(hs ? (ID3D11HullShader*)hs->m_d3dShader : NULL, NULL, 0);
    if (hs) {
        BindShaderCBs(1, hs);
        if (hs->m_patchControlPoints != m_field_2898) {
            if (m_primTopology == 8) {
                m_primTopology = 9;
            }
            m_field_2898 = hs->m_patchControlPoints;
        }
    }
}

// FUNCTION: KTGL 0x1402d9220
void KtDx11ContextBase::SetPixelShader(void* psPtr) {
    KtDx11PixelShader* ps = (KtDx11PixelShader*)psPtr;
    if (m_pixelShader == ps) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    if (ps) {
        m_d3dCtx->PSSetShader((ID3D11PixelShader*)ps->m_d3dShader, NULL, 0);
        m_pixelShader = ps;
        if (ps->m_alphaTestCBParam) {
            KtWriteStageCBFloat(this, 4, &ps->m_alphaTestCBParam, m_alphaTestRefFloat);
        }
        BindShaderCBs(4, ps);
    } else {
        m_d3dCtx->PSSetShader(NULL, NULL, 0);
        m_pixelShader = NULL;
    }
}

// FUNCTION: KTGL 0x1402d9310
void KtDx11ContextBase::SetVertexShader(void* vsPtr) {
    KtDx11VertexShader* vs = (KtDx11VertexShader*)vsPtr;
    if (m_vertexShader == vs) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    if (vs) {
        m_d3dCtx->VSSetShader((ID3D11VertexShader*)vs->m_d3dShader, NULL, 0);
        if (!m_vertexShader || m_vertexShader->m_inputSig != vs->m_inputSig) {
            m_stateDirty |= 8;
        }
        m_vertexShader = vs;
        if (vs->m_clipPlaneCount > 0) {
            KtDx11ContextBase_FlushVS(this, vs, 0);
        }
        BindShaderCBs(0, vs);
    } else {
        m_d3dCtx->VSSetShader(NULL, NULL, 0);
        m_vertexShader = NULL;
    }
}

// FUNCTION: KTGL 0x1402d93f0
void KtDx11ContextBase::SetInputLayout(void* ilPtr) {
    KtDx11IndexBuffer* ib = (KtDx11IndexBuffer*)ilPtr;
    if (m_inputLayout == ib) {
        return;
    }
    m_inputLayout = ib;
    if (ib) {
        m_d3dCtx->IASetIndexBuffer(ib->m_d3dBuf, ib->m_format, 0);
    } else {
        m_d3dCtx->IASetIndexBuffer(NULL, DXGI_FORMAT_R32_UINT, 0);
    }
}

// FUNCTION: KTGL 0x1402d9440
void KtDx11ContextBase::ResetDefault2DStatesBase() {
    if (m_blendEnable[0] != 1) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        ((uint8_t*)&m_bsKey.flags)[0] |= 1;
        m_stateDirty |= 2;
        m_blendEnable[0] = true;
    }
    SetBlendFuncAll(0x554400);
    SetAlphaTestEnable(false);
    SetAlphaTestFunc(4, 0x64);
    if (m_depthTestEnable != 1) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        m_dsKey.flags |= 1;
        m_stateDirty |= 4;
        m_depthTestEnable = true;
    }
    if (m_depthFunc != 3) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        m_dsKey.flags = (m_dsKey.flags & 0xffffffef) | 0xc;
        m_stateDirty |= 4;
        m_depthFunc = 3;
    }
    if (m_stencilEnable) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        m_dsKey.flags &= 0xffffffdf;
        m_stateDirty |= 4;
        m_stencilEnable = false;
    }
    if (m_fillMode != 3 && g_ktglFillModeTable[2] >= 0) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        *(uint32_t*)&m_rsKey &= 0xfffffffe;
        m_stateDirty |= 1;
        m_fillMode = 3;
    }
    if (m_cullMode != 1) {
        *(uint32_t*)&m_rsKey = (*(uint32_t*)&m_rsKey & 0xfffffffb) | 2;
        m_stateDirty |= 1;
        m_cullMode = 1;
    }
    if (m_colorWriteRGB[0] != 7 || m_colorWriteAlpha[0] != 1) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        m_bsKey.colorMask |= 0xf;
        m_stateDirty |= 2;
        m_colorWriteRGB[0] = 7;
        m_colorWriteAlpha[0] = true;
    }
    if (m_depthWriteEnable != 1) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        m_dsKey.flags |= 2;
        m_stateDirty |= 4;
        m_depthWriteEnable = true;
    }
    if (m_fixedPsMode != 4) {
        if (m_batchVertCount) {
            Flush2DBatch();
        }
        m_fixedPsMode = 4;
    }
    if (m_pixelShaderOverride != NULL) {
        m_pixelShaderOverride = NULL;
        m_default2DPS[5] = NULL;
    }
    if (m_in2DBatch) {
        SetPixelShader(m_default2DPS[4]);
    }
}

// FUNCTION: KTGL 0x1402d9700
void KtDx11ContextBase::ResetStatesBase() {
    m_cullMode = 2;
    m_fillMode = 3;
    m_scissorEnable = false;
    m_depthClipEnable = false;
    m_depthBiasEnable = false;
    m_depthBias = 0.0f;
    m_slopeScaledDepthBias = 0.0f;
    m_rsKey = 4;
    for (int i = 0; i < 8; ++i) {
        m_colorWriteRGB[i] = 7;
        m_colorWriteAlpha[i] = true;
        m_blendEnable[i] = false;
    }
    m_blendFunc[0] = 0x1100;
    for (int i = 1; i < 8; ++i) {
        m_blendFunc[i] = 0x1100;
    }
    memset(&m_bsKey, 0, 16);
    struct KtBsKeyBF { uint32_t colorMask; uint32_t lo : 8; uint32_t b8 : 1; uint32_t mid : 10; uint32_t b19 : 1; uint32_t hi : 12; };
    KtBsKeyBF* bk = reinterpret_cast<KtBsKeyBF*>(&m_bsKey);
    bk->lo = 0;
    bk->colorMask = 0xffffffff;
    bk->b8 = 1;
    bk->mid = 0;
    bk->b19 = 1;
    bk->hi = 0;
    m_bsKey.rtFuncsPtr = m_bsKey.rtFuncs;
    for (int i = 0; i < 7; ++i) {
        m_bsKey.rtFuncs[i] = 0x1100;
    }
    m_alphaTestEnable = false;
    m_depthTestEnable = true;
    m_depthWriteEnable = true;
    m_depthFunc = 1;
    m_vpMinDepth[0] = 0.0f;
    m_stencilEnable = false;
    m_stencilFront[0] = 7;
    m_stencilFront[1] = 0;
    m_stencilFront[2] = 0xff;
    m_stencilBack[0] = 0;
    m_stencilRef = 0xff;
    m_stencilBack[1] = 0;
    m_stencilBack[2] = 0;
    struct KtDsKeyBF {
        uint32_t depthEnable : 1; uint32_t depthWrite : 1; uint32_t stencilEnable : 1; uint32_t depthFunc : 3;
        uint32_t readMask : 8; uint32_t writeMask : 8; uint32_t rest : 10;
        uint16_t frontFail : 3; uint16_t frontDepthFail : 3; uint16_t frontPass : 3; uint16_t frontFunc : 3; uint16_t frontRest : 4;
        uint16_t backFail : 3; uint16_t backDepthFail : 3; uint16_t backPass : 3; uint16_t backFunc : 3; uint16_t backRest : 4;
    };
    memset(&m_dsKey, 0, 8);
    KtDsKeyBF* dk = reinterpret_cast<KtDsKeyBF*>(&m_dsKey);
    dk->depthEnable = 1;
    dk->depthWrite = 1;
    dk->stencilEnable = 1;
    dk->depthFunc = 0;
    dk->readMask = 0xff;
    dk->writeMask = 0xff;
    dk->frontFail = 0;
    dk->frontDepthFail = 0;
    dk->frontPass = 0;
    dk->frontFunc = 7;
    dk->backFail = 0;
    dk->backDepthFail = 0;
    dk->backPass = 0;
    dk->backFunc = 7;
    m_field_f0 = 2;
    m_alphaTestFunc = 7;
    m_alphaTestRef = 0;
    m_vpMaxDepth[0] = 1.0f;
    m_field_1da = 0;
    m_field_1e0 = (uint32_t)-1;
    m_clipPlaneMask = 0;
    m_clipPlanes[0][0] = 0.0f;
    m_clipPlanes[0][1] = 0.0f;
    m_clipPlanes[1][0] = 0.0f;
    m_clipPlanes[1][1] = 0.0f;
    m_clipPlanes[0][2] = 0.0f;
    m_clipPlanes[0][3] = 0.0f;
    m_clipPlanes[1][2] = 0.0f;
    m_clipPlanes[1][3] = 0.0f;
    m_clipPlanes[2][0] = 0.0f;
    m_clipPlanes[2][1] = 0.0f;
    m_clipPlanes[2][2] = 0.0f;
    m_clipPlanes[2][3] = 0.0f;
    m_clipPlanes[3][0] = 0.0f;
    m_clipPlanes[3][1] = 0.0f;
    m_clipPlanes[3][2] = 0.0f;
    m_clipPlanes[3][3] = 0.0f;
    m_clipPlanes[4][0] = 0.0f;
    m_clipPlanes[4][1] = 0.0f;
    m_clipPlanes[4][2] = 0.0f;
    m_clipPlanes[4][3] = 0.0f;
    m_clipPlanes[5][0] = 0.0f;
    m_clipPlanes[5][1] = 0.0f;
    m_clipPlanes[5][2] = 0.0f;
    m_clipPlanes[5][3] = 0.0f;
    m_clipPlanes[6][0] = 0.0f;
    m_clipPlanes[6][1] = 0.0f;
    m_clipPlanes[6][2] = 0.0f;
    m_clipPlanes[6][3] = 0.0f;
    m_clipPlanes[7][0] = 0.0f;
    m_clipPlanes[7][1] = 0.0f;
    m_clipPlanes[7][2] = 0.0f;
    m_clipPlanes[7][3] = 0.0f;
    m_pointSpriteMode = 0;
    m_pointSize = 1.0f;
    m_fixedPsMode = 4;
    m_field_a0 = NULL;
    for (int i = 0; i < 3; ++i) {
        m_field_288[i] = NULL;
        m_field_2a0[i] = 0;
    }
    m_vertexShader = NULL;
    m_pixelShader = NULL;
    m_geometryShader = NULL;
    m_hullShader = NULL;
    m_domainShader = NULL;
    m_computeShader = NULL;
    m_savedVertexShader = NULL;
    m_pixelShaderOverride = NULL;
    m_inputLayout = NULL;
    m_indexBuffer = NULL;
    for (int i = 0; i < 32; ++i) {
        m_vertexBuffers[i] = NULL;
        m_vbStrides[i] = 0;
        m_vbOffsets[i] = 0;
        m_vbInputFlags[i] = 1;
    }
    m_stateDirty |= 7;
}

// FUNCTION: KTGL 0x1402d9a90
void KtDx11ContextBase::SetSamplerState(uint32_t slot, void* uavPtr) {
    int32_t sl = (int32_t)slot;
    ID3D11UnorderedAccessView* uav = (ID3D11UnorderedAccessView*)uavPtr;
    if (m_omUavs[sl] == uav) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_omUavs[sl] = uav;
    if (uav) {
        uint32_t next = (uint32_t)(sl + 1);
        m_field_20e0 = (next >= m_field_20e0) ? next : m_field_20e0;
    } else if (sl >= (int32_t)(m_field_20e0 - 1)) {
        int32_t i = sl - 1;
        while (i >= 0 && m_omUavs[i] == NULL) {
            --i;
        }
        m_field_20e0 = (uint32_t)(i + 1);
    }
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (cur && sl >= cur->rtCount) {
        ApplyRenderTargets();
    }
}

// FUNCTION: KTGL 0x1402d9ba0
void KtDx11ContextBase::SetSampleMaskOrFactor(float val) {
    if (m_pointSize == val) {
        return;
    }
    m_pointSize = val;
    if (m_geometryShader && m_geometryShader->m_pointSizeCBParam) {
        uint32_t param = m_geometryShader->m_pointSizeCBParam;
        uint32_t slot = param >> 28;
        uint32_t off = param & 0xffff;
        memcpy(m_cbShadowBufs[3][slot] + off, &val, sizeof(float));
        m_cbDirtyMask[3] |= (uint32_t)(1 << slot);
    }
}

// FUNCTION: KTGL 0x1402d9c20
void KtDx11ContextBase::SetAlphaToCoverage(uint32_t val) {
    if (m_pointSpriteMode == val) {
        return;
    }
    m_pointSpriteMode = val;
    if (m_geometryShader && m_geometryShader->m_pointSpriteModeCBParam) {
        KtWriteStageCBU32(this, 3, m_geometryShader->m_pointSpriteModeCBParam, val);
    }
}

// FUNCTION: KTGL 0x1402d9c80
void KtDx11ContextBase::ApplyRenderTargets() {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    ID3D11RenderTargetView* rtvs[8];
    uint32_t count = (uint32_t)cur->rtCount;
    for (uint32_t i = 0; i < count; ++i) {
        rtvs[i] = (ID3D11RenderTargetView*)cur->rtSurfaces[i]->m_view;
        UnbindResourceFromSrvs(cur->rtSurfaces[i]->m_resource);
    }
    ID3D11DepthStencilView* dsv = NULL;
    if (cur->dsSurface) {
        dsv = (ID3D11DepthStencilView*)cur->dsSurface->m_view;
        UnbindResourceFromSrvs(cur->dsSurface->m_resource);
    }
    if (m_field_20e0 > count) {
        m_d3dCtx->OMSetRenderTargetsAndUnorderedAccessViews(
            count, rtvs, dsv, count, m_field_20e0 - count, &m_omUavs[count], NULL);
    } else {
        m_d3dCtx->OMSetRenderTargets(count, rtvs, dsv);
    }
    bool clip = cur->primarySurface->m_depthClipFlag ? m_depthClipEnable : false;
    *(uint32_t*)&m_rsKey = (*(uint32_t*)&m_rsKey & 0xffffffef) | (clip ? 0x10u : 0u);
    m_stateDirty |= 1;
}

// FUNCTION: KTGL 0x1402d9e60
void KtDx11ContextBase::SetScissorRect(const KtRect* rect) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    cur->scissorRects[0] = *rect;
    ApplyScissorRects(cur->vpCount, cur->scissorRects);
}

// FUNCTION: KTGL 0x1402d9ef0
void KtDx11ContextBase::SetScissorRects(uint32_t count, const KtRect* rects) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    for (uint32_t i = 0; i < count; ++i) {
        cur->scissorRects[i] = rects[i];
    }
    ApplyScissorRects(cur->vpCount, cur->scissorRects);
}

// FUNCTION: KTGL 0x1402d9fc0
void KtDx11ContextBase::ApplyScissorRects(uint32_t count, const KtRect* rects) {
    D3D11_RECT d3dRects[16];
    for (uint32_t i = 0; i < count; ++i) {
        int32_t x = rects[i].x;
        int32_t y = rects[i].y;
        d3dRects[i].top = y;
        d3dRects[i].left = x;
        d3dRects[i].right = x + rects[i].w;
        d3dRects[i].bottom = y + rects[i].h;
    }
    m_d3dCtx->RSSetScissorRects(count, d3dRects);
}

// FUNCTION: KTGL 0x1402da0a0
void KtDx11ContextBase::SetStencilFront(uint32_t a, uint32_t b, uint32_t c) {
    if (m_stencilFront[0] == a && m_stencilFront[1] == b && m_stencilFront[2] == c) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_dsKey.flags &= 0xffffc03f;
    m_dsKey.frontOp &= 0xf1ff;
    m_dsKey.backOp &= 0xf1ff;
    m_stencilFront[0] = a;
    uint16_t funcBits = (uint16_t)((a & 7) << 9);
    m_dsKey.frontOp |= funcBits;
    m_dsKey.backOp |= funcBits;
    m_dsKey.flags |= ((c & 0xff) << 6);
    m_stateDirty |= 4;
    m_stencilFront[1] = b;
    m_stencilFront[2] = c;
}

// FUNCTION: KTGL 0x1402da190
void KtDx11ContextBase::SetStencilBack(uint32_t a, uint32_t b, uint32_t c) {
    if (m_stencilBack[0] == a && m_stencilBack[1] == b && m_stencilBack[2] == c) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    struct KtStencilOpBits {
        uint16_t fail : 3;
        uint16_t zfail : 3;
        uint16_t pass : 3;
        uint16_t func : 3;
    };
    KtStencilOpBits* fop = reinterpret_cast<KtStencilOpBits*>(&m_dsKey.frontOp);
    KtStencilOpBits* bop = reinterpret_cast<KtStencilOpBits*>(&m_dsKey.backOp);
    m_stencilBack[1] = b;
    m_dsKey.frontOp &= 0xfff8;
    m_dsKey.backOp &= 0xfff8;
    m_stencilBack[2] = c;
    m_stencilBack[0] = a;
    uint16_t a3 = static_cast<uint16_t>(a & 7);
    fop->fail = a3;
    fop->zfail = static_cast<uint16_t>(b);
    fop->pass = static_cast<uint16_t>(c);
    bop->fail = a3;
    bop->zfail = static_cast<uint16_t>(b);
    bop->pass = static_cast<uint16_t>(c);
    m_stateDirty |= 4;
}

// FUNCTION: KTGL 0x1402da2c0
void KtDx11ContextBase::SetTextureSliceBase(uint32_t stage, uint32_t slot, KtDx11TextureSliceObj* texObj, int32_t sliceIdx) {
    if (!texObj || !texObj->m_slices) {
        return;
    }
    KtDx11SubTextureEntry* entry = &texObj->m_slices[sliceIdx];
    if (!entry || !entry->m_srv) {
        return;
    }
    KtDx11Texture* tex = (KtDx11Texture*)&texObj->m_resource;
    ID3D11ShaderResourceView* saved = tex->m_srv;
    tex->m_srv = entry->m_srv;
    SetTexture(stage, slot, tex);
    tex->m_srv = saved;
}

// FUNCTION: KTGL 0x1402da340
void KtDx11ContextBase::SetStencilRef(uint32_t ref) {
    if (m_stencilRef == ref) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_dsKey.flags = (m_dsKey.flags & 0xffc03fff) | ((ref & 0xff) << 14);
    m_stateDirty |= 4;
    m_stencilRef = ref;
}

// FUNCTION: KTGL 0x1402da3b0
void KtDx11ContextBase::SetStreamOutBuffer(uint32_t slot, void* buf, uint32_t offset) {
    size_t sl = (size_t)(int32_t)slot;
    ID3D11Buffer* b = (ID3D11Buffer*)buf;
    if (m_soBuffers[sl] == b && m_soOffsets[sl] == offset) {
        return;
    }
    m_soBuffers[sl] = b;
    m_soOffsets[sl] = offset;
    m_d3dCtx->SOSetTargets(4, m_soBuffers, m_soOffsets);
}

// FUNCTION: KTGL 0x1402da420
void KtDx11ContextBase::SetTexture(uint32_t stage, uint32_t slot, KtDx11Texture* tex) {
    int32_t st = static_cast<int32_t>(stage);
    int32_t sl = static_cast<int32_t>(slot);
    ID3D11ShaderResourceView** srvRow = m_srvs[st];
    KtSetSrvFn srvFn = s_ktSetSrvFns[st];
    KtSetSamplerFn smpFn = s_ktSetSamplerFns[st];
    uint64_t* smpRow = m_samplerKeys[st];
    if (!tex) {
        if (srvRow[sl] && m_batchVertCount) {
            Flush2DBatch();
        }
        if (m_d3dCtx) {
            ID3D11ShaderResourceView* nullSrv = NULL;
            (m_d3dCtx->*srvFn)(slot, 1, &nullSrv);
            (m_d3dCtx->*smpFn)(slot, 1, &m_defaultSampler);
        }
        srvRow[sl] = NULL;
        smpRow[sl] = (uint64_t)-1;
        return;
    }
    struct KtTexFlagsBF { uint16_t pad : 15; uint16_t isSrgb : 1; };
    ID3D11ShaderResourceView* srv = *reinterpret_cast<ID3D11ShaderResourceView**>(
        reinterpret_cast<uint8_t*>(tex) + (reinterpret_cast<const KtTexFlagsBF*>(&tex->m_flags)->isSrgb == 1 ? 0x10u : 0x08u));
    if (!srv) {
        return;
    }
    bool srvChanged = (srvRow[sl] != srv);
    uint64_t newKey = tex->m_samplerKey;
    uint64_t oldKey = smpRow[sl];
    if ((newKey != oldKey || srvChanged) && m_batchVertCount) {
        Flush2DBatch();
    }
    if (newKey != oldKey) {
        ID3D11SamplerState* smp = GetOrCreateSamplerState(&tex->m_samplerKey);
        (m_d3dCtx->*smpFn)(slot, 1, &smp);
        smpRow[sl] = tex->m_samplerKey;
    }
    if (srvChanged) {
        (m_d3dCtx->*srvFn)(slot, 1, &srv);
        srvRow[sl] = srv;
    }
}

// FUNCTION: KTGL 0x1402da630
void KtDx11ContextBase::SetTextureWithFormatBase(uint32_t stage, uint32_t slot, KtDx11Texture* tex, uint32_t fmt) {
    if (!tex || fmt == (uint32_t)(tex->m_flags & 0x7f)) {
        SetTexture(stage, slot, tex);
        return;
    }
    int32_t st = static_cast<int32_t>(stage);
    int32_t sl = static_cast<int32_t>(slot);
    KtSetSrvFn srvFn = s_ktSetSrvFns[st];
    KtSetSamplerFn smpFn = s_ktSetSamplerFns[st];
    ID3D11ShaderResourceView** srvRow = m_srvs[st];
    uint64_t* smpRow = m_samplerKeys[st];
    if (fmt != tex->m_altFormat) {
        if (tex->m_altSrv) {
            tex->m_altSrv->Release();
            tex->m_altSrv = NULL;
        }
        uint16_t flags = tex->m_flags;
        tex->m_altFormat = 0x7d;
        uint32_t mips = (flags >> 10) & 0x1f;
        uint32_t arrFlag = flags >> 15;
        KtDx11Device* dev = g_ktglDx11Device;
        switch ((flags >> 7) & 7) {
        case 0:
            tex->m_altSrv = KtDx11Device_CreateSrv2D(dev, tex->m_resource, fmt, arrFlag, mips, false);
            break;
        case 1:
            tex->m_altSrv = KtDx11Device_CreateSrvCube(dev, tex->m_resource, fmt, arrFlag, mips, false);
            break;
        case 2:
            tex->m_altSrv = KtDx11Device_CreateSrv3D(dev, tex->m_resource, fmt, arrFlag, mips);
            break;
        case 3:
            tex->m_altSrv = KtDx11Device_CreateSrv2D(dev, tex->m_resource, fmt, arrFlag, mips, true);
            break;
        case 4:
            tex->m_altSrv = KtDx11Device_CreateSrvCube(dev, tex->m_resource, fmt, arrFlag, mips, true);
            break;
        }
        if (!tex->m_altSrv) {
            return;
        }
        tex->m_altFormat = (uint8_t)fmt;
    }
    uint64_t oldKey = smpRow[sl];
    uint64_t newKey = tex->m_samplerKey;
    ID3D11ShaderResourceView* oldSrv = srvRow[sl];
    ID3D11ShaderResourceView* altSrv = tex->m_altSrv;
    if ((oldKey != newKey || oldSrv != altSrv) && m_batchVertCount) {
        Flush2DBatch();
    }
    if (oldKey != newKey) {
        ID3D11SamplerState* smp = GetOrCreateSamplerState(&tex->m_samplerKey);
        (m_d3dCtx->*smpFn)(slot, 1, &smp);
        smpRow[sl] = tex->m_samplerKey;
    }
    if (oldSrv != altSrv) {
        (m_d3dCtx->*srvFn)(slot, 1, &tex->m_altSrv);
        srvRow[sl] = tex->m_altSrv;
    }
}

// FUNCTION: KTGL 0x1402da8f0
void KtDx11ContextBase::SetTextureWithSampler(uint32_t stage, uint32_t slot, void* texPtr) {
    int32_t st = static_cast<int32_t>(stage);
    int32_t sl = static_cast<int32_t>(slot);
    KtDx11Texture* tex = (KtDx11Texture*)texPtr;
    KtSetSrvFn srvFn = s_ktSetSrvFns[st];
    struct KtTexFlagsBF { uint16_t pad : 15; uint16_t isSrgb : 1; };
    ID3D11ShaderResourceView** row = m_srvs[st];
    ID3D11ShaderResourceView* srv = tex ? *reinterpret_cast<ID3D11ShaderResourceView**>(
        reinterpret_cast<uint8_t*>(tex) + (reinterpret_cast<const KtTexFlagsBF*>(&tex->m_flags)->isSrgb == 1 ? 0x10u : 0x08u)) : NULL;
    if (row[sl] == srv) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    (m_d3dCtx->*srvFn)(slot, 1, &srv);
    row[sl] = srv;
}

// FUNCTION: KTGL 0x1402da9d0
bool KtDx11ContextBase::WriteTimestampBase(uint32_t idx) {
    KtDx11QueryPool* pool = &m_tsPools[m_curFrameSlot];
    if (pool->flags[idx] != 0) {
        return false;
    }
    m_d3dCtx->End(pool->queries[idx]);
    pool->flags[idx] = 1;
    return true;
}

// FUNCTION: KTGL 0x1402daa50
void KtDx11ContextBase::SetIndexBuffer(void* ib) {
    if (m_indexBuffer == ib) {
        return;
    }
    m_stateDirty |= 8;
    m_indexBuffer = ib;
}

// FUNCTION: KTGL 0x1402daa70
void KtDx11ContextBase::SetVertexBuffer(uint32_t slot, void* vbPtr, uint32_t stride, uint32_t offset, uint32_t flag) {
    size_t sl = (size_t)(int32_t)slot;
    KtDx11VertexBuffer* vb = (KtDx11VertexBuffer*)vbPtr;
    if (m_vertexBuffers[sl] == vb && m_vbOffsets[sl] == offset && m_vbStrides[sl] == stride) {
        return;
    }
    m_vertexBuffers[sl] = vb;
    m_vbStrides[sl] = stride;
    m_vbOffsets[sl] = offset;
    if (vb) {
        m_d3dCtx->IASetVertexBuffers(slot, 1, &vb->m_d3dBuf, &stride, &offset);
        vb->m_lastStride = stride;
        if (flag != m_vbInputFlags[sl]) {
            m_vbInputFlags[sl] = flag;
            m_stateDirty |= 8;
        }
    } else {
        ID3D11Buffer* nullBuf = NULL;
        UINT zStride = 0;
        UINT zOffset = 0;
        m_d3dCtx->IASetVertexBuffers(slot, 1, &nullBuf, &zStride, &zOffset);
    }
}

// FUNCTION: KTGL 0x1402daba0
void KtDx11ContextBase::SetViewport(const KtViewportDesc* vp) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    cur->viewports[0].x = vp->x;
    cur->viewports[0].y = vp->y;
    cur->viewports[0].w = vp->w;
    cur->viewports[0].h = vp->h;
    cur->scissorRects[0] = cur->viewports[0];
    cur->vpCount = 1;
    m_vpMinDepth[0] = vp->minDepth;
    m_vpMaxDepth[0] = vp->maxDepth;
    ApplyViewports(cur->vpCount, cur->viewports);
    ApplyScissorRects(cur->vpCount, cur->scissorRects);
    if (m_in2DBatch && m_vertexShader == m_default2DVS) {
        KtRect* r = cur->viewports;
        __declspec(align(16)) KtFloat4 v;
        v.x = (m_2dScaleX + m_2dScaleX) / (float)r->w;
        v.y = (m_2dScaleY * -2.0f) / (float)r->h;
        v.z = -1.0f;
        v.w = 1.0f;
        uint32_t param = m_2dViewportCBParam;
        uint32_t slot = param >> 28;
        uint32_t off = param & 0xffff;
        *(KtFloat4*)(m_cbShadowBufs[0][slot] + off) = v;
        m_cbDirtyMask[0] |= (uint32_t)(1 << slot);
    }
}

// FUNCTION: KTGL 0x1402dad70
void KtDx11ContextBase::SetViewports(uint32_t count, const KtViewportDesc* vps) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    for (uint32_t i = 0; i < count; ++i) {
        const KtViewportDesc& v = vps[i];
        cur->viewports[i].x = v.x;
        cur->viewports[i].y = v.y;
        cur->viewports[i].w = v.w;
        cur->viewports[i].h = v.h;
        cur->scissorRects[i] = cur->viewports[i];
        m_vpMinDepth[i] = v.minDepth;
        m_vpMaxDepth[i] = v.maxDepth;
    }
    cur->vpCount = count;
    ApplyViewports(count, cur->viewports);
    ApplyScissorRects(cur->vpCount, cur->scissorRects);
    if (m_in2DBatch && m_vertexShader == m_default2DVS) {
        KtRect* r = cur->viewports;
        __declspec(align(16)) KtFloat4 v;
        v.x = (m_2dScaleX + m_2dScaleX) / (float)r->w;
        v.y = (m_2dScaleY * -2.0f) / (float)r->h;
        v.z = -1.0f;
        v.w = 1.0f;
        uint32_t param = m_2dViewportCBParam;
        uint32_t slot = param >> 28;
        uint32_t off = param & 0xffff;
        *(KtFloat4*)(m_cbShadowBufs[0][slot] + off) = v;
        m_cbDirtyMask[0] |= (uint32_t)(1 << slot);
    }
}

// FUNCTION: KTGL 0x1402db1a0
void KtDx11ContextBase::ApplyViewports(uint32_t count, const KtRect* vps) {
    D3D11_VIEWPORT d3dVps[16];
    for (uint32_t i = 0; i < count; ++i) {
        D3D11_VIEWPORT& d = d3dVps[i];
        const KtRect& r = vps[i];
        d.TopLeftX = (float)r.x;
        d.TopLeftY = (float)r.y;
        d.Width = (float)r.w;
        d.Height = (float)r.h;
        d.MinDepth = m_vpMinDepth[i];
        d.MaxDepth = m_vpMaxDepth[i];
    }
    m_d3dCtx->RSSetViewports(count, d3dVps);
    if (m_geometryShader && m_geometryShader->m_invViewportCBParam) {
        uint32_t param = m_geometryShader->m_invViewportCBParam;
        uint32_t slot = param >> 28;
        uint32_t off = param & 0xffff;
        float inv[2];
        inv[0] = 1.0f / d3dVps[0].Width;
        inv[1] = 1.0f / d3dVps[0].Height;
        *(uint64_t*)(m_cbShadowBufs[3][slot] + off) = *(uint64_t*)inv;
        m_cbDirtyMask[3] |= (uint32_t)(1 << slot);
    }
}

// FUNCTION: KTGL 0x1402db510
void KtDx11ContextBase::SetDepthFunc(uint32_t func) {
    if (m_depthFunc == func) {
        return;
    }
    if (m_batchVertCount) {
        Flush2DBatch();
    }
    m_dsKey.flags &= 0xffffffe3;
    m_depthFunc = func;
    m_dsKey.flags |= ((func & 7) << 2);
    m_stateDirty |= 4;
}

static const GUID s_iidUserDefinedAnnotation = {
    0xb2daad8bu, 0x03d4u, 0x4dbfu, { 0x95u, 0xebu, 0x32u, 0xabu, 0x4bu, 0x63u, 0xd0u, 0xabu }
};

// FUNCTION: KTGL 0x1402d3710
bool KtDx11ContextBase::ResizeConstantBuffer(uint32_t stage, uint32_t slot, uint32_t oldSize, uint32_t newSize) {
    int32_t s = static_cast<int32_t>(stage);
    KtDx11Device* dev = g_ktglDx11Device;
    KtDx11Allocator* alloc = dev->m_cbAllocator;
    if (alloc == NULL) {
        alloc = dev->m_allocator;
    }
    void* newBuf = alloc->AllocAligned(newSize, 16, KtAllocHint(5, NULL));
    if (newBuf == NULL) {
        return false;
    }
    if (oldSize != 0) {
        memcpy(newBuf, m_cbShadowBufs[s][slot], oldSize);
    }
    uint8_t** pBuf = &m_cbShadowBufs[s][slot];
    if (*pBuf != NULL) {
        alloc->Free(*pBuf);
        *pBuf = NULL;
    }
    *pBuf = reinterpret_cast<uint8_t*>(newBuf);
    return true;
}

// FUNCTION: KTGL 0x1402d4dc0
bool KtDx11ContextBase::InitCreate(const KtDx11ContextCreateDesc* desc, void* allocPtr, void* csPtr, void* rtStackMem) {
    KtDx11Allocator* alloc = reinterpret_cast<KtDx11Allocator*>(allocPtr);
    m_cs = reinterpret_cast<KtCriticalSectionObj*>(csPtr);
    m_rtStack = reinterpret_cast<KtDx11RtStackEntry*>(rtStackMem);
    m_allocator = alloc;
    m_rtStackCapacity = desc->rtStackCapacity;

    if (!KtDx11BTree16_InitA(reinterpret_cast<KtDx11StateMapLayout16*>(&m_samplerMap), alloc, desc->samplerCacheMax, 0, NULL)) {
        return false;
    }
    if (!KtDx11BTree16_InitC(reinterpret_cast<KtDx11StateMapLayout16*>(&m_rsMap), alloc, desc->rsCacheMax, 0, NULL)) {
        return false;
    }
    if (!KtDx11BTree24_Init(reinterpret_cast<KtDx11StateMapLayout24*>(&m_bsMap), alloc, desc->bsCacheMax, 0, NULL)) {
        return false;
    }
    KtAllocHint hint(5, NULL);
    m_field_2938 = alloc->Alloc(static_cast<size_t>(desc->bsCacheMax) * 0x1cu, hint);
    if (m_field_2938 == NULL) {
        return false;
    }
    m_field_2940 = 0;
    if (!KtDx11BTree16_InitB(reinterpret_cast<KtDx11StateMapLayout16*>(&m_dsMap), alloc, desc->dsCacheMax, 0, NULL)) {
        return false;
    }
    m_ctxDesc = *desc;
    return true;
}

// FUNCTION: KTGL 0x1402d6ef0
void KtDx11ContextBase::RestoreDeferredState() {
    for (int stage = 0; stage < 6; ++stage) {
        KtSetSamplerFn smpFn = s_ktSetSamplerFns[stage];
        (m_d3dCtx->*s_ktSetSrvFns[stage])(0, 128, m_srvs[stage]);
        ID3D11SamplerState* samplers[16];
        for (uint32_t s = 0; s < 16u; ++s) {
            if (m_samplerKeys[stage][s] != 0xffffffffffffffffull) {
                samplers[s] = GetOrCreateSamplerState(&m_samplerKeys[stage][s]);
            } else {
                samplers[s] = m_defaultSampler;
            }
        }
        (m_d3dCtx->*smpFn)(0, 16, samplers);
    }

    UINT uavInitialCounts[8] = { 0 };
    m_d3dCtx->CSSetUnorderedAccessViews(0, 8, m_csUavs, uavInitialCounts);

    for (uint32_t stage = 0; stage < 6u; ++stage) {
        for (uint32_t slot = 0; slot < 14u; ++slot) {
            ID3D11Buffer* buf = m_d3dCBs[stage][slot];
            if (buf != NULL) {
                uint32_t bit = 1u << slot;
                if ((m_cbDirtyMask[stage] & bit) != 0) {
                    D3D11_MAPPED_SUBRESOURCE mapped;
                    m_d3dCtx->Map(buf, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
                    memcpy(mapped.pData, m_cbShadowBufs[stage][slot], m_cbSizes[stage][slot]);
                    m_d3dCtx->Unmap(buf, 0);
                    m_cbDirtyMask[stage] &= ~bit;
                }
                (m_d3dCtx->*s_ktSetCBFns[stage])(slot, 1, &buf);
            }
        }
        m_cbDirtyMask[stage] = 0;
    }

    m_d3dCtx->SOSetTargets(4, m_soBuffers, m_soOffsets);

    if (m_inputLayout != NULL) {
        m_d3dCtx->IASetIndexBuffer(m_inputLayout->m_d3dBuf, m_inputLayout->m_format, 0);
    } else {
        m_d3dCtx->IASetIndexBuffer(NULL, DXGI_FORMAT_R32_UINT, 0);
    }

    if (m_vertexShader != NULL) {
        m_d3dCtx->VSSetShader(reinterpret_cast<ID3D11VertexShader*>(m_vertexShader->m_d3dShader), NULL, 0);
        m_stateDirty |= 8u;
    }
    if (m_pixelShader != NULL) {
        m_d3dCtx->PSSetShader(reinterpret_cast<ID3D11PixelShader*>(m_pixelShader->m_d3dShader), NULL, 0);
    }
    if (!m_in2DBatch) {
        if (m_hullShader != NULL) {
            m_d3dCtx->HSSetShader(reinterpret_cast<ID3D11HullShader*>(m_hullShader->m_d3dShader), NULL, 0);
        }
        if (m_domainShader != NULL) {
            m_d3dCtx->DSSetShader(reinterpret_cast<ID3D11DomainShader*>(m_domainShader->m_d3dShader), NULL, 0);
        }
        if (m_geometryShader != NULL) {
            m_d3dCtx->GSSetShader(reinterpret_cast<ID3D11GeometryShader*>(m_geometryShader->m_d3dShader), NULL, 0);
        }
    }
    if (m_computeShader != NULL) {
        m_d3dCtx->CSSetShader(reinterpret_cast<ID3D11ComputeShader*>(m_computeShader->m_d3dShader), NULL, 0);
    }

    ID3D11Buffer* vbs[32];
    for (int i = 0; i < 32; ++i) {
        vbs[i] = (m_vertexBuffers[i] != NULL) ? m_vertexBuffers[i]->m_d3dBuf : NULL;
    }
    m_d3dCtx->IASetVertexBuffers(0, 32, vbs, m_vbStrides, m_vbOffsets);

    m_primTopology = 9;
    m_field_2898 = 0;
    m_dynVBStart = 0;
    m_dynIBStart = 0;
    m_dynVBCur = 0;
    m_dynIBCur = 0;

    KtDx11RtStackEntry* entry = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (entry != NULL) {
        ApplyRenderTargets();
        KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
        ApplyViewports(cur->vpCount, cur->viewports);
        ApplyScissorRects(cur->vpCount, cur->scissorRects);
    }
    m_stateDirty |= 7u;
}

// FUNCTION: KTGL 0x1402d74e0
bool KtDx11ContextBase::Init2DResources(const KtDx11CmdInitDesc* desc, KtDx11Device* dev) {
    uint32_t maxVerts = desc->field_00;
    uint32_t maxIndices = (maxVerts >> 2) * 6u;
    if (maxVerts != 0) {
        m_dynVB = KtDx11Device_CreateVertexBuffer(dev, NULL, static_cast<size_t>(maxVerts) * 0x18u, 1);
        if (m_dynVB == NULL) {
            return false;
        }
    }
    if (maxIndices != 0) {
        m_dynIB = KtDx11Device_CreateIndexBuffer(dev, NULL, static_cast<size_t>(maxIndices) * 2u, 1, 1);
        if (m_dynIB == NULL) {
            return false;
        }
    }
    m_default2DVS = dev->m_default2DVS;
    m_default2DVS->AddRefNoLock();
    m_2dViewportCBParam = dev->m_2dViewportCBParam;
    m_2dFactorCBParam = dev->m_2dFactorCBParam;
    m_default2DPS[0] = dev->m_default2DPS[0]; m_default2DPS[0]->AddRefNoLock();
    m_default2DPS[1] = dev->m_default2DPS[1]; m_default2DPS[1]->AddRefNoLock();
    m_default2DPS[2] = dev->m_default2DPS[2]; m_default2DPS[2]->AddRefNoLock();
    m_default2DPS[3] = dev->m_default2DPS[3]; m_default2DPS[3]->AddRefNoLock();
    m_default2DPS[4] = dev->m_default2DPS[4]; m_default2DPS[4]->AddRefNoLock();
    m_default2DPS[6] = dev->m_default2DPS[6]; m_default2DPS[6]->AddRefNoLock();
    m_default2DPS[7] = dev->m_default2DPS[7]; m_default2DPS[7]->AddRefNoLock();
    m_default2DPS[8] = dev->m_default2DPS[8]; m_default2DPS[8]->AddRefNoLock();
    m_default2DPS[9] = dev->m_default2DPS[9]; m_default2DPS[9]->AddRefNoLock();
    m_quadIB = dev->m_quadIB;
    m_quadIB->AddRefSyncInline();
    m_dynVBMaxVerts = maxVerts;
    m_batchVertCount = NULL;
    m_mappedIB = NULL;
    m_dynVBStart = 0;
    m_dynIBStart = 0;
    m_dynVBCur = 0;
    m_dynIBCur = 0;
    m_dynIBMaxIndices = maxIndices;
    m_batchPrimType = 4u;
    return true;
}

// FUNCTION: KTGL 0x1402d7720
bool KtDx11ContextBase::InitResources(const KtDx11CmdInitDesc* desc, KtDx11Device* dev, int32_t frameCount) {
    ID3D11Device* d3dDev = dev->m_d3dDevice;
    m_isDeferred = (m_d3dCtx->GetType() == D3D11_DEVICE_CONTEXT_IMMEDIATE) ? 1 : 0;

    uint32_t tsCount = desc->field_04;
    if (tsCount != 0) {
        int64_t fc = frameCount;
        size_t poolsAligned = ((static_cast<size_t>(fc) * sizeof(KtDx11QueryPool) + 7u) >> 3) * 8u;
        size_t restSize = (static_cast<size_t>(fc + 1) * 8u + static_cast<size_t>(fc)) * tsCount;
        KtAllocHint hint(5, NULL);
        void* mem = m_allocator->AllocAligned(poolsAligned + restSize, 8, hint);
        if (mem == NULL) {
            return false;
        }
        uint32_t cnt = desc->field_04;
        m_tsPools = reinterpret_cast<KtDx11QueryPool*>(mem);
        m_tsCountPerFrame = cnt;
        uint8_t* resBase = reinterpret_cast<uint8_t*>(mem) + poolsAligned;
        m_tsResults = resBase;
        ID3D11Query** queriesBase = reinterpret_cast<ID3D11Query**>(resBase + static_cast<size_t>(cnt) * 8u);
        uint8_t* flagsBase = reinterpret_cast<uint8_t*>(queriesBase + static_cast<size_t>(cnt * static_cast<uint32_t>(frameCount)));
        for (int32_t f = 0; f < fc; ++f) {
            KtDx11QueryPool* p = &m_tsPools[f];
            p->queries = queriesBase + static_cast<size_t>(m_tsCountPerFrame * static_cast<uint32_t>(f));
            p->flags = flagsBase + static_cast<size_t>(m_tsCountPerFrame * static_cast<uint32_t>(f));
        }
        D3D11_QUERY_DESC qd;
        qd.Query = D3D11_QUERY_TIMESTAMP;
        qd.MiscFlags = 0;
        for (int32_t f = 0; f < fc; ++f) {
            KtDx11QueryPool* pool = &m_tsPools[f];
            for (uint32_t q = 0; q < m_tsCountPerFrame; ++q) {
                HRESULT hr = d3dDev->CreateQuery(&qd, &pool->queries[q]);
                if (FAILED(hr)) {
                    KtDx11ErrorHandler* err = g_ktglDx11Device->m_errorHandler;
                    if (err != NULL) {
                        HRESULT localHr = hr;
                        err->OnError(localHr);
                    }
                    return false;
                }
                KtDx11SetDebugNameF(pool->queries[q], "TimeStamp[%d][%d]", f, q);
            }
        }
    }

    uint32_t psCount = desc->field_2c;
    if (psCount != 0) {
        int64_t fc = frameCount;
        size_t totalSize = static_cast<size_t>(fc) * (static_cast<size_t>(psCount) * 9u + 16u)
                         + static_cast<size_t>(psCount) * sizeof(D3D11_QUERY_DATA_PIPELINE_STATISTICS);
        KtAllocHint hint(5, NULL);
        void* mem = m_allocator->Alloc2(totalSize, hint);
        if (mem == NULL) {
            return false;
        }
        uint32_t cnt = desc->field_2c;
        m_psPools = reinterpret_cast<KtDx11QueryPool*>(mem);
        m_initDesc.field_2c = cnt;
        uint8_t* resBase = reinterpret_cast<uint8_t*>(mem) + static_cast<size_t>(fc) * sizeof(KtDx11QueryPool);
        m_psResults = resBase;
        ID3D11Query** queriesBase = reinterpret_cast<ID3D11Query**>(resBase + static_cast<size_t>(cnt) * sizeof(D3D11_QUERY_DATA_PIPELINE_STATISTICS));
        uint8_t* flagsBase = reinterpret_cast<uint8_t*>(queriesBase + static_cast<size_t>(cnt * static_cast<uint32_t>(frameCount)));
        for (int32_t f = 0; f < fc; ++f) {
            KtDx11QueryPool* p = &m_psPools[f];
            p->queries = queriesBase + static_cast<size_t>(desc->field_2c * static_cast<uint32_t>(f));
            p->flags = flagsBase + static_cast<size_t>(desc->field_2c * static_cast<uint32_t>(f));
        }
        D3D11_QUERY_DESC qd = {};
        qd.Query = D3D11_QUERY_PIPELINE_STATISTICS;
        for (int32_t f = 0; f < fc; ++f) {
            KtDx11QueryPool* pool = &m_psPools[f];
            for (uint32_t q = 0; q < desc->field_2c; ++q) {
                HRESULT hr = d3dDev->CreateQuery(&qd, &pool->queries[q]);
                if (FAILED(hr)) {
                    KtDx11ErrorHandler* err = g_ktglDx11Device->m_errorHandler;
                    if (err != NULL) {
                        HRESULT localHr = hr;
                        err->OnError(localHr);
                    }
                    return false;
                }
                KtDx11SetDebugNameF(pool->queries[q], "PipelineStatistics[%d][%d]", f, q);
            }
        }
    }

    m_defaultSampler = dev->m_defaultSampler;
    m_defaultSampler->AddRef();
    if (!Init2DResources(desc, dev)) {
        return false;
    }
    if (!desc->pad_2a[0]) {
        m_d3dCtx->QueryInterface(s_iidUserDefinedAnnotation, reinterpret_cast<void**>(&m_annotation));
    }
    m_initDesc = *desc;
    return true;
}

// FUNCTION: KTGL 0x1402d7c20
void KtDx11ContextBase::ClearCachedBindings() {
    for (int stage = 0; stage < 6; ++stage) {
        for (int i = 0; i < 128; ++i) {
            m_srvs[stage][i] = NULL;
        }
        for (int i = 0; i < 16; ++i) {
            m_samplerKeys[stage][i] = 0xffffffffffffffffull;
        }
    }
    for (int i = 0; i < 8; ++i) {
        m_csUavs[i] = NULL;
        m_omUavs[i] = NULL;
    }
    m_field_20e0 = 0;
    for (int stage = 0; stage < 6; ++stage) {
        for (int slot = 0; slot < 14; ++slot) {
            m_d3dCBs[stage][slot] = NULL;
            m_cbSizes[stage][slot] = 0;
        }
        m_cbDirtyMask[stage] = 0;
    }
    for (int i = 0; i < 4; ++i) {
        m_soBuffers[i] = NULL;
    }
    m_inputLayout = NULL;
    m_indexBuffer = NULL;
    m_vertexShader = NULL;
    m_savedVertexShader = NULL;
    m_pixelShader = NULL;
    m_pixelShaderOverride = NULL;
    m_hullShader = NULL;
    m_domainShader = NULL;
    m_geometryShader = NULL;
    m_computeShader = NULL;
    for (int i = 0; i < 32; ++i) {
        m_vertexBuffers[i] = NULL;
    }
    m_field_2898 = 0;
    m_dynVBStart = 0;
    m_dynIBStart = 0;
    m_dynVBCur = 0;
    m_dynIBCur = 0;
    m_primTopology = 9;
}

// FUNCTION: KTGL 0x1402db580
void KtDx11ContextBase::ShutdownContext() {
    if (m_tsPools != NULL) {
        int32_t frameCount = static_cast<int32_t>(g_ktglDx11Device->m_frameBufferCount);
        for (int32_t f = 0; f < frameCount; ++f) {
            for (uint32_t q = 0; q < m_tsCountPerFrame; ++q) {
                ID3D11Query* qry = m_tsPools[f].queries[q];
                if (qry != NULL) {
                    qry->Release();
                    m_tsPools[f].queries[q] = NULL;
                }
            }
        }
        m_allocator->Free(m_tsPools);
        m_tsPools = NULL;
        m_tsResults = NULL;
        m_tsCountPerFrame = 0;
    }
    if (m_psPools != NULL) {
        int32_t frameCount = static_cast<int32_t>(g_ktglDx11Device->m_frameBufferCount);
        for (int32_t f = 0; f < frameCount; ++f) {
            for (uint32_t q = 0; q < m_initDesc.field_2c; ++q) {
                ID3D11Query* qry = m_psPools[f].queries[q];
                if (qry != NULL) {
                    qry->Release();
                    m_psPools[f].queries[q] = NULL;
                }
            }
        }
        m_allocator->Free(m_psPools);
        m_psPools = NULL;
        m_psResults = NULL;
    }

    m_vertexShader = NULL;
    m_savedVertexShader = NULL;
    m_pixelShader = NULL;
    m_pixelShaderOverride = NULL;
    m_geometryShader = NULL;
    m_hullShader = NULL;
    m_domainShader = NULL;
    m_computeShader = NULL;
    m_indexBuffer = NULL;
    m_inputLayout = NULL;
    for (int i = 0; i < 32; ++i) {
        m_vertexBuffers[i] = NULL;
    }
    for (int stage = 0; stage < 6; ++stage) {
        for (int i = 0; i < 128; ++i) {
            m_srvs[stage][i] = NULL;
        }
        for (int i = 0; i < 16; ++i) {
            m_samplerKeys[stage][i] = 0xffffffffffffffffull;
        }
    }
    for (int i = 0; i < 8; ++i) {
        m_csUavs[i] = NULL;
        m_omUavs[i] = NULL;
    }
    for (int stage = 0; stage < 6; ++stage) {
        for (int slot = 0; slot < 14; ++slot) {
            m_d3dCBs[stage][slot] = NULL;
            uint8_t* shadow = m_cbShadowBufs[stage][slot];
            if (shadow != NULL) {
                KtDx11Device* dev = g_ktglDx11Device;
                KtDx11Allocator* alloc = dev->m_cbAllocator;
                if (alloc == NULL) {
                    alloc = dev->m_allocator;
                }
                if (alloc != NULL) {
                    KtDx11Allocator* a2 = dev->m_cbAllocator ? dev->m_cbAllocator : dev->m_allocator;
                    a2->Free(shadow);
                    m_cbShadowBufs[stage][slot] = NULL;
                }
            }
            m_cbSizes[stage][slot] = 0;
        }
        m_cbDirtyMask[stage] = 0;
    }
    for (int i = 0; i < 4; ++i) {
        m_soBuffers[i] = NULL;
    }

    if (m_defaultSampler != NULL) {
        m_defaultSampler->Release();
        m_defaultSampler = NULL;
    }
    if (m_default2DVS != NULL) {
        m_default2DVS->ReleaseNoRet();
        m_default2DVS = NULL;
    }
    for (uint32_t i = 0; i < 10u; ++i) {
        if (i == 5u) {
            m_default2DPS[i] = NULL;
        } else if (m_default2DPS[i] != NULL) {
            m_default2DPS[i]->ReleaseNoRet();
            m_default2DPS[i] = NULL;
        }
    }
    if (m_quadIB != NULL) {
        m_quadIB->ReleaseSyncInline();
        m_quadIB = NULL;
    }
    if (m_dynVB != NULL) {
        m_dynVB->ReleaseNoRet();
        m_dynVB = NULL;
    }
    if (m_dynIB != NULL) {
        m_dynIB->ReleaseNoRet();
        m_dynIB = NULL;
    }
    if (m_quadListIB != NULL) {
        m_quadListIB->ReleaseNoRet();
        m_quadListIB = NULL;
    }
    if (m_triFanIB != NULL) {
        m_triFanIB->ReleaseNoRet();
        m_triFanIB = NULL;
    }
    m_quadListMax = 0;
    m_triFanMax = 0;

    KtDx11ContextBase_ClearSamplerMap(this, reinterpret_cast<KtDx11StateMapLayout16*>(&m_samplerMap));
    KtDx11ContextBase_ClearDsMap(this, reinterpret_cast<KtDx11StateMapLayout16*>(&m_rsMap));
    KtDx11ContextBase_ClearRsMap(this, reinterpret_cast<KtDx11StateMapLayout24*>(&m_bsMap));
    m_field_2940 = 0;
    KtDx11ContextBase_ClearBsMap(this, reinterpret_cast<KtDx11StateMapLayout16*>(&m_dsMap));

    if (m_annotation != NULL) {
        reinterpret_cast<IUnknown*>(m_annotation)->Release();
        m_annotation = NULL;
    }
    memset(&m_initDesc, 0, sizeof(m_initDesc));
}

static __forceinline void KtUnbindTextureSlot(KtDx11ContextBase* ctx, int32_t st, uint32_t slot, ID3D11ShaderResourceView** srvRow) {
    int32_t sl = static_cast<int32_t>(slot);
    KtSetSrvFn srvFn = s_ktSetSrvFns[st];
    KtSetSamplerFn smpFn = s_ktSetSamplerFns[st];
    uint64_t* smpRow = ctx->m_samplerKeys[st];
    if (srvRow[sl] && ctx->m_batchVertCount) {
        ctx->Flush2DBatch();
    }
    if (ctx->m_d3dCtx) {
        ID3D11ShaderResourceView* nullSrv = NULL;
        (ctx->m_d3dCtx->*srvFn)(slot, 1, &nullSrv);
        (ctx->m_d3dCtx->*smpFn)(slot, 1, &ctx->m_defaultSampler);
    }
    srvRow[sl] = NULL;
    smpRow[sl] = (uint64_t)-1;
}

// FUNCTION: KTGL 0x1402dbc20
void KtDx11ContextBase::UnbindResourceFromSrvs(ID3D11Resource* res) {
    for (uint32_t stage = 0; stage < 6u; ++stage) {
        ID3D11ShaderResourceView** srvRow = m_srvs[stage];
        for (uint32_t slot = 0; slot < 16u; ++slot) {
            ID3D11ShaderResourceView* srv = srvRow[slot];
            if (srv != NULL) {
                ID3D11Resource* boundRes;
                srv->GetResource(&boundRes);
                bool match = (boundRes == res);
                boundRes->Release();
                if (match) {
                    KtUnbindTextureSlot(this, (int32_t)stage, slot, srvRow);
                }
            }
        }
    }
}

// ============================================================================
// Part 2: Command Handlers (`0x1402dbe10 .. 0x1402de41f`, 105 functions)
// ============================================================================

// FUNCTION: KTGL 0x1402dbe10
static uint32_t* KtCmd_077_DrawTri3C(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    float pos[6];
    float uv[6];
    KtColor colors[3];
    for (int i = 0; i < 3; ++i) {
        pos[i * 2 + 0] = KtBitsFloat(cmd[1 + i * 2 + 0]);
        pos[i * 2 + 1] = KtBitsFloat(cmd[1 + i * 2 + 1]);
    }
    for (int i = 0; i < 3; ++i) {
        uv[i * 2 + 0] = KtBitsFloat(cmd[7 + i * 2 + 0]);
        uv[i * 2 + 1] = KtBitsFloat(cmd[7 + i * 2 + 1]);
    }
    for (int i = 0; i < 3; ++i) {
        colors[i].rgba = cmd[13 + i];
    }
    ctx->DrawTri3CBase(pos, uv, colors, KtBitsFloat(cmd[16]));
    return cmd + 17;
}

// FUNCTION: KTGL 0x1402dbf10
static uint32_t* KtCmd_078_DrawLine(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    float x0 = KtBitsFloat(cmd[1]);
    float y0 = KtBitsFloat(cmd[2]);
    float x1 = KtBitsFloat(cmd[3]);
    float y1 = KtBitsFloat(cmd[4]);
    KtColor color(cmd[5]);
    float z = KtBitsFloat(cmd[6]);
    ctx->DrawLineBase(x0, y0, x1, y1, color, z);
    return cmd + 7;
}

// FUNCTION: KTGL 0x1402dbfa0
static uint32_t* KtCmd_079_CopyRT(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    KtRect srcRect;
    KtRect dstRect;
    srcRect.x = (int32_t)cmd[1];
    srcRect.y = (int32_t)cmd[2];
    srcRect.w = (int32_t)cmd[3];
    srcRect.h = (int32_t)cmd[4];
    dstRect.x = (int32_t)cmd[5];
    dstRect.y = (int32_t)cmd[6];
    dstRect.w = (int32_t)cmd[7];
    dstRect.h = (int32_t)cmd[8];
    KtDx11Surface* dstSurf = (KtDx11Surface*)KtReadU64(&cmd[9]);
    ctx->CopyRenderTargetBase(header >> 16, &srcRect, dstSurf, &dstRect);
    return cmd + 11;
}

// FUNCTION: KTGL 0x1402dc060
static uint32_t* KtCmd_080_CopyResource(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    void* src = (void*)KtReadU64(&cmd[1]);
    void* dst = (void*)KtReadU64(&cmd[3]);
    ctx->CopyResourceBase(src, dst);
    return cmd + 5;
}

// FUNCTION: KTGL 0x1402dc0a0
static uint32_t* KtCmd_081_SetPixEnabled(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetPixEnabled((header >> 16) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dc0d0
static uint32_t* KtCmd_082_BeginEvent(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    KtDx11ContextBase_BeginEvent(ctx, cmd[1], (const char*)(cmd + 2));
    return cmd + ((header >> 16) + 2);
}

// FUNCTION: KTGL 0x1402dc110
static uint32_t* KtCmd_083_EndEvent(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->EndEvent();
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dc130
static uint32_t* KtCmd_084_CmdFence(KtDx11ContextBase* /*ctx*/, uint32_t* cmd, uint32_t /*header*/) {
    cmd[1] = 0xbbbbbbbb;
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dc140
static uint32_t* KtCmd_085_RestoreDeferred(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->RestoreDeferredState();
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dc160
static uint32_t* KtCmd_086_UserCallback(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    KtDx11CallbackContext cbCtx;
    cbCtx.d3dCtx = ctx->m_d3dCtx;
    cbCtx.ctx = ctx;
    typedef void (*KtUserCallbackFn)(KtDx11CallbackContext*, void*);
    KtUserCallbackFn fn = (KtUserCallbackFn)KtReadU64(&cmd[1]);
    void* arg = (void*)KtReadU64(&cmd[3]);
    fn(&cbCtx, arg);
    return cmd + 5;
}

// FUNCTION: KTGL 0x1402dc1c0
static uint32_t* KtCmd_087_NopSkip(KtDx11ContextBase* /*ctx*/, uint32_t* cmd, uint32_t header) {
    return cmd + ((header >> 16) + 1);
}

// FUNCTION: KTGL 0x1402dc1d0
static uint32_t* KtCmd_088_SetAlphaToCoverageEnable(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetAlphaToCoverageEnable((header >> 16) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dc200
static uint32_t* KtCmd_089_FuncCB470(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    KtDx11ContextBase_FuncCB470(ctx, header >> 16);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dc230
static uint32_t* KtCmd_090_FuncD30F0(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->FuncD30F0(header >> 16);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dc260
static uint32_t* KtCmd_091_SetSamplerFilter(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t w = cmd[1];
    ctx->SetSamplerFilter(header >> 16, w & 0xf, (w >> 4) & 0xf, (w >> 8) & 0xf);
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dc2c0
static uint32_t* KtCmd_092_SetSamplerAddress(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t w = cmd[1];
    ctx->SetSamplerAddress(header >> 16, w & 0xf, (w >> 4) & 0xf, (w >> 8) & 0xf);
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dc320
static uint32_t* KtCmd_093_SetSamplerMipLodBias(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetSamplerMipLodBias(header >> 16, KtBitsFloat(cmd[1]));
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dc360
static uint32_t* KtCmd_094_SetSamplerMaxAnisotropy(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetSamplerMaxAnisotropy(header >> 16, cmd[1]);
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dc390
static uint32_t* KtCmd_095_SetSamplerBorderColor(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetSamplerBorderColor(header >> 16, cmd[1]);
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dc3c0
static uint32_t* KtCmd_096_EndGpuFence(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->m_d3dCtx->End((ID3D11Asynchronous*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dc400
static uint32_t* KtCmd_097_WriteTimestamp(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->m_d3dCtx->End((ID3D11Asynchronous*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dc440
static uint32_t* KtCmd_098_Set2DDepthRange(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    float a = KtBitsFloat(cmd[1]);
    float b = KtBitsFloat(cmd[2]);
    ctx->Set2DDepthRange(a, b);
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dc480
static uint32_t* KtCmd_099_Flush2DBatch(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    if (ctx->m_batchVertCount) {
        ctx->Flush2DBatch();
    }
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dc4c0
static uint32_t* KtCmd_100_Set2DFactor(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    KtFloat4 factor;
    factor.x = KtBitsFloat(cmd[1]);
    factor.y = KtBitsFloat(cmd[2]);
    factor.z = KtBitsFloat(cmd[3]);
    factor.w = KtBitsFloat(cmd[4]);
    ctx->Set2DFactor(&factor);
    return cmd + 5;
}

// FUNCTION: KTGL 0x1402dc510
static uint32_t* KtCmd_101_SetTextureWithSampler(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetTextureWithSampler((header >> 16) & 0xff, header >> 24, (void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dc560
static uint32_t* KtCmd_102_DrawIndexedInstancedIndirect(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->DrawIndexedInstancedIndirect(header >> 16, (void*)KtReadU64(&cmd[2]), cmd[1]);
    return cmd + 4;
}

// FUNCTION: KTGL 0x1402dc5b0
static uint32_t* KtCmd_103_PipelineStats(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ID3D11Asynchronous* q = (ID3D11Asynchronous*)KtReadU64(&cmd[1]);
    if (((uint8_t)(header >> 31) & 1) != 0) {
        ctx->m_d3dCtx->End(q);
    } else {
        ctx->m_d3dCtx->Begin(q);
    }
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dc610
static uint32_t* KtCmd_104_CopyDepthTarget(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    KtRect srcRect;
    KtRect dstRect;
    srcRect.x = (int32_t)cmd[1];
    srcRect.y = (int32_t)cmd[2];
    srcRect.w = (int32_t)cmd[3];
    srcRect.h = (int32_t)cmd[4];
    dstRect.x = (int32_t)cmd[5];
    dstRect.y = (int32_t)cmd[6];
    dstRect.w = (int32_t)cmd[7];
    dstRect.h = (int32_t)cmd[8];
    KtDx11Surface* dstSurf = (KtDx11Surface*)KtReadU64(&cmd[9]);
    ctx->CopyDepthTargetBase(&srcRect, dstSurf, &dstRect);
    return cmd + 11;
}

// FUNCTION: KTGL 0x1402dc6c0
static uint32_t* KtCmd_000_BeginScene(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t flags = (header >> 16) & 0xff;
    uint32_t color = cmd[1];
    uint32_t stencil = header >> 24;
    float depth = KtBitsFloat(cmd[2]);
    if (ctx->m_initDesc.useImmediateContext) {
        KtDx11Device_BeginFrameStats(ctx->GetDevice());
    }
    ID3D11SamplerState* samplers[16];
    for (int i = 0; i < 16; ++i) {
        samplers[i] = ctx->m_defaultSampler;
    }
    ctx->m_d3dCtx->PSSetSamplers(0, 16, samplers);
    KtDx11ContextBase_BeginScene(ctx, flags, color, depth, stencil);
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dc7c0
static uint32_t* KtCmd_001_EndScene(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->EndSceneBase(cmd[1]);
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dc7f0
static uint32_t* KtCmd_002_PushRT(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    uint32_t word1 = cmd[1];
    const uint8_t* b = reinterpret_cast<const uint8_t*>(&cmd[1]);
    size_t rtCount = (uint8_t)word1;
    uint8_t keepVp = b[1];
    uint32_t clearFlags = b[2];
    uint32_t clearStencil = word1 >> 24;
    uint32_t clearColor = cmd[2];
    float clearDepth = KtBitsFloat(cmd[3]);
    KtDx11Surface* ds = (KtDx11Surface*)KtReadU64(&cmd[4]);
    KtDx11Surface* rts[8];
    for (size_t i = 0; i < rtCount; ++i) {
        rts[i] = (KtDx11Surface*)KtReadU64(&cmd[6 + i * 2]);
    }
    uint32_t pos = (uint32_t)rtCount * 2 + 6;
    KtDx11RtStackEntry* entry = ctx->PushRenderTarget(rts, ds, (int32_t)rtCount);
    ctx->ApplyRenderTargets();
    if (ctx->m_depthBiasEnable) {
        ctx->UpdateDepthBias();
        ctx->m_stateDirty |= 1;
    }
    if (keepVp) {
        entry->viewports[0].x = 0;
        entry->viewports[0].y = 0;
        entry->viewports[0].w = entry->primarySurface->m_width;
        entry->viewports[0].h = entry->primarySurface->m_height;
        entry->scissorRects[0] = entry->viewports[0];
        entry->vpCount = 1;
    } else {
        KtRect vp;
        KtRect sc;
        vp.x = (int32_t)cmd[pos + 0];
        vp.y = (int32_t)cmd[pos + 1];
        vp.w = (int32_t)cmd[pos + 2];
        vp.h = (int32_t)cmd[pos + 3];
        sc.x = (int32_t)cmd[pos + 4];
        sc.y = (int32_t)cmd[pos + 5];
        sc.w = (int32_t)cmd[pos + 6];
        sc.h = (int32_t)cmd[pos + 7];
        pos += 8;
        entry->viewports[0] = vp;
        entry->scissorRects[0] = sc;
    }
    ctx->ApplyViewports(entry->vpCount, entry->viewports);
    ctx->ApplyScissorRects(entry->vpCount, entry->scissorRects);
    ctx->ClearTargets(clearFlags, clearColor, clearDepth, clearStencil);
    return cmd + pos;
}

// FUNCTION: KTGL 0x1402dca60
static uint32_t* KtCmd_003_PopRT(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->PopRenderTargetBase(cmd[1]);
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dca90
static uint32_t* KtCmd_004_ClearTargets(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    float depth = KtBitsFloat(cmd[2]);
    ctx->ClearTargets((header >> 16) & 0xff, cmd[1], depth, header >> 24);
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dcae0
static uint32_t* KtCmd_005_SetViewports(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t count = header >> 16;
    KtViewportDesc vps[16];
    uint32_t pos = 1;
    for (uint32_t i = 0; i < count; ++i) {
        KtViewportDesc& vp = vps[i];
        vp.x = (int32_t)cmd[pos + 0];
        vp.y = (int32_t)cmd[pos + 1];
        vp.w = (int32_t)cmd[pos + 2];
        vp.h = (int32_t)cmd[pos + 3];
        vp.minDepth = KtBitsFloat(cmd[pos + 4]);
        vp.maxDepth = KtBitsFloat(cmd[pos + 5]);
        pos += 6;
    }
    ctx->SetViewports(count, vps);
    return cmd + (count * 6 + 1);
}

// FUNCTION: KTGL 0x1402dcd80
static uint32_t* KtCmd_006_SetDepthWriteEnable(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetDepthWriteEnable((header >> 16) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dcdb0
static uint32_t* KtCmd_007_SetColorWriteMask(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetColorWriteMask(
        (int32_t)((header >> 16) & 0xff),
        (uint8_t)((header >> 24) & 1),
        (uint8_t)((header >> 25) & 1),
        (uint8_t)((header >> 26) & 1),
        (header >> 28) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dce20
static uint32_t* KtCmd_008_SetDepthClipEnable(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetDepthClipEnable((header >> 16) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dce50
static uint32_t* KtCmd_009_SetMultisampleEnable(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetMultisampleEnable((header >> 16) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dce80
static uint32_t* KtCmd_010_SetBlendFunc(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t idx = header >> 16;
    uint32_t func = cmd[1];
    if (idx != 0xff) {
        ctx->SetBlendFunc((int32_t)idx, func);
    } else {
        ctx->SetBlendFuncAll(func);
    }
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dced0
static uint32_t* KtCmd_011_SetBlendEnable(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetBlendEnable((int32_t)((header >> 16) & 0xff), (header >> 24) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dcf10
static uint32_t* KtCmd_012_SetFillMode(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetFillMode(header >> 16);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dcf40
static uint32_t* KtCmd_013_SetVertexShader(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetVertexShader((void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dcf70
static uint32_t* KtCmd_014_SetPixelShader(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetPixelShader((void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dcfa0
static uint32_t* KtCmd_015_SetGeometryShader(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetGeometryShader((void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dcfd0
static uint32_t* KtCmd_016_SetHullShader(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetHullShader((void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd000
static uint32_t* KtCmd_017_SetDomainShader(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetDomainShader((void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd030
static uint32_t* KtCmd_018_SetComputeShader(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetComputeShader((void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd060
static uint32_t* KtCmd_019_SetScissorEnable(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetScissorEnable((header >> 16) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dd090
static uint32_t* KtCmd_020_SetScissorRects(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t count = header >> 16;
    KtRect rects[16];
    uint32_t pos = 1;
    for (uint32_t i = 0; i < count; ++i) {
        KtRect& r = rects[i];
        r.x = (int32_t)cmd[pos + 0];
        r.y = (int32_t)cmd[pos + 1];
        r.w = (int32_t)cmd[pos + 2];
        r.h = (int32_t)cmd[pos + 3];
        pos += 4;
    }
    ctx->SetScissorRects(count, rects);
    return cmd + (count * 4 + 1);
}

// FUNCTION: KTGL 0x1402dd170
static uint32_t* KtCmd_021_SetDepthTestEnable(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetDepthTestEnable((header >> 16) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dd1a0
static uint32_t* KtCmd_022_SetDepthFunc(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetDepthFunc(header >> 16);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dd1d0
static uint32_t* KtCmd_023_SetAlphaTestEnable(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetAlphaTestEnable((header >> 16) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dd200
static uint32_t* KtCmd_024_SetAlphaTestFunc(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetAlphaTestFunc((header >> 16) & 0xff, header >> 24);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dd230
static uint32_t* KtCmd_025_SetStencilEnable(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetStencilEnable((header >> 16) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dd260
static uint32_t* KtCmd_026_SetStencilFront(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    const uint8_t* b = (const uint8_t*)&cmd[1];
    ctx->SetStencilFront(b[0], b[1], b[2]);
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dd290
static uint32_t* KtCmd_027_SetStencilBack(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    uint32_t w = cmd[1];
    ctx->SetStencilBack(w & 0xff, ((const uint8_t*)&cmd[1])[1], w >> 16);
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dd2d0
static uint32_t* KtCmd_028_SetStencilRef(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetStencilRef(header >> 16);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dd300
static uint32_t* KtCmd_029_SetCullMode(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetCullMode(header >> 16);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dd330
static uint32_t* KtCmd_030_SetTexture(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t stage = (header >> 16) & 0xff;
    uint32_t slot = header >> 24;
    ID3D11ShaderResourceView* srv = (ID3D11ShaderResourceView*)KtReadU64(&cmd[3]);
    if (srv) {
        KtDx11Texture tmp;
        tmp.m_srv = srv;
        tmp.m_samplerKey = KtReadU64(&cmd[1]);
        tmp.m_flags &= 0x7fff;
        ctx->SetTexture(stage, slot, &tmp);
    } else {
        ctx->SetTexture(stage, slot, NULL);
    }
    return cmd + 5;
}

// FUNCTION: KTGL 0x1402dd3c0
static uint32_t* KtCmd_031_SetSamplerState(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetSamplerState(header >> 16, (void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd400
static uint32_t* KtCmd_032_SetComputeUav(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetComputeUav(header >> 16, (void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd440
static uint32_t* KtCmd_033_SetStructuredBuffer(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetStructuredBuffer((header >> 16) & 0xff, header >> 24, (void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd490
static uint32_t* KtCmd_034_SetDepthBiasEnable(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetDepthBiasEnable((header >> 16) != 0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dd4c0
static uint32_t* KtCmd_035_SetDepthBias(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    float bias = KtBitsFloat(cmd[1]);
    float slope = KtBitsFloat(cmd[2]);
    ctx->SetDepthBias(bias, slope);
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd500
static uint32_t* KtCmd_036_SetClipPlaneMask(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetClipPlaneMask(cmd[1]);
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dd530
static uint32_t* KtCmd_037_SetClipPlane(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    KtFloat4 plane;
    plane.x = KtBitsFloat(cmd[1]);
    plane.y = KtBitsFloat(cmd[2]);
    plane.z = KtBitsFloat(cmd[3]);
    plane.w = KtBitsFloat(cmd[4]);
    ctx->SetClipPlane((int32_t)(header >> 16), &plane.x);
    return cmd + 5;
}

// FUNCTION: KTGL 0x1402dd590
static uint32_t* KtCmd_038_SetAlphaToCoverage(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetAlphaToCoverage(header >> 16);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dd5c0
static uint32_t* KtCmd_039_SetSampleMaskOrFactor(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetSampleMaskOrFactor(KtBitsFloat(cmd[1]));
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dd5f0
static uint32_t* KtCmd_040_SetVertexBuffer(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t slot = (header >> 16) & 0x1f;
    uint32_t flag = (~(header >> 21)) & 1;
    uint32_t stride = header >> 24;
    void* vb = (void*)KtReadU64(&cmd[2]);
    ctx->SetVertexBuffer(slot, vb, stride, cmd[1], flag);
    return cmd + 4;
}

// FUNCTION: KTGL 0x1402dd660
static uint32_t* KtCmd_041_SetInputLayout(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetInputLayout((void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd690
static uint32_t* KtCmd_042_SetIndexBuffer(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetIndexBuffer((void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd6c0
static uint32_t* KtCmd_043_SetStreamOutBuffer(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetStreamOutBuffer(header >> 16, (void*)KtReadU64(&cmd[2]), cmd[1]);
    return cmd + 4;
}

// FUNCTION: KTGL 0x1402dd710
static uint32_t* KtCmd_044_SetConstantBuffer(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t slot = (header >> 16) & 0xff;
    uint32_t stage = (header >> 24) & 0xf;
    KtDx11ConstantBuffer* cb = (KtDx11ConstantBuffer*)KtReadU64(&cmd[1]);
    uint32_t advance = 3;
    if ((header >> 28) != 0) {
        ID3D11DeviceContext* d3dCtx = ctx->m_d3dCtx;
        D3D11_MAPPED_SUBRESOURCE mapped;
        if (SUCCEEDED(d3dCtx->Map(cb->m_d3dBuf, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
            memmove(mapped.pData, cmd + 3, (size_t)cb->m_size);
            d3dCtx->Unmap(cb->m_d3dBuf, 0);
        }
        advance = (uint32_t)((cb->m_size + 3) >> 2) + 3;
    }
    ctx->SetConstantBuffer(stage, slot, cb);
    return cmd + advance;
}

// FUNCTION: KTGL 0x1402dd830
static uint32_t* KtCmd_045_Draw(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->Draw(header >> 16, cmd[1], cmd[2]);
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd870
static uint32_t* KtCmd_046_DrawIndexed(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->DrawIndexed(header >> 16, 0, 0, cmd[1], cmd[2]);
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402dd8c0
static uint32_t* KtCmd_047_DrawAuto(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->DrawAuto(header >> 16, cmd[1]);
    return cmd + 2;
}

// FUNCTION: KTGL 0x1402dd8f0
static uint32_t* KtCmd_048_DrawIndexedInstanced(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->DrawIndexedInstanced(header >> 16, 0, 0, cmd[1], cmd[2], cmd[3]);
    return cmd + 4;
}

// FUNCTION: KTGL 0x1402dd940
static uint32_t* KtCmd_049_DrawInstanced(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->DrawInstanced(header >> 16, cmd[1], cmd[2], cmd[3], cmd[4]);
    return cmd + 5;
}

// FUNCTION: KTGL 0x1402dd990
static uint32_t* KtCmd_050_DrawInstancedIndirect(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->DrawInstancedIndirect(header >> 16, (void*)KtReadU64(&cmd[2]), cmd[1]);
    return cmd + 4;
}

// FUNCTION: KTGL 0x1402dd9e0
static uint32_t* KtCmd_051_DrawAuto2(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->DrawAuto2(header >> 16);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402dda10
static uint32_t* KtCmd_052_DrawUserPrimitives(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t stride = header >> 24;
    uint32_t count = cmd[1];
    ctx->DrawUserPrimitivesBase((header >> 16) & 0xff, count, cmd + 2, stride);
    size_t bytes = (uint32_t)(count * stride);
    return cmd + ((uint32_t)((bytes + 3) >> 2) + 2);
}

// FUNCTION: KTGL 0x1402dda80
static uint32_t* KtCmd_053_ClearState(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    KtDx11ContextBase_BeginFrame(ctx);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402ddaa0
static uint32_t* KtCmd_054_DispatchIndirectOrSync(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->DispatchIndirectOrSync(0);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402ddac0
static uint32_t* KtCmd_055_Dispatch(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->Dispatch(cmd[1], cmd[2], cmd[3]);
    return cmd + 4;
}

static __forceinline uint32_t* KtUpdateCBInlineImpl(int32_t stage, KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t word1 = cmd[1];
    uint32_t slot = word1 >> 28;
    uint32_t byteOff = word1 & 0xffff;
    uint32_t dwords = header >> 16;
    memmove(ctx->m_cbShadowBufs[stage][slot] + byteOff, cmd + 2, dwords * 4);
    ctx->m_cbDirtyMask[stage] |= (uint32_t)(1 << slot);
    return cmd + (uint32_t)(dwords + 2);
}

// FUNCTION: KTGL 0x1402ddaf0
static uint32_t* KtCmd_056_UpdateCBVS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtUpdateCBInlineImpl(0, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402ddb90
static uint32_t* KtCmd_057_UpdateCBPS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtUpdateCBInlineImpl(4, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402ddc30
static uint32_t* KtCmd_058_UpdateCBGS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtUpdateCBInlineImpl(3, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402ddcd0
static uint32_t* KtCmd_059_UpdateCBHS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtUpdateCBInlineImpl(1, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402ddd70
static uint32_t* KtCmd_060_UpdateCBDS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtUpdateCBInlineImpl(2, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402dde10
static uint32_t* KtCmd_061_UpdateCBCS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtUpdateCBInlineImpl(5, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402ddeb0
static uint32_t* KtCmd_062_UpdateCBStridedVS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtDx11UpdateCBStrided(0, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402dded0
static uint32_t* KtCmd_063_UpdateCBStridedPS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtDx11UpdateCBStrided(4, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402ddef0
static uint32_t* KtCmd_064_UpdateCBStridedGS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtDx11UpdateCBStrided(3, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402ddf10
static uint32_t* KtCmd_065_UpdateCBStridedHS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtDx11UpdateCBStrided(1, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402ddf30
static uint32_t* KtCmd_066_UpdateCBStridedDS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtDx11UpdateCBStrided(2, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402ddf50
static uint32_t* KtCmd_067_UpdateCBStridedCS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    return KtDx11UpdateCBStrided(5, ctx, cmd, header);
}

// FUNCTION: KTGL 0x1402ddf70
static uint32_t* KtCmd_068_Begin2DBatch(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    KtDx11ContextBase_Begin2DBatch(ctx);
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402ddf90
static uint32_t* KtCmd_069_End2DBatch(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->End2DBatch();
    return cmd + 1;
}

// FUNCTION: KTGL 0x1402ddfb0
static uint32_t* KtCmd_070_SetFixedPS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    ctx->SetFixedPixelShader((int32_t)(header >> 16), (void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402ddff0
static uint32_t* KtCmd_071_SetSavedVS(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->SetSavedVertexShader((void*)KtReadU64(&cmd[1]));
    return cmd + 3;
}

// FUNCTION: KTGL 0x1402de020
static uint32_t* KtCmd_072_Draw2DBatch(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    ctx->Draw2DBatchCmd((void*)KtReadU64(&cmd[3]), cmd[1], cmd[2]);
    return cmd + 5;
}

// FUNCTION: KTGL 0x1402de060
static uint32_t* KtCmd_073_DrawQuad(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    float pos[4];
    float uv[4];
    pos[0] = KtBitsFloat(cmd[1]);
    pos[1] = KtBitsFloat(cmd[2]);
    pos[2] = KtBitsFloat(cmd[3]);
    pos[3] = KtBitsFloat(cmd[4]);
    uv[0] = KtBitsFloat(cmd[5]);
    uv[1] = KtBitsFloat(cmd[6]);
    uv[2] = KtBitsFloat(cmd[7]);
    uv[3] = KtBitsFloat(cmd[8]);
    ctx->DrawQuadBase(pos, uv, KtColor(cmd[9]), KtBitsFloat(cmd[10]));
    return cmd + 11;
}

// FUNCTION: KTGL 0x1402de110
static uint32_t* KtCmd_074_DrawQuad8(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    float pos[8];
    float uv[8];
    pos[0] = KtBitsFloat(cmd[1]);
    pos[1] = KtBitsFloat(cmd[2]);
    pos[2] = KtBitsFloat(cmd[3]);
    pos[3] = KtBitsFloat(cmd[4]);
    pos[4] = KtBitsFloat(cmd[5]);
    pos[5] = KtBitsFloat(cmd[6]);
    pos[6] = KtBitsFloat(cmd[7]);
    pos[7] = KtBitsFloat(cmd[8]);
    uv[0] = KtBitsFloat(cmd[9]);
    uv[1] = KtBitsFloat(cmd[10]);
    uv[2] = KtBitsFloat(cmd[11]);
    uv[3] = KtBitsFloat(cmd[12]);
    uv[4] = KtBitsFloat(cmd[13]);
    uv[5] = KtBitsFloat(cmd[14]);
    uv[6] = KtBitsFloat(cmd[15]);
    uv[7] = KtBitsFloat(cmd[16]);
    ctx->DrawQuad8Base(pos, uv, KtColor(cmd[17]), KtBitsFloat(cmd[18]));
    return cmd + 19;
}

// FUNCTION: KTGL 0x1402de210
static uint32_t* KtCmd_075_DrawQuad4C(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    float pos[8];
    float uv[8];
    KtColor colors[4];
    for (int i = 0; i < 4; ++i) {
        pos[i * 2 + 0] = KtBitsFloat(cmd[1 + i * 2 + 0]);
        pos[i * 2 + 1] = KtBitsFloat(cmd[1 + i * 2 + 1]);
    }
    for (int i = 0; i < 4; ++i) {
        uv[i * 2 + 0] = KtBitsFloat(cmd[9 + i * 2 + 0]);
        uv[i * 2 + 1] = KtBitsFloat(cmd[9 + i * 2 + 1]);
    }
    for (int i = 0; i < 4; ++i) {
        colors[i].rgba = cmd[17 + i];
    }
    ctx->DrawQuad4CBase(pos, uv, colors, KtBitsFloat(cmd[21]));
    return cmd + 22;
}

// FUNCTION: KTGL 0x1402de340
static uint32_t* KtCmd_076_DrawTri(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t /*header*/) {
    float pos[6];
    float uv[6];
    for (int i = 0; i < 3; ++i) {
        pos[i * 2 + 0] = KtBitsFloat(cmd[1 + i * 2 + 0]);
        pos[i * 2 + 1] = KtBitsFloat(cmd[1 + i * 2 + 1]);
        uv[i * 2 + 0] = KtBitsFloat(cmd[7 + i * 2 + 0]);
        uv[i * 2 + 1] = KtBitsFloat(cmd[7 + i * 2 + 1]);
    }
    ctx->DrawTriBase(pos, uv, KtColor(cmd[13]), KtBitsFloat(cmd[14]));
    return cmd + 15;
}

KtDx11CmdHandler const g_ktglDx11CmdHandlers[105] = {
    KtCmd_000_BeginScene,
    KtCmd_001_EndScene,
    KtCmd_002_PushRT,
    KtCmd_003_PopRT,
    KtCmd_004_ClearTargets,
    KtCmd_005_SetViewports,
    KtCmd_006_SetDepthWriteEnable,
    KtCmd_007_SetColorWriteMask,
    KtCmd_008_SetDepthClipEnable,
    KtCmd_009_SetMultisampleEnable,
    KtCmd_010_SetBlendFunc,
    KtCmd_011_SetBlendEnable,
    KtCmd_012_SetFillMode,
    KtCmd_013_SetVertexShader,
    KtCmd_014_SetPixelShader,
    KtCmd_015_SetGeometryShader,
    KtCmd_016_SetHullShader,
    KtCmd_017_SetDomainShader,
    KtCmd_018_SetComputeShader,
    KtCmd_019_SetScissorEnable,
    KtCmd_020_SetScissorRects,
    KtCmd_021_SetDepthTestEnable,
    KtCmd_022_SetDepthFunc,
    KtCmd_023_SetAlphaTestEnable,
    KtCmd_024_SetAlphaTestFunc,
    KtCmd_025_SetStencilEnable,
    KtCmd_026_SetStencilFront,
    KtCmd_027_SetStencilBack,
    KtCmd_028_SetStencilRef,
    KtCmd_029_SetCullMode,
    KtCmd_030_SetTexture,
    KtCmd_031_SetSamplerState,
    KtCmd_032_SetComputeUav,
    KtCmd_033_SetStructuredBuffer,
    KtCmd_034_SetDepthBiasEnable,
    KtCmd_035_SetDepthBias,
    KtCmd_036_SetClipPlaneMask,
    KtCmd_037_SetClipPlane,
    KtCmd_038_SetAlphaToCoverage,
    KtCmd_039_SetSampleMaskOrFactor,
    KtCmd_040_SetVertexBuffer,
    KtCmd_041_SetInputLayout,
    KtCmd_042_SetIndexBuffer,
    KtCmd_043_SetStreamOutBuffer,
    KtCmd_044_SetConstantBuffer,
    KtCmd_045_Draw,
    KtCmd_046_DrawIndexed,
    KtCmd_047_DrawAuto,
    KtCmd_048_DrawIndexedInstanced,
    KtCmd_049_DrawInstanced,
    KtCmd_050_DrawInstancedIndirect,
    KtCmd_051_DrawAuto2,
    KtCmd_052_DrawUserPrimitives,
    KtCmd_053_ClearState,
    KtCmd_054_DispatchIndirectOrSync,
    KtCmd_055_Dispatch,
    KtCmd_056_UpdateCBVS,
    KtCmd_057_UpdateCBPS,
    KtCmd_058_UpdateCBGS,
    KtCmd_059_UpdateCBHS,
    KtCmd_060_UpdateCBDS,
    KtCmd_061_UpdateCBCS,
    KtCmd_062_UpdateCBStridedVS,
    KtCmd_063_UpdateCBStridedPS,
    KtCmd_064_UpdateCBStridedGS,
    KtCmd_065_UpdateCBStridedHS,
    KtCmd_066_UpdateCBStridedDS,
    KtCmd_067_UpdateCBStridedCS,
    KtCmd_068_Begin2DBatch,
    KtCmd_069_End2DBatch,
    KtCmd_070_SetFixedPS,
    KtCmd_071_SetSavedVS,
    KtCmd_072_Draw2DBatch,
    KtCmd_073_DrawQuad,
    KtCmd_074_DrawQuad8,
    KtCmd_075_DrawQuad4C,
    KtCmd_076_DrawTri,
    KtCmd_077_DrawTri3C,
    KtCmd_078_DrawLine,
    KtCmd_079_CopyRT,
    KtCmd_080_CopyResource,
    KtCmd_081_SetPixEnabled,
    KtCmd_082_BeginEvent,
    KtCmd_083_EndEvent,
    KtCmd_084_CmdFence,
    KtCmd_085_RestoreDeferred,
    KtCmd_086_UserCallback,
    KtCmd_087_NopSkip,
    KtCmd_088_SetAlphaToCoverageEnable,
    KtCmd_089_FuncCB470,
    KtCmd_090_FuncD30F0,
    KtCmd_091_SetSamplerFilter,
    KtCmd_092_SetSamplerAddress,
    KtCmd_093_SetSamplerMipLodBias,
    KtCmd_094_SetSamplerMaxAnisotropy,
    KtCmd_095_SetSamplerBorderColor,
    KtCmd_096_EndGpuFence,
    KtCmd_097_WriteTimestamp,
    KtCmd_098_Set2DDepthRange,
    KtCmd_099_Flush2DBatch,
    KtCmd_100_Set2DFactor,
    KtCmd_101_SetTextureWithSampler,
    KtCmd_102_DrawIndexedInstancedIndirect,
    KtCmd_103_PipelineStats,
    KtCmd_104_CopyDepthTarget,
};

// ============================================================================
// Part 3: KtDx11CmdContext (`0x1402de420 .. 0x1402e4178`, 62 functions)
// ============================================================================

// FUNCTION: KTGL 0x1402de420
KtDx11CmdContext::KtDx11CmdContext()
    : m_threadHandle(NULL)
    , m_semaphore(NULL)
    , m_activeBufferIdx(0)
    , m_cmdKickStart(NULL)
    , m_cmdBufEnd(NULL)
    , m_cmdPtr(NULL)
    , m_cmdChunkStart(NULL)
    , m_drawsUntilKick((uint32_t)-1)
    , m_kickRing(NULL)
    , m_kickWriteIdx(0)
    , m_kickReadIdx(0)
    , m_fencePools(NULL)
    , m_frameSeq(0)
    , m_kickCountCur(0)
    , m_kickCountPrev(0)
    , m_wrapCountCur(0)
    , m_wrapCountPrev(0)
    , m_stallCountCur(0)
    , m_stallCountPrev(0)
    , m_field_2ea8(0)
    , m_field_2eb0(0)
    , m_chunkCount(0)
    , m_field_2ebc(0)
{
    for (int s = 0; s < 6; ++s) {
        for (int i = 0; i < 16; ++i) {
            m_boundTextures[s][i] = NULL;
        }
    }
    for (int i = 0; i < 1; ++i) {
        m_deferredContexts[i] = NULL;
        m_cmdBufBases[i] = NULL;
        m_execQueues[i].items = NULL;
        m_execQueues[i].count = 0;
        m_execQueues[i].executed = 0;
    }
}

// FUNCTION: KTGL 0x1402de560
KtDx11CmdContext::~KtDx11CmdContext() {
    ShutdownContext();
}
// Compiler-synthesized scalar deleting dtor: KTGL 0x1402de590 (73B)

// FUNCTION: KTGL 0x1402de5f0
bool KtDx11CmdContext::Begin2D() {
    m_saved2DDepthTest = m_depthTestEnable;
    m_saved2DCullMode = m_cullMode;
    m_saved2DVB0Offset = m_vbOffsets[0];
    m_saved2DVB0Stride = m_vbStrides[0];
    m_saved2DClipPlaneMask = m_clipPlaneMask;
    m_saved2DIB = m_indexBuffer;
    m_saved2DVB0 = m_vertexBuffers[0];
    m_saved2DInputLayout = m_inputLayout;

    m_depthTestEnable = 0;
    m_cullMode = 1;
    m_clipPlaneMask = 0;

    KtDx11VertexShader* vs = m_savedVertexShader;
    if (!vs) {
        vs = m_default2DVS;
    }
    m_vertexShader = vs;
    m_pixelShader = m_default2DPS[m_fixedPsMode];
    m_indexBuffer = m_quadIB;

    m_cmdPtr[0] = 0x44;
    m_cmdPtr += 1;
    m_in2DBatch = 1;
    return true;
}

// FUNCTION: KTGL 0x1402de710
bool KtDx11CmdContext::BeginPipelineStats(uint32_t idx) {
    KtDx11QueryPool* pool = &m_psPools[m_curFrameSlot];
    if (pool->flags[idx] & 1) {
        return false;
    }
    if (m_initDesc.useImmediateContext) {
        ID3D11Query* q = pool->queries[idx];
        m_cmdPtr[0] = 0x67;
        KtWritePtr(&m_cmdPtr[1], q);
        m_cmdPtr += 3;
    } else {
        KickCommandBuffer(true);
        uint32_t slot = m_execQueues[m_activeBufferIdx].count++;
        KtDx11ExecItem* item = &m_execQueues[m_activeBufferIdx].items[slot];
        item->type = 5;
        item->ptr = pool->queries[idx];
    }
    pool->flags[idx] |= 1;
    return true;
}

// FUNCTION: KTGL 0x1402de820
bool KtDx11CmdContext::BeginEventFmt(uint32_t color, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    bool r = BeginEventV(color, fmt, args);
    va_end(args);
    return r;
}

// FUNCTION: KTGL 0x1402de850
bool KtDx11CmdContext::BeginEventFmtNoColor(const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    bool r = BeginEventV(0, fmt, args);
    va_end(args);
    return r;
}

// FUNCTION: KTGL 0x1402de880
bool KtDx11CmdContext::BeginEvent(uint32_t color, const char* name) {
    if (!m_pixEventEnabled) {
        return false;
    }
    size_t len = strlen(name);
    size_t dwords = (len + 4) >> 2;
    size_t copyBytes = (size_t)(uint32_t)dwords * 4;
    if (m_initDesc.useImmediateEvents) {
        m_cmdPtr[0] = 0x57 | (((uint32_t)dwords + 1) << 16);
        uint32_t* payload = m_cmdPtr + 1;
        payload[0] = color;
        memmove(payload + 1, name, copyBytes);
        m_cmdPtr += (uint32_t)(dwords + 2);
        KickCommandBuffer(true);
        uint32_t slot = m_execQueues[m_activeBufferIdx].count++;
        KtDx11ExecItem* item = &m_execQueues[m_activeBufferIdx].items[slot];
        item->type = 3;
        item->ptr = payload;
        return true;
    } else {
        m_cmdPtr[0] = 0x52 | ((uint32_t)dwords << 16);
        m_cmdPtr[1] = color;
        memmove(m_cmdPtr + 2, name, copyBytes);
        m_cmdPtr += (uint32_t)(dwords + 2);
        return true;
    }
}

// FUNCTION: KTGL 0x1402de9f0
bool KtDx11CmdContext::BeginEventV(uint32_t color, const char* fmt, va_list args) {
    if (!m_pixEventEnabled) {
        return false;
    }
    char buf[1024];
    vsprintf_s(buf, sizeof(buf), fmt, args);
    return BeginEvent(color, buf);
}

static __forceinline KtDx11RtStackEntry* KtPushSingleRT(KtDx11ContextBase* ctx, KtDx11Surface* rt, KtDx11Surface* ds) {
    return ctx->PushRenderTarget(&rt, ds, 1);
}

// FUNCTION: KTGL 0x1402deab0
bool KtDx11CmdContext::BeginScene(uint32_t flags, uint32_t color, float depth, uint32_t stencil) {
    KtDx11Device* dev = GetDevice();
    if (!KtDx11Device_EnsureExternalDevice(dev)) {
        return false;
    }
    KtDx11Surface* rt = dev->m_backBuffer;
    KtDx11RtStackEntry* entry = PushRenderTarget(&rt, dev->m_depthBuffer, 1);
    if (!entry) {
        return false;
    }
    entry->viewports[0].x = 0;
    entry->viewports[0].y = 0;
    entry->viewports[0].w = entry->primarySurface->m_width;
    entry->viewports[0].h = entry->primarySurface->m_height;
    entry->scissorRects[0] = entry->viewports[0];
    entry->vpCount = 1;

    uint32_t depthBits = KtFloatToU32(depth);
    m_cmdPtr[0] = ((flags & 0xff) | (stencil << 8)) << 16;
    m_cmdPtr[1] = color;
    m_cmdPtr[2] = depthBits;
    m_cmdPtr += 3;
    m_ownerThreadId = GetCurrentThreadId();
    return true;
}

// FUNCTION: KTGL 0x1402dec10
bool KtDx11CmdContext::PushRTsOnly(KtDx11Surface** rts, int32_t rtCount, bool keepVp, uint32_t clearFlags, uint32_t clearColor) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtDx11Surface* resolved[8];
    for (int i = 0; i < rtCount; ++i) {
        if (rts && rts[i]) {
            resolved[i] = rts[i];
        } else {
            resolved[i] = cur->rtSurfaces[i];
        }
    }
    return PushRenderTargetCmd(resolved, NULL, rtCount, keepVp, clearFlags, clearColor, 1.0f, 0);
}

// FUNCTION: KTGL 0x1402ded60
bool KtDx11CmdContext::PushRTsAndDS(KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount, bool keepVp, uint32_t clearFlags, uint32_t clearColor, float clearDepth, uint32_t clearStencil) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtDx11Surface* resolved[8];
    for (int i = 0; i < rtCount; ++i) {
        if (rts && rts[i]) {
            resolved[i] = rts[i];
        } else {
            resolved[i] = cur->rtSurfaces[i];
        }
    }
    if (!ds) {
        ds = cur->dsSurface;
    }
    return PushRenderTargetCmd(resolved, ds, rtCount, keepVp, clearFlags, clearColor, clearDepth, clearStencil);
}

// FUNCTION: KTGL 0x1402deed0
bool KtDx11CmdContext::PushDSOnly(KtDx11Surface* ds, bool keepVp, uint32_t clearFlags, float clearDepth, uint32_t clearStencil) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (!ds) {
        ds = cur->dsSurface;
    }
    return PushRenderTargetCmd(NULL, ds, 0, keepVp, clearFlags, 0, clearDepth, clearStencil);
}

// FUNCTION: KTGL 0x1402def60
bool KtDx11CmdContext::PushRenderTargetCmd(KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount, bool keepVp, uint32_t clearFlags, uint32_t clearColor, float clearDepth, uint32_t clearStencil) {
    KtDx11RtStackEntry* entry = PushRenderTarget(rts, ds, rtCount);
    if (!entry) {
        return false;
    }
    uint32_t depthBits = KtFloatToU32(clearDepth);
    m_cmdPtr[0] = 2;
    m_cmdPtr[1] = ((((((clearFlags & 0xff) | (clearStencil << 8)) << 8) | (uint8_t)keepVp) << 8) | (uint32_t)rtCount);
    m_cmdPtr[2] = clearColor;
    m_cmdPtr[3] = depthBits;
    KtWritePtr(&m_cmdPtr[4], ds);

    for (int i = 0; i < rtCount; ++i) {
        uint64_t p = (uint64_t)rts[i];
        uint32_t* cmd = m_cmdPtr;
        cmd[6 + i * 2 + 0] = (uint32_t)p;
        cmd[6 + i * 2 + 1] = (uint32_t)(p >> 32);
    }
    uint32_t pos = (uint32_t)(rtCount * 2 + 6);
    if (!keepVp) {
        KtDx11Surface* surf = entry->primarySurface;
        m_cmdPtr[pos + 0] = surf->m_clearParam0[0];
        m_cmdPtr[pos + 1] = surf->m_clearParam0[1];
        m_cmdPtr[pos + 2] = surf->m_clearParam0[2];
        m_cmdPtr[pos + 3] = surf->m_clearParam0[3];
        m_cmdPtr[pos + 4] = surf->m_clearParam1[0];
        m_cmdPtr[pos + 5] = surf->m_clearParam1[1];
        m_cmdPtr[pos + 6] = surf->m_clearParam1[2];
        m_cmdPtr[pos + 7] = surf->m_clearParam1[3];
        pos += 8;
    }
    m_cmdPtr += pos;

    for (int i = 0; i < rtCount; ++i) {
        KtDx11UnbindSurfaceFromSrvs(this, rts[i]->m_resource);
    }
    if (ds) {
        KtDx11UnbindSurfaceFromSrvs(this, ds->m_resource);
    }
    CheckPartialClear(clearFlags);
    return true;
}

// FUNCTION: KTGL 0x1402df1d0
int64_t KtDx11CmdContext::CaptureSurface(void* dst, uint32_t a3, uint32_t a4) {
    WaitGpuFence(InsertGpuFence());
    return ReadbackSurface(dst, static_cast<int32_t>(a3), a4);
}

// FUNCTION: KTGL 0x1402df240
void KtDx11CmdContext::CheckPartialClear(uint32_t clearFlags) {
    if ((clearFlags & 0x3f) == 0) {
        return;
    }
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    KtRect vp = cur->viewports[0];
    if (m_scissorEnable) {
        KtRect sc = cur->scissorRects[0];
        if (sc.x > vp.x) {
            vp.w -= sc.x - vp.x;
            vp.x = sc.x;
        }
        if (sc.y > vp.y) {
            vp.h -= sc.y - vp.y;
            vp.y = sc.y;
        }
        vp.w = (vp.w <= sc.w) ? vp.w : sc.w;
        vp.h = (vp.h <= sc.h) ? vp.h : sc.h;
    }
    KtDx11Surface* surf = cur->primarySurface;
    if (vp.x != 0 || vp.y != 0 || vp.w != (int32_t)surf->m_width || vp.h != (int32_t)surf->m_height) {
        if (!m_in2DBatch) {
            m_vertexShader = NULL;
            m_pixelShader = NULL;
        }
    }
}

// FUNCTION: KTGL 0x1402df370
bool KtDx11CmdContext::ClearAllBindings() {
    if (m_rtStackTop >= 0) {
        return false;
    }
    if (m_savedVertexShader) {
        m_cmdPtr[0] = 0x47;
        KtWritePtr(&m_cmdPtr[1], NULL);
        m_cmdPtr += 3;
        m_savedVertexShader = NULL;
    }
    if (m_fixedPsMode != 0 || m_pixelShaderOverride != NULL) {
        m_cmdPtr[0] = 0x46;
        KtWritePtr(&m_cmdPtr[1], NULL);
        m_cmdPtr += 3;
        m_fixedPsMode = 0;
        m_pixelShaderOverride = NULL;
    }
    if (m_pixelShader) {
        m_cmdPtr[0] = 0x0e;
        KtWritePtr(&m_cmdPtr[1], NULL);
        m_cmdPtr += 3;
        m_pixelShader = NULL;
    }
    if (m_vertexShader) {
        m_cmdPtr[0] = 0x0d;
        KtWritePtr(&m_cmdPtr[1], NULL);
        m_cmdPtr += 3;
        m_vertexShader = NULL;
    }
    if (m_geometryShader) {
        m_cmdPtr[0] = 0x0f;
        KtWritePtr(&m_cmdPtr[1], NULL);
        m_cmdPtr += 3;
        m_geometryShader = NULL;
    }
    if (m_hullShader) {
        m_cmdPtr[0] = 0x10;
        KtWritePtr(&m_cmdPtr[1], NULL);
        m_cmdPtr += 3;
        m_hullShader = NULL;
    }
    if (m_domainShader) {
        m_cmdPtr[0] = 0x11;
        KtWritePtr(&m_cmdPtr[1], NULL);
        m_cmdPtr += 3;
        m_domainShader = NULL;
    }
    if (m_computeShader) {
        m_cmdPtr[0] = 0x12;
        KtWritePtr(&m_cmdPtr[1], NULL);
        m_cmdPtr += 3;
        m_computeShader = NULL;
    }
    if (m_inputLayout) {
        m_cmdPtr[0] = 0x29;
        KtWritePtr(&m_cmdPtr[1], NULL);
        m_cmdPtr += 3;
        m_inputLayout = NULL;
    }
    for (uint32_t i = 0; i < 16; ++i) {
        KtDx11CmdContext_SetTexture(this, 4, (int32_t)i, NULL);
    }
    if (m_indexBuffer) {
        m_cmdPtr[0] = 0x2a;
        KtWritePtr(&m_cmdPtr[1], NULL);
        m_cmdPtr += 3;
        m_indexBuffer = NULL;
    }
    for (uint32_t i = 0; i < 32; ++i) {
        int32_t idx = (int32_t)i;
        if (m_vertexBuffers[idx] != NULL || m_vbOffsets[idx] != 0 || m_vbStrides[idx] != 0) {
            m_cmdPtr[0] = 0x28 | ((i & 0x1f) << 16);
            m_cmdPtr[1] = 0;
            KtWritePtr(&m_cmdPtr[2], NULL);
            m_cmdPtr += 4;
            m_vertexBuffers[idx] = NULL;
            m_vbStrides[idx] = 0;
            m_vbOffsets[idx] = 0;
        }
    }
    return true;
}

static __forceinline KtDx11Surface* KtGetCurrentRT(KtDx11ContextBase* ctx, int32_t rtIdx) {
    if (ctx->m_rtStackTop >= 0) {
        KtDx11RtStackEntry* cur = &ctx->m_rtStack[ctx->m_rtStackTop];
        if (cur && rtIdx < cur->rtCount) {
            return cur->rtSurfaces[rtIdx];
        }
    }
    return NULL;
}

// FUNCTION: KTGL 0x1402df710
void KtDx11CmdContext::CopyRenderTarget(int32_t rtIdx, const KtRect* srcRect, KtDx11Surface* dstSurf, const KtRect* dstRect) {
    KtDx11Surface* srcSurf = KtGetCurrentRT(this, rtIdx);
    KtRect defaultSrc;
    if (!srcRect) {
        defaultSrc.x = 0;
        defaultSrc.y = 0;
        defaultSrc.w = srcSurf->m_width;
        defaultSrc.h = srcSurf->m_height;
        srcRect = &defaultSrc;
    }
    KtRect defaultDst;
    if (!dstRect) {
        defaultDst.x = 0;
        defaultDst.y = 0;
        defaultDst.w = dstSurf->m_width;
        defaultDst.h = dstSurf->m_height;
        dstRect = &defaultDst;
    }
    m_cmdPtr[0] = 0x4f | ((uint32_t)rtIdx << 16);
    m_cmdPtr[1] = (uint32_t)srcRect->x;
    m_cmdPtr[2] = (uint32_t)srcRect->y;
    m_cmdPtr[3] = (uint32_t)srcRect->w;
    m_cmdPtr[4] = (uint32_t)srcRect->h;
    m_cmdPtr[5] = (uint32_t)dstRect->x;
    m_cmdPtr[6] = (uint32_t)dstRect->y;
    m_cmdPtr[7] = (uint32_t)dstRect->w;
    m_cmdPtr[8] = (uint32_t)dstRect->h;
    KtWritePtr(&m_cmdPtr[9], dstSurf);
    m_cmdPtr += 11;
    if (--m_drawsUntilKick == 0) {
        KickCommandBuffer(false);
    }
}

// FUNCTION: KTGL 0x1402df8c0
void KtDx11CmdContext::CopyDepthTarget(const KtRect* srcRect, KtDx11Surface* dstSurf, const KtRect* dstRect) {
    KtDx11Surface* srcSurf = GetCurrentDepthSurface();
    KtRect defaultSrc;
    if (!srcRect) {
        defaultSrc.x = 0;
        defaultSrc.y = 0;
        defaultSrc.w = srcSurf->m_width;
        defaultSrc.h = srcSurf->m_height;
        srcRect = &defaultSrc;
    }
    KtRect defaultDst;
    if (!dstRect) {
        defaultDst.x = 0;
        defaultDst.y = 0;
        defaultDst.w = dstSurf->m_width;
        defaultDst.h = dstSurf->m_height;
        dstRect = &defaultDst;
    }
    m_cmdPtr[0] = 0x68;
    m_cmdPtr[1] = (uint32_t)srcRect->x;
    m_cmdPtr[2] = (uint32_t)srcRect->y;
    m_cmdPtr[3] = (uint32_t)srcRect->w;
    m_cmdPtr[4] = (uint32_t)srcRect->h;
    m_cmdPtr[5] = (uint32_t)dstRect->x;
    m_cmdPtr[6] = (uint32_t)dstRect->y;
    m_cmdPtr[7] = (uint32_t)dstRect->w;
    m_cmdPtr[8] = (uint32_t)dstRect->h;
    KtWritePtr(&m_cmdPtr[9], dstSurf);
    m_cmdPtr += 11;
    if (--m_drawsUntilKick == 0) {
        KickCommandBuffer(false);
    }
}

// FUNCTION: KTGL 0x1402dfa50
uint32_t* KtDx11UpdateCBInline(int32_t stage, KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t word1 = cmd[1];
    uint32_t slot = word1 >> 28;
    uint32_t byteOff = word1 & 0xffff;
    uint32_t dwords = header >> 16;
    memmove(ctx->m_cbShadowBufs[stage][slot] + byteOff, cmd + 2, dwords * 4);
    ctx->m_cbDirtyMask[stage] |= (uint32_t)(1 << slot);
    return cmd + (uint32_t)(dwords + 2);
}

// FUNCTION: KTGL 0x1402dfb00
uint32_t* KtDx11UpdateCBStrided(int32_t stage, KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header) {
    uint32_t word2 = cmd[2];
    const uint8_t* src = (const uint8_t*)(cmd + 3);
    uint32_t word1 = cmd[1];
    uint32_t rowBytes = header >> 16;
    uint32_t rowCount = word2 >> 16;
    uint32_t slot = word1 >> 28;
    uint32_t totalBytes = rowCount * rowBytes;
    uint32_t rowIdx = word2 & 0xffff;
    uint32_t totalDwords = totalBytes >> 2;
    size_t stride = (rowBytes >= 16) ? rowBytes : 16;
    uint8_t* dst = ctx->m_cbShadowBufs[stage][slot] + rowIdx * stride + (word1 & 0xffff);
    if (rowBytes < 16) {
        for (uint32_t i = 0; i < rowCount; ++i) {
            memmove(dst, src, rowBytes);
            src += rowBytes;
            dst += stride;
        }
    } else {
        memmove(dst, src, totalBytes);
    }
    ctx->m_cbDirtyMask[stage] |= (uint32_t)(1 << slot);
    return cmd + (uint32_t)(totalDwords + 3);
}

// FUNCTION: KTGL 0x1402dfc30
void KtDx11CmdContext::DispatchEntry(KtDx11KickEntry* entry) {
    uint32_t* p = entry->start;
    uint32_t* end = entry->end;
    KtDx11ContextBase* ctx = entry->ctx;
    while (p < end) {
        uint32_t hdr = *p;
        p = g_ktglDx11CmdHandlers[hdr & 0xffff](ctx, p, hdr);
    }
    if (entry->outCmdList) {
        if (ctx->m_batchVertCount) {
            ctx->Flush2DBatch();
        }
        if (m_initDesc.useImmediateContext) {
            *entry->outCmdList = (ID3D11CommandList*)-1;
        } else {
            ID3D11CommandList* cmdList = NULL;
            HRESULT hr = ctx->m_d3dCtx->FinishCommandList(FALSE, &cmdList);
            if (FAILED(hr)) {
                KtReportError(this, hr);
                *entry->outCmdList = (ID3D11CommandList*)-1;
            } else {
                *entry->outCmdList = cmdList;
            }
        }
    }
}

// FUNCTION: KTGL 0x1402dfd50
void KtDx11CmdContext::DrawQuadF(const float* pos, const float* uv, KtColor color, float z) {
    m_cmdPtr[0] = 0x49;
    m_cmdPtr[1] = KtFloatToU32(pos[0]);
    m_cmdPtr[2] = KtFloatToU32(pos[1]);
    m_cmdPtr[3] = KtFloatToU32(pos[2]);
    m_cmdPtr[4] = KtFloatToU32(pos[3]);
    m_cmdPtr[5] = KtFloatToU32(uv[0]);
    m_cmdPtr[6] = KtFloatToU32(uv[1]);
    m_cmdPtr[7] = KtFloatToU32(uv[2]);
    m_cmdPtr[8] = KtFloatToU32(uv[3]);
    m_cmdPtr[9] = color.rgba;
    m_cmdPtr[10] = KtFloatToU32(z);
    m_cmdPtr += 11;
    if (--m_drawsUntilKick == 0) {
        KickCommandBuffer(false);
    }
}

// FUNCTION: KTGL 0x1402dfed0
void KtDx11CmdContext::DrawQuad4CF(const float* pos, const float* uv, const KtColor* colors, float z) {
    m_cmdPtr[0] = 0x4b;
    m_cmdPtr[1] = KtFloatToU32(pos[0]);
    m_cmdPtr[2] = KtFloatToU32(pos[1]);
    m_cmdPtr[3] = KtFloatToU32(pos[2]);
    m_cmdPtr[4] = KtFloatToU32(pos[3]);
    m_cmdPtr[5] = KtFloatToU32(pos[4]);
    m_cmdPtr[6] = KtFloatToU32(pos[5]);
    m_cmdPtr[7] = KtFloatToU32(pos[6]);
    m_cmdPtr[8] = KtFloatToU32(pos[7]);
    m_cmdPtr[9] = KtFloatToU32(uv[0]);
    m_cmdPtr[10] = KtFloatToU32(uv[1]);
    m_cmdPtr[11] = KtFloatToU32(uv[2]);
    m_cmdPtr[12] = KtFloatToU32(uv[3]);
    m_cmdPtr[13] = KtFloatToU32(uv[4]);
    m_cmdPtr[14] = KtFloatToU32(uv[5]);
    m_cmdPtr[15] = KtFloatToU32(uv[6]);
    m_cmdPtr[16] = KtFloatToU32(uv[7]);
    KtWriteU32(&m_cmdPtr[17], colors[0].rgba);
    KtWriteU32(&m_cmdPtr[18], colors[1].rgba);
    KtWriteU32(&m_cmdPtr[19], colors[2].rgba);
    KtWriteU32(&m_cmdPtr[20], colors[3].rgba);
    m_cmdPtr[21] = KtFloatToU32(z);
    m_cmdPtr += 22;
    if (--m_drawsUntilKick == 0) {
        KickCommandBuffer(false);
    }
}

// FUNCTION: KTGL 0x1402e0180
void KtDx11CmdContext::DrawQuad8F(const float* pos, const float* uv, KtColor color, float z) {
    m_cmdPtr[0] = 0x4a;
    m_cmdPtr[1] = KtFloatToU32(pos[0]);
    m_cmdPtr[2] = KtFloatToU32(pos[1]);
    m_cmdPtr[3] = KtFloatToU32(pos[2]);
    m_cmdPtr[4] = KtFloatToU32(pos[3]);
    m_cmdPtr[5] = KtFloatToU32(pos[4]);
    m_cmdPtr[6] = KtFloatToU32(pos[5]);
    m_cmdPtr[7] = KtFloatToU32(pos[6]);
    m_cmdPtr[8] = KtFloatToU32(pos[7]);
    m_cmdPtr[9] = KtFloatToU32(uv[0]);
    m_cmdPtr[10] = KtFloatToU32(uv[1]);
    m_cmdPtr[11] = KtFloatToU32(uv[2]);
    m_cmdPtr[12] = KtFloatToU32(uv[3]);
    m_cmdPtr[13] = KtFloatToU32(uv[4]);
    m_cmdPtr[14] = KtFloatToU32(uv[5]);
    m_cmdPtr[15] = KtFloatToU32(uv[6]);
    m_cmdPtr[16] = KtFloatToU32(uv[7]);
    m_cmdPtr[17] = color.rgba;
    m_cmdPtr[18] = KtFloatToU32(z);
    m_cmdPtr += 19;
    if (--m_drawsUntilKick == 0) {
        KickCommandBuffer(false);
    }
}

// FUNCTION: KTGL 0x1402e0400
void KtDx11CmdContext::DrawQuadI(const int32_t* pos, const float* uv, KtColor color, float z) {
    float fpos[4] = { (float)pos[0], (float)pos[1], (float)pos[2], (float)pos[3] };
    DrawQuadF(fpos, uv, color, z);
}

// FUNCTION: KTGL 0x1402e0470
void KtDx11CmdContext::DrawQuad4CI(const int32_t* pos, const float* uv, const KtColor* colors, float z) {
    float fpos[8] = {
        (float)pos[0], (float)pos[1], (float)pos[2], (float)pos[3],
        (float)pos[4], (float)pos[5], (float)pos[6], (float)pos[7]
    };
    DrawQuad4CF(fpos, uv, colors, z);
}

// FUNCTION: KTGL 0x1402e0520
void KtDx11CmdContext::DrawQuad8I(const int32_t* pos, const float* uv, KtColor color, float z) {
    float fpos[8] = {
        (float)pos[0], (float)pos[1], (float)pos[2], (float)pos[3],
        (float)pos[4], (float)pos[5], (float)pos[6], (float)pos[7]
    };
    DrawQuad8F(fpos, uv, color, z);
}

static __forceinline void KtEmitDrawTri3C(KtDx11CmdContext* self, const float* pos, const float* uv, const KtColor* colors, float z) {
    self->m_cmdPtr[0] = 0x4d;
    self->m_cmdPtr[1] = KtFloatToU32(pos[0]);
    self->m_cmdPtr[2] = KtFloatToU32(pos[1]);
    self->m_cmdPtr[3] = KtFloatToU32(pos[2]);
    self->m_cmdPtr[4] = KtFloatToU32(pos[3]);
    self->m_cmdPtr[5] = KtFloatToU32(pos[4]);
    self->m_cmdPtr[6] = KtFloatToU32(pos[5]);
    self->m_cmdPtr[7] = KtFloatToU32(uv[0]);
    self->m_cmdPtr[8] = KtFloatToU32(uv[1]);
    self->m_cmdPtr[9] = KtFloatToU32(uv[2]);
    self->m_cmdPtr[10] = KtFloatToU32(uv[3]);
    self->m_cmdPtr[11] = KtFloatToU32(uv[4]);
    self->m_cmdPtr[12] = KtFloatToU32(uv[5]);
    self->m_cmdPtr[13] = colors[0].rgba;
    self->m_cmdPtr[14] = colors[1].rgba;
    self->m_cmdPtr[15] = colors[2].rgba;
    self->m_cmdPtr[16] = KtFloatToU32(z);
    self->m_cmdPtr += 17;
    if (--self->m_drawsUntilKick == 0) {
        self->KickCommandBuffer(false);
    }
}

static __forceinline void KtEmitDrawTri(KtDx11CmdContext* self, const float* pos, const float* uv, KtColor color, float z) {
    self->m_cmdPtr[0] = 0x4c;
    self->m_cmdPtr[1] = KtFloatToU32(pos[0]);
    self->m_cmdPtr[2] = KtFloatToU32(pos[1]);
    self->m_cmdPtr[3] = KtFloatToU32(pos[2]);
    self->m_cmdPtr[4] = KtFloatToU32(pos[3]);
    self->m_cmdPtr[5] = KtFloatToU32(pos[4]);
    self->m_cmdPtr[6] = KtFloatToU32(pos[5]);
    self->m_cmdPtr[7] = KtFloatToU32(uv[0]);
    self->m_cmdPtr[8] = KtFloatToU32(uv[1]);
    self->m_cmdPtr[9] = KtFloatToU32(uv[2]);
    self->m_cmdPtr[10] = KtFloatToU32(uv[3]);
    self->m_cmdPtr[11] = KtFloatToU32(uv[4]);
    self->m_cmdPtr[12] = KtFloatToU32(uv[5]);
    self->m_cmdPtr[13] = color.rgba;
    self->m_cmdPtr[14] = KtFloatToU32(z);
    self->m_cmdPtr += 15;
    if (--self->m_drawsUntilKick == 0) {
        self->KickCommandBuffer(false);
    }
}

// FUNCTION: KTGL 0x1402e05d0
void KtDx11CmdContext::DrawTri3CF(const float* pos, const float* uv, const KtColor* colors, float z) {
    m_cmdPtr[0] = 0x4d;
    m_cmdPtr[1] = KtFloatToU32(pos[0]);
    m_cmdPtr[2] = KtFloatToU32(pos[1]);
    m_cmdPtr[3] = KtFloatToU32(pos[2]);
    m_cmdPtr[4] = KtFloatToU32(pos[3]);
    m_cmdPtr[5] = KtFloatToU32(pos[4]);
    m_cmdPtr[6] = KtFloatToU32(pos[5]);
    m_cmdPtr[7] = KtFloatToU32(uv[0]);
    m_cmdPtr[8] = KtFloatToU32(uv[1]);
    m_cmdPtr[9] = KtFloatToU32(uv[2]);
    m_cmdPtr[10] = KtFloatToU32(uv[3]);
    m_cmdPtr[11] = KtFloatToU32(uv[4]);
    m_cmdPtr[12] = KtFloatToU32(uv[5]);
    for (int i = 0; i < 3; ++i) {
        m_cmdPtr[13 + i] = colors[i].rgba;
    }
    m_cmdPtr[16] = KtFloatToU32(z);
    m_cmdPtr += 17;
    if (--m_drawsUntilKick == 0) {
        KickCommandBuffer(false);
    }
}

// FUNCTION: KTGL 0x1402e07f0
void KtDx11CmdContext::DrawTriF(const float* pos, const float* uv, KtColor color, float z) {
    KtEmitDrawTri(this, pos, uv, color, z);
}

// FUNCTION: KTGL 0x1402e09f0
void KtDx11CmdContext::DrawTri3CI(const int32_t* pos, const float* uv, const KtColor* colors, float z) {
    float fpos[6];
    for (int i = 0; i < 6; ++i) {
        fpos[i] = (float)pos[i];
    }
    KtEmitDrawTri3C(this, fpos, uv, colors, z);
}

// FUNCTION: KTGL 0x1402e0c20
void KtDx11CmdContext::DrawTriI(const int32_t* pos, const float* uv, uint32_t color, float z) {
    float fpos[6];
    for (int i = 0; i < 6; ++i) {
        fpos[i] = (float)pos[i];
    }
    KtColor c;
    c.rgba = color;
    KtEmitDrawTri(this, fpos, uv, c, z);
}

// FUNCTION: KTGL 0x1402e0e30
void KtDx11CmdContext::DrawUserPrimitives(uint32_t primType, uint32_t primCount, const void* verts, uint32_t stride) {
    uint32_t hdr = (primType << 16) | 0x34u;
    uint32_t s = stride << 24;
    m_cmdPtr[0] = hdr | s;
    m_cmdPtr[1] = primCount;
    size_t bytes = (uint32_t)(primCount * stride);
    memmove(m_cmdPtr + 2, verts, bytes);
    m_cmdPtr += (uint32_t)((bytes + 3) >> 2) + 2;
}

// FUNCTION: KTGL 0x1402e0fb0
bool KtDx11CmdContext::EnablePixEvents(bool enable) {
    if (!KtDx11ContextBase::SetPixEnabled(enable)) {
        return false;
    }
    m_cmdPtr[0] = 0x51 | ((uint32_t)(int8_t)enable << 16);
    m_cmdPtr += 1;
    m_pixEventEnabled = enable;
    return true;
}

// FUNCTION: KTGL 0x1402e1020
void KtDx11CmdContext::End2D() {
    m_depthTestEnable = m_saved2DDepthTest;
    m_cullMode = m_saved2DCullMode;
    m_clipPlaneMask = m_saved2DClipPlaneMask;
    m_in2DBatch = 0;
    m_vertexBuffers[0] = m_saved2DVB0;
    m_vbStrides[0] = m_saved2DVB0Stride;
    m_vbOffsets[0] = m_saved2DVB0Offset;
    m_indexBuffer = m_saved2DIB;
    m_inputLayout = m_saved2DInputLayout;
    m_saved2DVB0 = NULL;
    m_saved2DIB = NULL;
    m_saved2DInputLayout = NULL;
    m_vertexShader = NULL;
    m_pixelShader = NULL;
    m_cmdPtr[0] = 0x45;
    m_cmdPtr += 1;
}

// FUNCTION: KTGL 0x1402e1100
bool KtDx11CmdContext::EndPipelineStats(uint32_t idx) {
    KtDx11QueryPool* pool = &m_psPools[m_curFrameSlot];
    if ((pool->flags[idx] & 1) == 0) {
        return false;
    }
    if ((pool->flags[idx] & 2) != 0) {
        return false;
    }
    if (m_initDesc.useImmediateContext) {
        ID3D11Query* q = pool->queries[idx];
        m_cmdPtr[0] = 0x80000067;
        KtWritePtr(&m_cmdPtr[1], q);
        m_cmdPtr += 3;
    } else {
        KickCommandBuffer(true);
        uint32_t slot = m_execQueues[m_activeBufferIdx].count++;
        KtDx11ExecItem* item = &m_execQueues[m_activeBufferIdx].items[slot];
        item->type = 6;
        item->ptr = pool->queries[idx];
    }
    pool->flags[idx] |= 2;
    return true;
}

// FUNCTION: KTGL 0x1402e1220
void KtDx11CmdContext::EndEventCmd() {
    if (!m_pixEventEnabled) {
        return;
    }
    if (m_initDesc.useImmediateEvents) {
        KickCommandBuffer(true);
        uint32_t slot = m_execQueues[m_activeBufferIdx].count++;
        m_execQueues[m_activeBufferIdx].items[slot].type = 4;
    } else {
        m_cmdPtr[0] = 0x53;
        m_cmdPtr += 1;
    }
}

// FUNCTION: KTGL 0x1402e12c0
void KtDx11CmdContext::EndScene(uint32_t flags) {
    KtDx11Device_DrawStatsOverlay(GetDevice());
    KtDx11Device_UpscalePass(GetDevice());
    PopRenderTarget();

    KtDx11ContextBase* ctx = m_deferredContexts[m_activeBufferIdx];
    m_statDrawCalls = ctx->m_statDrawCalls;
    m_statPrims = ctx->m_statPrims;
    m_statVerts = ctx->m_statVerts;

    m_kickCountPrev = m_kickCountCur;
    m_wrapCountPrev = m_wrapCountCur;
    m_stallCountPrev = m_stallCountCur;
    m_kickCountCur = 0;
    m_wrapCountCur = 0;
    m_stallCountCur = 0;

    m_cmdPtr[0] = 1;
    m_cmdPtr[1] = flags;
    m_cmdPtr += 2;

    ClearCachedBindings();
    for (int s = 0; s < 6; ++s) {
        for (int i = 0; i < 16; ++i) {
            m_boundTextures[s][i] = NULL;
        }
    }
    KickCommandBuffer(true);
}

// FUNCTION: KTGL 0x1402e1430
void KtDx11CmdContext::PopRenderTargetCmd(uint32_t flags) {
    PopRenderTarget();
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    if (cur) {
        cur->vpCount = 1;
        for (int i = 0; i < cur->rtCount; ++i) {
            KtDx11UnbindSurfaceFromSrvs(this, cur->rtSurfaces[i]->m_resource);
        }
        if (cur->dsSurface) {
            KtDx11UnbindSurfaceFromSrvs(this, cur->dsSurface->m_resource);
        }
    }
    m_cmdPtr[0] = 3;
    m_cmdPtr[1] = flags;
    m_cmdPtr += 2;
}

// FUNCTION: KTGL 0x1402e1520
bool KtDx11CmdContext::ResizeConstantBuffer(uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    for (uint32_t i = 0; i < 1; ++i) {
        if (m_deferredContexts[i]) {
            if (!m_deferredContexts[i]->ResizeConstantBuffer(a2, a3, a4, a5)) {
                return false;
            }
        }
    }
    return true;
}

// FUNCTION: KTGL 0x1402e15c0
void KtDx11CmdContext::ExecutePending(int32_t targetCount, bool endFrame, uint64_t* outWaitTicks) {
    uint64_t totalWait = 0;
    KtDx11ExecQueue* eq = &m_execQueues[m_activeBufferIdx];
    if (targetCount > (int32_t)eq->executed) {
        if (m_cs) {
            m_cs->Lock();
        }
        if (eq->executed == 0 && !m_initDesc.useImmediateContext) {
            KtDx11Device_BeginFrameStats(GetDevice());
        }
        for (int32_t i = (int32_t)eq->executed; i < targetCount; ++i) {
            KtDx11ExecItem* item = &eq->items[i];
            switch (item->type) {
            case 0: {
                uint64_t t0 = KtGetPerformanceCounter();
                while (item->ptr == NULL) {
                    Sleep(0);
                }
                uint64_t t1 = KtGetPerformanceCounter();
                totalWait += (t1 - t0);
                ID3D11CommandList* cmdList = (ID3D11CommandList*)item->ptr;
                if (cmdList != (ID3D11CommandList*)-1) {
                    m_d3dCtx->ExecuteCommandList(cmdList, FALSE);
                    ((ID3D11CommandList*)item->ptr)->Release();
                }
                item->ptr = NULL;
                break;
            }
            case 1:
            case 2:
            case 6:
                m_d3dCtx->End((ID3D11Asynchronous*)item->ptr);
                break;
            case 3: {
                uint32_t* p = (uint32_t*)item->ptr;
                KtDx11ContextBase_BeginEvent(this, p[0], (const char*)(p + 1));
                break;
            }
            case 4:
                EndEvent();
                break;
            case 5:
                m_d3dCtx->Begin((ID3D11Asynchronous*)item->ptr);
                break;
            }
        }
        eq->executed = (uint32_t)targetCount;
        if (endFrame) {
            KtDx11Device_EndFrameQueries(GetDevice());
        }
        if (m_cs) {
            m_cs->Unlock();
        }
    } else if (endFrame) {
        if (m_cs) {
            m_cs->Lock();
        }
        KtDx11Device_EndFrameQueries(GetDevice());
        if (m_cs) {
            m_cs->Unlock();
        }
    }
    if (outWaitTicks) {
        *outWaitTicks = totalWait;
    }
}

// FUNCTION: KTGL 0x1402e1870
void KtDx11CmdContext::KickCommandBuffer(bool finishCmdList) {
    if (m_cmdPtr == m_cmdKickStart) {
        if (!finishCmdList || m_cmdChunkStart == m_cmdKickStart) {
            return;
        }
    }
    if (m_cmdPtr == m_cmdChunkStart + 1 && m_cmdChunkStart[0] == 0x55 && finishCmdList) {
        return;
    }
    while (m_kickWriteIdx - m_kickReadIdx == m_initDesc.kickRingCapacity) {
        ++m_stallCountCur;
        Sleep(0);
    }
    if (m_cmdKickStart == m_cmdChunkStart) {
        ++m_chunkCount;
    }
    bool needWrap = (uint32_t)((uintptr_t)m_cmdBufEnd - (uintptr_t)m_cmdPtr) < m_initDesc.cmdBufWrapThreshold;
    KtFenceHandle wrapFence;
    if (needWrap) {
        finishCmdList = true;
        m_cmdPtr[0] = 0x54;
        uint32_t* p = m_cmdPtr;
        uint64_t val = (uint64_t)((p + 1) - m_cmdBufBases[m_activeBufferIdx]) | (uint64_t)(m_frameSeq << 28);
        p[1] = 0xaaaaaaaa;
        wrapFence.value = val;
        m_cmdPtr += 2;
    }
    uint32_t writeIdx = m_kickWriteIdx;
    KtDx11KickEntry* entry = &m_kickRing[writeIdx % m_initDesc.kickRingCapacity];
    entry->start = m_cmdKickStart;
    entry->end = m_cmdPtr;
    entry->ctx = m_deferredContexts[m_activeBufferIdx];
    if (finishCmdList) {
        uint32_t slot = m_execQueues[m_activeBufferIdx].count++;
        KtDx11ExecItem* item = &m_execQueues[m_activeBufferIdx].items[slot];
        item->type = 0;
        item->ptr = NULL;
        entry->outCmdList = (ID3D11CommandList**)&item->ptr;
    } else {
        entry->outCmdList = NULL;
    }
    m_kickWriteIdx = writeIdx + 1;
    ReleaseSemaphore(m_semaphore, 1, NULL);

    m_cmdKickStart = m_cmdPtr;
    if (needWrap) {
        WaitCmdFence(wrapFence);
        uint32_t* base = m_cmdBufBases[m_activeBufferIdx];
        ++m_wrapCountCur;
        m_cmdKickStart = base;
        m_cmdPtr = base;
    }
    if (finishCmdList) {
        m_cmdChunkStart = m_cmdKickStart;
        m_cmdPtr[0] = 0x55;
        m_cmdPtr += 1;
    }
    m_drawsUntilKick = m_initDesc.drawKickInterval;
    ++m_kickCountCur;
}

// FUNCTION: KTGL 0x1402e1b90
bool KtDx11CmdContext::InitCreate(const KtDx11ContextCreateDesc* desc, void* a3, void* a4, void* a5) {
    KtDx11ContextCreateDesc localDesc = *desc;
    localDesc.samplerCacheMax = 0;
    localDesc.rsCacheMax = 0;
    localDesc.bsCacheMax = 0;
    localDesc.dsCacheMax = 0;
    if (!KtDx11ContextBase::InitCreate(&localDesc, a3, a4, a5)) {
        return false;
    }
    m_ctxDesc = *desc;
    return true;
}

// FUNCTION: KTGL 0x1402e1c10
KtFenceHandle KtDx11CmdContext::InsertGpuFence() {
    KtDx11FencePool* pool = &m_fencePools[m_curFrameSlot];
    uint32_t idx = pool->usedCount++;
    if (idx >= m_initDesc.fenceCountPerFrame) {
        return KtFenceHandle(0);
    }
    uint32_t execSlot = 0;
    if (m_initDesc.useImmediateContext) {
        ID3D11Query* q = pool->queries[idx];
        m_cmdPtr[0] = 0x60;
        KtWritePtr(&m_cmdPtr[1], q);
        m_cmdPtr += 3;

        m_cmdPtr[0] = 0x54;
        KtFenceHandle h((uint64_t)(m_frameSeq << 28) | (uint64_t)((m_cmdPtr + 1) - m_cmdBufBases[m_activeBufferIdx]));
        m_cmdPtr[1] = 0xaaaaaaaa;
        m_cmdPtr += 2;
        pool->cmdFences[idx] = h.value;
    } else {
        KickCommandBuffer(true);
        execSlot = m_execQueues[m_activeBufferIdx].count++;
        KtDx11ExecItem* item = &m_execQueues[m_activeBufferIdx].items[execSlot];
        item->type = 1;
        item->ptr = pool->queries[idx];
    }
    uint32_t packed = ((((execSlot | 0xffff8000u) << 8) | idx) << 8);
    return KtFenceHandle((uint64_t)packed | (uint64_t)m_curFrameSlot);
}

// FUNCTION: KTGL 0x1402e1dd0
KtFenceHandle KtDx11CmdContext::InsertCmdFence() {
    m_cmdPtr[0] = 0x54;
    KtFenceHandle h((uint64_t)(m_frameSeq << 28) | (uint64_t)((m_cmdPtr + 1) - m_cmdBufBases[m_activeBufferIdx]));
    m_cmdPtr[1] = 0xaaaaaaaa;
    m_cmdPtr += 2;
    return h;
}

// FUNCTION: KTGL 0x1402e1e40
bool KtDx11CmdContext::IsGpuFenceDone(KtFenceHandle fence) {
    if (fence.value == 0) {
        return true;
    }
    uint32_t frameSlot = (uint32_t)(fence.value & 0xff);
    uint32_t idx = (uint32_t)((fence.value >> 8) & 0xff);
    uint32_t execSlot = (uint32_t)((fence.value >> 16) & 0x7fff);
    KtDx11FencePool* pool = &m_fencePools[frameSlot];
    ID3D11Query* q = pool->queries[idx];
    if (frameSlot != m_curFrameSlot) {
        return true;
    }
    if (m_initDesc.useImmediateContext) {
        bool (KtDx11CmdContext::*pfnIsCmdFenceDone)(KtFenceHandle) = &KtDx11CmdContext::IsCmdFenceDone;
        if (!(this->*pfnIsCmdFenceDone)(KtFenceHandle(pool->cmdFences[idx]))) {
            return false;
        }
    } else {
        KtDx11ExecQueue* eq = &m_execQueues[m_activeBufferIdx];
        if ((int32_t)execSlot < (int32_t)eq->count && (int32_t)execSlot >= (int32_t)eq->executed) {
            KtDx11ExecItem* item = &eq->items[execSlot];
            if (item->type == 1 && item->ptr == q) {
                return false;
            }
        }
    }
    BOOL data = FALSE;
    if (m_cs) {
        m_cs->Lock();
    }
    HRESULT hr = m_d3dCtx->GetData(q, &data, sizeof(data), D3D11_ASYNC_GETDATA_DONOTFLUSH);
    if (m_cs) {
        m_cs->Unlock();
    }
    bool done = (hr != S_FALSE);
    if (done && (hr != S_OK || data == FALSE)) {
        KtReportError(this, hr);
    }
    return done;
}

// FUNCTION: KTGL 0x1402e2020
bool KtDx11CmdContext::IsCmdFenceDone(KtFenceHandle fence) {
    if (fence.value != 0) {
        if ((((uint32_t)(fence.value >> 28)) ^ m_frameSeq) & 0xf) {
            return true;
        }
        uint32_t val = m_cmdBufBases[m_activeBufferIdx][fence.value & 0xfffffff];
        if (val == 0xbbbbbbbb) {
            return true;
        }
        return val != 0xaaaaaaaa;
    }
    return true;
}

// FUNCTION: KTGL 0x1402e2080
bool KtDx11CmdContext::InitResources(const KtDx11CmdInitDesc* desc, KtDx11Device* dev, int32_t frameCount) {
    KtDx11CmdInitDesc baseDesc = *desc;
    baseDesc.field_00 = 0;
    if (!KtDx11ContextBase::InitResources(&baseDesc, dev, frameCount)) {
        return false;
    }
    uint32_t* cmdBuf = (uint32_t*)m_allocator->Alloc(desc->cmdBufSize, KtAllocHint(5, NULL));
    if (!cmdBuf) {
        return false;
    }
    m_cmdBufBases[0] = cmdBuf;

    m_kickRing = (KtDx11KickEntry*)m_allocator->Alloc(desc->kickRingCapacity * sizeof(KtDx11KickEntry), KtAllocHint(5, NULL));
    if (!m_kickRing) {
        return false;
    }
    KtDx11ExecItem* execItems = (KtDx11ExecItem*)m_allocator->Alloc(desc->execQueueCapacity * sizeof(KtDx11ExecItem), KtAllocHint(5, NULL));
    if (!execItems) {
        return false;
    }
    m_execQueues[0].items = execItems;
    m_execQueues[0].count = 0;
    m_execQueues[0].executed = 0;

    if (desc->fenceCountPerFrame != 0) {
        size_t extraBytes = desc->useImmediateContext ? ((size_t)desc->fenceCountPerFrame * frameCount * sizeof(uint64_t)) : 0;
        size_t totalBytes = (size_t)frameCount * (sizeof(KtDx11FencePool) + desc->fenceCountPerFrame * sizeof(ID3D11Query*)) + extraBytes;
        void* mem = m_allocator->AllocAligned(totalBytes, 8, KtAllocHint(5, NULL));
        if (!mem) {
            return false;
        }
        KtDx11FencePool* pools = (KtDx11FencePool*)mem;
        ID3D11Query** queriesBase = (ID3D11Query**)(pools + frameCount);
        uint64_t* fencesBase = desc->useImmediateContext ? (uint64_t*)(queriesBase + desc->fenceCountPerFrame * frameCount) : NULL;
        m_fencePools = pools;
        for (int32_t i = 0; i < frameCount; ++i) {
            m_fencePools[i].queries = queriesBase + desc->fenceCountPerFrame * i;
            m_fencePools[i].cmdFences = desc->useImmediateContext ? (fencesBase + desc->fenceCountPerFrame * i) : NULL;
        }
        ID3D11Device* d3dDev = dev->m_d3dDevice;
        D3D11_QUERY_DESC qdesc;
        qdesc.Query = D3D11_QUERY_EVENT;
        qdesc.MiscFlags = 0;
        for (int32_t i = 0; i < frameCount; ++i) {
            KtDx11FencePool* pool = &m_fencePools[i];
            for (uint32_t j = 0; j < desc->fenceCountPerFrame; ++j) {
                HRESULT hr = d3dDev->CreateQuery(&qdesc, &pool->queries[j]);
                if (FAILED(hr)) {
                    KtReportError(this, hr);
                    return false;
                }
                KtDx11SetDebugNameF(pool->queries[j], "DLFence[%d][%d]", i, j);
            }
        }
    }

    m_semaphore = CreateSemaphoreA(NULL, 0, 0x400, NULL);
    if (!m_semaphore) {
        return false;
    }
    m_threadHandle = (HANDLE)_beginthreadex(NULL, desc->threadStackSize, WorkerThreadProc, this, CREATE_SUSPENDED, NULL);
    if (!m_threadHandle) {
        return false;
    }
    int prioTable[7] = {
        THREAD_PRIORITY_IDLE,
        THREAD_PRIORITY_LOWEST,
        THREAD_PRIORITY_BELOW_NORMAL,
        THREAD_PRIORITY_NORMAL,
        THREAD_PRIORITY_ABOVE_NORMAL,
        THREAD_PRIORITY_HIGHEST,
        THREAD_PRIORITY_TIME_CRITICAL
    };
    SetThreadPriority(m_threadHandle, prioTable[desc->threadPriorityIdx]);
    ResumeThread(m_threadHandle);

    KtDx11CmdInitDesc subDesc = *desc;
    subDesc.field_04 = 0;
    subDesc.field_2c = 0;
    for (uint32_t i = 0; i < 1; ++i) {
        KtDx11ContextBase* subCtx = KtDx11Device_CreateDeferredContext(dev, &m_ctxDesc, &subDesc, true);
        m_deferredContexts[i] = subCtx;
        if (!subCtx) {
            return false;
        }
        if (desc->useImmediateContext) {
            if (m_d3dCtx) {
                m_d3dCtx->AddRef();
            }
            if (m_deferredContexts[i]->m_d3dCtx) {
                m_deferredContexts[i]->m_d3dCtx->Release();
            }
            m_deferredContexts[i]->m_d3dCtx = m_d3dCtx;
        }
    }
    m_field_2eb0 = 0;
    ResetForNextFrame(0);
    return true;
}

// FUNCTION: KTGL 0x1402e25b0
void KtDx11CmdContext::SetConstantBufferCmd(uint32_t stage, uint32_t slot, KtDx11ConstantBuffer* cb) {
    bool needUpload = (cb != NULL && cb->m_uploadedSeq != cb->m_dirtySeq);
    m_cmdPtr[0] = 0x2c | (((((uint32_t)needUpload << 4) | stage) << 8 | slot) << 16);
    KtWritePtr(&m_cmdPtr[1], cb);
    if (needUpload) {
        memmove(m_cmdPtr + 3, cb->m_cpuData, (size_t)cb->m_size);
        cb->m_uploadedSeq = cb->m_dirtySeq;
        m_cmdPtr += ((uint32_t)((cb->m_size + 3) >> 2)) + 3;
    } else {
        m_cmdPtr += 3;
    }
}

// FUNCTION: KTGL 0x1402e26a0
void KtDx11CmdContext::ResetForNextFrame(uint32_t bufIdx) {
    m_activeBufferIdx = bufIdx;
    uint32_t* base = m_cmdBufBases[bufIdx];
    m_cmdKickStart = base;
    m_cmdPtr = base;
    m_cmdChunkStart = base;
    m_cmdBufEnd = base + (m_initDesc.cmdBufSize >> 2);
    m_drawsUntilKick = m_initDesc.drawKickInterval;

    KtDx11ContextBase* ctx = m_deferredContexts[bufIdx];
    ctx->SetFillMode(m_fillMode);
    ctx->SetCullMode(m_cullMode);
    ctx->SetScissorEnable(m_scissorEnable);
    ctx->SetDepthClipEnable(m_depthClipEnable);
    ctx->SetDepthBiasEnable(m_depthBiasEnable);
    ctx->SetDepthBias(m_depthBias, m_slopeScaledDepthBias);
    for (uint32_t i = 0; i < 8; ++i) {
        uint8_t rgb = m_colorWriteRGB[i];
        ctx->SetColorWriteMask((int32_t)i, rgb & 1, rgb & 2, rgb & 4, m_colorWriteAlpha[i]);
        ctx->SetBlendEnable((int32_t)i, m_blendEnable[i]);
        ctx->SetBlendFunc((int32_t)i, m_blendFunc[i]);
    }
    ctx->SetDepthTestEnable(m_depthTestEnable);
    ctx->SetDepthWriteEnable(m_depthWriteEnable);
    ctx->SetDepthFunc(m_depthFunc);
    ctx->SetStencilEnable(m_stencilEnable);
    ctx->SetStencilFront(m_stencilFront[0], m_stencilFront[1], m_stencilFront[2]);
    ctx->SetStencilBack(m_stencilBack[0], m_stencilBack[1], m_stencilBack[2]);
    ctx->SetStencilRef(m_stencilRef);
    ctx->SetAlphaTestEnable(m_alphaTestEnable);
    ctx->SetAlphaTestFunc(m_alphaTestFunc, m_alphaTestRef);
    ctx->SetFixedPixelShader(m_fixedPsMode, m_pixelShaderOverride);
    ctx->SetClipPlaneMask(m_clipPlaneMask);
    for (int32_t i = 0; i < 8; ++i) {
        ctx->SetClipPlane(i, m_clipPlanes[i]);
    }
    m_execQueues[m_activeBufferIdx].count = 0;
    m_execQueues[m_activeBufferIdx].executed = 0;
    KtDx11Device* dev = GetDevice();
    ctx->m_curFrameSlot = (dev->m_frameIndex + 1) % dev->m_frameBufferCount;
    ++m_frameSeq;
}

// FUNCTION: KTGL 0x1402e29e0
void KtDx11CmdContext::ResetDefault2DStates() {
    if (m_blendEnable[0] != 1) {
        m_cmdPtr[0] = 0x0100000b;
        m_cmdPtr += 1;
        m_blendEnable[0] = 1;
    }
    if (m_blendFunc[0] != 0x554400) {
        m_cmdPtr[0] = 0x00ff000a;
        m_cmdPtr[1] = 0x554400;
        m_cmdPtr += 2;
        for (int i = 0; i < 8; ++i) {
            m_blendFunc[i] = 0x554400;
        }
    }
    if (m_alphaTestEnable != 0) {
        m_cmdPtr[0] = 0x17;
        m_cmdPtr += 1;
        m_alphaTestEnable = 0;
    }
    if (m_alphaTestFunc != 4 || m_alphaTestRef != 0x64) {
        m_cmdPtr[0] = 0x64040018;
        m_cmdPtr += 1;
        m_alphaTestFunc = 4;
        m_alphaTestRef = 0x64;
    }
    if (m_depthTestEnable != 1) {
        m_cmdPtr[0] = 0x00010015;
        m_cmdPtr += 1;
        m_depthTestEnable = 1;
    }
    if (m_depthFunc != 3) {
        m_cmdPtr[0] = 0x00030016;
        m_cmdPtr += 1;
        m_depthFunc = 3;
    }
    if (m_stencilEnable != 0) {
        m_cmdPtr[0] = 0x19;
        m_cmdPtr += 1;
        m_stencilEnable = 0;
    }
    if (m_fillMode != 3) {
        m_cmdPtr[0] = 0x0003000c;
        m_cmdPtr += 1;
        m_fillMode = 3;
    }
    if (m_cullMode != 1) {
        m_cmdPtr[0] = 0x0001001d;
        m_cmdPtr += 1;
        m_cullMode = 1;
    }
    if (m_colorWriteRGB[0] != 7 || m_colorWriteAlpha[0] != 1) {
        m_cmdPtr[0] = 0x17000007;
        m_cmdPtr += 1;
        m_colorWriteRGB[0] = 7;
        m_colorWriteAlpha[0] = 1;
    }
    if (m_depthWriteEnable != 1) {
        m_cmdPtr[0] = 0x00010006;
        m_cmdPtr += 1;
        m_depthWriteEnable = 1;
    }
    if (m_fixedPsMode != 4 || m_pixelShaderOverride != NULL) {
        m_cmdPtr[0] = 0x00040046;
        *(void**)(m_cmdPtr + 1) = NULL;
        m_cmdPtr += 3;
        m_fixedPsMode = 4;
        m_pixelShaderOverride = NULL;
    }
}

// FUNCTION: KTGL 0x1402e2d50
void KtDx11CmdContext::SetScissorRectsCmd(uint32_t count, const KtRect* rects) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    m_cmdPtr[0] = 0x14 | (count << 16);
    uint32_t pos = 1;
    for (uint32_t i = 0; i < count; ++i) {
        cur->scissorRects[i] = rects[i];
        m_cmdPtr[pos + 0] = (uint32_t)rects[i].x;
        m_cmdPtr[pos + 1] = (uint32_t)rects[i].y;
        m_cmdPtr[pos + 2] = (uint32_t)rects[i].w;
        m_cmdPtr[pos + 3] = (uint32_t)rects[i].h;
        pos += 4;
    }
    m_cmdPtr += pos;
}

// FUNCTION: KTGL 0x1402e2e70
void KtDx11CmdContext::SetTextureSlice(int32_t stage, int32_t slot, KtDx11TextureSliceObj* texObj, int32_t sliceIdx) {
    if (!texObj) {
        return;
    }
    if (!texObj->m_slices) {
        return;
    }
    KtDx11SubTextureEntry* entry = &texObj->m_slices[sliceIdx];
    if (!entry) {
        return;
    }
    ID3D11ShaderResourceView* srv = entry->m_srv;
    if (!srv) {
        return;
    }
    KtDx11Texture* tex = (KtDx11Texture*)&texObj->m_resource;
    ID3D11ShaderResourceView* saved = tex->m_srv;
    tex->m_srv = srv;
    KtDx11CmdContext_SetTexture(this, stage, slot, tex);
    tex->m_srv = saved;
}

// FUNCTION: KTGL 0x1402e2f40
void KtDx11CmdContext::SetTextureWithFormat(int32_t stage, int32_t slot, KtDx11Texture* tex, uint32_t fmt) {
    if (!tex || fmt == (uint32_t)(tex->m_flags & 0x7f)) {
        KtDx11CmdContext_SetTexture(this, stage, slot, tex);
        return;
    }
    if (fmt != tex->m_altFormat) {
        if (tex->m_altSrv) {
            tex->m_altSrv->Release();
            tex->m_altSrv = NULL;
        }
        tex->m_altFormat = 0x7d;
        KtDx11Device* dev = GetDevice();
        uint16_t flags = tex->m_flags;
        uint32_t dim = (flags >> 7) & 7;
        uint32_t mips = (flags >> 10) & 0x1f;
        uint32_t arrFlag = flags >> 15;
        switch (dim) {
        case 0:
            tex->m_altSrv = KtDx11Device_CreateSrv2D(dev, tex->m_resource, fmt, arrFlag, mips, false);
            break;
        case 1:
            tex->m_altSrv = KtDx11Device_CreateSrvCube(dev, tex->m_resource, fmt, arrFlag, mips, false);
            break;
        case 2:
            tex->m_altSrv = KtDx11Device_CreateSrv3D(dev, tex->m_resource, fmt, arrFlag, mips);
            break;
        case 3:
            tex->m_altSrv = KtDx11Device_CreateSrv2D(dev, tex->m_resource, fmt, arrFlag, mips, true);
            break;
        case 4:
            tex->m_altSrv = KtDx11Device_CreateSrvCube(dev, tex->m_resource, fmt, arrFlag, mips, true);
            break;
        }
        if (!tex->m_altSrv) {
            return;
        }
        tex->m_altFormat = (uint8_t)fmt;
    }
    m_cmdPtr[0] = 0x1e | ((((uint32_t)slot << 8) | (uint32_t)stage) << 16);
    {
        uint64_t key = tex->m_samplerKey;
        uint32_t* p = m_cmdPtr;
        p[1] = (uint32_t)key;
        p[2] = (uint32_t)(key >> 32);
    }
    {
        uint64_t srv = (uint64_t)tex->m_altSrv;
        uint32_t* p = m_cmdPtr;
        p[3] = (uint32_t)srv;
        p[4] = (uint32_t)(srv >> 32);
    }
    m_cmdPtr += 5;
}

// FUNCTION: KTGL 0x1402e3110
bool KtDx11CmdContext::WriteTimestamp(uint32_t idx) {
    KtDx11QueryPool* pool = &m_tsPools[m_curFrameSlot];
    if (pool->flags[idx] != 0) {
        return false;
    }
    if (m_initDesc.useImmediateContext) {
        ID3D11Query* q = pool->queries[idx];
        m_cmdPtr[0] = 0x61;
        KtWritePtr(&m_cmdPtr[1], q);
        m_cmdPtr += 3;
    } else {
        KickCommandBuffer(true);
        uint32_t slot = m_execQueues[m_activeBufferIdx].count++;
        KtDx11ExecItem* item = &m_execQueues[m_activeBufferIdx].items[slot];
        item->type = 2;
        item->ptr = pool->queries[idx];
    }
    pool->flags[idx] = 1;
    return true;
}

static __forceinline void KtEmitSingleViewport(uint32_t** cmdPtr, int32_t x, int32_t y, int32_t w, int32_t h, float minD, float maxD) {
    (*cmdPtr)[0] = 0x00010005;
    (*cmdPtr)[1] = (uint32_t)x;
    (*cmdPtr)[2] = (uint32_t)y;
    (*cmdPtr)[3] = (uint32_t)w;
    (*cmdPtr)[4] = (uint32_t)h;
    (*cmdPtr)[5] = *(const uint32_t*)&minD;
    (*cmdPtr)[6] = *(const uint32_t*)&maxD;
    *cmdPtr += 7;
}

// FUNCTION: KTGL 0x1402e3220
void KtDx11CmdContext::SetViewportCmd(const KtViewportDesc* vp) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    cur->viewports[0].x = vp->x;
    cur->viewports[0].y = vp->y;
    cur->viewports[0].w = vp->w;
    cur->viewports[0].h = vp->h;
    cur->scissorRects[0] = cur->viewports[0];
    m_vpMinDepth[0] = vp->minDepth;
    m_vpMaxDepth[0] = vp->maxDepth;
    cur->vpCount = 1;

    KtEmitSingleViewport(&m_cmdPtr, vp->x, vp->y, vp->w, vp->h, vp->minDepth, vp->maxDepth);
}

// FUNCTION: KTGL 0x1402e3360
void KtDx11CmdContext::SetViewportsCmd(uint32_t count, const KtViewportDesc* vps) {
    KtDx11RtStackEntry* cur = (m_rtStackTop >= 0) ? &m_rtStack[m_rtStackTop] : NULL;
    m_cmdPtr[0] = 5 | (count << 16);
    uint32_t pos = 1;
    for (uint32_t i = 0; i < count; ++i) {
        const KtViewportDesc& vp = vps[i];
        cur->viewports[i].x = vp.x;
        cur->viewports[i].y = vp.y;
        cur->viewports[i].w = vp.w;
        cur->viewports[i].h = vp.h;
        cur->scissorRects[i] = cur->viewports[i];
        m_vpMinDepth[i] = vp.minDepth;
        m_vpMaxDepth[i] = vp.maxDepth;
        m_cmdPtr[pos + 0] = (uint32_t)vp.x;
        m_cmdPtr[pos + 1] = (uint32_t)vp.y;
        m_cmdPtr[pos + 2] = (uint32_t)vp.w;
        m_cmdPtr[pos + 3] = (uint32_t)vp.h;
        m_cmdPtr[pos + 4] = KtFloatToU32(vp.minDepth);
        m_cmdPtr[pos + 5] = KtFloatToU32(vp.maxDepth);
        pos += 6;
    }
    cur->vpCount = count;
    m_cmdPtr += pos;
}

static __forceinline bool KtIsGpuFenceDoneInline(KtDx11CmdContext* self, KtFenceHandle fence) {
    if (fence.value == 0) {
        return true;
    }
    uint32_t frameSlot = (uint32_t)(fence.value & 0xff);
    uint32_t idx = (uint32_t)((fence.value >> 8) & 0xff);
    uint32_t execSlot = (uint32_t)((fence.value >> 16) & 0x7fff);
    KtDx11FencePool* pool = &self->m_fencePools[frameSlot];
    ID3D11Query* q = pool->queries[idx];
    if (frameSlot != self->m_curFrameSlot) {
        return true;
    }
    if (self->m_initDesc.useImmediateContext) {
        if (!self->IsCmdFenceDone(KtFenceHandle(pool->cmdFences[idx]))) {
            return false;
        }
    } else {
        KtDx11ExecQueue* eq = &self->m_execQueues[self->m_activeBufferIdx];
        if ((int32_t)execSlot < (int32_t)eq->count && (int32_t)execSlot >= (int32_t)eq->executed) {
            KtDx11ExecItem* item = &eq->items[execSlot];
            if (item->type == 1 && item->ptr == q) {
                return false;
            }
        }
    }
    BOOL data = FALSE;
    if (self->m_cs) {
        self->m_cs->Lock();
    }
    HRESULT hr = self->m_d3dCtx->GetData(q, &data, sizeof(data), D3D11_ASYNC_GETDATA_DONOTFLUSH);
    if (self->m_cs) {
        self->m_cs->Unlock();
    }
    bool done = (hr != S_FALSE);
    if (done && (hr != S_OK || data == FALSE)) {
        KtReportError(self, hr);
    }
    return done;
}

// FUNCTION: KTGL 0x1402e39f0
void KtDx11CmdContext::WaitGpuFence(KtFenceHandle fence) {
    if (KtDx11CheckDeviceValid(this, fence, true)) {
        return;
    }
    while (!KtIsGpuFenceDoneInline(this, fence)) {
        Sleep(0);
    }
}

// FUNCTION: KTGL 0x1402e3c10
void KtDx11CmdContext::WaitCmdFence(KtFenceHandle fence) {
    if (IsCmdFenceDone(fence)) {
        return;
    }
    uint32_t* slot = &m_cmdBufBases[m_activeBufferIdx][fence.value & 0xfffffff];
    if (slot >= m_cmdKickStart) {
        KickCommandBuffer(false);
    }
    while (!IsCmdFenceDone(fence)) {
        Sleep(0);
    }
}

// FUNCTION: KTGL 0x1402e3ce0
unsigned int KtDx11CmdContext::WorkerThreadMain() {
    {
#pragma pack(push, 8)
        struct KtThreadNameInfo {
            DWORD dwType;
            LPCSTR szName;
            DWORD dwThreadID;
            DWORD dwFlags;
        };
#pragma pack(pop)
        KtThreadNameInfo info;
        info.dwType = 0x1000;
        info.szName = "SynergisticDispatcherTask";
        info.dwThreadID = (DWORD)-1;
        info.dwFlags = 0;
        __try {
            RaiseException(0x406D1388, 0, sizeof(info) / sizeof(ULONG_PTR), (ULONG_PTR*)&info);
        } __except (EXCEPTION_CONTINUE_EXECUTION) {
        }
    }

    bool done = false;
    do {
        WaitForSingleObject(m_semaphore, INFINITE);
        uint32_t readIdx = m_kickReadIdx;
        if (m_kickWriteIdx == readIdx) {
            done = true;
        } else {
            KtDx11KickEntry entry = m_kickRing[readIdx % m_initDesc.kickRingCapacity];
            m_kickReadIdx = readIdx + 1;

            uint32_t* p = entry.start;
            uint32_t* end = entry.end;
            KtDx11ContextBase* ctx = entry.ctx;
            while (p < end) {
                uint32_t hdr = *p;
                p = g_ktglDx11CmdHandlers[hdr & 0xffff](ctx, p, hdr);
            }
            if (entry.outCmdList) {
                if (ctx->m_batchVertCount) {
                    ctx->Flush2DBatch();
                }
                if (m_initDesc.useImmediateContext) {
                    *entry.outCmdList = (ID3D11CommandList*)-1;
                } else {
                    ID3D11CommandList* cmdList = NULL;
                    HRESULT hr = ctx->m_d3dCtx->FinishCommandList(FALSE, &cmdList);
                    if (FAILED(hr)) {
                        KtReportError(this, hr);
                        *entry.outCmdList = (ID3D11CommandList*)-1;
                    } else {
                        *entry.outCmdList = cmdList;
                    }
                }
            }
        }
    } while (!done);
    return 0;
}

// FUNCTION: KTGL 0x1402e3ed0
unsigned int __stdcall KtDx11CmdContext::WorkerThreadProc(void* arg) {
    return ((KtDx11CmdContext*)arg)->WorkerThreadMain();
}

// FUNCTION: KTGL 0x1402e3ee0
void KtDx11CmdContext::ShutdownContext() {
    if (m_threadHandle) {
        ReleaseSemaphore(m_semaphore, 1, NULL);
        WaitForSingleObject(m_threadHandle, INFINITE);
        CloseHandle(m_threadHandle);
        m_threadHandle = NULL;
    }
    if (m_semaphore) {
        CloseHandle(m_semaphore);
        m_semaphore = NULL;
    }
    for (int i = 0; i < 1; ++i) {
        if (m_deferredContexts[i]) {
            m_deferredContexts[i]->ReleaseSyncInline();
            m_deferredContexts[i] = NULL;
        }
        uint32_t execCount = m_execQueues[i].count;
        for (uint32_t j = 0; j < execCount; ++j) {
            if (m_execQueues[i].items[j].type == 0) {
                ID3D11CommandList* cmdList = (ID3D11CommandList*)m_execQueues[i].items[j].ptr;
                if (cmdList != NULL && cmdList != (ID3D11CommandList*)-1) {
                    cmdList->Release();
                    m_execQueues[i].items[j].ptr = NULL;
                }
            }
        }
        if (m_execQueues[i].items) {
            if (m_allocator) {
                m_allocator->Free(m_execQueues[i].items);
                m_execQueues[i].items = NULL;
            }
        }
        m_execQueues[i].items = NULL;
        m_execQueues[i].count = 0;
        m_execQueues[i].executed = 0;

        if (m_cmdBufBases[i]) {
            if (m_allocator) {
                m_allocator->Free(m_cmdBufBases[i]);
                m_cmdBufBases[i] = NULL;
            }
        }
    }
    m_cmdKickStart = NULL;
    m_cmdBufEnd = NULL;
    m_cmdPtr = NULL;
    m_cmdChunkStart = NULL;
    m_drawsUntilKick = (uint32_t)-1;
    if (m_kickRing) {
        if (m_allocator) {
            m_allocator->Free(m_kickRing);
            m_kickRing = NULL;
        }
    }
    m_kickWriteIdx = 0;
    m_kickReadIdx = 0;

    if (m_fencePools) {
        int32_t frameCount = (int32_t)GetDevice()->m_frameBufferCount;
        for (int32_t i = 0; i < frameCount; ++i) {
            for (uint32_t j = 0; j < m_initDesc.fenceCountPerFrame; ++j) {
                if (m_fencePools[i].queries[j]) {
                    m_fencePools[i].queries[j]->Release();
                    m_fencePools[i].queries[j] = NULL;
                }
            }
        }
        m_allocator->Free(m_fencePools);
        m_fencePools = NULL;
    }
    for (int s = 0; s < 6; ++s) {
        for (int i = 0; i < 16; ++i) {
            m_boundTextures[s][i] = NULL;
        }
    }
    KtDx11ContextBase::ShutdownContext();
}
