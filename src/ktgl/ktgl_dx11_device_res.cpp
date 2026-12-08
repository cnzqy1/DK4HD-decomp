// KTGL DX11 helper utilities and input/vertex/index buffer resources
// (original object file 0x1402f94a0 .. 0x1402fbfd5; split from ktgl_dx11_device.cpp).
//
// Evidence for the object boundary before KtDx11GetErrorString (0x1402f94d0):
// - .rdata grouping: apart from the shared lookup tables (0x1405bf020..0x1405c0198, used by both sides and
//   by other TUs) and COMDAT constants first emitted by earlier objects, the strings/constants/vtables used
//   by functions up to KtDx11VertexBufferWrapper::WriteVertex
//   (0x1402f9440) all lie in 0x1405be9d8..0x1405bef30 (ending with the RenderTarget and VertexBufferWrapper
//   vtables), and those used from 0x1402f94d0 on all lie in 0x1405c0518..0x1405c0c78 (error strings, then the
//   InputSignature, VertexDecl, IndexBuffer and VertexBuffer vtables); the tables sit between the two blocks.
// - codegen: KtDx11Device::CreateVertexDecl (0x1402f2b20) and CreateSamplerState (0x1402ed4c0) only
//   match when KtDx11VertexDecl::CalcSize / KtDx11MapFilter are not defined in their TU.

#include "ktgl_dx11_dev_internal.h"
#include <stdarg.h>
#include <stdio.h>
#include <float.h>

extern const GUID g_ktglDebugObjectNameGuid; // WKPDID_D3DDebugObjectName (0x140600028)

// ============================================================================
// DX11 Error String, Semantic Lookup, Debug Name & Filter Map (0x1402f94d0 .. 0x1402f9b39)
// ============================================================================

// FUNCTION: KTGL 0x1402f94d0
char* KtDx11GetErrorString(HRESULT hr, char* buf, uint32_t bufSize) {
    if (FormatMessageA(FORMAT_MESSAGE_FROM_SYSTEM, NULL, (DWORD)hr, 0x409, buf, bufSize, NULL) == 0) {
        const char* msg = "Unknown Error";
        switch (hr) {
        case (HRESULT)0x887a0001:
            msg = "The application has made an erroneous API call that it had enough information to avoid. This error is intended to denote that the application should be altered to avoid the error. Use of the debug version of the DXGI.DLL will provide run-time debug output with further information.";
            break;
        case (HRESULT)0x887a0002:
            msg = "The item requested was not found. For GetPrivateData calls, this means that the specified GUID had not been previously associated with the object.";
            break;
        case (HRESULT)0x887a0003:
            msg = "The specified size of the destination buffer is too small to hold the requested data.";
            break;
        case (HRESULT)0x887a0004:
            msg = "Unsupported.";
            break;
        case (HRESULT)0x887a0005:
            msg = "Hardware device removed.";
            break;
        case (HRESULT)0x887a0006:
            msg = "Device hung due to badly formed commands.";
            break;
        case (HRESULT)0x887a0007:
            msg = "Device reset due to a badly formed commant.";
            break;
        case (HRESULT)0x887a000a:
            msg = "Was still drawing.";
            break;
        case (HRESULT)0x887a000b:
        case (HRESULT)0x887a000c:
        case (HRESULT)0x887a0022:
            msg = "The requested functionality is not supported by the device or the driver.";
            break;
        case (HRESULT)0x887a0020:
            msg = "An internal driver error occurred.";
            break;
        case (HRESULT)0x887a0021:
            msg = "The application attempted to perform an operation on an DXGI output that is only legal after the output has been claimed for exclusive owenership.";
            break;
        case (HRESULT)0x887a0023:
            msg = "Remote desktop client disconnected.";
            break;
        case (HRESULT)0x887a0024:
            msg = "Remote desktop client is out of memory.";
            break;
        case (HRESULT)0x887c0001:
            msg = "There are too many unique state objects.";
            break;
        case (HRESULT)0x887c0002:
            msg = "File not found";
            break;
        case (HRESULT)0x887c0003:
            msg = "Therea are too many unique view objects.";
            break;
        case (HRESULT)0x887c0004:
            msg = "Deferred context requires Map-Discard usage pattern";
            break;
        case (HRESULT)0x087a0001:
            msg = "The target window or output has been occluded. The application should suspend rendering operations if possible.";
            break;
        case (HRESULT)0x087a0002:
            msg = "Target window is clipped.";
            break;
        case (HRESULT)0x087a0004:
        case (HRESULT)0x087a0006:
            msg = "";
            break;
        case (HRESULT)0x087a0005:
            msg = "No access to desktop.";
            break;
        case (HRESULT)0x087a0007:
            msg = "Display mode has changed";
            break;
        case (HRESULT)0x087a0008:
            msg = "Display mode is changing";
            break;
        default:
            break;
        }
        size_t len = strlen(msg);
        size_t copyLen = (len <= (size_t)(bufSize - 1)) ? len : (size_t)(bufSize - 1);
        strncpy_s(buf, (size_t)bufSize, msg, copyLen);
        buf[copyLen] = '\0';
    }
    return buf;
}

// FUNCTION: KTGL 0x1402f9800
__declspec(noinline) uint32_t KtDx11FindSemanticIndex(const char* name, bool useAlt) {
    uint32_t i = 0;
    const char* const* p = reinterpret_cast<const char* const*>(
        reinterpret_cast<const uint8_t*>(&g_ktglSemanticTableBase[0]) + (useAlt ? 8 : 0));
    for (; i < 14; ++i, p += 2) {
        if (strcmp(name, *p) == 0) {
            return i;
        }
    }
    return 14;
}

// FUNCTION: KTGL 0x1402f9880
bool KtDx11SetDebugName(ID3D11DeviceChild* obj, const char* name) {
    return SUCCEEDED(obj->SetPrivateData(g_ktglDebugObjectNameGuid, (UINT)strlen(name), name));
}

// FUNCTION: KTGL 0x1402f98c0
bool KtDx11SetDebugNameF(ID3D11DeviceChild* obj, const char* fmt, ...) {
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    vsprintf_s(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    return SUCCEEDED(obj->SetPrivateData(g_ktglDebugObjectNameGuid, (UINT)strlen(buf), buf));
}

// FUNCTION: KTGL 0x1402f99a0
uint32_t KtDx11MapFilter(int32_t magF, int32_t minF, int32_t mipF, float* outMaxLod, bool comparison) {
    uint32_t filter = 0;
    *outMaxLod = FLT_MAX;
    switch (magF) {
    case 0:
        switch (minF) {
        case 0:
            switch (mipF) {
            case 0:
                *outMaxLod = 0.0f;
                filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
                break;
            case 1:
                filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
                break;
            case 2:
                filter = D3D11_FILTER_MIN_MAG_POINT_MIP_LINEAR;
                break;
            default:
                break;
            }
            break;
        case 1:
            switch (mipF) {
            case 0:
                *outMaxLod = 0.0f;
                filter = D3D11_FILTER_MIN_LINEAR_MAG_MIP_POINT;
                break;
            case 1:
                filter = D3D11_FILTER_MIN_LINEAR_MAG_MIP_POINT;
                break;
            case 2:
                filter = D3D11_FILTER_MIN_LINEAR_MAG_POINT_MIP_LINEAR;
                break;
            default:
                break;
            }
            break;
        case 2:
            switch (mipF) {
            case 0:
                *outMaxLod = 0.0f;
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            case 1:
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            case 2:
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            default:
                break;
            }
            break;
        default:
            break;
        }
        break;
    case 1:
        switch (minF) {
        case 0:
            switch (mipF) {
            case 0:
                *outMaxLod = 0.0f;
                filter = D3D11_FILTER_MIN_POINT_MAG_LINEAR_MIP_POINT;
                break;
            case 1:
                filter = D3D11_FILTER_MIN_POINT_MAG_LINEAR_MIP_POINT;
                break;
            case 2:
                filter = D3D11_FILTER_MIN_POINT_MAG_MIP_LINEAR;
                break;
            default:
                break;
            }
            break;
        case 1:
            switch (mipF) {
            case 0:
                *outMaxLod = 0.0f;
                filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
                break;
            case 1:
                filter = D3D11_FILTER_MIN_MAG_LINEAR_MIP_POINT;
                break;
            case 2:
                filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
                break;
            default:
                break;
            }
            break;
        case 2:
            switch (mipF) {
            case 0:
                *outMaxLod = 0.0f;
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            case 1:
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            case 2:
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            default:
                break;
            }
            break;
        default:
            break;
        }
        break;
    case 2:
        switch (minF) {
        case 0:
            switch (mipF) {
            case 0:
                *outMaxLod = 0.0f;
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            case 1:
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            case 2:
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            default:
                break;
            }
            break;
        case 1:
            switch (mipF) {
            case 0:
                *outMaxLod = 0.0f;
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            case 1:
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            case 2:
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            default:
                break;
            }
            break;
        case 2:
            switch (mipF) {
            case 0:
                *outMaxLod = 0.0f;
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            case 1:
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            case 2:
                filter = D3D11_FILTER_ANISOTROPIC;
                break;
            default:
                break;
            }
            break;
        default:
            break;
        }
        break;
    default:
        break;
    }
    if (comparison) {
        filter |= 0x80u;
    }
    return filter;
}

// ============================================================================
// KtDx11InputParam, KtDx11InputLayoutCache, KtDx11InputSignature, KtDx11VertexDecl
// (0x1402f9ba0 .. 0x1402faefb)
// ============================================================================

// FUNCTION: KTGL 0x1402f9ba0
KtDx11InputParam::KtDx11InputParam(const D3D11_SIGNATURE_PARAMETER_DESC* desc) {
    raw = 0;
    Init(desc);
}

// FUNCTION: KTGL 0x1402f9c20
KtDx11InputParam::KtDx11InputParam() {
    raw = 0;
}

// FUNCTION: KTGL 0x1402f9c30
KtDx11InputLayoutCache::KtDx11InputLayoutCache(
    KtDx11VertexDecl* decl, KtDx11InputParam* params, uint32_t numParams)
{
    m_next = NULL;
    m_decl = decl;
    m_params = params;
    m_numParams = numParams;
    uint32_t n = 1u << (decl ? decl->m_numStreams : 0u);
    for (uint32_t i = 0; i < n; ++i) {
        m_layouts[i] = NULL;
    }
}

// FUNCTION: KTGL 0x1402f9c90
KtDx11InputSignature::KtDx11InputSignature(
    uint32_t numParams, ID3D11ShaderReflection* refl, KtAllocator64* alloc)
{
    m_next = NULL;
    m_alloc = alloc;
    m_cacheHead = NULL;
    m_numParams = numParams;
    for (uint32_t i = 0; i < numParams; ++i) {
        D3D11_SIGNATURE_PARAMETER_DESC desc;
        refl->GetInputParameterDesc(i, &desc);
        m_params[i].Init(&desc);
    }
}

// FUNCTION: KTGL 0x1402f9d90
KtDx11InputLayoutCache::~KtDx11InputLayoutCache() {
    uint32_t n = 1u << (m_decl ? m_decl->m_numStreams : 0u);
    for (uint32_t i = 0; i < n; ++i) {
        if (m_layouts[i]) {
            m_layouts[i]->Release();
            m_layouts[i] = NULL;
        }
    }
}

static __forceinline bool RemoveCacheEntryImpl(KtDx11InputSignature* self, KtDx11VertexDecl* decl) {
    KtDx11InputLayoutCache* cur = self->m_cacheHead;
    KtDx11InputLayoutCache* prev = NULL;
    while (cur) {
        if (cur->m_decl == decl) {
            if (prev) {
                prev->m_next = cur->m_next;
            } else {
                self->m_cacheHead = cur->m_next;
            }
            cur->~KtDx11InputLayoutCache();
            KtAllocator64* alloc = g_ktglDx11Device->m_initParam.layoutAlloc;
            if (!alloc) {
                alloc = g_ktglDx11Device->m_allocator;
            }
            alloc->Free(cur);
            return true;
        }
        prev = cur;
        cur = cur->m_next;
    }
    return false;
}

// FUNCTION: KTGL 0x1402f9e10
KtDx11InputSignature::~KtDx11InputSignature() {
    while (m_cacheHead) {
        RemoveCacheEntryImpl(this, m_cacheHead->m_decl);
    }
}

// FUNCTION: KTGL 0x1402f9fb0
ID3D11InputLayout* KtDx11InputLayoutCache::CreateLayout(
    const uint32_t* stepRates, const KtDx11VertexShader* vs)
{
    D3D11_INPUT_ELEMENT_DESC elems[32];
    uint32_t numParams = m_numParams;
    const KtDx11VertexDecl* decl = m_decl;
    uint32_t usedMask = 0;
    uint32_t numElems = 0;
    const KtDx11InputParam* params = m_params;
    if (decl) {
        for (uint32_t i = 0; i < decl->m_numElems; ++i) {
            const KtDx11VertexElem* ve = &decl->m_elems[i];
            uint8_t key[2];
            key[0] = (uint8_t)ve->usage;
            key[1] = (uint8_t)ve->usageIndex;
            for (uint32_t matched = 0; matched < numParams; ++matched) {
                if (*(const uint16_t*)&params[matched] == *(const uint16_t*)key) {
                    D3D11_INPUT_ELEMENT_DESC* d = &elems[numElems];
                    d->SemanticName = g_ktglSemanticTableBase[ve->usage].name;
                    d->SemanticIndex = ve->usageIndex;
                    d->Format = (DXGI_FORMAT)g_ktglVertexFmtTable[ve->type].dxgiFmt;
                    d->InputSlot = ve->stream;
                    d->AlignedByteOffset = ve->offset;
                    int32_t sr = (int32_t)stepRates[ve->stream];
                    uint32_t slotClass = g_ktglInputSlotClassTable[sr];
                    d->InputSlotClass = (D3D11_INPUT_CLASSIFICATION)slotClass;
                    d->InstanceDataStepRate = (slotClass == D3D11_INPUT_PER_INSTANCE_DATA) ? 1u : 0u;
                    usedMask |= (1 << matched);
                    ++numElems;
                    break;
                }
            }
        }
    }
    if (numElems != 0) {
        for (uint32_t i = 0; i < numParams; ++i) {
            if ((usedMask & (1 << i)) == 0 && params[i].semantic != 14) {
                elems[numElems] = elems[0];
                elems[numElems].SemanticName = g_ktglSemanticTableBase[params[i].semantic].name;
                elems[numElems].SemanticIndex = params[i].semanticIdx;
                ++numElems;
            }
        }
    }
    ID3D11InputLayout* layout;
    HRESULT hr = g_ktglDx11Device->m_d3dDevice->CreateInputLayout(
        elems, numElems, vs->m_bytecode, vs->m_bytecodeCopySize, &layout);
    if (FAILED(hr)) {
        g_ktglDx11Device->NotifyError(hr);
        return NULL;
    }
    return layout;
}

// FUNCTION: KTGL 0x1402fa2e0
__declspec(noinline) KtDx11InputLayoutCache* KtDx11InputSignature::CreateCacheEntry(
    KtDx11VertexDecl* decl)
{
    uint32_t numStreams = decl ? decl->m_numStreams : 0u;
    size_t sz = 0x20 + ((size_t)1 << numStreams) * sizeof(ID3D11InputLayout*);
    KtAllocator64* alloc = g_ktglDx11Device->m_initParam.layoutAlloc;
    if (!alloc) {
        alloc = g_ktglDx11Device->m_allocator;
    }
    KtAllocHint hint(5, NULL);
    void* mem = alloc->Alloc2(sz, hint);
    if (!mem) {
        return NULL;
    }
    KtDx11InputLayoutCache* entry = new (mem) KtDx11InputLayoutCache(decl, m_params, m_numParams);
    entry->m_next = m_cacheHead;
    m_cacheHead = entry;
    return entry;
}

// FUNCTION: KTGL 0x1402fa3e0
bool KtDx11InputSignature::RemoveCacheEntry(KtDx11VertexDecl* decl) {
    return RemoveCacheEntryImpl(this, decl);
}

// FUNCTION: KTGL 0x1402fa520
__declspec(noinline) ID3D11InputLayout* KtDx11InputLayoutCache::GetOrCreateLayout(
    const uint32_t* stepRates, const KtDx11VertexShader* vs)
{
    uint32_t key = 0;
    uint32_t numStreams = m_decl ? m_decl->m_numStreams : 0u;
    for (uint32_t i = 0; i < numStreams; ++i) {
        key |= (stepRates[m_decl->m_streamIds[i]] << i);
    }
    ID3D11InputLayout** slot = &m_layouts[key];
    ID3D11InputLayout* layout = *slot;
    if (!layout) {
        layout = CreateLayout(stepRates, vs);
        *slot = layout;
    }
    return layout;
}

// FUNCTION: KTGL 0x1402fa8c0
ID3D11InputLayout* KtDx11InputSignature::GetInputLayout(
    KtDx11VertexDecl* decl, const KtDx11VertexShader* vs,
    const uint32_t* stepRates, KtCriticalSectionObj* lock)
{
    lock->Lock();
    KtDx11InputLayoutCache* cur = m_cacheHead;
    while (cur) {
        if (cur->m_decl == decl) {
            break;
        }
        cur = cur->m_next;
    }
    if (!cur) {
        cur = CreateCacheEntry(decl);
        if (!cur) {
            lock->Unlock();
            return NULL;
        }
    }
    lock->Unlock();
    return cur->GetOrCreateLayout(stepRates, vs);
}

// FUNCTION: KTGL 0x1402fa990
void KtDx11InputSignature::Destroy() {
    g_ktglDx11Device->DestroyInputSignature(this);
}

// FUNCTION: KTGL 0x1402fa9b0
bool KtDx11InputSignature::Matches(ID3D11ShaderReflection* refl) {
    D3D11_SHADER_DESC desc;
    refl->GetDesc(&desc);
    uint32_t numParams = desc.InputParameters;
    if (numParams != m_numParams) {
        return false;
    }
    uint32_t matchedMask = 0;
    for (uint32_t i = 0; i < numParams; ++i) {
        D3D11_SIGNATURE_PARAMETER_DESC pdesc;
        refl->GetInputParameterDesc(i, &pdesc);
        KtDx11InputParam param(&pdesc);
        bool found = false;
        for (uint32_t j = 0; j < numParams; ++j) {
            if ((matchedMask & (1 << j)) == 0 && param.raw == m_params[j].raw) {
                matchedMask |= (1 << j);
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
    }
    return true;
}

// FUNCTION: KTGL 0x1402fab30
void KtDx11InputParam::Init(const D3D11_SIGNATURE_PARAMETER_DESC* desc) {
    semantic = (uint8_t)KtDx11FindSemanticIndex(desc->SemanticName, false);
    semanticIdx = (uint8_t)desc->SemanticIndex;
    systemValueType = (uint8_t)desc->SystemValueType;
    registerIdx = (uint8_t)desc->Register;
    componentType = (uint8_t)desc->ComponentType;
    mask = desc->Mask;
    readWriteMask = desc->ReadWriteMask;
}

// FUNCTION: KTGL 0x1402faba0
size_t KtDx11InputSignature::CalcSize(uint32_t numParams) {
    if (numParams < 1) {
        return sizeof(KtDx11InputSignature);
    }
    return sizeof(KtDx11InputSignature) + (size_t)(numParams - 1) * sizeof(KtDx11InputParam);
}

// FUNCTION: KTGL 0x1402fac40
KtDx11VertexDecl::KtDx11VertexDecl(
    const KtDx11VertexElem* elems, uint32_t numElems, uint32_t hash)
{
    m_next = NULL;
    m_hash = hash;
    m_numElems = numElems;
    memcpy(m_elems, elems, (size_t)numElems * sizeof(KtDx11VertexElem));
    m_numStreams = 0;
    for (uint32_t i = 0; i < numElems; ++i) {
        uint8_t s = (uint8_t)elems[i].stream;
        uint32_t j = 0;
        for (; j < m_numStreams; ++j) {
            if (m_streamIds[j] == s) {
                break;
            }
        }
        if (j >= m_numStreams) {
            m_streamIds[m_numStreams++] = s;
        }
    }
}

// FUNCTION: KTGL 0x1402fada0
uint32_t KtDx11VertexDecl::CalcHash(const KtDx11VertexElem* elems, uint32_t numElems) {
    const int8_t* p = (const int8_t*)elems;
    uint32_t len = numElems * 8;
    uint32_t h = (uint32_t)(int32_t)p[0];
    uint32_t pow31 = 1;
    for (uint32_t i = 0; i < len; ++i) {
        pow31 *= 31;
        h += (uint32_t)(int32_t)p[i] * pow31;
    }
    return h;
}

// FUNCTION: KTGL 0x1402fae70
uint32_t KtDx11VertexDecl::CopyElements(KtDx11VertexElem* out) {
    memcpy(out, m_elems, (size_t)m_numElems * sizeof(KtDx11VertexElem));
    return m_numElems;
}

// FUNCTION: KTGL 0x1402faed0
void KtDx11VertexDecl::Destroy() {
    g_ktglDx11Device->DestroyVertexDecl(this);
}

// FUNCTION: KTGL 0x1402faef0
size_t KtDx11VertexDecl::CalcSize(uint32_t numElems) {
    return offsetof(KtDx11VertexDecl, m_elems) + (size_t)numElems * sizeof(KtDx11VertexElem);
}

// ============================================================================
// KtDx11IndexBuffer (0x1402fafc0 .. 0x1402fb864)
// ============================================================================

// FUNCTION: KTGL 0x1402fafc0
KtDx11IndexBuffer::KtDx11IndexBuffer(
    ID3D11Buffer* buf, uint64_t byteSize, int32_t fmtIdx, bool isDynamic)
{
    m_d3dBuf = buf;
    m_dxgiFormat = g_ktglIndexDxgiFmt[fmtIdx];
    m_count = (uint32_t)(byteSize / g_ktglIndexElemSize[fmtIdx]);
    m_primType = 1;
    m_minVertex = 0;
    m_numVertices = 0;
    m_lockOffset = 0;
    m_lockSize = 0;
    m_lockMode = 0;
    m_stagingBuf = NULL;
    m_isDynamic = isDynamic;
}

// FUNCTION: KTGL 0x1402fb030
KtDx11IndexBuffer::~KtDx11IndexBuffer() {
    if (m_d3dBuf) {
        m_d3dBuf->Release();
        m_d3dBuf = NULL;
    }
    if (m_stagingBuf) {
        m_stagingBuf->Release();
        m_stagingBuf = NULL;
    }
}

// FUNCTION: KTGL 0x1402fb150
void KtDx11IndexBuffer::Destroy() {
    g_ktglDx11Device->DestroyIndexBuffer(this);
}

// FUNCTION: KTGL 0x1402fb170
void KtDx11IndexBuffer::LockAll(void** outPtr, int32_t mode) {
    uint32_t totalBytes = ((m_dxgiFormat == DXGI_FORMAT_R16_UINT) ? 2u : 4u) * m_count;
    Lock(outPtr, mode, 0, totalBytes);
}

// FUNCTION: KTGL 0x1402fb1b0
__declspec(noinline) void KtDx11IndexBuffer::Lock(
    void** outPtr, int32_t mode, uint64_t offset, uint64_t size)
{
    *outPtr = NULL;
    if (size == 0) {
        if (offset != 0) {
            return;
        }
        uint32_t totalBytes = ((m_dxgiFormat == DXGI_FORMAT_R16_UINT) ? 2u : 4u) * m_count;
        size = totalBytes;
        if (totalBytes == 0) {
            return;
        }
    }

    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11Device* d3dDev = dev->m_d3dDevice;
    ID3D11DeviceContext* d3dCtx = dev->m_d3dCtx;
    bool needLock = dev->m_initParam.syn.field_3D != 0;

    uint32_t fullBytes = ((m_dxgiFormat == DXGI_FORMAT_R16_UINT) ? 2u : 4u) * m_count;
    bool isFullWriteDiscard = (offset == 0 && size == (uint64_t)fullBytes && mode == 3);

    if (m_isDynamic && isFullWriteDiscard) {
        if (needLock && dev->m_lock) {
            dev->m_lock->Lock();
        }
        D3D11_MAPPED_SUBRESOURCE mapped;
        HRESULT hr = d3dCtx->Map(m_d3dBuf, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
        if (FAILED(hr)) {
            g_ktglDx11Device->NotifyError(hr);
            return;
        }
        *outPtr = mapped.pData;
    } else {
        D3D11_BUFFER_DESC origDesc;
        m_d3dBuf->GetDesc(&origDesc);
        D3D11_BUFFER_DESC stgDesc;
        memset(&stgDesc, 0, sizeof(stgDesc));
        stgDesc.ByteWidth = origDesc.ByteWidth;
        stgDesc.Usage = D3D11_USAGE_STAGING;
        stgDesc.BindFlags = 0;
        stgDesc.CPUAccessFlags = g_ktglStagingCpuAccessTable[mode];
        stgDesc.MiscFlags = 0;
        HRESULT hr = d3dDev->CreateBuffer(&stgDesc, NULL, &m_stagingBuf);
        if (FAILED(hr)) {
            g_ktglDx11Device->NotifyError(hr);
            return;
        }
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Lock();
        }
        if (!isFullWriteDiscard) {
            d3dCtx->CopyResource(m_stagingBuf, m_d3dBuf);
        }
        D3D11_MAPPED_SUBRESOURCE mapped;
        hr = d3dCtx->Map(m_stagingBuf, 0, (D3D11_MAP)g_ktglMapTypeTable[mode], 0, &mapped);
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
        if (FAILED(hr)) {
            g_ktglDx11Device->NotifyError(hr);
            if (m_stagingBuf) {
                m_stagingBuf->Release();
                m_stagingBuf = NULL;
            }
            return;
        }
        *outPtr = (uint8_t*)mapped.pData + offset;
    }

    m_lockOffset = (uint32_t)offset;
    m_lockSize = (uint32_t)size;
    m_lockMode = (uint32_t)mode;
}

// FUNCTION: KTGL 0x1402fb5b0
bool KtDx11IndexBuffer::CalcIndexRange(uint32_t primType) {
    void* ptr = NULL;
    uint32_t totalBytes = ((m_dxgiFormat == DXGI_FORMAT_R16_UINT) ? 2u : 4u) * m_count;
    Lock(&ptr, 0, 0, totalBytes);
    if (!ptr) {
        return false;
    }

    uint32_t minIdx = 0xFFFFFFFFu;
    uint32_t maxIdx = 0;
    uint32_t count = m_count;
    if (m_dxgiFormat != DXGI_FORMAT_R16_UINT) {
        const uint32_t* p = (const uint32_t*)ptr;
        for (uint32_t i = 0; i < count; ++i) {
            uint32_t v = p[i];
            if (v <= minIdx) {
                minIdx = v;
            }
            if (v >= maxIdx) {
                maxIdx = v;
            }
        }
    } else {
        const uint16_t* p = (const uint16_t*)ptr;
        for (uint32_t i = 0; i < count; ++i) {
            uint32_t v = p[i];
            if (v <= minIdx) {
                minIdx = v;
            }
            if (v >= maxIdx) {
                maxIdx = v;
            }
        }
    }
    Unlock();
    m_primType = primType;
    m_minVertex = minIdx;
    m_numVertices = maxIdx - minIdx + 1;
    return true;
}

// FUNCTION: KTGL 0x1402fb6e0
__declspec(noinline) void KtDx11IndexBuffer::Unlock() {
    if (m_lockSize == 0) {
        return;
    }
    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11DeviceContext* d3dCtx = dev->m_d3dCtx;
    bool needLock = dev->m_initParam.syn.field_3D != 0;

    if (m_stagingBuf) {
        if (needLock && dev->m_lock) {
            dev->m_lock->Lock();
        }
        d3dCtx->Unmap(m_stagingBuf, 0);
        if (m_lockMode - 1 <= 2u) {
            D3D11_BOX box;
            box.left = m_lockOffset;
            box.top = 0;
            box.front = 0;
            box.right = m_lockOffset + m_lockSize;
            box.bottom = 1;
            box.back = 1;
            d3dCtx->CopySubresourceRegion(m_d3dBuf, 0, m_lockOffset, 0, 0, m_stagingBuf, 0, &box);
        }
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
        if (m_stagingBuf) {
            m_stagingBuf->Release();
            m_stagingBuf = NULL;
        }
    } else {
        if (needLock && dev->m_lock) {
            dev->m_lock->Lock();
        }
        d3dCtx->Unmap(m_d3dBuf, 0);
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
    }
    m_lockOffset = 0;
    m_lockSize = 0;
}

// ============================================================================
// KtDx11VertexBuffer (0x1402fb8d0 .. 0x1402fbfd4)
// ============================================================================

// FUNCTION: KTGL 0x1402fb8d0
KtDx11VertexBuffer::KtDx11VertexBuffer(
    ID3D11Buffer* buf, uint64_t byteSize, bool isDynamic, bool allowStreamOut)
{
    m_d3dBuf = buf;
    m_unk20 = 0;
    m_byteSize = byteSize;
    m_unk24 = 1;
    m_isDynamic = isDynamic;
    m_allowStreamOut = allowStreamOut;
    m_lockOffset = 0;
    m_lockSize = 0;
    m_lockMode = 0;
    m_stagingBuf = NULL;
}

// FUNCTION: KTGL 0x1402fb920
KtDx11VertexBuffer::~KtDx11VertexBuffer() {
    if (m_d3dBuf) {
        m_d3dBuf->Release();
        m_d3dBuf = NULL;
    }
    if (m_stagingBuf) {
        m_stagingBuf->Release();
        m_stagingBuf = NULL;
    }
}

// FUNCTION: KTGL 0x1402fba30
void KtDx11VertexBuffer::Destroy() {
    g_ktglDx11Device->DestroyVertexBuffer(this);
}

// FUNCTION: KTGL 0x1402fba50
void KtDx11VertexBuffer::LockAll(void** outPtr, int32_t mode) {
    Lock(outPtr, mode, 0, m_byteSize);
}

// FUNCTION: KTGL 0x1402fba70
__declspec(noinline) void KtDx11VertexBuffer::Lock(
    void** outPtr, int32_t mode, uint64_t offset, uint64_t size)
{
    *outPtr = NULL;
    if (size == 0) {
        if (offset != 0) {
            return;
        }
        size = m_byteSize;
        if (size == 0) {
            return;
        }
    }

    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11DeviceContext* d3dCtx = dev->m_d3dCtx;
    bool needLock = dev->m_initParam.syn.field_3D != 0;

    bool isFullWriteDiscard = (offset == 0 && size == m_byteSize && mode == 3);

    if (m_isDynamic && isFullWriteDiscard) {
        if (needLock && dev->m_lock) {
            dev->m_lock->Lock();
        }
        D3D11_MAPPED_SUBRESOURCE mapped;
        HRESULT hr = d3dCtx->Map(m_d3dBuf, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
        if (FAILED(hr)) {
            g_ktglDx11Device->NotifyError(hr);
            return;
        }
        *outPtr = mapped.pData;
    } else {
        D3D11_BUFFER_DESC origDesc;
        m_d3dBuf->GetDesc(&origDesc);
        D3D11_BUFFER_DESC stgDesc;
        memset(&stgDesc, 0, sizeof(stgDesc));
        stgDesc.ByteWidth = origDesc.ByteWidth;
        stgDesc.Usage = D3D11_USAGE_STAGING;
        stgDesc.BindFlags = 0;
        stgDesc.CPUAccessFlags = g_ktglStagingCpuAccessTable[mode];
        stgDesc.MiscFlags = 0;
        HRESULT hr = dev->m_d3dDevice->CreateBuffer(&stgDesc, NULL, &m_stagingBuf);
        if (FAILED(hr)) {
            g_ktglDx11Device->NotifyError(hr);
            return;
        }
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Lock();
        }
        if (!isFullWriteDiscard) {
            d3dCtx->CopyResource(m_stagingBuf, m_d3dBuf);
        }
        D3D11_MAPPED_SUBRESOURCE mapped;
        hr = d3dCtx->Map(m_stagingBuf, 0, (D3D11_MAP)g_ktglMapTypeTable[mode], 0, &mapped);
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
        if (FAILED(hr)) {
            g_ktglDx11Device->NotifyError(hr);
            if (m_stagingBuf) {
                m_stagingBuf->Release();
                m_stagingBuf = NULL;
            }
            return;
        }
        *outPtr = (uint8_t*)mapped.pData + offset;
    }

    m_lockOffset = (uint32_t)offset;
    m_lockSize = (uint32_t)size;
    m_lockMode = (uint32_t)mode;
}

// FUNCTION: KTGL 0x1402fbe50
__declspec(noinline) void KtDx11VertexBuffer::Unlock() {
    if (m_lockSize == 0) {
        return;
    }
    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11DeviceContext* d3dCtx = dev->m_d3dCtx;
    bool needLock = dev->m_initParam.syn.field_3D != 0;

    if (m_stagingBuf) {
        if (needLock && dev->m_lock) {
            dev->m_lock->Lock();
        }
        d3dCtx->Unmap(m_stagingBuf, 0);
        if (m_lockMode - 1 <= 2u) {
            D3D11_BOX box;
            box.left = m_lockOffset;
            box.top = 0;
            box.front = 0;
            box.right = m_lockOffset + m_lockSize;
            box.bottom = 1;
            box.back = 1;
            d3dCtx->CopySubresourceRegion(m_d3dBuf, 0, m_lockOffset, 0, 0, m_stagingBuf, 0, &box);
        }
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
        if (m_stagingBuf) {
            m_stagingBuf->Release();
            m_stagingBuf = NULL;
        }
    } else {
        if (needLock && dev->m_lock) {
            dev->m_lock->Lock();
        }
        d3dCtx->Unmap(m_d3dBuf, 0);
        if (needLock && g_ktglDx11Device->m_lock) {
            g_ktglDx11Device->m_lock->Unlock();
        }
    }
    m_lockOffset = 0;
    m_lockSize = 0;
}
