#include "ktgl_internal.h"
#include <d3d11.h>
#include <d3d11shader.h>
#include <stdarg.h>
#include <stdio.h>

// ============================================================================
// KTGL 2.7.6 Shaders, Textures, Buffers & HUD
// (`0x1402fc040 .. 0x1403020e6` + `.text$di` `0x14002acf0`, `0x14002ad10`)
// ============================================================================

// ============================================================================
// Shared DX11 Device / Format Tables & Forward Declarations
// ============================================================================

class KtDx11ComputeShader;
class KtDx11DomainShader;
class KtDx11GeometryShader;
class KtDx11HullShader;
class KtDx11PixelShader;
class KtDx11VertexShader;
class KtDx11TextureGroup;
class KtDx11TextureGroupData;
class KtDx11Texture2D;
class KtDx11TextureCube;
class KtDx11Texture3D;
class KtDx11ConstantBuffer;
class KtDx11Buffer;
struct KtDx11TextureSubData;

struct KtColor {
    uint32_t rgba;
    KtColor() {}
    KtColor(uint32_t c) : rgba(c) {}
};
static_assert(sizeof(KtColor) == 4, "KtColor size");

class KtDx11CmdContext {
public:
    __forceinline void SetTextureCmd(int32_t stage, int32_t slot, KtDx11TextureSubData* texData) {  // the game's copy (0x14003ed70, Base/DDrawManager.cpp)
        reinterpret_cast<CKtglContext*>(this)->SetTextureStage(stage, slot, reinterpret_cast<CKtglTexResource*>(texData));
    }
    void DrawQuadI(const int32_t* pos, const float* uv, KtColor color, float z);                   // 0x1402e0400
    void DrawLine(float x0, float y0, float x1, float y1, KtColor color, float z);                 // 0x140059f10
};

struct KtDx11ErrorHandler {
    virtual ~KtDx11ErrorHandler() {}                                            // +0x00
    virtual void OnError(const HRESULT* hr) = 0;                                // +0x08
};

struct KtDx11Device {
    uint8_t pad_00[0x10];                       // +0x00
    ID3D11DeviceContext* immediateCtx;          // +0x10
    uint8_t pad_18[0x18];                       // +0x18
    KtCriticalSectionObj* ctxLock;              // +0x30
    uint8_t pad_38[0x2EC8];                     // +0x38
    uint8_t featureFlags;                       // +0x2F00 (bit 0 = no sRGB separate SRV)
    uint8_t pad_2F01[0x3F];                     // +0x2F01
    KtDx11ErrorHandler* errorHandler;           // +0x2F40
    uint8_t pad_2F48[0x3D];                     // +0x2F48
    bool useCtxLock;                            // +0x2F85
    uint8_t pad_2F86[0xF2];                     // +0x2F86
    ID3D11Device* d3dDevice;                    // +0x3078

    // Canonical methods defined in ktgl_dx11_device.cpp & ktgl_dx11_shader.cpp
    void DestroyShaderCS(KtDx11ComputeShader* p);                               // 0x1402f3a70
    void DestroyShaderDS(KtDx11DomainShader* p);                                // 0x1402f3ad0
    void DestroyShaderGS(KtDx11GeometryShader* p);                              // 0x1402f3b30
    void DestroyShaderHS(KtDx11HullShader* p);                                  // 0x1402f3b90
    void DestroyShaderPS(KtDx11PixelShader* p);                                 // 0x1402f3bf0
    void DestroyShaderVS(KtDx11VertexShader* p);                                // 0x1402f3c50
    void DestroyTextureGroup(KtDx11TextureGroup* p);                            // 0x1402f3e80
    void DestroyTextureGroupData(KtDx11TextureGroupData* p);                    // 0x1402f3ee0
    void DestroyTexture2D(KtDx11Texture2D* p);                                  // 0x1402f3f30
    void DestroyTextureCube(KtDx11TextureCube* p);                              // 0x1402f36f0
    void DestroyTexture3D(KtDx11Texture3D* p);                                  // 0x1402f4170
    void DestroyConstantBuffer(KtDx11ConstantBuffer* p);                        // 0x1402f3690
    void DestroyBuffer(KtDx11Buffer* p);                                        // 0x1402f3610
    KtDx11TextureGroup* CloneTextureGroup(const KtDx11TextureGroup* src);       // 0x1402e7080
    ID3D11ShaderResourceView* CreateTex2DSRVByKtFmt(ID3D11Texture2D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels, bool isArray);  // 0x1402ed7f0
    ID3D11ShaderResourceView* CreateTexCubeSRV(ID3D11Texture2D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels, bool isCubeArray);   // 0x1402ed820
    ID3D11ShaderResourceView* CreateTex3DSRV(ID3D11Texture3D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels);                       // 0x1402ed960
    ID3D11ShaderResourceView* CreateSubMipSRV(ID3D11ShaderResourceView* srcSrv, uint32_t mostDetailedMip, uint32_t maxMip);                   // 0x1402eda20
    void SetDefaultTexture(KtSyncRefObject* tex);                               // 0x1402f7e20

    // Inline forwarding wrappers
    __forceinline void DestroyComputeShader(KtDx11ComputeShader* obj) { DestroyShaderCS(obj); }
    __forceinline void DestroyDomainShader(KtDx11DomainShader* obj) { DestroyShaderDS(obj); }
    __forceinline void DestroyGeometryShader(KtDx11GeometryShader* obj) { DestroyShaderGS(obj); }
    __forceinline void DestroyHullShader(KtDx11HullShader* obj) { DestroyShaderHS(obj); }
    __forceinline void DestroyPixelShader(KtDx11PixelShader* obj) { DestroyShaderPS(obj); }
    __forceinline void DestroyVertexShader(KtDx11VertexShader* obj) { DestroyShaderVS(obj); }
    __forceinline void DestroyTextureArray(KtDx11TextureGroup* obj) { DestroyTextureGroup(obj); }
    __forceinline void DestroyTexturePool(KtDx11TextureGroupData* obj) { DestroyTextureGroupData(obj); }
    __forceinline void DestroyBufferBase(KtDx11ConstantBuffer* obj) { DestroyConstantBuffer(obj); }
    __forceinline void* CloneTextureArray(const KtDx11TextureGroup* src) { return CloneTextureGroup(src); }
    __forceinline ID3D11ShaderResourceView* CreateSrv2D(ID3D11Resource* res, uint32_t fmt, uint32_t srgb, uint32_t mips, bool isArray) {
        return CreateTex2DSRVByKtFmt(static_cast<ID3D11Texture2D*>(res), static_cast<int32_t>(fmt), static_cast<int32_t>(srgb), mips, isArray);
    }
    __forceinline ID3D11ShaderResourceView* CreateSrvCube(ID3D11Resource* res, uint32_t fmt, uint32_t srgb, uint32_t mips, bool isArray) {
        return CreateTexCubeSRV(static_cast<ID3D11Texture2D*>(res), static_cast<int32_t>(fmt), static_cast<int32_t>(srgb), mips, isArray);
    }
    __forceinline ID3D11ShaderResourceView* CreateSrv3D(ID3D11Resource* res, uint32_t fmt, uint32_t srgb, uint32_t mips) {
        return CreateTex3DSRV(static_cast<ID3D11Texture3D*>(res), static_cast<int32_t>(fmt), static_cast<int32_t>(srgb), mips);
    }
    __forceinline ID3D11ShaderResourceView* CloneSrv(ID3D11ShaderResourceView* src, uint32_t mipStart, uint32_t mipCount) {
        return CreateSubMipSRV(src, mipStart, mipCount);
    }
};
static_assert(offsetof(KtDx11Device, immediateCtx) == 0x10, "KtDx11Device::immediateCtx");
static_assert(offsetof(KtDx11Device, ctxLock) == 0x30, "KtDx11Device::ctxLock");
static_assert(offsetof(KtDx11Device, featureFlags) == 0x2F00, "KtDx11Device::featureFlags");
static_assert(offsetof(KtDx11Device, errorHandler) == 0x2F40, "KtDx11Device::errorHandler");
static_assert(offsetof(KtDx11Device, useCtxLock) == 0x2F85, "KtDx11Device::useCtxLock");
static_assert(offsetof(KtDx11Device, d3dDevice) == 0x3078, "KtDx11Device::d3dDevice");

// GLOBAL: KTGL 0x1442ce540
extern KtDx11Device* g_ktglDx11Device;

// Format bits-per-pixel table (0x1405bfc80) and DX11 map/cpu-access tables (0x1405c0020 / 0x1405c0030)
extern const uint32_t g_ktglFmtBppTable[];
extern const uint32_t g_ktglMapTypeTable[];
extern const uint32_t g_ktglStagingCpuAccessTable[];

__forceinline void KtDx11LockCtx(bool useLock) {
    if (useLock) {
        KtCriticalSectionObj* cs = g_ktglDx11Device->ctxLock;
        if (cs) {
            cs->Lock();
        }
    }
}

__forceinline void KtDx11UnlockCtx(bool useLock) {
    if (useLock) {
        KtCriticalSectionObj* cs = g_ktglDx11Device->ctxLock;
        if (cs) {
            cs->Unlock();
        }
    }
}

__forceinline void KtDx11ReportError(HRESULT hr) {
    KtDx11ErrorHandler* h = g_ktglDx11Device->errorHandler;
    if (h) {
        HRESULT localHr = hr;
        h->OnError(&localHr);
    }
}

// ============================================================================
// Section A: DX11 Shaders (`0x1402fc040 .. 0x1402fcbf0` + `.text$di`)
// ============================================================================

// Reserved uniform name tables (0x1405c0cb8, 0x14068b6f8..0x14068b730, 0x1442ce550)
// Dynamic initializers 0x14002acf0 & 0x14002ad10 copy s_vsReservedNames[0] into
// s_gsReservedNames[3] and s_dsReservedNames[0].
static const char* s_vsReservedNames[1] = { "ksgClipPlane" };
static const char* s_psReservedNames[1] = { "vATest" };
static const char* s_gsReservedNames[4] = {
    "ktglPointSize",
    "ktglPointScale",
    "ktglPointSpriteEnable",
    s_vsReservedNames[0]
};
static const char* s_dsReservedNames[1] = { s_vsReservedNames[0] };

struct KtDx11ConstBufSlot {
    ID3D11Buffer* buffer;                       // +0x00
    uint32_t size;                              // +0x08
    uint32_t slotIndex;                         // +0x0C
};
static_assert(sizeof(KtDx11ConstBufSlot) == 0x10, "KtDx11ConstBufSlot size");

// vtable 0x1405c0c78, size 0x28
class KtDx11ShaderBase : public KtRefObject {
public:
    ID3D11ShaderReflection* m_reflector;        // +0x10
    uint32_t m_unk18;                           // +0x18
    uint32_t m_cbCount;                         // +0x1C
    KtDx11ConstBufSlot* m_cbSlots;              // +0x20

    __declspec(noinline) KtDx11ShaderBase();    // 0x1402fc040
    __declspec(noinline) virtual ~KtDx11ShaderBase(); // 0x1402fc070, SDD 0x1402fc120
    virtual uint32_t FindUniform(const char* name);   // 0x1402fc330

    bool FindSamplerSlot(const char* name, uint32_t* outSlot); // 0x1402fc170
    __declspec(noinline) uint32_t FindUniformWithReserved(
        const char* name, const char* const* reserved, uint32_t reservedCount); // 0x1402fc1c0
};
static_assert(sizeof(KtDx11ShaderBase) == 0x28, "KtDx11ShaderBase size");

// FUNCTION: KTGL 0x1402fc040
KtDx11ShaderBase::KtDx11ShaderBase()
    : m_reflector(NULL), m_cbCount(0), m_cbSlots(NULL) {
}

// FUNCTION: KTGL 0x1402fc070
KtDx11ShaderBase::~KtDx11ShaderBase() {
    if (m_reflector) {
        m_reflector->Release();
        m_reflector = NULL;
    }
    for (uint32_t i = 0; i < m_cbCount; ++i) {
        if (m_cbSlots[i].buffer) {
            m_cbSlots[i].buffer->Release();
            m_cbSlots[i].buffer = NULL;
        }
    }
}

// FUNCTION: KTGL 0x1402fc170
bool KtDx11ShaderBase::FindSamplerSlot(const char* name, uint32_t* outSlot) {
    D3D11_SHADER_INPUT_BIND_DESC desc;
    if (SUCCEEDED(m_reflector->GetResourceBindingDescByName(name, &desc))) {
        if (desc.Type == D3D_SIT_SAMPLER) {
            *outSlot = desc.BindPoint;
            return true;
        }
    }
    return false;
}

// FUNCTION: KTGL 0x1402fc1c0
uint32_t KtDx11ShaderBase::FindUniformWithReserved(
    const char* name, const char* const* reserved, uint32_t reservedCount) {
    for (uint32_t i = 0; i < reservedCount; ++i) {
        if (strcmp(reserved[i], name) == 0) {
            return 0;
        }
    }
    uint32_t cbCount = m_cbCount;
    for (uint32_t i = 0; i < cbCount; ++i) {
        ID3D11ShaderReflectionConstantBuffer* cb = m_reflector->GetConstantBufferByIndex(i);
        ID3D11ShaderReflectionVariable* var = cb->GetVariableByName(name);
        D3D11_SHADER_VARIABLE_DESC varDesc;
        if (SUCCEEDED(var->GetDesc(&varDesc))) {
            ID3D11ShaderReflectionType* varType = var->GetType();
            D3D11_SHADER_TYPE_DESC typeDesc;
            varType->GetDesc(&typeDesc);
            uint32_t elemCount = (typeDesc.Elements >= 1u) ? typeDesc.Elements : 1u;
            uint32_t hi = (m_cbSlots[i].slotIndex << 12) | elemCount;
            return (hi << 16) | varDesc.StartOffset;
        }
    }
    return 0;
}

// FUNCTION: KTGL 0x1402fc330
uint32_t KtDx11ShaderBase::FindUniform(const char* name) {
    return FindUniformWithReserved(name, NULL, 0);
}

// vtable 0x1405c0cc8, size 0x50
class KtDx11VertexShader : public KtDx11ShaderBase {
public:
    ID3D11VertexShader* m_shader;               // +0x28
    void* m_unk30;                              // +0x30
    uint32_t m_unk38;                           // +0x38
    uint32_t m_pad3C;                           // +0x3C
    KtSyncRefObject* m_bytecode;                // +0x40
    void* m_unk48;                              // +0x48

    KtDx11VertexShader();                       // 0x1402fc360
    __declspec(noinline) virtual ~KtDx11VertexShader(); // 0x1402fc3b0, SDD 0x1402fc470
    virtual void Destroy();                     // 0x1402fc500
    virtual uint32_t FindUniform(const char* name); // 0x1402fc4e0

    ID3D11VertexShader* GetD3DShader();         // 0x1402fc4d0
};
static_assert(sizeof(KtDx11VertexShader) == 0x50, "KtDx11VertexShader size");

// FUNCTION: KTGL 0x1402fc360
KtDx11VertexShader::KtDx11VertexShader()
    : m_shader(NULL), m_unk30(NULL), m_unk38(0), m_bytecode(NULL), m_unk48(NULL) {
}

// FUNCTION: KTGL 0x1402fc3b0
KtDx11VertexShader::~KtDx11VertexShader() {
    if (m_shader) {
        m_shader->Release();
        m_shader = NULL;
    }
    if (m_bytecode) {
        m_bytecode->ReleaseSyncInline();
        m_bytecode = NULL;
    }
}

// FUNCTION: KTGL 0x1402fc4d0
ID3D11VertexShader* KtDx11VertexShader::GetD3DShader() {
    return m_shader;
}

// FUNCTION: KTGL 0x1402fc4e0
uint32_t KtDx11VertexShader::FindUniform(const char* name) {
    return FindUniformWithReserved(name, s_vsReservedNames, 1);
}

// FUNCTION: KTGL 0x1402fc500
void KtDx11VertexShader::Destroy() {
    g_ktglDx11Device->DestroyVertexShader(this);
}

// vtable 0x1405c0d10, size 0x38
class KtDx11PixelShader : public KtDx11ShaderBase {
public:
    ID3D11PixelShader* m_shader;                // +0x28
    uint32_t m_unk30;                           // +0x30
    uint32_t m_pad34;                           // +0x34

    KtDx11PixelShader();                        // 0x1402fc520
    virtual ~KtDx11PixelShader();               // 0x1402fc560, SDD 0x1402fc5b0
    virtual void Destroy();                     // 0x1402fc670
    virtual uint32_t FindUniform(const char* name); // 0x1402fc650

    ID3D11PixelShader* GetD3DShader();          // 0x1402fc640
};
static_assert(sizeof(KtDx11PixelShader) == 0x38, "KtDx11PixelShader size");

// FUNCTION: KTGL 0x1402fc520
KtDx11PixelShader::KtDx11PixelShader()
    : m_shader(NULL), m_unk30(0) {
}

// FUNCTION: KTGL 0x1402fc560
KtDx11PixelShader::~KtDx11PixelShader() {
    if (m_shader) {
        m_shader->Release();
        m_shader = NULL;
    }
}

// FUNCTION: KTGL 0x1402fc640
ID3D11PixelShader* KtDx11PixelShader::GetD3DShader() {
    return m_shader;
}

// FUNCTION: KTGL 0x1402fc650
uint32_t KtDx11PixelShader::FindUniform(const char* name) {
    return FindUniformWithReserved(name, s_psReservedNames, 1);
}

// FUNCTION: KTGL 0x1402fc670
void KtDx11PixelShader::Destroy() {
    g_ktglDx11Device->DestroyPixelShader(this);
}

// vtable 0x1405c0da8, size 0x48
class KtDx11GeometryShader : public KtDx11ShaderBase {
public:
    ID3D11GeometryShader* m_shader;             // +0x28
    void* m_unk30;                              // +0x30
    void* m_unk38;                              // +0x38
    uint32_t m_unk40;                           // +0x40
    uint32_t m_pad44;                           // +0x44

    KtDx11GeometryShader();                     // 0x1402fc690
    virtual ~KtDx11GeometryShader();            // 0x1402fc6d0, SDD 0x1402fc720
    virtual void Destroy();                     // 0x1402fc7e0
    virtual uint32_t FindUniform(const char* name); // 0x1402fc7c0

    ID3D11GeometryShader* GetD3DShader();       // 0x1402fc7b0
};
static_assert(sizeof(KtDx11GeometryShader) == 0x48, "KtDx11GeometryShader size");

// FUNCTION: KTGL 0x1402fc690
KtDx11GeometryShader::KtDx11GeometryShader()
    : m_shader(NULL), m_unk30(NULL), m_unk38(NULL), m_unk40(0) {
}

// FUNCTION: KTGL 0x1402fc6d0
KtDx11GeometryShader::~KtDx11GeometryShader() {
    if (m_shader) {
        m_shader->Release();
        m_shader = NULL;
    }
}

// FUNCTION: KTGL 0x1402fc7b0
ID3D11GeometryShader* KtDx11GeometryShader::GetD3DShader() {
    return m_shader;
}

// FUNCTION: KTGL 0x1402fc7c0
uint32_t KtDx11GeometryShader::FindUniform(const char* name) {
    return FindUniformWithReserved(name, s_gsReservedNames, 4);
}

// FUNCTION: KTGL 0x1402fc7e0
void KtDx11GeometryShader::Destroy() {
    g_ktglDx11Device->DestroyGeometryShader(this);
}

// vtable 0x1405c0dd8, size 0x38
class KtDx11HullShader : public KtDx11ShaderBase {
public:
    ID3D11HullShader* m_shader;                 // +0x28
    uint32_t m_unk30;                           // +0x30
    uint32_t m_pad34;                           // +0x34

    KtDx11HullShader();                         // 0x1402fc800
    virtual ~KtDx11HullShader();                // 0x1402fc840, SDD 0x1402fc890
    virtual void Destroy();                     // 0x1402fc930

    ID3D11HullShader* GetD3DShader();           // 0x1402fc920
};
static_assert(sizeof(KtDx11HullShader) == 0x38, "KtDx11HullShader size");

// FUNCTION: KTGL 0x1402fc800
KtDx11HullShader::KtDx11HullShader()
    : m_shader(NULL), m_unk30(0) {
}

// FUNCTION: KTGL 0x1402fc840
KtDx11HullShader::~KtDx11HullShader() {
    if (m_shader) {
        m_shader->Release();
        m_shader = NULL;
    }
}

// FUNCTION: KTGL 0x1402fc920
ID3D11HullShader* KtDx11HullShader::GetD3DShader() {
    return m_shader;
}

// FUNCTION: KTGL 0x1402fc930
void KtDx11HullShader::Destroy() {
    g_ktglDx11Device->DestroyHullShader(this);
}

// vtable 0x1405c0e08, size 0x38
class KtDx11DomainShader : public KtDx11ShaderBase {
public:
    ID3D11DomainShader* m_shader;               // +0x28
    void* m_unk30;                              // +0x30

    KtDx11DomainShader();                       // 0x1402fc950
    virtual ~KtDx11DomainShader();              // 0x1402fc990, SDD 0x1402fc9e0
    virtual void Destroy();                     // 0x1402fcaa0
    virtual uint32_t FindUniform(const char* name); // 0x1402fca80

    ID3D11DomainShader* GetD3DShader();         // 0x1402fca70
};
static_assert(sizeof(KtDx11DomainShader) == 0x38, "KtDx11DomainShader size");

// FUNCTION: KTGL 0x1402fc950
KtDx11DomainShader::KtDx11DomainShader()
    : m_shader(NULL), m_unk30(NULL) {
}

// FUNCTION: KTGL 0x1402fc990
KtDx11DomainShader::~KtDx11DomainShader() {
    if (m_shader) {
        m_shader->Release();
        m_shader = NULL;
    }
}

// FUNCTION: KTGL 0x1402fca70
ID3D11DomainShader* KtDx11DomainShader::GetD3DShader() {
    return m_shader;
}

// FUNCTION: KTGL 0x1402fca80
uint32_t KtDx11DomainShader::FindUniform(const char* name) {
    return FindUniformWithReserved(name, s_dsReservedNames, 1);
}

// FUNCTION: KTGL 0x1402fcaa0
void KtDx11DomainShader::Destroy() {
    g_ktglDx11Device->DestroyDomainShader(this);
}

// vtable 0x1405c0e38, size 0x30
class KtDx11ComputeShader : public KtDx11ShaderBase {
public:
    ID3D11ComputeShader* m_shader;              // +0x28

    KtDx11ComputeShader();                      // 0x1402fcac0
    virtual ~KtDx11ComputeShader();             // 0x1402fcb00, SDD 0x1402fcb50
    virtual void Destroy();                     // 0x1402fcbf0

    ID3D11ComputeShader* GetD3DShader();        // 0x1402fcbe0
};
static_assert(sizeof(KtDx11ComputeShader) == 0x30, "KtDx11ComputeShader size");

// FUNCTION: KTGL 0x1402fcac0
KtDx11ComputeShader::KtDx11ComputeShader()
    : m_shader(NULL) {
}

// FUNCTION: KTGL 0x1402fcb00
KtDx11ComputeShader::~KtDx11ComputeShader() {
    if (m_shader) {
        m_shader->Release();
        m_shader = NULL;
    }
}

// FUNCTION: KTGL 0x1402fcbe0
ID3D11ComputeShader* KtDx11ComputeShader::GetD3DShader() {
    return m_shader;
}

// FUNCTION: KTGL 0x1402fcbf0
void KtDx11ComputeShader::Destroy() {
    g_ktglDx11Device->DestroyComputeShader(this);
}

// ============================================================================
// Section B: Textures, Texture Arrays/Pools & Buffers (`0x1402fcc10 .. 0x1402ff920`)
// ============================================================================

struct KtDx11TextureSubData {
    ID3D11Resource* m_resource;                 // +0x00
    ID3D11ShaderResourceView* m_srv;            // +0x08
    ID3D11ShaderResourceView* m_srvSrgb;        // +0x10
    ID3D11UnorderedAccessView* m_uav;           // +0x18
    ID3D11Resource* m_auxRes;                   // +0x20
    void* m_unk28;                              // +0x28
    uint16_t m_width;                           // +0x30
    uint16_t m_height;                          // +0x32
    uint16_t m_depth;                           // +0x34 (arraySize or depth)
    uint16_t m_fmt : 7;                         // +0x36 bits 0..6
    uint16_t m_type : 3;                        // +0x36 bits 7..9 (0=2D, 1=Cube, 2=3D, 3=2DArray, 4=CubeArray)
    uint16_t m_mips : 5;                        // +0x36 bits 10..14
    uint16_t m_isSrgb : 1;                      // +0x36 bit 15
    union {
        uint64_t m_samplerRaw;                  // +0x38
        struct {
            uint16_t m_sampler0;                // +0x38
            uint16_t m_sampler1;                // +0x3A
            uint32_t m_sampler2;                // +0x3C
        };
    };
    uint8_t m_unk40;                            // +0x40
    uint8_t m_unk41;                            // +0x41 (0x7D)
    uint8_t m_pad42[6];                         // +0x42

    __declspec(noinline) uint64_t CalcSize2D(uint32_t sampleShift);             // 0x1402fcec0
    uint64_t CalcMemSize();                                                        // 0x1402fcf80
    __declspec(noinline) uint64_t CalcSizeCube(uint32_t sampleShift);           // 0x1402fcfd0
    __declspec(noinline) uint64_t CalcSize3D();                                 // 0x1402fd080
    __declspec(noinline) void ReleaseViews();                                   // 0x1402fd300
    bool CopyFrom(const KtDx11TextureSubData* src, bool addRef, bool releaseOld);  // 0x1402fd3b0
    bool RecreateSrv(KtDx11Device* dev, uint32_t mipStart, uint32_t mipCount); // 0x1402fd510
    void SetSrgbMode(KtDx11Device* dev, uint32_t srgb);                      // 0x140301c10
};
static_assert(sizeof(KtDx11TextureSubData) == 0x48, "KtDx11TextureSubData size");
static_assert(offsetof(KtDx11TextureSubData, m_width) == 0x30, "KtDx11TextureSubData::m_width");
static_assert(offsetof(KtDx11TextureSubData, m_unk41) == 0x41, "KtDx11TextureSubData::m_unk41");

struct KtDx11StagingSlot {
    ID3D11Resource* staging;                    // +0x00
    uint32_t accessMode;                        // +0x08
    uint32_t pad_0C;                            // +0x0C
};
static_assert(sizeof(KtDx11StagingSlot) == 0x10, "KtDx11StagingSlot size");

struct KtDx11SurfaceBase {
    virtual ~KtDx11SurfaceBase() {}             // +0x00
    uint8_t pad_08[0x44];                       // +0x08
    uint32_t m_sampleShift;                     // +0x4C
    uint8_t pad_50[0x218];                      // +0x50
};
static_assert(sizeof(KtDx11SurfaceBase) == 0x268, "KtDx11SurfaceBase size");
static_assert(offsetof(KtDx11SurfaceBase, m_sampleShift) == 0x4C, "KtDx11SurfaceBase::m_sampleShift");

// vtable 0x1405c0e90, size 0x60 (header 0x18 + 1 inline KtDx11TextureSubData)
class KtDx11TextureGroupData : public KtRefObject {
public:
    int32_t m_count;                            // +0x10
    uint32_t m_pad14;                           // +0x14
    KtDx11TextureSubData m_entries[1];             // +0x18 (variable-length)

    KtDx11TextureGroupData(int32_t count);           // 0x1402fcc60
    __declspec(noinline) virtual ~KtDx11TextureGroupData(); // 0x1402fcd00, SDD 0x1402fce70
    virtual void Destroy();                     // 0x1402fd280

    void* GetExtraData();                       // 0x1402fd220
    static size_t CalcSize(int32_t count, uint32_t extraBytes); // 0x1402fd670
};
static_assert(sizeof(KtDx11TextureGroupData) == 0x60, "KtDx11TextureGroupData size");

// vtable 0x1405c0e68, size 0x30 (header 0x28 + 1 inline pointer)
class KtDx11TextureGroup : public KtRefObject {
public:
    KtDx11TextureGroupData* m_pool;                  // +0x10
    void* m_unk18;                              // +0x18
    int32_t m_count;                            // +0x20
    uint32_t m_pad24;                           // +0x24
    KtDx11TextureSubData* m_ptrs[1];               // +0x28 (variable-length)

    KtDx11TextureGroup(int32_t count, KtDx11TextureGroupData* pool); // 0x1402fcc10
    virtual ~KtDx11TextureGroup();              // 0x1402fccb0, SDD 0x1402fcdf0
    virtual void Destroy();                     // 0x1402fd260

    KtDx11TextureGroup* CloneReset();           // 0x1402fd120
    KtDx11TextureGroup* CloneCopy();            // 0x1402fd1b0
    void InitPointers();                     // 0x1402fd2a0
    static size_t CalcSize(int32_t count); // 0x1402fd660
};
static_assert(sizeof(KtDx11TextureGroup) == 0x30, "KtDx11TextureGroup size");

// FUNCTION: KTGL 0x1402fcc10
KtDx11TextureGroup::KtDx11TextureGroup(int32_t count, KtDx11TextureGroupData* pool)
    : m_pool(pool), m_unk18(NULL), m_count(count) {
    memset(m_ptrs, 0, static_cast<size_t>(count) * sizeof(KtDx11TextureSubData*));
}

// FUNCTION: KTGL 0x1402fcc60
KtDx11TextureGroupData::KtDx11TextureGroupData(int32_t count)
    : m_count(count) {
    memset(m_entries, 0, static_cast<size_t>(count) * sizeof(KtDx11TextureSubData));
}

// FUNCTION: KTGL 0x1402fccb0
KtDx11TextureGroup::~KtDx11TextureGroup() {
    if (m_pool) {
        m_pool->ReleaseNoRet();
        m_pool = NULL;
    }
}

// FUNCTION: KTGL 0x1402fcd00
KtDx11TextureGroupData::~KtDx11TextureGroupData() {
    for (int32_t i = 0; i < m_count; ++i) {
        KtDx11TextureSubData& e = m_entries[i];
        if (e.m_resource) {
            e.m_resource->Release();
            e.m_resource = NULL;
        }
        if (e.m_srv) {
            e.m_srv->Release();
            e.m_srv = NULL;
        }
        if (e.m_srvSrgb) {
            e.m_srvSrgb->Release();
            e.m_srvSrgb = NULL;
        }
        if (e.m_uav) {
            e.m_uav->Release();
            e.m_uav = NULL;
        }
        if (e.m_auxRes) {
            e.m_auxRes->Release();
            e.m_auxRes = NULL;
        }
        e.m_unk41 = 0x7D;
    }
}

// FUNCTION: KTGL 0x1402fcec0
uint64_t KtDx11TextureSubData::CalcSize2D(uint32_t sampleShift) {
    uint64_t total = 0;
    uint64_t bpp = g_ktglFmtBppTable[m_fmt];
    int32_t w = m_width;
    int32_t h = m_height;
    int32_t arr = m_depth;
    for (uint16_t i = 0; i < m_mips; ++i) {
        total += (static_cast<uint64_t>(static_cast<int64_t>((arr << sampleShift) * h * w)) * bpp) >> 3;
        if (w > 1) {
            w >>= 1;
        }
        if (h > 1) {
            h >>= 1;
        }
    }
    return total;
}

// FUNCTION: KTGL 0x1402fcf80
uint64_t KtDx11TextureSubData::CalcMemSize() {
    switch (m_type) {
    case 0:
    case 3:
        return CalcSize2D(0);
    case 1:
    case 4:
        return CalcSizeCube(0);
    case 2:
        return CalcSize3D();
    default:
        return 0;
    }
}

// FUNCTION: KTGL 0x1402fcfd0
uint64_t KtDx11TextureSubData::CalcSizeCube(uint32_t sampleShift) {
    uint64_t total = 0;
    uint64_t bpp = g_ktglFmtBppTable[m_fmt];
    int32_t w = m_width;
    int32_t arr = m_depth;
    uint16_t mips = m_mips;
    for (uint16_t i = 0; i < mips; ++i) {
        total += (static_cast<uint64_t>(static_cast<int64_t>((arr << sampleShift) * w * w * 6)) * bpp) >> 3;
        if (w > 1) {
            w >>= 1;
        }
    }
    return total;
}

// FUNCTION: KTGL 0x1402fd080
uint64_t KtDx11TextureSubData::CalcSize3D() {
    uint64_t total = 0;
    uint64_t bpp = g_ktglFmtBppTable[m_fmt];
    int32_t w = m_width;
    int32_t h = m_height;
    int32_t d = m_depth;
    uint16_t mips = m_mips;
    for (uint16_t i = 0; i < mips; ++i) {
        total += (static_cast<uint64_t>(static_cast<int64_t>(d * h * w)) * bpp) >> 3;
        if (w > 1) {
            w >>= 1;
        }
        if (h > 1) {
            h >>= 1;
        }
        if (d > 1) {
            d >>= 1;
        }
    }
    return total;
}

// FUNCTION: KTGL 0x1402fd120
KtDx11TextureGroup* KtDx11TextureGroup::CloneReset() {
    KtDx11TextureGroup* clone = static_cast<KtDx11TextureGroup*>(g_ktglDx11Device->CloneTextureArray(this));
    if (!clone) {
        return NULL;
    }
    if (clone->m_pool) {
        int32_t count = clone->m_count;
        for (int32_t i = 0; i < count; ++i) {
            clone->m_ptrs[i] = &clone->m_pool->m_entries[i];
        }
    }
    return clone;
}

// FUNCTION: KTGL 0x1402fd1b0
KtDx11TextureGroup* KtDx11TextureGroup::CloneCopy() {
    KtDx11TextureGroup* clone = static_cast<KtDx11TextureGroup*>(g_ktglDx11Device->CloneTextureArray(this));
    if (!clone) {
        return NULL;
    }
    int32_t count = m_count;
    for (int32_t i = 0; i < count; ++i) {
        clone->m_ptrs[i] = m_ptrs[i];
    }
    return clone;
}

// FUNCTION: KTGL 0x1402fd220
void* KtDx11TextureGroupData::GetExtraData() {
    return &m_entries[m_count];
}

// FUNCTION: KTGL 0x1402fd260
void KtDx11TextureGroup::Destroy() {
    g_ktglDx11Device->DestroyTextureArray(this);
}

// FUNCTION: KTGL 0x1402fd280
void KtDx11TextureGroupData::Destroy() {
    g_ktglDx11Device->DestroyTexturePool(this);
}

// FUNCTION: KTGL 0x1402fd2a0
void KtDx11TextureGroup::InitPointers() {
    if (m_pool) {
        int32_t count = m_count;
        for (int32_t i = 0; i < count; ++i) {
            m_ptrs[i] = &m_pool->m_entries[i];
        }
    }
}

// FUNCTION: KTGL 0x1402fd300
void KtDx11TextureSubData::ReleaseViews() {
    if (m_resource) {
        m_resource->Release();
        m_resource = NULL;
    }
    if (m_srv) {
        m_srv->Release();
        m_srv = NULL;
    }
    if (m_srvSrgb) {
        m_srvSrgb->Release();
        m_srvSrgb = NULL;
    }
    if (m_uav) {
        m_uav->Release();
        m_uav = NULL;
    }
    if (m_auxRes) {
        m_auxRes->Release();
        m_auxRes = NULL;
    }
    m_unk41 = 0x7D;
}

// FUNCTION: KTGL 0x1402fd3b0
bool KtDx11TextureSubData::CopyFrom(const KtDx11TextureSubData* src, bool addRef, bool releaseOld) {
    bool hasRes = (src->m_resource != NULL);
    if (addRef) {
        if (src->m_resource) {
            src->m_resource->AddRef();
        }
        if (src->m_srv) {
            src->m_srv->AddRef();
        }
        if (src->m_srvSrgb) {
            src->m_srvSrgb->AddRef();
        }
        if (src->m_uav) {
            src->m_uav->AddRef();
        }
        if (src->m_auxRes) {
            src->m_auxRes->AddRef();
        }
    }
    if (releaseOld) {
        if (m_resource) {
            m_resource->Release();
            m_resource = NULL;
        }
        if (m_srv) {
            m_srv->Release();
            m_srv = NULL;
        }
        if (m_srvSrgb) {
            m_srvSrgb->Release();
            m_srvSrgb = NULL;
        }
        if (m_uav) {
            m_uav->Release();
            m_uav = NULL;
        }
        if (m_auxRes) {
            m_auxRes->Release();
            m_auxRes = NULL;
        }
    }
    m_resource = src->m_resource;
    m_srv = src->m_srv;
    m_srvSrgb = src->m_srvSrgb;
    m_uav = src->m_uav;
    m_auxRes = src->m_auxRes;
    return hasRes;
}

// FUNCTION: KTGL 0x1402fd510
bool KtDx11TextureSubData::RecreateSrv(KtDx11Device* dev, uint32_t mipStart, uint32_t mipCount) {
    ID3D11ShaderResourceView* newSrv = NULL;
    ID3D11ShaderResourceView* newSrvSrgb = NULL;
    uint8_t noSeparate = dev->featureFlags & 1;
    if (noSeparate != 0 || m_isSrgb == 0) {
        newSrv = dev->CloneSrv(m_srv, mipStart, mipCount);
        if (!newSrv) {
            return false;
        }
    }
    if (noSeparate != 0 || m_isSrgb == 1) {
        if (m_srvSrgb) {
            newSrvSrgb = dev->CloneSrv(m_srvSrgb, mipStart, mipCount);
            if (!newSrvSrgb) {
                if (newSrv) {
                    newSrv->Release();
                }
                return false;
            }
        }
    }
    if (m_srv) {
        m_srv->Release();
        m_srv = NULL;
    }
    if (m_srvSrgb) {
        m_srvSrgb->Release();
        m_srvSrgb = NULL;
    }
    m_srv = newSrv;
    m_srvSrgb = newSrvSrgb;
    return true;
}

// FUNCTION: KTGL 0x1402fd660
size_t KtDx11TextureGroup::CalcSize(int32_t count) {
    return static_cast<size_t>(count) * sizeof(KtDx11TextureSubData*) + 0x28;
}

// FUNCTION: KTGL 0x1402fd670
size_t KtDx11TextureGroupData::CalcSize(int32_t count, uint32_t extraBytes) {
    return static_cast<size_t>(count) * sizeof(KtDx11TextureSubData) + extraBytes + 0x18;
}

// vtable 0x1405c0eb8, size 0x78
class KtDx11Texture2D : public KtRefObject {
public:
    KtDx11TextureSubData m_core;                   // +0x10 (size 0x48 -> +0x58)
    KtDx11SurfaceBase* m_surfaces;              // +0x58
    ID3D11UnorderedAccessView** m_uavArray;     // +0x60
    KtDx11StagingSlot* m_staging;               // +0x68
    bool m_isDynamic;                           // +0x70
    bool m_isArray;                             // +0x71
    uint8_t m_unk72;                            // +0x72
    uint8_t m_pad73[5];                         // +0x73

    KtDx11Texture2D(ID3D11Texture2D* tex, ID3D11ShaderResourceView* srv, ID3D11ShaderResourceView* srvSrgb,
                    ID3D11Resource* auxRes, uint32_t w, uint32_t h, uint32_t fmt, int32_t mips,
                    uint32_t isSrgb, KtDx11StagingSlot* staging, bool isDynamic, uint32_t arraySize); // 0x1402fd690
    __declspec(noinline) virtual ~KtDx11Texture2D(); // 0x1402fd810, SDD 0x1402fd970
    virtual void Destroy();                     // 0x1402fda80

    uint64_t CalcMemSize();                     // 0x1402fd9c0
    __declspec(noinline) uint32_t Lock(void** outData, uint32_t slice, uint32_t mip, int32_t accessMode); // 0x1402fdaa0
    uint32_t LockSlice0(void** outData, uint32_t mip, int32_t accessMode); // 0x1402fdf30
    void Unlock(uint32_t slice, uint32_t mip);  // 0x1402fdf80
};
static_assert(sizeof(KtDx11Texture2D) == 0x78, "KtDx11Texture2D size");
static_assert(offsetof(KtDx11Texture2D, m_surfaces) == 0x58, "KtDx11Texture2D::m_surfaces");
static_assert(offsetof(KtDx11Texture2D, m_staging) == 0x68, "KtDx11Texture2D::m_staging");
static_assert(offsetof(KtDx11Texture2D, m_isDynamic) == 0x70, "KtDx11Texture2D::m_isDynamic");

// FUNCTION: KTGL 0x1402fd690
KtDx11Texture2D::KtDx11Texture2D(
    ID3D11Texture2D* tex, ID3D11ShaderResourceView* srv, ID3D11ShaderResourceView* srvSrgb,
    ID3D11Resource* auxRes, uint32_t w, uint32_t h, uint32_t fmt, int32_t mips,
    uint32_t isSrgb, KtDx11StagingSlot* staging, bool isDynamic, uint32_t arraySize) {
    m_core.m_resource = tex;
    m_core.m_samplerRaw = 0;
    m_core.m_srv = srv;
    m_core.m_srvSrgb = srvSrgb;
    m_core.m_sampler0 = 0x1415 | ((mips > 1 ? 2 : 0) << 14);
    m_core.m_sampler2 = 0;
    m_core.m_unk28 = NULL;
    m_core.m_sampler1 = (m_core.m_sampler1 & 0xFFB0) | 0x30;
    m_core.m_width = static_cast<uint16_t>(w);
    m_core.m_height = static_cast<uint16_t>(h);
    m_core.m_depth = static_cast<uint16_t>((arraySize >= 1) ? arraySize : 1);
    m_core.m_uav = NULL;
    m_core.m_unk41 = 0x7D;
    m_surfaces = NULL;
    m_uavArray = NULL;
    m_core.m_fmt = static_cast<uint16_t>(fmt);
    m_core.m_type = (arraySize > 0u) ? 3 : 0;
    m_core.m_mips = static_cast<uint16_t>(mips);
    m_core.m_isSrgb = static_cast<uint16_t>(isSrgb);
    m_core.m_auxRes = auxRes;
    m_staging = staging;
    for (int32_t i = 0; i < mips; ++i) {
        m_staging[i].staging = NULL;
        m_staging[i].accessMode = 0;
    }
    m_isDynamic = isDynamic;
    m_isArray = false;
    m_unk72 = 0;
}

// FUNCTION: KTGL 0x1402fd810
KtDx11Texture2D::~KtDx11Texture2D() {
    uint32_t mips = m_core.m_mips;
    for (uint32_t i = 0; i < mips; ++i) {
        if (m_staging[i].staging) {
            m_staging[i].staging->Release();
            m_staging[i].staging = NULL;
        }
    }
    if (m_surfaces) {
        uint32_t slices = 0;
        if (m_isArray) {
            slices = m_core.m_depth;
        } else {
            ++slices;
        }
        uint32_t count = mips * slices;
        for (uint32_t i = 0; i < count; ++i) {
            m_surfaces[i].~KtDx11SurfaceBase();
        }
    }
    if (m_uavArray) {
        for (uint32_t i = 0; i < mips; ++i) {
            if (m_uavArray[i]) {
                m_uavArray[i]->Release();
                m_uavArray[i] = NULL;
            }
        }
    }
    m_core.ReleaseViews();
}

// FUNCTION: KTGL 0x1402fd9c0
uint64_t KtDx11Texture2D::CalcMemSize() {
    uint32_t sampleShift = m_surfaces ? m_surfaces->m_sampleShift : 0;
    uint64_t (KtDx11TextureSubData::*pfnCalc)(uint32_t) = &KtDx11TextureSubData::CalcSize2D;
    uint64_t sz = (m_core.*pfnCalc)(sampleShift);
    if (m_surfaces) {
        uint32_t fmt = m_core.m_fmt;
        uint64_t loMask = (fmt < 64) ? (1ULL << fmt) : 0ULL;
        uint64_t hiMask = 0ULL;
        if (fmt >= 64) {
            hiMask = 1ULL << (fmt - 64);
        }
        if ((loMask & 0x0001800180380020ULL) || (hiMask & 0x020070000000CC00ULL)) {
            sz *= 2;
        }
    }
    return sz;
}

// FUNCTION: KTGL 0x1402fda80
void KtDx11Texture2D::Destroy() {
    g_ktglDx11Device->DestroyTexture2D(this);
}

// FUNCTION: KTGL 0x1402fdaa0
uint32_t KtDx11Texture2D::Lock(void** outData, uint32_t slice, uint32_t mip, int32_t accessMode) {
    *outData = NULL;
    if (!m_core.m_resource) {
        return 0;
    }
    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11Device* d3dDev = dev->d3dDevice;
    ID3D11DeviceContext* ctx = dev->immediateCtx;
    bool useLock = dev->useCtxLock;
    uint32_t subRes = slice * m_core.m_mips + mip;

    if (m_isDynamic && accessMode == 3) {
        KtDx11LockCtx(useLock);
        D3D11_MAPPED_SUBRESOURCE mapped;
        HRESULT hr = ctx->Map(m_core.m_resource, subRes, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        KtDx11UnlockCtx(useLock);
        if (FAILED(hr)) {
            KtDx11ReportError(hr);
            return 0;
        }
        KtDx11StagingSlot* slot = &m_staging[subRes];
        slot->staging = NULL;
        slot->accessMode = 3;
        *outData = mapped.pData;
        return mapped.RowPitch;
    }

    D3D11_TEXTURE2D_DESC srcDesc;
    static_cast<ID3D11Texture2D*>(m_core.m_resource)->GetDesc(&srcDesc);

    D3D11_TEXTURE2D_DESC stgDesc;
    memset(&stgDesc, 0, sizeof(stgDesc));
    stgDesc.Width = (static_cast<uint16_t>(m_core.m_width >> mip) >= 1) ? static_cast<uint32_t>(m_core.m_width >> mip) : 1u;
    stgDesc.Height = (static_cast<uint16_t>(m_core.m_height >> mip) >= 1) ? static_cast<uint32_t>(m_core.m_height >> mip) : 1u;
    stgDesc.MipLevels = 1;
    stgDesc.ArraySize = 1;
    stgDesc.Format = srcDesc.Format;
    stgDesc.SampleDesc = srcDesc.SampleDesc;
    stgDesc.Usage = D3D11_USAGE_STAGING;
    stgDesc.BindFlags = 0;
    stgDesc.CPUAccessFlags = g_ktglStagingCpuAccessTable[accessMode];
    stgDesc.MiscFlags = 0;

    ID3D11Texture2D* stgTex;
    HRESULT hr = d3dDev->CreateTexture2D(&stgDesc, NULL, &stgTex);
    if (FAILED(hr)) {
        KtDx11ReportError(hr);
        return 0;
    }

    KtDx11LockCtx(useLock);
    if (accessMode != 3) {
        ctx->CopySubresourceRegion(stgTex, 0, 0, 0, 0, m_core.m_resource, subRes, NULL);
    }
    D3D11_MAPPED_SUBRESOURCE mapped;
    hr = ctx->Map(stgTex, 0, static_cast<D3D11_MAP>(g_ktglMapTypeTable[accessMode]), 0, &mapped);
    KtDx11UnlockCtx(useLock);
    if (FAILED(hr)) {
        KtDx11ReportError(hr);
        if (stgTex) {
            stgTex->Release();
        }
        return 0;
    }

    KtDx11StagingSlot* slot = &m_staging[subRes];
    slot->staging = stgTex;
    slot->accessMode = static_cast<uint32_t>(accessMode);
    *outData = mapped.pData;
    return mapped.RowPitch;
}

// FUNCTION: KTGL 0x1402fdf30
uint32_t KtDx11Texture2D::LockSlice0(void** outData, uint32_t mip, int32_t accessMode) {
    return Lock(outData, 0, mip, accessMode);
}

// FUNCTION: KTGL 0x1402fdf80
void KtDx11Texture2D::Unlock(uint32_t slice, uint32_t mip) {
    uint32_t subRes = slice * m_core.m_mips + mip;
    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11DeviceContext* ctx = dev->immediateCtx;
    bool useLock = dev->useCtxLock;
    KtDx11StagingSlot* slot = &m_staging[subRes];

    if (slot->staging) {
        KtDx11LockCtx(useLock);
        ctx->Unmap(slot->staging, 0);
        if (slot->accessMode == 1 || slot->accessMode == 2 || slot->accessMode == 3) {
            ctx->CopySubresourceRegion(m_core.m_resource, subRes, 0, 0, 0, slot->staging, 0, NULL);
        }
        KtDx11UnlockCtx(useLock);
        if (slot->staging) {
            slot->staging->Release();
            slot->staging = NULL;
        }
    } else if (slot->accessMode == 3) {
        KtDx11LockCtx(useLock);
        ctx->Unmap(m_core.m_resource, subRes);
        KtDx11UnlockCtx(useLock);
    }
    slot->accessMode = 0;
}

// vtable 0x1405c0ee0, size 0x70
class KtDx11TextureCube : public KtRefObject {
public:
    KtDx11TextureSubData m_core;                   // +0x10 (size 0x48 -> +0x58)
    KtDx11SurfaceBase* m_surfaces;              // +0x58
    KtDx11StagingSlot* m_staging;               // +0x60
    bool m_isDynamic;                           // +0x68
    uint8_t m_unk69;                            // +0x69
    uint8_t m_pad6A[6];                         // +0x6A

    KtDx11TextureCube(ID3D11Texture2D* tex, ID3D11ShaderResourceView* srv, ID3D11ShaderResourceView* srvSrgb,
                      uint32_t size, uint32_t fmt, int32_t mips, uint32_t isSrgb,
                      KtDx11StagingSlot* staging, bool isDynamic, int32_t arraySize); // 0x1402fe130
    __declspec(noinline) virtual ~KtDx11TextureCube(); // 0x1402fe2a0, SDD 0x1402fe3b0
    virtual void Destroy();                     // 0x1402fe440

    uint64_t CalcMemSize();                     // 0x1402fe400
    __declspec(noinline) uint32_t Lock(void** outData, uint32_t arrayIdx, uint32_t mip, uint32_t face, int32_t accessMode); // 0x1402fe460
    uint32_t LockSlice0(void** outData, uint32_t mip, uint32_t face, int32_t accessMode); // 0x1402fe7c0
    void Unlock(uint32_t arrayIdx, uint32_t mip, uint32_t face); // 0x1402fe810
};
static_assert(sizeof(KtDx11TextureCube) == 0x70, "KtDx11TextureCube size");

// FUNCTION: KTGL 0x1402fe130
KtDx11TextureCube::KtDx11TextureCube(
    ID3D11Texture2D* tex, ID3D11ShaderResourceView* srv, ID3D11ShaderResourceView* srvSrgb,
    uint32_t size, uint32_t fmt, int32_t mips, uint32_t isSrgb,
    KtDx11StagingSlot* staging, bool isDynamic, int32_t arraySize) {
    m_core.m_resource = tex;
    m_core.m_samplerRaw = 0;
    m_core.m_srv = srv;
    m_core.m_srvSrgb = srvSrgb;
    m_core.m_sampler0 = 0x1415 | ((mips > 1 ? 2 : 0) << 14);
    m_core.m_sampler2 = 0;
    m_core.m_unk28 = NULL;
    m_core.m_sampler1 = (m_core.m_sampler1 & 0xFFB0) | 0x30;
    m_core.m_width = static_cast<uint16_t>(size);
    m_core.m_height = static_cast<uint16_t>(size);
    m_core.m_depth = static_cast<uint16_t>((arraySize >= 1) ? arraySize : 1);
    m_core.m_uav = NULL;
    m_core.m_unk41 = 0x7D;
    m_core.m_auxRes = NULL;
    m_core.m_fmt = static_cast<uint16_t>(fmt);
    m_core.m_type = (arraySize > 0) ? 4 : 1;
    m_surfaces = NULL;
    m_core.m_mips = static_cast<uint16_t>(mips);
    m_core.m_isSrgb = static_cast<uint16_t>(isSrgb);
    m_staging = staging;
    int32_t total = mips * 6;
    for (int32_t i = 0; i < total; ++i) {
        m_staging[i].staging = NULL;
        m_staging[i].accessMode = 0;
    }
    m_isDynamic = isDynamic;
    m_unk69 = 0;
}

// FUNCTION: KTGL 0x1402fe2a0
KtDx11TextureCube::~KtDx11TextureCube() {
    uint32_t total = m_core.m_mips * m_core.m_depth * 6;
    for (uint32_t i = 0; i < total; ++i) {
        if (m_staging[i].staging) {
            m_staging[i].staging->Release();
            m_staging[i].staging = NULL;
        }
    }
    if (m_surfaces) {
        uint32_t surfCount = m_core.m_mips * m_core.m_depth * 7;
        for (uint32_t i = 0; i < surfCount; ++i) {
            m_surfaces[i].~KtDx11SurfaceBase();
        }
    }
    m_core.ReleaseViews();
}

// FUNCTION: KTGL 0x1402fe400
uint64_t KtDx11TextureCube::CalcMemSize() {
    return m_core.CalcSizeCube(m_surfaces ? m_surfaces->m_sampleShift : 0);
}

// FUNCTION: KTGL 0x1402fe440
void KtDx11TextureCube::Destroy() {
    g_ktglDx11Device->DestroyTextureCube(this);
}

// FUNCTION: KTGL 0x1402fe460
uint32_t KtDx11TextureCube::Lock(void** outData, uint32_t arrayIdx, uint32_t mip, uint32_t face, int32_t accessMode) {
    *outData = NULL;
    if (!m_core.m_resource) {
        return 0;
    }
    uint32_t subRes = (arrayIdx * 6 + face) * m_core.m_mips + mip;
    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11Device* d3dDev = dev->d3dDevice;
    ID3D11DeviceContext* ctx = dev->immediateCtx;
    bool useLock = dev->useCtxLock;

    D3D11_TEXTURE2D_DESC srcDesc;
    static_cast<ID3D11Texture2D*>(m_core.m_resource)->GetDesc(&srcDesc);

    D3D11_TEXTURE2D_DESC stgDesc;
    memset(&stgDesc, 0, sizeof(stgDesc));
    uint32_t dim = (static_cast<uint16_t>(m_core.m_width >> mip) >= 1) ? static_cast<uint32_t>(m_core.m_width >> mip) : 1u;
    stgDesc.Width = dim;
    stgDesc.Height = dim;
    stgDesc.MipLevels = 1;
    stgDesc.ArraySize = 1;
    stgDesc.Format = srcDesc.Format;
    stgDesc.SampleDesc = srcDesc.SampleDesc;
    stgDesc.Usage = D3D11_USAGE_STAGING;
    stgDesc.BindFlags = 0;
    stgDesc.CPUAccessFlags = g_ktglStagingCpuAccessTable[accessMode];
    stgDesc.MiscFlags = 0;

    ID3D11Texture2D* stgTex;
    HRESULT hr = d3dDev->CreateTexture2D(&stgDesc, NULL, &stgTex);
    if (FAILED(hr)) {
        KtDx11ReportError(hr);
        return 0;
    }

    KtDx11LockCtx(useLock);
    if (accessMode != 3) {
        ctx->CopySubresourceRegion(stgTex, 0, 0, 0, 0, m_core.m_resource, subRes, NULL);
    }
    D3D11_MAPPED_SUBRESOURCE mapped;
    hr = ctx->Map(stgTex, 0, static_cast<D3D11_MAP>(g_ktglMapTypeTable[accessMode]), 0, &mapped);
    KtDx11UnlockCtx(useLock);
    if (FAILED(hr)) {
        KtDx11ReportError(hr);
        if (stgTex) {
            stgTex->Release();
        }
        return 0;
    }

    KtDx11StagingSlot* slot = &m_staging[subRes];
    slot->staging = stgTex;
    slot->accessMode = static_cast<uint32_t>(accessMode);
    *outData = mapped.pData;
    return mapped.RowPitch;
}

// FUNCTION: KTGL 0x1402fe7c0
uint32_t KtDx11TextureCube::LockSlice0(void** outData, uint32_t mip, uint32_t face, int32_t accessMode) {
    return Lock(outData, 0, mip, face, accessMode);
}

// FUNCTION: KTGL 0x1402fe810
void KtDx11TextureCube::Unlock(uint32_t arrayIdx, uint32_t mip, uint32_t face) {
    uint32_t subRes = (arrayIdx * 6 + face) * m_core.m_mips + mip;
    KtDx11StagingSlot* slot = &m_staging[subRes];
    if (!slot->staging) {
        return;
    }
    KtDx11Device* dev = g_ktglDx11Device;
    bool useLock = dev->useCtxLock;
    ID3D11DeviceContext* ctx = dev->immediateCtx;
    KtDx11LockCtx(useLock);
    ctx->Unmap(slot->staging, 0);
    if (slot->accessMode == 1 || slot->accessMode == 2 || slot->accessMode == 3) {
        ctx->CopySubresourceRegion(m_core.m_resource, subRes, 0, 0, 0, slot->staging, 0, NULL);
    }
    KtDx11UnlockCtx(useLock);
    if (slot->staging) {
        slot->staging->Release();
        slot->staging = NULL;
    }
}

struct KtDx11Pitch3D {
    uint32_t rowPitch;
    uint32_t depthPitch;
};

struct KtDx11BoxOrigin {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

// vtable 0x1405c0f08, size 0x70
class KtDx11Texture3D : public KtRefObject {
public:
    KtDx11TextureSubData m_core;                   // +0x10 (size 0x48 -> +0x58)
    KtDx11StagingSlot* m_staging;               // +0x58
    ID3D11UnorderedAccessView** m_uavArray;     // +0x60
    bool m_isDynamic;                           // +0x68
    uint8_t m_pad69[7];                         // +0x69

    KtDx11Texture3D(ID3D11Texture3D* tex, ID3D11ShaderResourceView* srv, ID3D11ShaderResourceView* srvSrgb,
                    ID3D11Resource* auxRes, uint32_t w, uint32_t h, uint32_t d, uint32_t fmt,
                    int32_t mips, uint32_t isSrgb, KtDx11StagingSlot* staging, bool isDynamic); // 0x1402fe970
    __declspec(noinline) virtual ~KtDx11Texture3D(); // 0x1402feac0, SDD 0x1402febd0
    virtual void Destroy();                     // 0x1402fec40

    uint64_t CalcMemSize();                     // 0x1402fec20
    KtDx11Pitch3D Lock(void** outData, int32_t mip, const KtDx11BoxOrigin* origin, int32_t accessMode); // 0x1402fec60
    void Unlock(int32_t mip);                   // 0x1402ff020
};
static_assert(sizeof(KtDx11Texture3D) == 0x70, "KtDx11Texture3D size");

// FUNCTION: KTGL 0x1402fe970
KtDx11Texture3D::KtDx11Texture3D(
    ID3D11Texture3D* tex, ID3D11ShaderResourceView* srv, ID3D11ShaderResourceView* srvSrgb,
    ID3D11Resource* auxRes, uint32_t w, uint32_t h, uint32_t d, uint32_t fmt,
    int32_t mips, uint32_t isSrgb, KtDx11StagingSlot* staging, bool isDynamic) {
    m_core.m_resource = tex;
    m_core.m_samplerRaw = 0;
    m_core.m_srv = srv;
    m_core.m_srvSrgb = srvSrgb;
    m_core.m_sampler0 = 0x1415 | ((mips > 1 ? 2 : 0) << 14);
    m_core.m_sampler2 = 0;
    m_core.m_unk28 = NULL;
    m_core.m_uav = NULL;
    m_core.m_unk41 = 0x7D;
    m_core.m_sampler1 = (m_core.m_sampler1 & 0xFFB0) | 0x30;
    m_core.m_width = static_cast<uint16_t>(w);
    m_core.m_height = static_cast<uint16_t>(h);
    m_core.m_depth = static_cast<uint16_t>(d);
    m_core.m_mips = static_cast<uint16_t>(mips);
    m_core.m_isSrgb = static_cast<uint16_t>(isSrgb);
    m_uavArray = NULL;
    m_core.m_fmt = static_cast<uint16_t>(fmt);
    m_core.m_type = 2;
    m_core.m_auxRes = auxRes;
    m_staging = staging;
    for (int32_t i = 0; i < mips; ++i) {
        i[m_staging].staging = NULL;
        i[m_staging].accessMode = 0;
    }
    m_isDynamic = isDynamic;
}

// FUNCTION: KTGL 0x1402feac0
KtDx11Texture3D::~KtDx11Texture3D() {
    uint32_t mips = m_core.m_mips;
    for (uint32_t i = 0; i < mips; ++i) {
        if (m_staging[i].staging) {
            m_staging[i].staging->Release();
            m_staging[i].staging = NULL;
        }
    }
    if (m_uavArray) {
        for (uint32_t i = 0; i < mips; ++i) {
            if (m_uavArray[i]) {
                m_uavArray[i]->Release();
                m_uavArray[i] = NULL;
            }
        }
    }
    m_core.ReleaseViews();
}

// FUNCTION: KTGL 0x1402fec20
uint64_t KtDx11Texture3D::CalcMemSize() {
    return m_core.CalcSize3D();
}

// FUNCTION: KTGL 0x1402fec40
void KtDx11Texture3D::Destroy() {
    g_ktglDx11Device->DestroyTexture3D(this);
}

// FUNCTION: KTGL 0x1402fec60
KtDx11Pitch3D KtDx11Texture3D::Lock(void** outData, int32_t mip, const KtDx11BoxOrigin* origin, int32_t accessMode) {
    *outData = NULL;
    KtDx11Pitch3D res = { 0, 0 };
    if (!m_core.m_resource) {
        return res;
    }
    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11Device* d3dDev = dev->d3dDevice;
    ID3D11DeviceContext* ctx = dev->immediateCtx;
    bool useLock = dev->useCtxLock;

    D3D11_TEXTURE3D_DESC srcDesc;
    static_cast<ID3D11Texture3D*>(m_core.m_resource)->GetDesc(&srcDesc);

    D3D11_TEXTURE3D_DESC stgDesc;
    memset(&stgDesc, 0, sizeof(stgDesc));
    stgDesc.Width = (static_cast<uint16_t>(m_core.m_width >> mip) >= 1) ? static_cast<uint32_t>(m_core.m_width >> mip) : 1u;
    stgDesc.Height = (static_cast<uint16_t>(m_core.m_height >> mip) >= 1) ? static_cast<uint32_t>(m_core.m_height >> mip) : 1u;
    stgDesc.Depth = (static_cast<uint16_t>(m_core.m_depth >> mip) >= 1) ? static_cast<uint32_t>(m_core.m_depth >> mip) : 1u;
    stgDesc.MipLevels = 1;
    stgDesc.Format = srcDesc.Format;
    stgDesc.Usage = D3D11_USAGE_STAGING;
    stgDesc.BindFlags = 0;
    stgDesc.CPUAccessFlags = g_ktglStagingCpuAccessTable[accessMode];
    stgDesc.MiscFlags = 0;

    ID3D11Texture3D* stgTex;
    HRESULT hr = d3dDev->CreateTexture3D(&stgDesc, NULL, &stgTex);
    if (FAILED(hr)) {
        KtDx11ReportError(hr);
        return res;
    }

    KtDx11LockCtx(useLock);
    if (accessMode != 3) {
        ctx->CopySubresourceRegion(stgTex, 0, 0, 0, 0, m_core.m_resource, static_cast<uint32_t>(mip), NULL);
    }
    D3D11_MAPPED_SUBRESOURCE mapped;
    hr = ctx->Map(stgTex, 0, static_cast<D3D11_MAP>(g_ktglMapTypeTable[accessMode]), 0, &mapped);
    KtDx11UnlockCtx(useLock);
    if (FAILED(hr)) {
        KtDx11ReportError(hr);
        if (stgTex) {
            stgTex->Release();
        }
        return res;
    }

    KtDx11StagingSlot* slot = &m_staging[mip];
    slot->staging = stgTex;
    slot->accessMode = static_cast<uint32_t>(accessMode);
    uint32_t bpp = g_ktglFmtBppTable[m_core.m_fmt];
    uint8_t* ptr = static_cast<uint8_t*>(mapped.pData)
        + (static_cast<uint64_t>(origin->x * bpp) >> 3)
        + static_cast<uint64_t>(origin->y * mapped.RowPitch)
        + static_cast<uint64_t>(origin->z * mapped.DepthPitch);
    *outData = ptr;
    res.rowPitch = mapped.RowPitch;
    res.depthPitch = mapped.DepthPitch;
    return res;
}

// FUNCTION: KTGL 0x1402ff020
void KtDx11Texture3D::Unlock(int32_t mip) {
    KtDx11StagingSlot* slot = &m_staging[mip];
    if (!slot->staging) {
        return;
    }
    KtDx11Device* dev = g_ktglDx11Device;
    bool useLock = dev->useCtxLock;
    ID3D11DeviceContext* ctx = dev->immediateCtx;
    KtDx11LockCtx(useLock);
    ctx->Unmap(slot->staging, 0);
    if (slot->accessMode == 1 || slot->accessMode == 2 || slot->accessMode == 3) {
        ctx->CopySubresourceRegion(m_core.m_resource, mip, 0, 0, 0, slot->staging, 0, NULL);
    }
    KtDx11UnlockCtx(useLock);
    if (slot->staging) {
        slot->staging->Release();
        slot->staging = NULL;
    }
}

// vtable 0x1405c0f30, size 0x40
class KtDx11ConstantBuffer : public KtRefObject {
public:
    uint64_t m_size;                            // +0x10
    ID3D11Buffer* m_buffer;                     // +0x18
    ID3D11Buffer* m_staging;                    // +0x20
    uint64_t m_lockOffset;                      // +0x28
    uint64_t m_lockSize;                        // +0x30
    uint32_t m_accessMode;                      // +0x38
    uint32_t m_pad3C;                           // +0x3C

    KtDx11ConstantBuffer(uint64_t size, ID3D11Buffer* buf); // 0x1402ff160
    virtual ~KtDx11ConstantBuffer();                // 0x1402ff1a0, SDD 0x1402ff210
    virtual void Destroy();                     // 0x1402ff2b0
};
static_assert(sizeof(KtDx11ConstantBuffer) == 0x40, "KtDx11ConstantBuffer size");

// FUNCTION: KTGL 0x1402ff160
KtDx11ConstantBuffer::KtDx11ConstantBuffer(uint64_t size, ID3D11Buffer* buf)
    : m_size(size), m_buffer(buf), m_staging(NULL), m_lockOffset(0), m_lockSize(0), m_accessMode(4) {
}

// FUNCTION: KTGL 0x1402ff1a0
KtDx11ConstantBuffer::~KtDx11ConstantBuffer() {
    if (m_buffer) {
        m_buffer->Release();
        m_buffer = NULL;
    }
    if (m_staging) {
        m_staging->Release();
        m_staging = NULL;
    }
}

// FUNCTION: KTGL 0x1402ff2b0
void KtDx11ConstantBuffer::Destroy() {
    g_ktglDx11Device->DestroyBufferBase(this);
}

// vtable 0x1405c0f58, size 0x60
class KtDx11Buffer : public KtRefObject {
public:
    uint64_t m_size;                            // +0x10
    ID3D11Buffer* m_buffer;                     // +0x18
    ID3D11ShaderResourceView* m_srv;            // +0x20
    ID3D11UnorderedAccessView* m_uav;           // +0x28
    ID3D11Buffer* m_staging;                    // +0x30
    uint64_t m_lockOffset;                      // +0x38
    uint64_t m_lockSize;                        // +0x40
    uint32_t m_accessMode;                      // +0x48
    uint32_t m_usageType;                       // +0x4C (2=dynamic, 3=staging)
    KtRefObject* m_owner;                       // +0x50
    bool m_flag58;                              // +0x58
    uint8_t m_pad59[7];                         // +0x59

    KtDx11Buffer(uint64_t size, uint32_t usageType, ID3D11Buffer* buf,
                 ID3D11ShaderResourceView* srv, ID3D11UnorderedAccessView* uav, bool flag58); // 0x1402ff310
    __declspec(noinline) virtual ~KtDx11Buffer(); // 0x1402ff380, SDD 0x1402ff440
    virtual void Destroy();                     // 0x1402ff4b0

    uint32_t LockAll(void** outData, int32_t accessMode); // 0x1402ff4d0
    __declspec(noinline) uint32_t LockRange(void** outData, int32_t accessMode, uint64_t offset, uint64_t size); // 0x1402ff4f0
    void Unlock();                              // 0x1402ff920
};
static_assert(sizeof(KtDx11Buffer) == 0x60, "KtDx11Buffer size");

// FUNCTION: KTGL 0x1402ff310
KtDx11Buffer::KtDx11Buffer(
    uint64_t size, uint32_t usageType, ID3D11Buffer* buf,
    ID3D11ShaderResourceView* srv, ID3D11UnorderedAccessView* uav, bool flag58)
    : m_size(size), m_srv(srv), m_uav(uav), m_flag58(flag58) {
    m_usageType = usageType;
    m_buffer = buf;
    m_staging = NULL;
    m_lockOffset = 0;
    m_lockSize = 0;
    m_accessMode = 0;
    m_owner = NULL;
}

// FUNCTION: KTGL 0x1402ff380
KtDx11Buffer::~KtDx11Buffer() {
    if (m_buffer) {
        m_buffer->Release();
        m_buffer = NULL;
    }
    if (m_srv) {
        m_srv->Release();
        m_srv = NULL;
    }
    if (m_uav) {
        m_uav->Release();
        m_uav = NULL;
    }
    if (m_staging) {
        m_staging->Release();
        m_staging = NULL;
    }
    if (m_owner) {
        m_owner->ReleaseNoRet();
        m_owner = NULL;
    }
}

// FUNCTION: KTGL 0x1402ff4b0
void KtDx11Buffer::Destroy() {
    g_ktglDx11Device->DestroyBuffer(this);
}

// FUNCTION: KTGL 0x1402ff4d0
uint32_t KtDx11Buffer::LockAll(void** outData, int32_t accessMode) {
    return LockRange(outData, accessMode, 0, m_size);
}

// FUNCTION: KTGL 0x1402ff4f0
uint32_t KtDx11Buffer::LockRange(void** outData, int32_t accessMode, uint64_t offset, uint64_t size) {
    if (size == 0) {
        if (offset == 0) {
            size = m_size;
        }
        if (size == 0) {
            return 0;
        }
    }
    *outData = NULL;
    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11Device* d3dDev = dev->d3dDevice;
    ID3D11DeviceContext* ctx = dev->immediateCtx;
    bool useLock = dev->useCtxLock;

    bool fullRange = (offset == 0 && size == m_size);
    bool fullDiscard = (fullRange && accessMode == 3);

    if (m_usageType == 2 && fullDiscard) {
        D3D11_MAPPED_SUBRESOURCE mapped;
        KtDx11LockCtx(useLock);
        HRESULT hr = ctx->Map(m_buffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped);
        KtDx11UnlockCtx(useLock);
        if (FAILED(hr)) {
            KtDx11ReportError(hr);
            return 0;
        }
        *outData = mapped.pData;
        m_accessMode = static_cast<uint32_t>(accessMode);
        m_lockOffset = offset;
        m_lockSize = size;
        return static_cast<uint32_t>(size);
    }
    if (m_usageType == 3 && fullRange) {
        D3D11_MAPPED_SUBRESOURCE mapped;
        D3D11_MAP mapType = static_cast<D3D11_MAP>(g_ktglMapTypeTable[accessMode]);
        KtDx11LockCtx(useLock);
        HRESULT hr = ctx->Map(m_buffer, 0, mapType, 0, &mapped);
        KtDx11UnlockCtx(useLock);
        if (FAILED(hr)) {
            KtDx11ReportError(hr);
            return 0;
        }
        *outData = mapped.pData;
        m_accessMode = static_cast<uint32_t>(accessMode);
        m_lockOffset = offset;
        m_lockSize = size;
        return static_cast<uint32_t>(size);
    }

    D3D11_BUFFER_DESC stgDesc;
    memset(&stgDesc, 0, sizeof(stgDesc));
    stgDesc.ByteWidth = static_cast<UINT>(m_size);
    stgDesc.Usage = D3D11_USAGE_STAGING;
    stgDesc.BindFlags = 0;
    stgDesc.CPUAccessFlags = g_ktglStagingCpuAccessTable[accessMode];
    stgDesc.MiscFlags = 0;
    stgDesc.StructureByteStride = 0;

    HRESULT hr = d3dDev->CreateBuffer(&stgDesc, NULL, &m_staging);
    if (FAILED(hr)) {
        KtDx11ReportError(hr);
        return 0;
    }

    KtDx11LockCtx(useLock);
    if (!fullDiscard) {
        ctx->CopyResource(m_staging, m_buffer);
    }
    D3D11_MAPPED_SUBRESOURCE mapped;
    hr = ctx->Map(m_staging, 0, static_cast<D3D11_MAP>(g_ktglMapTypeTable[accessMode]), 0, &mapped);
    KtDx11UnlockCtx(useLock);
    if (FAILED(hr)) {
        KtDx11ReportError(hr);
        if (m_staging) {
            m_staging->Release();
            m_staging = NULL;
        }
        return 0;
    }

    *outData = static_cast<uint8_t*>(mapped.pData) + offset;
    m_accessMode = static_cast<uint32_t>(accessMode);
    m_lockOffset = offset;
    m_lockSize = size;
    return static_cast<uint32_t>(size);
}

// FUNCTION: KTGL 0x1402ff920
void KtDx11Buffer::Unlock() {
    if (m_lockSize == 0) {
        return;
    }
    KtDx11Device* dev = g_ktglDx11Device;
    ID3D11DeviceContext* ctx = dev->immediateCtx;
    bool useLock = dev->useCtxLock;

    if (m_staging) {
        KtDx11LockCtx(useLock);
        ctx->Unmap(m_staging, 0);
        if (m_accessMode == 1 || m_accessMode == 2 || m_accessMode == 3) {
            D3D11_BOX box;
            box.left = static_cast<UINT>(m_lockOffset);
            box.top = 0;
            box.front = 0;
            box.right = static_cast<UINT>(m_lockOffset + m_lockSize);
            box.bottom = 1;
            box.back = 1;
            ctx->CopySubresourceRegion(m_buffer, 0, static_cast<UINT>(m_lockOffset), 0, 0, m_staging, 0, &box);
        }
        KtDx11UnlockCtx(useLock);
        if (m_staging) {
            m_staging->Release();
            m_staging = NULL;
        }
    } else {
        KtDx11LockCtx(useLock);
        ctx->Unmap(m_buffer, 0);
        KtDx11UnlockCtx(useLock);
    }
    m_lockOffset = 0;
    m_lockSize = 0;
}

// FUNCTION: KTGL 0x140301c10
void KtDx11TextureSubData::SetSrgbMode(KtDx11Device* dev, uint32_t srgb) {
    if (m_isSrgb == srgb) {
        return;
    }
    if ((dev->featureFlags & 1) == 0) {
        ID3D11ShaderResourceView* curSrv = *((m_isSrgb == 1) ? &m_srvSrgb : &m_srv);
        if (!curSrv) {
            return;
        }
        D3D11_SHADER_RESOURCE_VIEW_DESC desc;
        curSrv->GetDesc(&desc);
        uint32_t fmt = m_fmt;
        uint32_t mips = m_mips;
        ID3D11ShaderResourceView* newSrv = NULL;
        switch (desc.ViewDimension) {
        case D3D_SRV_DIMENSION_TEXTURE2D:
            newSrv = dev->CreateSrv2D(m_resource, fmt, srgb, mips, false);
            break;
        case D3D_SRV_DIMENSION_TEXTURE2DARRAY:
            newSrv = dev->CreateSrv2D(m_resource, fmt, srgb, mips, true);
            break;
        case D3D_SRV_DIMENSION_TEXTURE3D:
            newSrv = dev->CreateSrv3D(m_resource, fmt, srgb, mips);
            break;
        case D3D_SRV_DIMENSION_TEXTURECUBE:
            newSrv = dev->CreateSrvCube(m_resource, fmt, srgb, mips, false);
            break;
        case D3D_SRV_DIMENSION_TEXTURECUBEARRAY:
            newSrv = dev->CreateSrvCube(m_resource, fmt, srgb, mips, true);
            break;
        default:
            return;
        }
        if (!newSrv) {
            return;
        }
        if (srgb == 1) {
            if (m_srvSrgb) {
                m_srvSrgb->Release();
                m_srvSrgb = NULL;
            }
            m_srvSrgb = newSrv;
        } else {
            if (m_srv) {
                m_srv->Release();
                m_srv = NULL;
            }
            m_srv = newSrv;
        }
    }
    m_isSrgb = srgb;
    if (m_uav) {
        m_uav->Release();
        m_uav = NULL;
    }
    m_unk41 = 0x7D;
}

// ============================================================================
// Section C: KTGL HUD (`0x1402ffb80 .. 0x140301b00`, `0x140301de0`)
// ============================================================================

struct KtHudRenderCtx;
class KtHudManager;
class KtHudItem;
struct KtHudCanvas;

struct KtHudRectI {
    int32_t x0, y0, x1, y1;
};

struct KtHudRectF {
    float u0, v0, u1, v1;
};

struct KtHudColor {
    uint8_t r, g, b, a;
    KtHudColor() {}
    KtHudColor(uint8_t rr, uint8_t gg, uint8_t bb, uint8_t aa) : r(rr), g(gg), b(bb), a(aa) {}
};

struct KtHudRenderCtx {
    uint8_t pad_00[0xC0];                       // +0x00
    uint64_t m_blendArg;                        // +0xC0
    uint8_t pad_C8[0x74];                       // +0xC8
    float m_depth;                              // +0x13C
    uint8_t pad_140[0xA4];                      // +0x140
    uint32_t m_blendMode;                       // +0x1E4
    uint8_t pad_1E8[0x2970];                    // +0x1E8
    uint32_t* m_cmdPtr;                         // +0x2B58
    uint8_t pad_2B60[0x360];                    // +0x2B60
    KtAllocator* m_alloc;                       // +0x2EC0
    uint8_t pad_2EC8[0x1D0];                    // +0x2EC8
    float m_fps;                                // +0x3098

    __forceinline void SetTexture(uint32_t slot, uint32_t idx, KtDx11TextureSubData* tex) {
        reinterpret_cast<KtDx11CmdContext*>(this)->SetTextureCmd(static_cast<int32_t>(slot), static_cast<int32_t>(idx), tex);
    }
    __forceinline void DrawQuad(const KtHudRectI* pos, const KtHudRectF* uv, KtHudColor color, float depth) {
        KtColor c;
        memcpy(&c, &color, sizeof(c));
        reinterpret_cast<KtDx11CmdContext*>(this)->DrawQuadI(&pos->x0, &uv->u0, c, depth);
    }
    __forceinline void DrawLine(float x0, float y0, float x1, float y1, KtHudColor color, float depth) {
        KtColor c;
        memcpy(&c, &color, sizeof(c));
        reinterpret_cast<KtDx11CmdContext*>(this)->DrawLine(x0, y0, x1, y1, c, depth);
    }
    __forceinline void SetHudOwner(KtHudManager* mgr) {
        reinterpret_cast<KtDx11Device*>(this)->SetDefaultTexture(reinterpret_cast<KtSyncRefObject*>(mgr));
    }
    void* Alloc48();                                                                            // 0x140301b00
};
static_assert(offsetof(KtHudRenderCtx, m_blendArg) == 0xC0, "KtHudRenderCtx::m_blendArg");
static_assert(offsetof(KtHudRenderCtx, m_depth) == 0x13C, "KtHudRenderCtx::m_depth");
static_assert(offsetof(KtHudRenderCtx, m_blendMode) == 0x1E4, "KtHudRenderCtx::m_blendMode");
static_assert(offsetof(KtHudRenderCtx, m_cmdPtr) == 0x2B58, "KtHudRenderCtx::m_cmdPtr");
static_assert(offsetof(KtHudRenderCtx, m_alloc) == 0x2EC0, "KtHudRenderCtx::m_alloc");
static_assert(offsetof(KtHudRenderCtx, m_fps) == 0x3098, "KtHudRenderCtx::m_fps");

struct KtHudMouseState {
    uint8_t pad_00[0x8C];                       // +0x00
    int32_t posX;                               // +0x8C
    int32_t posY;                               // +0x90
};

struct KtHudKeyEventBuf {
    uint32_t unk00[3];                          // +0x00
    uint32_t count;                             // +0x0C
    uint16_t keys[62];                          // +0x10 (size 0x7C -> +0x8C)
    uint16_t chars[62];                         // +0x8C
};
static_assert(offsetof(KtHudKeyEventBuf, count) == 0x0C, "KtHudKeyEventBuf::count");
static_assert(offsetof(KtHudKeyEventBuf, keys) == 0x10, "KtHudKeyEventBuf::keys");
static_assert(offsetof(KtHudKeyEventBuf, chars) == 0x8C, "KtHudKeyEventBuf::chars");

struct KtHudKeyboard : public KtSyncRefObject {
    uint8_t pad_10[0x38];                       // +0x10
    KtHudKeyEventBuf m_buf;                     // +0x48 (flags @ +0x4C = m_buf.unk00[1])
};
static_assert(offsetof(KtHudKeyboard, m_buf) == 0x48, "KtHudKeyboard::m_buf");

struct KtHudPad : public KtSyncRefObject {
    uint8_t pad_10[0x40];                       // +0x10
    uint32_t m_flags50;                         // +0x50
    uint32_t m_connected54;                     // +0x54
    uint8_t pad_58[0x105];                      // +0x58
    uint8_t m_btnPrev;                          // +0x15D
    uint8_t pad_15E[0x0B];                      // +0x15E
    uint8_t m_btnNext;                          // +0x169
    uint8_t pad_16A[0x28];                      // +0x16A
    uint8_t m_btnToggle;                        // +0x192
};
static_assert(offsetof(KtHudPad, m_flags50) == 0x50, "KtHudPad::m_flags50");
static_assert(offsetof(KtHudPad, m_btnPrev) == 0x15D, "KtHudPad::m_btnPrev");
static_assert(offsetof(KtHudPad, m_btnNext) == 0x169, "KtHudPad::m_btnNext");
static_assert(offsetof(KtHudPad, m_btnToggle) == 0x192, "KtHudPad::m_btnToggle");

// GLOBAL: KTGL 0x1442ce560
KtHudManager* g_ktglHud = NULL;

// GLOBAL: KTGL 0x1442ce569
uint8_t g_ktglHudBlinkCounter = 0;

// vtable 0x1405c0f80, size 0x20
class KtHudItem : public KtSyncRefObject {
public:
    KtHudItem* m_next;                          // +0x10
    void (*m_drawFunc)(KtHudItem*, KtHudCanvas*, KtHudPad*, KtSyncRefObject*, KtHudKeyboard*); // +0x18

    KtHudItem();                                // 0x1402ffb80
    virtual ~KtHudItem();                       // 0x1402ffbf0, SDD 0x1402ffca0
    virtual void Destroy() = 0;                 // +0x18
    virtual const char* GetName() = 0;          // +0x20
    virtual KtHudRenderCtx* GetRenderCtx() = 0; // +0x28
    virtual bool WantKeyboard();                // +0x30 (0x1403006e0)
    virtual bool WantPad();                     // +0x38 (0x1403006c0)
    virtual bool WantMouse();                   // +0x40 (0x1403006d0)
};
static_assert(sizeof(KtHudItem) == 0x20, "KtHudItem size");

// vtable 0x1405c0fd8, size 0x58
class KtHudManager : public KtSyncRefObject {
public:
    KtAllocator* m_alloc;                       // +0x10
    KtHudItem* m_itemList;                      // +0x18
    KtHudItem* m_activeItem;                    // +0x20
    uint16_t m_itemCount;                       // +0x28
    bool m_enabled;                             // +0x2A
    uint8_t m_pad2B[5];                         // +0x2B
    KtHudPad* m_pad;                            // +0x30
    KtSyncRefObject* m_mouse;                   // +0x38
    KtHudKeyboard* m_keyboard;                  // +0x40
    KtHudRenderCtx* m_renderCtx;                // +0x48
    void (*m_drawCallback)(KtHudManager*, KtHudCanvas*, KtHudPad*, KtSyncRefObject*, KtHudKeyboard*); // +0x50

    KtHudManager(KtAllocator* alloc) : m_alloc(alloc), m_drawCallback(&KtHudManager::DefaultDrawCallback) {}
    virtual ~KtHudManager() {}                  // SDD 0x1402ffc40 (65B)
    virtual void Destroy();                     // 0x1403004e0

    __declspec(noinline) void RegisterItem(KtHudItem* item);     // 0x1402ffd10
    static KtHudManager* Create(KtAllocator* alloc);             // 0x1402ffdf0
    __declspec(noinline) void DestroyImpl();                     // 0x1402fff20
    void SetEnabled(bool enabled);                               // 0x140300100
    void SelectItem(KtHudItem* item);                            // 0x140300160
    KtHudItem* GetActiveItem();                                  // 0x140300240
    KtHudRenderCtx* GetRenderCtx();                              // 0x140300290
    KtHudPad* GetPad();                                          // 0x1403002f0
    KtSyncRefObject* GetMouse();                                 // 0x140300340
    KtHudKeyboard* GetKeyboard();                                // 0x140300390
    bool IsEnabled();                                            // 0x1403004f0
    bool WantPad();                                              // 0x140300540
    bool WantMouse();                                            // 0x1403005c0
    bool WantKeyboard();                                         // 0x140300640
    void UpdateAndDraw(KtHudCanvas* canvas);                     // 0x140300710
    void SetRenderCtx(KtHudRenderCtx* ctx);                      // 0x1403011b0
    void SetPad(KtHudPad* pad);                                  // 0x140301240
    void SetMouse(KtSyncRefObject* mouse);                       // 0x140301350
    void SetKeyboard(KtHudKeyboard* kb);                         // 0x140301460
    __declspec(noinline) void UnregisterItem(KtHudItem* item);   // 0x1403015d0
    static void DefaultDrawCallback(KtHudManager* mgr, KtHudCanvas* canvas,
                                    KtHudPad* pad, KtSyncRefObject* mouse, KtHudKeyboard* kb); // 0x140301de0
};
static_assert(sizeof(KtHudManager) == 0x58, "KtHudManager size");
static_assert(offsetof(KtHudManager, m_itemCount) == 0x28, "KtHudManager::m_itemCount");
static_assert(offsetof(KtHudManager, m_drawCallback) == 0x50, "KtHudManager::m_drawCallback");

struct KtHudCanvas {
    int32_t m_row;                              // +0x00
    int32_t m_col;                              // +0x04
    int32_t m_maxCols;                          // +0x08
    int32_t m_originX;                          // +0x0C
    int32_t m_originY;                          // +0x10
    int32_t m_charW;                            // +0x14
    int32_t m_charH;                            // +0x18
    float m_glyphU;                             // +0x1C
    float m_glyphV;                             // +0x20
    uint32_t m_unk24;                           // +0x24
    uint32_t m_unk28;                           // +0x28
    KtHudColor m_color;                         // +0x2C
    KtHudColor m_altColor;                      // +0x30
    uint32_t m_pad34;                           // +0x34
    KtDx11TextureGroup* m_fontTexArray;         // +0x38
    int32_t m_fontTexIdx;                       // +0x40
    uint32_t m_pad44;                           // +0x44
    KtHudRenderCtx* m_renderCtx;                // +0x48
    uint8_t m_pad50[0x18];                      // +0x50
    char* m_editBuf;                            // +0x68
    int32_t m_editCap;                          // +0x70
    int32_t m_editCursor;                       // +0x74
    int32_t m_editLen;                          // +0x78
    uint32_t m_pad7C;                           // +0x7C
    void* m_editUser;                           // +0x80
    void (*m_editSubmitCb)(const char*, int32_t, void*); // +0x88
    bool m_insertMode;                          // +0x90
    uint8_t m_submitOnEnter;                    // +0x91
    int8_t m_minChar;                           // +0x92
    int8_t m_maxChar;                           // +0x93

    __forceinline void BindFontTexture() {
        KtDx11TextureGroup* arr = m_fontTexArray;
        if (arr) {
            int32_t idx = m_fontTexIdx;
            KtDx11TextureSubData* tex = (idx >= 0 && idx < arr->m_count) ? arr->m_ptrs[idx] : NULL;
            m_renderCtx->SetTexture(4, 0, tex);
        }
    }

    __declspec(noinline) KtHudCanvas* PutChar(char ch);          // 0x1403007f0
    __declspec(noinline) KtHudCanvas* PutString(const char* s);  // 0x140300960
    KtHudCanvas* DrawMouseCursor(const KtHudMouseState* mouse);  // 0x140300a00
    KtHudCanvas* DrawEditBox();                                  // 0x140300b40
    __declspec(noinline) KtHudCanvas* Printf(const char* fmt, ...); // 0x140300f20
    __declspec(noinline) KtHudCanvas* PutLine(const char* s);    // 0x140301030
    __declspec(noinline) KtHudCanvas* SetColor(uint32_t color);  // 0x140301190
    __forceinline KtHudCanvas* SetColor(KtHudColor color) {
        uint32_t v;
        memcpy(&v, &color, sizeof(v));
        return SetColor(v);
    }
    KtHudCanvas* ProcessKeyboard(const KtHudKeyboard* kb);       // 0x140301690
};
static_assert(offsetof(KtHudCanvas, m_color) == 0x2C, "KtHudCanvas::m_color");
static_assert(offsetof(KtHudCanvas, m_renderCtx) == 0x48, "KtHudCanvas::m_renderCtx");
static_assert(offsetof(KtHudCanvas, m_editBuf) == 0x68, "KtHudCanvas::m_editBuf");
static_assert(offsetof(KtHudCanvas, m_minChar) == 0x92, "KtHudCanvas::m_minChar");

// FUNCTION: KTGL 0x1402ffb80
KtHudItem::KtHudItem() : m_drawFunc(NULL) {
    if (g_ktglHud) {
        g_ktglHud->RegisterItem(this);
    }
}

// FUNCTION: KTGL 0x1402ffbf0
KtHudItem::~KtHudItem() {
    if (g_ktglHud) {
        g_ktglHud->UnregisterItem(this);
    }
}

// FUNCTION: KTGL 0x1402ffd10
void KtHudManager::RegisterItem(KtHudItem* item) {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    KtHudItem** pp = &m_itemList;
    while (*pp != NULL) {
        if (*pp == item) {
            break;
        }
        pp = &(*pp)->m_next;
    }
    if (*pp == NULL) {
        *pp = item;
        item->m_next = NULL;
        ++m_itemCount;
    }
    if (m_activeItem == NULL) {
        m_activeItem = item;
    }
    LeaveCriticalSection(&ctx->refCountLock);
}

// FUNCTION: KTGL 0x1402ffdf0
KtHudManager* KtHudManager::Create(KtAllocator* alloc) {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    if (g_ktglHud == NULL) {
        if (alloc == NULL) {
            alloc = g_ktgl->defaultAllocator;
        }
        void* mem = alloc->Alloc2(sizeof(KtHudManager), KtAllocHint(5, NULL));
        if (mem != NULL) {
            KtHudManager* mgr = new (mem) KtHudManager(alloc);
            mgr->AddRefSyncInline();
            g_ktglHud = mgr;
        }
    }
    LeaveCriticalSection(&ctx->refCountLock);
    return g_ktglHud;
}

// FUNCTION: KTGL 0x1402fff20
void KtHudManager::DestroyImpl() {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    if (m_pad) {
        m_pad->ReleaseSyncInline();
        m_pad = NULL;
    }
    if (m_mouse) {
        m_mouse->ReleaseSyncInline();
        m_mouse = NULL;
    }
    if (m_keyboard) {
        m_keyboard->ReleaseSyncInline();
        m_keyboard = NULL;
    }
    KtHudItem* cur = m_itemList;
    while (cur != NULL) {
        KtHudItem* next = cur->m_next;
        cur->m_next = NULL;
        --m_itemCount;
        cur = next;
    }
    KtAllocator* alloc = m_alloc;
    g_ktglHud = NULL;
    delete this;
    alloc->Free(this);
    LeaveCriticalSection(&ctx->refCountLock);
}

// FUNCTION: KTGL 0x140300100
void KtHudManager::SetEnabled(bool enabled) {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    m_enabled = enabled;
    LeaveCriticalSection(&ctx->refCountLock);
}

// FUNCTION: KTGL 0x140300160
void KtHudManager::SelectItem(KtHudItem* item) {
    if (item != NULL) {
        KtglContext* ctx = g_ktgl;
        EnterCriticalSection(&ctx->refCountLock);
        RegisterItem(item);
        m_activeItem = item;
        LeaveCriticalSection(&ctx->refCountLock);
    }
}

// FUNCTION: KTGL 0x140300240
KtHudItem* KtHudManager::GetActiveItem() {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    KtHudItem* r = m_activeItem;
    LeaveCriticalSection(&ctx->refCountLock);
    return r;
}

// FUNCTION: KTGL 0x140300290
KtHudRenderCtx* KtHudManager::GetRenderCtx() {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    KtHudRenderCtx* r = m_renderCtx;
    LeaveCriticalSection(&ctx->refCountLock);
    return r;
}

// FUNCTION: KTGL 0x1403002f0
KtHudPad* KtHudManager::GetPad() {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    KtHudPad* r = m_pad;
    LeaveCriticalSection(&ctx->refCountLock);
    return r;
}

// FUNCTION: KTGL 0x140300340
KtSyncRefObject* KtHudManager::GetMouse() {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    KtSyncRefObject* r = m_mouse;
    LeaveCriticalSection(&ctx->refCountLock);
    return r;
}

// FUNCTION: KTGL 0x140300390
KtHudKeyboard* KtHudManager::GetKeyboard() {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    KtHudKeyboard* r = m_keyboard;
    LeaveCriticalSection(&ctx->refCountLock);
    return r;
}

// FUNCTION: KTGL 0x1403004e0
void KtHudManager::Destroy() {
    DestroyImpl();
}

// FUNCTION: KTGL 0x1403004f0
bool KtHudManager::IsEnabled() {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    bool r = m_enabled;
    LeaveCriticalSection(&ctx->refCountLock);
    return r;
}

// FUNCTION: KTGL 0x140300540
bool KtHudManager::WantPad() {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    bool r = false;
    if (m_enabled && m_activeItem && m_activeItem->m_drawFunc) {
        r = m_activeItem->WantPad();
    }
    LeaveCriticalSection(&ctx->refCountLock);
    return r;
}

// FUNCTION: KTGL 0x1403005c0
bool KtHudManager::WantMouse() {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    bool r = false;
    if (m_enabled && m_activeItem && m_activeItem->m_drawFunc) {
        r = m_activeItem->WantMouse();
    }
    LeaveCriticalSection(&ctx->refCountLock);
    return r;
}

// FUNCTION: KTGL 0x140300640
bool KtHudManager::WantKeyboard() {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    bool r = false;
    if (m_enabled && m_activeItem && m_activeItem->m_drawFunc) {
        r = m_activeItem->WantKeyboard();
    }
    LeaveCriticalSection(&ctx->refCountLock);
    return r;
}

// FUNCTION: KTGL 0x1403006c0
bool KtHudItem::WantPad() {
    return false;
}

// FUNCTION: KTGL 0x1403006d0
bool KtHudItem::WantMouse() {
    return false;
}

// FUNCTION: KTGL 0x1403006e0
bool KtHudItem::WantKeyboard() {
    return false;
}

// FUNCTION: KTGL 0x140300710
void KtHudManager::UpdateAndDraw(KtHudCanvas* canvas) {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    m_drawCallback(this, canvas, m_pad, m_mouse, m_keyboard);
    LeaveCriticalSection(&ctx->refCountLock);
}

// FUNCTION: KTGL 0x1403007f0
KtHudCanvas* KtHudCanvas::PutChar(char ch) {
    if (ch == '\n') {
        ++m_row;
        m_col = 0;
        return this;
    }
    if (m_col >= m_maxCols) {
        ++m_row;
        m_col = 0;
    }
    if (ch >= m_minChar && ch <= m_maxChar) {
        int32_t y0 = m_row * m_charH + m_originY;
        int32_t x0 = m_col * m_charW + m_originX;
        KtHudRectI pos;
        pos.y0 = y0;
        pos.y1 = y0 + m_charH;
        pos.x0 = x0;
        pos.x1 = x0 + m_charW;

        float v0 = static_cast<float>(ch >> 4) * m_glyphV;
        float u0 = static_cast<float>(ch & 0x0F) * m_glyphU;
        KtHudRectF uv;
        uv.v0 = v0;
        uv.u0 = u0;
        uv.v1 = v0 + m_glyphV;
        uv.u1 = u0 + m_glyphU;

        float depth = m_renderCtx->m_depth;
        m_renderCtx->DrawQuad(&pos, &uv,
            (static_cast<uint8_t>(ch - 0x20) <= 0x5E) ? m_color : m_altColor,
            depth);
    }
    ++m_col;
    return this;
}

// FUNCTION: KTGL 0x140300960
KtHudCanvas* KtHudCanvas::PutString(const char* s) {
    BindFontTexture();
    for (const char* p = s; *p != '\0'; ++p) {
        PutChar(*p);
    }
    return this;
}

// FUNCTION: KTGL 0x140300a00
KtHudCanvas* KtHudCanvas::DrawMouseCursor(const KtHudMouseState* mouse) {
    if (mouse != NULL) {
        BindFontTexture();
        int32_t y0 = mouse->posY;
        int32_t x0 = mouse->posX;
        KtHudRectI pos;
        pos.y0 = y0;
        pos.y1 = y0 + m_charH;
        pos.x0 = x0;
        pos.x1 = x0 + m_charW;

        KtHudRectF uv;
        uv.v0 = 7.0f * m_glyphV;
        uv.u0 = 15.0f * m_glyphU;
        uv.v1 = uv.v0 + m_glyphV;
        uv.u1 = uv.u0 + m_glyphU;

        m_renderCtx->DrawQuad(&pos, &uv, m_color, m_renderCtx->m_depth);
    }
    return this;
}

static __forceinline void KtHudSetFixedPs(KtHudRenderCtx* rctx, uint32_t mode, uint64_t arg) {
    if (rctx->m_blendMode != mode || rctx->m_blendArg != arg) {
        rctx->m_cmdPtr[0] = (mode << 16) | 0x46;
        uint32_t* p = rctx->m_cmdPtr;
        p[1] = static_cast<uint32_t>(arg);
        p[2] = static_cast<uint32_t>(arg >> 32);
        rctx->m_cmdPtr += 3;
        rctx->m_blendMode = mode;
        rctx->m_blendArg = arg;
    }
}

// FUNCTION: KTGL 0x140300b40
KtHudCanvas* KtHudCanvas::DrawEditBox() {
    if (m_editBuf == NULL) {
        return this;
    }
    BindFontTexture();
        for (int32_t i = 0; i < m_editCursor; ++i) {
            PutChar(m_editBuf[i]);
        }

        KtHudColor cursorCol = m_color;
        cursorCol.a = 0xFF;

        KtHudRenderCtx* rctx = m_renderCtx;
        g_ktglHudBlinkCounter += static_cast<uint8_t>(188u / static_cast<uint8_t>(rctx->m_fps));
        if (g_ktglHudBlinkCounter++ <= 100) {
            cursorCol.a = g_ktglHudBlinkCounter;
        }

        if (m_insertMode) {
            KtHudRectI pos;
            if (m_col >= m_maxCols) {
                pos.y0 = (m_row + 1) * m_charH + m_originY;
                pos.x0 = m_originX + m_charW;
            } else {
                pos.y0 = m_row * m_charH + m_originY;
                pos.x0 = m_col * m_charW + m_originX;
            }
            pos.y1 = pos.y0 + m_charH;
            pos.x1 = pos.x0 + m_charW;

        uint32_t savedMode = rctx->m_blendMode;
        uint64_t savedArg = rctx->m_blendArg;
        KtHudSetFixedPs(rctx, 0, savedArg);

        KtHudRectF dummyUv;
        m_renderCtx->DrawQuad(&pos, &dummyUv, cursorCol, m_renderCtx->m_depth);

        KtHudRenderCtx* rctx2 = m_renderCtx;
        KtHudSetFixedPs(rctx2, savedMode, rctx2->m_blendArg);

            if (m_editCursor < m_editLen) {
                KtHudColor savedColor = m_color;
                if (g_ktglHudBlinkCounter > 100) {
                    m_color.r = static_cast<uint8_t>(0xFF - cursorCol.r);
                    m_color.g = static_cast<uint8_t>(0xFF - cursorCol.g);
                    m_color.b = static_cast<uint8_t>(0xFF - cursorCol.b);
                }
                PutChar(m_editBuf[m_editCursor]);
                m_color = savedColor;
            }
        } else {
            int32_t x, y;
            if (m_col >= m_maxCols) {
                y = (m_row + 1) * m_charH + m_originY;
                x = m_originX + m_charW;
            } else {
                y = m_row * m_charH + m_originY;
                x = m_col * m_charW + m_originX;
            }
            rctx->DrawLine(static_cast<float>(x), static_cast<float>(y),
                           static_cast<float>(x), static_cast<float>(y + m_charH),
                           cursorCol, rctx->m_depth);
            if (m_editCursor < m_editLen) {
                PutChar(m_editBuf[m_editCursor]);
            }
        }

    for (int32_t i = m_editCursor + 1; i < m_editLen; ++i) {
        PutChar(m_editBuf[i]);
    }
    return this;
}

// FUNCTION: KTGL 0x140300f20
KtHudCanvas* KtHudCanvas::Printf(const char* fmt, ...) {
    char buf[0x400];
    va_list ap;
    va_start(ap, fmt);
    vsprintf_s(buf, sizeof(buf), fmt, ap);
    va_end(ap);
    BindFontTexture();
    for (const char* p = buf; *p != '\0'; ++p) {
        PutChar(*p);
    }
    return this;
}

// FUNCTION: KTGL 0x140301030
KtHudCanvas* KtHudCanvas::PutLine(const char* s) {
    PutString(s);
    ++m_row;
    m_col = 0;
    return this;
}

// FUNCTION: KTGL 0x140301190
KtHudCanvas* KtHudCanvas::SetColor(uint32_t color) {
    memcpy(&m_color, &color, sizeof(m_color));
    return this;
}

// FUNCTION: KTGL 0x1403011b0
void KtHudManager::SetRenderCtx(KtHudRenderCtx* rctx) {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    if (m_renderCtx != NULL) {
        m_renderCtx->SetHudOwner(NULL);
    }
    m_renderCtx = rctx;
    if (rctx != NULL) {
        rctx->SetHudOwner(this);
    }
    LeaveCriticalSection(&ctx->refCountLock);
}

// FUNCTION: KTGL 0x140301240
void KtHudManager::SetPad(KtHudPad* pad) {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    if (pad != NULL) {
        pad->AddRefSyncInline();
    }
    if (m_pad != NULL) {
        m_pad->ReleaseSyncInline();
    }
    m_pad = pad;
    LeaveCriticalSection(&ctx->refCountLock);
}

// FUNCTION: KTGL 0x140301350
void KtHudManager::SetMouse(KtSyncRefObject* mouse) {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    if (mouse != NULL) {
        mouse->AddRefSyncInline();
    }
    if (m_mouse != NULL) {
        m_mouse->ReleaseSyncInline();
    }
    m_mouse = mouse;
    LeaveCriticalSection(&ctx->refCountLock);
}

// FUNCTION: KTGL 0x140301460
void KtHudManager::SetKeyboard(KtHudKeyboard* kb) {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    if (kb != NULL) {
        kb->AddRefSyncInline();
    }
    if (m_keyboard != NULL) {
        m_keyboard->ReleaseSyncInline();
    }
    m_keyboard = kb;
    LeaveCriticalSection(&ctx->refCountLock);
}

// FUNCTION: KTGL 0x1403015d0
void KtHudManager::UnregisterItem(KtHudItem* item) {
    KtglContext* ctx = g_ktgl;
    EnterCriticalSection(&ctx->refCountLock);
    KtHudItem** pp = &m_itemList;
    while (*pp != NULL) {
        if (*pp == item) {
            *pp = item->m_next;
            if (m_activeItem == item) {
                m_activeItem = item->m_next ? item->m_next : m_itemList;
                m_enabled = false;
            }
            item->m_next = NULL;
            --m_itemCount;
            break;
        }
        pp = &(*pp)->m_next;
    }
    LeaveCriticalSection(&ctx->refCountLock);
}

// FUNCTION: KTGL 0x140301690
KtHudCanvas* KtHudCanvas::ProcessKeyboard(const KtHudKeyboard* kb) {
    if (m_editBuf != NULL && kb != NULL) {
        const KtHudKeyEventBuf* ev = &kb->m_buf;
        m_insertMode = ((ev->unk00[1] >> 5) & 1) != 0;
        int32_t overwrite = (!m_insertMode || m_editCursor == m_editLen) ? 1 : 0;
        uint32_t idx = 0;
        while (idx < ev->count) {
            char tmp[64];
            int32_t notOverwrite = overwrite ^ 1;
            int32_t tailLen = m_editLen;
            int32_t maxAdd = m_editCap - tailLen;
            int32_t lenDelta = 0;
            int32_t overwriteCount = 0;
            int32_t writeCount = 0;
            bool cont = true;

            while (idx < ev->count && cont) {
                uint16_t key = ev->keys[idx];
                if (((uint8_t)(~(key >> 15)) & 1) != 0) {
                    char ch = static_cast<char>(ev->chars[idx]);
                    if (static_cast<uint8_t>(ch - 0x20) <= 0x5E) {
                        if (lenDelta < maxAdd) {
                            tmp[writeCount] = ch;
                            lenDelta += overwrite;
                            overwriteCount += notOverwrite;
                            ++writeCount;
                        }
                    } else if (ch == '\n') {
                        if (lenDelta < maxAdd) {
                            tmp[writeCount] = ch;
                            ++lenDelta;
                            ++writeCount;
                            cont = false;
                        }
                    } else if (ch == '\b') {
                        if (writeCount > 0) {
                            --writeCount;
                        }
                        --lenDelta;
                    }
                } else {
                    switch (static_cast<uint8_t>(key)) {
                    case 0x4C: // Delete
                        if (m_editCursor < tailLen) {
                            ++m_editCursor;
                            --lenDelta;
                        }
                        break;
                    case 0x4F: // Right
                        if (m_editCursor < tailLen) {
                            ++m_editCursor;
                        }
                        break;
                    case 0x50: // Left
                        if (m_editCursor > 0) {
                            --m_editCursor;
                        }
                        break;
                    default:
                        break;
                    }
                }
                ++idx;
            }

            if (m_editCursor + lenDelta < 0) {
                lenDelta = -m_editCursor;
            }
            if (tailLen != m_editCursor) {
                int32_t rem = tailLen - m_editCursor;
                while (rem > 0) {
                    char moveBuf[0x400];
                    int32_t chunk = (rem >= 0x400) ? 0x400 : (rem <= 0 ? 0 : rem);
                    tailLen -= chunk;
                    char* src = m_editBuf + tailLen;
                    memmove(moveBuf, src, static_cast<size_t>(chunk));
                    memmove(src + lenDelta, moveBuf, static_cast<size_t>(chunk));
                    rem = tailLen - m_editCursor;
                }
            }
            if (writeCount > 0) {
                memmove(m_editBuf + m_editCursor, tmp, static_cast<size_t>(writeCount));
            }
            m_editLen += lenDelta;
            if (!overwrite) {
                m_editCursor += overwriteCount;
            }
            m_editCursor += lenDelta;

            if (m_editSubmitCb != NULL && m_submitOnEnter == 1 && !cont) {
                char* lineEnd = m_editBuf + m_editCursor - 1;
                char* p = lineEnd;
                while (--p >= m_editBuf && *p != '\n') {
                }
                m_editSubmitCb(p + 1, static_cast<int32_t>((m_editBuf - p) + m_editCursor - 2), m_editUser);
            }
        }
    }
    return this;
}

// FUNCTION: KTGL 0x140301b00
void* KtHudRenderCtx::Alloc48() {
    return m_alloc->Alloc2(0x48, KtAllocHint(5, NULL));
}

// FUNCTION: KTGL 0x140301de0
void KtHudManager::DefaultDrawCallback(
    KtHudManager* mgr, KtHudCanvas* canvas,
    KtHudPad* pad, KtSyncRefObject* mouse, KtHudKeyboard* kb) {
    bool navActive = false;
    if (pad != NULL && pad->m_connected54 != 0 && (pad->m_flags50 & 5) == 5) {
        navActive = true;
        if (pad->m_btnToggle == 1) {
            mgr->m_enabled = !mgr->m_enabled;
        }
        if (mgr->m_enabled && mgr->m_activeItem != NULL) {
            if (pad->m_btnNext == 1) {
                KtHudItem* next = mgr->m_activeItem->m_next;
                mgr->m_activeItem = next ? next : mgr->m_itemList;
            }
            if (pad->m_btnPrev == 1) {
                KtHudItem* cur = mgr->m_activeItem;
                KtHudItem* prev = cur;
                while (prev->m_next != NULL) {
                    prev = prev->m_next;
                }
                KtHudItem* scan = mgr->m_itemList;
                while (scan != cur) {
                    prev = scan;
                    scan = scan->m_next;
                }
                mgr->m_activeItem = prev;
            }
        }
    }

    bool canDraw = (mgr->m_enabled && mgr->m_activeItem != NULL
        && mgr->m_activeItem->m_drawFunc != NULL
        && mgr->m_activeItem->GetRenderCtx() == mgr->m_renderCtx);

    KtHudRenderCtx* rctx = mgr->m_renderCtx;
    if (rctx->m_blendMode != 4 || rctx->m_blendArg != 0) {
        rctx->m_cmdPtr[0] = 0x40046;
        *reinterpret_cast<uint64_t*>(rctx->m_cmdPtr + 1) = 0;
        rctx->m_cmdPtr += 3;
        rctx->m_blendMode = 4;
        rctx->m_blendArg = 0;
    }

    canvas->SetColor(KtHudColor(0x2F, 0xAF, 0x2F, 0xAF));
    canvas->PutString("-- KTGL HUD(");
    canvas->SetColor(KtHudColor(0xAF, 0xAF, 0x5F, 0xAF));
    canvas->Printf("%2d", mgr->m_itemCount);
    canvas->SetColor(KtHudColor(0x2F, 0xAF, 0x2F, 0xAF));
    canvas->PutString(")[");
    canvas->SetColor(KtHudColor(0xAF, 0xAF, 0x5F, 0xAF));

    if (!mgr->m_enabled) {
        canvas->PutString("DISABLE");
    } else if (canDraw) {
        canvas->Printf("%s", mgr->m_activeItem->GetName());
    } else if (mgr->m_activeItem != NULL) {
        const char* status = mgr->m_activeItem->m_drawFunc ? "OTHER" : "INVALID";
        canvas->Printf("%s(%s)", mgr->m_activeItem->GetName(), status);
    } else {
        canvas->PutString("NO_ENTRY");
    }

    canvas->SetColor(KtHudColor(0x2F, 0xAF, 0x2F, 0xAF));
    canvas->PutLine("] --");

    if (canDraw) {
        if (navActive) {
            mgr->m_activeItem->m_drawFunc(mgr->m_activeItem, canvas, NULL, NULL, NULL);
        } else {
            KtHudItem* item = mgr->m_activeItem;
            KtHudKeyboard* useKb = item->WantKeyboard() ? kb : NULL;
            KtSyncRefObject* useMouse = item->WantMouse() ? mouse : NULL;
            KtHudPad* usePad = item->WantPad() ? pad : NULL;
            item->m_drawFunc(mgr->m_activeItem, canvas, usePad, useMouse, useKb);
        }
    }
}
