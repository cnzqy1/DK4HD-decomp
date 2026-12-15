// KTGL DX11 render-target and 2D vertex-buffer wrapper objects
// (original object file 0x1402f8ae0 .. 0x1402f9487; split from ktgl_dx11_device.cpp).
//
// Evidence for a separate object between ktgl_dx11_device.cpp and ktgl_dx11_device_res.cpp:
// - .rdata: the KtDx11RenderTarget and KtDx11VertexBufferWrapper vtables (0x1405beee8, 0x1405bef10) are the
//   last items of the device .rdata block, directly after the device SetGamma constant (0x1405beed0).
// - codegen: with these classes in the device TU, four __declspec(noinline) markers were needed only to stop
//   inlining across exactly the RenderTarget/VertexBufferWrapper <-> KtDx11Device pairs (RT ctor,
//   RT::CalcMemSize, KtDx11Device::DestroyRenderTarget, KtDx11Device::DestroyVertexBufferWrapper);
//   after the split none of them is needed.

#include "ktgl_dx11_dev_internal.h"

// ============================================================================
// KtDx11RenderTarget (0x1402f8ae0 .. 0x1402f8d9f)
// ============================================================================

// FUNCTION: KTGL 0x1402f8ae0
KtDx11RenderTarget::KtDx11RenderTarget(
    ID3D11Texture2D* tex, void* view, uint32_t width, uint32_t height,
    uint32_t format, uint32_t msaaMode, uint32_t unk60, uint32_t subresIdx,
    bool owned, uint32_t sliceCount, uint32_t arraySize,
    ID3D11ShaderResourceView* srv, ID3D11UnorderedAccessView* uav)
{
    m_tex = tex;
    m_srv = srv;
    m_rtv = (ID3D11RenderTargetView*)view;
    m_dsv = NULL;
    m_uav = uav;
    m_unk38 = NULL;
    m_unk40 = (uint8_t)unk60;
    m_unk41 = 0;
    m_unk48 = format;
    m_msaaMode = msaaMode;
    m_width = width;
    m_height = height;
    m_sliceCount = sliceCount;
    m_arraySize = ((int32_t)arraySize >= 1) ? arraySize : 1;
    m_unk60 = unk60;
    struct KtRect4 { uint32_t a, b, c, d; };
    KtRect4* r0 = (KtRect4*)m_block64;
    KtRect4* r1 = (KtRect4*)m_block164;
    r0[0].a = 0; r0[0].b = 0; r0[0].c = width; r0[0].d = height;
    r1[0].a = 0; r1[0].b = 0; r1[0].c = width; r1[0].d = height;
    m_subresIdx = subresIdx;
    m_owned = owned;
    for (int i = 1; i < 16; ++i) {
        ((KtRect4*)m_block64)[i].a = 0;
        ((KtRect4*)m_block64)[i].b = 0;
        ((KtRect4*)m_block64)[i].c = 0;
        ((KtRect4*)m_block64)[i].d = 0;
        ((KtRect4*)m_block164)[i].a = 0;
        ((KtRect4*)m_block164)[i].b = 0;
        ((KtRect4*)m_block164)[i].c = 0;
        ((KtRect4*)m_block164)[i].d = 0;
    }
}

// FUNCTION: KTGL 0x1402f8c00
KtDx11RenderTarget::~KtDx11RenderTarget() {
    if (m_tex) {
        m_tex->Release();
        m_tex = NULL;
    }
    if (m_srv) {
        m_srv->Release();
        m_srv = NULL;
    }
    if (m_rtv) {
        m_rtv->Release();
        m_rtv = NULL;
    }
    if (m_dsv) {
        m_dsv->Release();
        m_dsv = NULL;
    }
    if (m_uav) {
        m_uav->Release();
        m_uav = NULL;
    }
    if (m_unk38) {
        m_unk38->Release();
        m_unk38 = NULL;
    }
}

// FUNCTION: KTGL 0x1402f8d20
uint64_t KtDx11RenderTarget::CalcMemSize() {
    int32_t pixels = (int32_t)((m_arraySize << m_msaaMode) * m_height * m_width);
    return ((uint64_t)(int64_t)pixels * g_ktglFmtBppTable[(int32_t)m_unk48]) >> 3;
}

// FUNCTION: KTGL 0x1402f8d80
void* KtDx11RenderTarget::GetBlock164() {
    return m_block164;
}

// FUNCTION: KTGL 0x1402f8d90
void KtDx11RenderTarget::Destroy() {
    g_ktglDx11Device->DestroyRenderTarget(this);
}

// ============================================================================
// KtDx11VertexBufferWrapper (0x1402f8db0 .. 0x1402f9487)
// ============================================================================

// FUNCTION: KTGL 0x1402f8db0
KtDx11VertexBufferWrapper::KtDx11VertexBufferWrapper(
    uint32_t stride, uint32_t count, uint32_t usage, KtDx11VertexBuffer* vb)
{
    m_vb = vb;
    m_stagingBuf = NULL;
    m_count = count;
    m_stride = stride;
    m_usage = usage;
    m_mappedPtr = NULL;
    m_lockStart = 0xFFFFFFFFu;
    m_lockCount = 0xFFFFFFFFu;
}

// FUNCTION: KTGL 0x1402f8e00
KtDx11VertexBufferWrapper::~KtDx11VertexBufferWrapper() {
    if (m_vb) {
        m_vb->ReleaseNoRet();
        m_vb = NULL;
    }
    if (m_stagingBuf) {
        m_stagingBuf->Release();
        m_stagingBuf = NULL;
    }
}

// FUNCTION: KTGL 0x1402f8f10
bool KtDx11VertexBufferWrapper::Lock(uint32_t startIdx) {
    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11Device* d3dDev = dev->m_d3dDevice;
    ID3D11DeviceContext* d3dCtx = dev->m_d3dCtx;
    bool needLock = dev->m_initParam.syn.field_3D != 0;

    D3D11_MAPPED_SUBRESOURCE mapped;
    switch (m_usage) {
    case 0: {
        D3D11_BUFFER_DESC origDesc;
        m_vb->m_d3dBuf->GetDesc(&origDesc);
        D3D11_BUFFER_DESC stgDesc;
        memset(&stgDesc, 0, sizeof(stgDesc));
        stgDesc.ByteWidth = origDesc.ByteWidth;
        stgDesc.Usage = D3D11_USAGE_STAGING;
        stgDesc.BindFlags = 0;
        stgDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        stgDesc.MiscFlags = 0;
        HRESULT hr = d3dDev->CreateBuffer(&stgDesc, NULL, &m_stagingBuf);
        if (FAILED(hr)) {
            g_ktglDx11Device->NotifyError(hr);
            return false;
        }
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Lock();
        }
        hr = d3dCtx->Map(m_stagingBuf, 0, D3D11_MAP_WRITE, 0, &mapped);
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
        if (FAILED(hr)) {
            g_ktglDx11Device->NotifyError(hr);
            if (m_stagingBuf) {
                m_stagingBuf->Release();
                m_stagingBuf = NULL;
            }
            return false;
        }
        break;
    }
    case 1: {
        D3D11_MAP mapType = D3D11_MAP_WRITE_DISCARD;
        if (startIdx != 0) {
            mapType = D3D11_MAP_WRITE_NO_OVERWRITE;
        }
        if (needLock && dev->m_lock) {
            dev->m_lock->Lock();
        }
        HRESULT hr = d3dCtx->Map(m_vb->m_d3dBuf, 0, mapType, 0, &mapped);
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
        if (FAILED(hr)) {
            g_ktglDx11Device->NotifyError(hr);
            return false;
        }
        break;
    }
    default:
        return false;
    }

    m_mappedPtr = (uint8_t*)mapped.pData;
    m_lockStart = startIdx;
    m_lockCount = startIdx;
    return true;
}

// FUNCTION: KTGL 0x1402f9210
void KtDx11VertexBufferWrapper::Unlock() {
    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11DeviceContext* d3dCtx = dev->m_d3dCtx;
    bool needLock = dev->m_initParam.syn.field_3D != 0;

    switch (m_usage) {
    case 0: {
        if (needLock && dev->m_lock) {
            dev->m_lock->Lock();
        }
        d3dCtx->Unmap(m_stagingBuf, 0);
        if (m_lockCount > m_lockStart) {
            D3D11_BOX box;
            box.left = m_lockStart * 24;
            box.top = 0;
            box.front = 0;
            box.right = m_lockCount * 24;
            box.bottom = 1;
            box.back = 1;
            d3dCtx->CopySubresourceRegion(m_vb->m_d3dBuf, 0, m_lockStart * 24, 0, 0, m_stagingBuf, 0, &box);
        }
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
        if (m_stagingBuf) {
            m_stagingBuf->Release();
            m_stagingBuf = NULL;
        }
        break;
    }
    case 1: {
        if (needLock && dev->m_lock) {
            dev->m_lock->Lock();
        }
        d3dCtx->Unmap(m_vb->m_d3dBuf, 0);
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
        break;
    }
    default:
        break;
    }
    m_mappedPtr = NULL;
    m_lockStart = 0xFFFFFFFFu;
    m_lockCount = 0xFFFFFFFFu;
}

// FUNCTION: KTGL 0x1402f9420
void KtDx11VertexBufferWrapper::Destroy() {
    g_ktglDx11Device->DestroyVertexBufferWrapper(this);
}

// FUNCTION: KTGL 0x1402f9440
void KtDx11VertexBufferWrapper::WriteVertex(
    float x, float y, float u, float v, uint32_t color, float z)
{
    struct Kt2DVertex {
        float x, y, z;
        uint32_t color;
        float u, v;
    };
    Kt2DVertex* dst = (Kt2DVertex*)m_mappedPtr + (m_lockCount++);
    dst->z = z;
    dst->x = x;
    dst->y = y;
    dst->v = v;
    dst->u = u;
    dst->color = color;
}
