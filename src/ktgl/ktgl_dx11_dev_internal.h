#pragma once

#include "ktgl_internal.h"
#include <d3d11.h>
#include <d3d11shader.h>
#include <d3dcompiler.h>
#include <dxgi.h>
#include <intrin.h>

// ============================================================================
// KTGL 2.7.6 DX11 Device & Shader Internal Declarations
// Shared strictly between ktgl_dx11_shader.cpp and ktgl_dx11_device.cpp
// ============================================================================

// 64-bit size_t view of KtAllocator (matches vtable of KtAllocator in ktgl_internal.h)
struct KtAllocator64 {
    virtual ~KtAllocator64() {}                                                                 // +0x00
    virtual void vfunc_08() = 0;                                                                // +0x08
    virtual void vfunc_10() = 0;                                                                // +0x10
    virtual void vfunc_18() = 0;                                                                // +0x18
    virtual void vfunc_20() = 0;                                                                // +0x20
    virtual void* Alloc(size_t size, const KtAllocHint& hint = KtAllocHint()) = 0;              // +0x28
    virtual void* Alloc2(size_t size, const KtAllocHint& hint = KtAllocHint()) = 0;             // +0x30
    virtual void vfunc_38() = 0;                                                                // +0x38
    virtual void* AllocAligned(size_t size, size_t align, const KtAllocHint& hint = KtAllocHint()) = 0; // +0x40
    virtual void* Realloc(void* ptr, size_t size, const KtAllocHint& hint = KtAllocHint()) = 0; // +0x48
    virtual void vfunc_50() = 0;                                                                // +0x50
    virtual void Free(void* ptr) = 0;                                                           // +0x58
    virtual void vfunc_60() = 0;                                                                // +0x60
    virtual void vfunc_68() = 0;                                                                // +0x68
    virtual void vfunc_70() = 0;                                                                // +0x70
    virtual void vfunc_78() = 0;                                                                // +0x78
    virtual bool IsValid() = 0;                                                                 // +0x80
};

__forceinline KtAllocator64* KtAsAlloc64(KtAllocator* a) {
    return reinterpret_cast<KtAllocator64*>(a);
}

// File reader view with Skip at +0x10
struct KtFileReaderDx11 {
    virtual ~KtFileReaderDx11() {}                                                              // +0x00
    virtual void vfunc_08() = 0;                                                                // +0x08
    virtual uint64_t Skip(uint64_t size) = 0;                                                   // +0x10
    virtual void vfunc_18() = 0;                                                                // +0x18
    virtual uint64_t Read(void* dst, uint32_t flags, uint64_t size) = 0;                        // +0x20
};

// G1T header structs (used by CreateTextureGroupFromG1T)
struct KtG1tFileHeader {
    uint32_t magic;             // +0x00
    uint32_t version;           // +0x04
    uint32_t fileSize;          // +0x08
    uint32_t headerSize;        // +0x0C
    int32_t  numTextures;       // +0x10
    uint32_t platform;          // +0x14
    uint32_t extraSize;         // +0x18
};
static_assert(sizeof(KtG1tFileHeader) == 0x1C, "KtG1tFileHeader size");

struct KtG1tTexHeader {
    uint32_t type      : 4;
    uint32_t mipCount  : 4;
    uint32_t format    : 8;
    uint32_t widthPow  : 4;
    uint32_t heightPow : 4;
    uint32_t unk24     : 4;
    uint32_t numChunks : 4;
    uint32_t extFlags;
};
static_assert(sizeof(KtG1tTexHeader) == 8, "KtG1tTexHeader size");

#pragma pack(push, 4)
struct KtG1tExtHeader {
    union {
        const void* p0;
        struct {
            uint32_t size;      // +0x00
            float    f4;        // +0x04
        };
    };
    union {
        uint32_t raw;
        struct {
            uint32_t lowFlags  : 4;
            uint32_t sliceCnt  : 12;
            uint32_t midFlags  : 8;
            uint32_t highFlags : 8;
        };
    } u8;                       // +0x08
    uint32_t width;             // +0x0C
    uint32_t height;            // +0x10
};
#pragma pack(pop)
static_assert(sizeof(KtG1tExtHeader) == 0x14, "KtG1tExtHeader size");

#pragma pack(push, 4)
struct KtG1tCubeExtHeader {
    union {
        const void* p0;
        struct {
            uint32_t size;
            float f4;
        };
    };
    uint32_t flags;
};
#pragma pack(pop)
static_assert(sizeof(KtG1tCubeExtHeader) == 0xC, "KtG1tCubeExtHeader size");

// Error callback interface at KtDx11Device + 0x2f40
struct KtDx11ErrorCallback {
    virtual void vfunc_00() = 0;                                                                // +0x00
    virtual void OnError(const HRESULT* pHr) = 0;                                               // +0x08
};

// ============================================================================
// KTGL DX11 Initialization & Display Parameter Structs
// ============================================================================

struct KtDx11CmdConfig {
    uint32_t field_00;          // +0x00 (0x400)
    uint32_t field_04;          // +0x04 (0x10)
    uint32_t field_08;          // +0x08 (0x400000)
    uint32_t field_0C;          // +0x0C (0x40000)
    uint32_t field_10;          // +0x10 (0x20)
    uint32_t field_14;          // +0x14 (0x80)
    uint32_t field_18;          // +0x18 (3)
    uint32_t field_1C;          // +0x1C (0x10000)
    uint32_t field_20;          // +0x20 (8)
    uint32_t field_24;          // +0x24 (0x400)
    uint8_t  field_28;          // +0x28 (0)
    uint8_t  field_29;          // +0x29 (0)
    uint8_t  field_2A;          // +0x2A (0)
    uint8_t  pad_2B;            // +0x2B
    uint32_t field_2C;          // +0x2C (0)

    __forceinline KtDx11CmdConfig()
        : field_00(0x400)
        , field_04(0x10)
        , field_08(0x400000)
        , field_0C(0x40000)
        , field_10(0x20)
        , field_14(0x80)
        , field_18(3)
        , field_1C(0x10000)
        , field_20(8)
        , field_24(0x400)
        , field_28(0)
        , field_29(0)
        , field_2A(0)
        , field_2C(0)
    {}
};
static_assert(sizeof(KtDx11CmdConfig) == 0x30, "KtDx11CmdConfig size");

struct KtDx11SynergisticParam {
    uint64_t field_00;          // +0x00 (0)
    uint32_t field_08;          // +0x08 (4)
    KtDx11CmdConfig cmdCfg;     // +0x0C (size 0x30 -> +0x3C)
    uint8_t  field_3C;          // +0x3C (1)
    uint8_t  field_3D;          // +0x3D (0)
    uint8_t  field_3E;          // +0x3E (0)
    uint8_t  pad_3F;            // +0x3F
    uint64_t field_40;          // +0x40 (0)
    uint32_t field_48;          // +0x48 (0)
    uint32_t field_4C[7];       // +0x4C..+0x67 (0x1C bytes memset 0)
    uint32_t field_68;          // +0x68 (0)
    uint32_t field_6C;          // +0x6C (0)
    uint32_t field_70;          // +0x70 (0)
    uint32_t pad_74;            // +0x74

    __forceinline KtDx11SynergisticParam() {
        field_00 = 0;
        field_08 = 4;
        field_3C = 1;
        field_3D = 0;
        field_3E = 0;
        field_40 = 0;
        field_48 = 0;
        memset(field_4C, 0, sizeof(field_4C));
        field_68 = 0;
        field_6C = 0;
        field_70 = 0;
    }
};
static_assert(sizeof(KtDx11SynergisticParam) == 0x78, "KtDx11SynergisticParam size");

struct KtDx11PresentParam {
    uint8_t  flag;              // +0x00
    uint8_t  pad_01[7];         // +0x01
    IDXGISwapChain* swapChain;  // +0x08
};
static_assert(sizeof(KtDx11PresentParam) == 0x10, "KtDx11PresentParam size");

// The init parameters are the game's SKtglWrapperInitParam: ktgl calls its out-of-line ctor (0x1400324e0, Base/App.cpp).
// KtDx11InitParam adds nothing; its implicit ctor inlines to that call, and the name stays for KtDx11CreateDevice.
struct SKtglWrapperInitParam {
    IDXGIAdapter* adapter;      // +0x00 (+0x2ec8)
    uint32_t createFlags;       // +0x08 (+0x2ed0)
    uint32_t maxDeferredCtx;    // +0x0C (0x20)
    uint32_t field_10;          // +0x10 (0x64)
    uint32_t field_14;          // +0x14 (0x64)
    uint32_t field_18;          // +0x18 (0x64)
    uint32_t field_1C;          // +0x1C (0x64)
    KtDx11Device* existingDev;  // +0x20
    KtAllocator64* tempAlloc;   // +0x28
    KtAllocator64* layoutAlloc; // +0x30
    uint32_t flags;             // +0x38
    uint32_t pad_3C;            // +0x3C
    HWND     hwnd;              // +0x40 (+0x2f08 in KtDx11Device)
    uint32_t wndFlags;          // +0x48 (+0x2f10 in KtDx11Device)
    uint8_t  useMtProtect;      // +0x4C (+0x2f14)
    uint8_t  pad_4D[3];         // +0x4D
    const D3D_FEATURE_LEVEL* featureLevels; // +0x50 (+0x2f18)
    uint32_t numFeatureLevels;  // +0x58 (+0x2f20)
    uint32_t pad_5C;            // +0x5C
    ID3D11Device* externalDev;  // +0x60 (+0x2f28)
    ID3D11DeviceContext* externalCtx; // +0x68 (+0x2f30)
    IDXGISwapChain* externalSwapChain; // +0x70 (+0x2f38)
    KtDx11ErrorCallback* errCb; // +0x78 (+0x2f40)
    KtDx11SynergisticParam syn; // +0x80 (size 0x78 -> +0xF8)
    KtDx11PresentParam present; // +0xF8 (size 0x10 -> +0x108)

    SKtglWrapperInitParam();    // 0x1400324e0 (Base/App.cpp)
};
struct KtDx11InitParam : SKtglWrapperInitParam {
    KtDx11InitParam() {}  // user-provided: a value-initialized member is not zero-filled first
};
static_assert(sizeof(KtDx11InitParam) == 0x108, "KtDx11InitParam size");
static_assert(offsetof(KtDx11InitParam, syn) == 0x80, "KtDx11InitParam::syn");
static_assert(offsetof(KtDx11InitParam, present) == 0xF8, "KtDx11InitParam::present");

struct KtDx11DisplayParam {
    uint32_t width;             // +0x00 (0x280)
    uint32_t height;            // +0x04 (0x1e0)
    uint32_t bufferCount;       // +0x08 (2)
    uint32_t field_0C;          // +0x0C (0)
    uint32_t field_10;          // +0x10 (5)
    uint32_t syncInterval;      // +0x14 (1)
    uint32_t field_18;          // +0x18 (9)
    uint32_t field_1C;          // +0x1C (0)
    uint32_t backWidth;         // +0x20 (0x280)
    uint32_t backHeight;        // +0x24 (0x1e0)
    uint32_t field_28;          // +0x28 (0)
    uint32_t field_2C;          // +0x2C (1)

    __forceinline KtDx11DisplayParam()
        : width(0x280), height(0x1e0), bufferCount(2), field_0C(0)
        , field_10(5), syncInterval(1), field_18(9), field_1C(0)
        , backWidth(0x280), backHeight(0x1e0), field_28(0), field_2C(1)
    {}
};
static_assert(sizeof(KtDx11DisplayParam) == 0x30, "KtDx11DisplayParam size");

// ============================================================================
// KTGL DX11 Shader & Resource Object Structures
// ============================================================================

struct KtDx11ShaderCbSlot {
    ID3D11Buffer* buffer;       // +0x00
    uint32_t size;              // +0x08
    uint32_t bindPoint;         // +0x0C
};
static_assert(sizeof(KtDx11ShaderCbSlot) == 0x10, "KtDx11ShaderCbSlot size");

// Shader parameter handle (bitfield union matching MSVC v140 codegen)
union KtShaderParamHandle {
    uint32_t raw;
    struct {
        uint32_t offset : 16;
        uint32_t count  : 12;
        uint32_t flags  : 4;
    };
};
static_assert(sizeof(KtShaderParamHandle) == 4, "KtShaderParamHandle size");

// Fence handle passed by value (struct to match ktgl_dx11_cmd_internal.h mangling)
struct KtFenceHandle {
    union {
        uint64_t raw;
        struct {
            uint64_t frameIdx   : 8;
            uint64_t slotIdx    : 8;
            uint64_t cmdListIdx : 15;
            uint64_t rest       : 33;
        };
    };
};
static_assert(sizeof(KtFenceHandle) == 8, "KtFenceHandle size");

struct KtDx11ContextCreateDesc;
struct KtDx11CmdInitDesc;
struct KtDx11Surface;
struct KtDx11StagingSlot;

struct KtColor {
    union {
        uint32_t rgba;
        struct {
            uint8_t r;
            uint8_t g;
            uint8_t b;
            uint8_t a;
        };
    };
    KtColor() {}
    KtColor(uint32_t c) : rgba(c) {}
};
static_assert(sizeof(KtColor) == 4, "KtColor size");

class KtDx11ShaderBase : public KtRefObject {
public:
    ID3D11ShaderReflection* m_reflection;   // +0x10
    uint32_t m_bytecodeSize;                // +0x18
    uint32_t m_numCbufs;                    // +0x1C
    KtDx11ShaderCbSlot* m_cbufs;            // +0x20

    KtDx11ShaderBase();                     // 0x1402fc040
    virtual ~KtDx11ShaderBase();
    virtual void Destroy();
    virtual uint32_t FindUniform(const char* name); // +0x20 (0x1402fc330)
    uint32_t FindUniformWithReserved(const char* name, const char* const* reserved, uint32_t reservedCount); // 0x1402fc1c0
    __forceinline uint32_t FindParam(const char* name, const char** aliases, uint32_t aliasCount) {
        return FindUniformWithReserved(name, aliases, aliasCount);
    }
    __forceinline uint32_t FindParamSimple(const char* name) {
        return KtDx11ShaderBase::FindUniform(name);
    }
};
static_assert(sizeof(KtDx11ShaderBase) == 0x28, "KtDx11ShaderBase size");

class KtDx11ComputeShader : public KtDx11ShaderBase {
public:
    ID3D11ComputeShader* m_d3dShader;       // +0x28

    KtDx11ComputeShader();                  // 0x1402fcac0
    virtual ~KtDx11ComputeShader();
};
static_assert(sizeof(KtDx11ComputeShader) == 0x30, "KtDx11ComputeShader size");

class KtDx11DomainShader : public KtDx11ShaderBase {
public:
    ID3D11DomainShader* m_d3dShader;        // +0x28
    KtShaderParamHandle m_clipPlaneHandle;  // +0x30
    uint32_t m_clipPlaneCount;              // +0x34

    KtDx11DomainShader();                   // 0x1402fc950
    virtual ~KtDx11DomainShader();
};
static_assert(sizeof(KtDx11DomainShader) == 0x38, "KtDx11DomainShader size");

class KtDx11GeometryShader : public KtDx11ShaderBase {
public:
    ID3D11GeometryShader* m_d3dShader;      // +0x28
    uint32_t m_pointSizeHandle;             // +0x30
    uint32_t m_pointScaleHandle;            // +0x34
    uint32_t m_pointSpriteHandle;           // +0x38
    KtShaderParamHandle m_clipPlaneHandle;  // +0x3C
    uint32_t m_clipPlaneCount;              // +0x40
    uint32_t m_pad44;                       // +0x44

    KtDx11GeometryShader();                 // 0x1402fc690
    virtual ~KtDx11GeometryShader();
};
static_assert(sizeof(KtDx11GeometryShader) == 0x48, "KtDx11GeometryShader size");

class KtDx11HullShader : public KtDx11ShaderBase {
public:
    ID3D11HullShader* m_d3dShader;          // +0x28
    uint32_t m_outputControlPoints;         // +0x30
    uint32_t m_pad34;                       // +0x34

    KtDx11HullShader();                     // 0x1402fc800
    virtual ~KtDx11HullShader();
};
static_assert(sizeof(KtDx11HullShader) == 0x38, "KtDx11HullShader size");

class KtDx11PixelShader : public KtDx11ShaderBase {
public:
    ID3D11PixelShader* m_d3dShader;         // +0x28
    KtShaderParamHandle m_alphaTestHandle;  // +0x30
    uint32_t m_pad34;                       // +0x34

    KtDx11PixelShader();                    // 0x1402fc520
    virtual ~KtDx11PixelShader();
};
static_assert(sizeof(KtDx11PixelShader) == 0x38, "KtDx11PixelShader size");

// Vertex element descriptor (8 bytes)
struct KtDx11VertexElem {
    int16_t stream;             // +0x00
    int16_t offset;             // +0x02
    int8_t  type;               // +0x04
    int8_t  method;             // +0x05
    int8_t  usage;              // +0x06
    int8_t  usageIndex;         // +0x07
};
static_assert(sizeof(KtDx11VertexElem) == 8, "KtDx11VertexElem size");

// Input signature parameter descriptor (8 bytes)
struct KtDx11InputParam {
    union {
        uint64_t raw;
        struct {
            uint8_t semantic;        // +0x00
            uint8_t semanticIdx;     // +0x01
            uint8_t systemValueType; // +0x02
            uint8_t registerIdx;     // +0x03
            uint8_t componentType;   // +0x04
            uint8_t mask;            // +0x05
            uint8_t readWriteMask;   // +0x06
            uint8_t pad_07;          // +0x07
        };
    };

    KtDx11InputParam();                                                 // 0x1402f9c20
    KtDx11InputParam(const D3D11_SIGNATURE_PARAMETER_DESC* desc);       // 0x1402f9ba0
    void Init(const D3D11_SIGNATURE_PARAMETER_DESC* desc);              // 0x1402fab30
};
static_assert(sizeof(KtDx11InputParam) == 8, "KtDx11InputParam size");

class KtDx11VertexShader;

class KtDx11VertexDecl : public KtSyncRefObject {
public:
    KtDx11VertexDecl* m_next;               // +0x10
    uint32_t m_hash;                        // +0x18
    uint32_t m_numStreams;                  // +0x1C
    uint8_t m_streamIds[32];                // +0x20
    uint32_t m_numElems;                    // +0x40
    KtDx11VertexElem m_elems[1];            // +0x44

    KtDx11VertexDecl(const KtDx11VertexElem* elems, uint32_t numElems, uint32_t hash); // 0x1402fac40
    virtual ~KtDx11VertexDecl() {}          // SDD 0x1402fad40
    virtual void Destroy();                 // 0x1402faed0
    static uint32_t CalcHash(const KtDx11VertexElem* elems, uint32_t numElems); // 0x1402fada0
    uint32_t CopyElements(KtDx11VertexElem* out); // 0x1402fae70
    static size_t CalcSize(uint32_t numElems); // 0x1402faef0
};
static_assert(sizeof(KtDx11VertexDecl) == 0x50, "KtDx11VertexDecl size");

struct KtDx11InputLayoutCache {
    KtDx11InputLayoutCache* m_next;         // +0x00
    KtDx11VertexDecl* m_decl;               // +0x08
    KtDx11InputParam* m_params;             // +0x10
    uint32_t m_numParams;                   // +0x18
    uint32_t m_pad1C;                       // +0x1C
    ID3D11InputLayout* m_layouts[1];        // +0x20

    KtDx11InputLayoutCache(KtDx11VertexDecl* decl, KtDx11InputParam* params, uint32_t numParams); // 0x1402f9c30
    ~KtDx11InputLayoutCache();              // 0x1402f9d90
    ID3D11InputLayout* CreateLayout(const uint32_t* stepRates, const KtDx11VertexShader* vs); // 0x1402f9fb0
    ID3D11InputLayout* GetOrCreateLayout(const uint32_t* stepRates, const KtDx11VertexShader* vs); // 0x1402fa520
};

class KtDx11InputSignature : public KtSyncRefObject {
public:
    KtDx11InputSignature* m_next;           // +0x10
    KtAllocator64* m_alloc;                 // +0x18
    KtDx11InputLayoutCache* m_cacheHead;    // +0x20
    uint32_t m_numParams;                   // +0x28
    uint32_t m_pad2C;                       // +0x2C
    KtDx11InputParam m_params[1];           // +0x30

    KtDx11InputSignature(uint32_t numParams, ID3D11ShaderReflection* refl, KtAllocator64* alloc); // 0x1402f9c90
    virtual ~KtDx11InputSignature();        // 0x1402f9e10 (SDD 0x1402f9f60)
    virtual void Destroy();                 // 0x1402fa990
    KtDx11InputLayoutCache* CreateCacheEntry(KtDx11VertexDecl* decl); // 0x1402fa2e0
    bool RemoveCacheEntry(KtDx11VertexDecl* decl); // 0x1402fa3e0
    ID3D11InputLayout* GetInputLayout(KtDx11VertexDecl* decl, const KtDx11VertexShader* vs, const uint32_t* stepRates, KtCriticalSectionObj* lock); // 0x1402fa8c0
    bool Matches(ID3D11ShaderReflection* refl); // 0x1402fa9b0
    static size_t CalcSize(uint32_t numParams); // 0x1402faba0
};
static_assert(sizeof(KtDx11InputSignature) == 0x38, "KtDx11InputSignature size");

class KtDx11VertexShader : public KtDx11ShaderBase {
public:
    ID3D11VertexShader* m_d3dShader;        // +0x28
    void* m_bytecode;                       // +0x30
    uint32_t m_bytecodeCopySize;            // +0x38
    uint32_t m_pad3C;                       // +0x3C
    KtDx11InputSignature* m_inputSig;       // +0x40
    KtShaderParamHandle m_clipPlaneHandle;  // +0x48
    uint32_t m_clipPlaneCount;              // +0x4C

    KtDx11VertexShader();                   // 0x1402fc360
    virtual ~KtDx11VertexShader();
};
static_assert(sizeof(KtDx11VertexShader) == 0x50, "KtDx11VertexShader size");

// Stream output element input descriptor (8 bytes per element)
struct KtSoDeclEntry {
    uint8_t stream;             // +0x00
    uint8_t semantic;           // +0x01
    uint8_t semanticIndex;      // +0x02
    uint8_t startComponent;     // +0x03
    uint8_t componentCount;     // +0x04
    uint8_t outputSlot;         // +0x05
    uint8_t pad_06[2];          // +0x06
};
static_assert(sizeof(KtSoDeclEntry) == 8, "KtSoDeclEntry size");

// Render Target / Surface object (size 0x268)
class KtDx11RenderTarget : public KtRefObject {
public:
    ID3D11Texture2D* m_tex;                 // +0x10
    ID3D11ShaderResourceView* m_srv;        // +0x18
    ID3D11RenderTargetView* m_rtv;          // +0x20
    ID3D11DepthStencilView* m_dsv;          // +0x28
    ID3D11UnorderedAccessView* m_uav;       // +0x30
    IUnknown* m_unk38;                      // +0x38
    uint8_t m_unk40;                        // +0x40
    uint8_t m_unk41;                        // +0x41
    uint8_t m_owned;                        // +0x42
    uint8_t pad_43;                         // +0x43
    uint32_t m_subresIdx;                   // +0x44
    uint32_t m_unk48;                       // +0x48 (ktFmt)
    uint32_t m_msaaMode;                    // +0x4C
    uint32_t m_width;                       // +0x50
    uint32_t m_height;                      // +0x54
    uint32_t m_sliceCount;                  // +0x58
    uint32_t m_arraySize;                   // +0x5C
    uint32_t m_unk60;                       // +0x60
    uint8_t m_block64[0x100];               // +0x64 (16 x 16B rects)
    uint8_t m_block164[0x100];              // +0x164 (16 x 16B rects)
    uint8_t pad_264[4];                     // +0x264

    KtDx11RenderTarget(ID3D11Texture2D* tex, void* view, uint32_t width, uint32_t height,
                       uint32_t format, uint32_t msaaMode, uint32_t unk60, uint32_t subresIdx,
                       bool owned, uint32_t sliceCount, uint32_t arraySize,
                       ID3D11ShaderResourceView* srv, ID3D11UnorderedAccessView* uav); // 0x1402f8ae0
    virtual ~KtDx11RenderTarget();          // 0x1402f8c00 (SDD 0x1402f8cd0)
    virtual void Destroy();                 // 0x1402f8d90
    uint64_t CalcMemSize();                 // 0x1402f8d20
    void* GetBlock164();                    // 0x1402f8d80
};
static_assert(sizeof(KtDx11RenderTarget) == 0x268, "KtDx11RenderTarget size");

// Buffer objects
class KtDx11VertexBuffer : public KtRefObject {
public:
    ID3D11Buffer* m_d3dBuf;                 // +0x10
    uint64_t m_byteSize;                    // +0x18
    uint32_t m_unk20;                       // +0x20
    uint32_t m_unk24;                       // +0x24
    uint8_t m_isDynamic;                    // +0x28
    uint8_t m_allowStreamOut;               // +0x29
    uint8_t pad_2A[2];                      // +0x2A
    uint32_t m_lockOffset;                  // +0x2C
    uint32_t m_lockSize;                    // +0x30
    uint32_t m_lockMode;                    // +0x34
    ID3D11Buffer* m_stagingBuf;             // +0x38

    KtDx11VertexBuffer(ID3D11Buffer* buf, uint64_t byteSize, bool isDynamic, bool allowStreamOut); // 0x1402fb8d0
    virtual ~KtDx11VertexBuffer();          // 0x1402fb920 (SDD 0x1402fb990)
    virtual void Destroy();                 // 0x1402fba30
    void LockAll(void** outPtr, int32_t mode); // 0x1402fba50
    void Lock(void** outPtr, int32_t mode, uint64_t offset, uint64_t size); // 0x1402fba70
    void Unlock();                          // 0x1402fbe50
};
static_assert(sizeof(KtDx11VertexBuffer) == 0x40, "KtDx11VertexBuffer size");

class KtDx11VertexBufferWrapper : public KtRefObject {
public:
    KtDx11VertexBuffer* m_vb;               // +0x10
    ID3D11Buffer* m_stagingBuf;             // +0x18
    uint32_t m_count;                       // +0x20
    uint32_t m_stride;                      // +0x24
    uint32_t m_usage;                       // +0x28
    uint32_t m_pad2C;                       // +0x2C
    uint8_t* m_mappedPtr;                   // +0x30
    uint32_t m_lockStart;                   // +0x38
    uint32_t m_lockCount;                   // +0x3C

    KtDx11VertexBufferWrapper(uint32_t stride, uint32_t count, uint32_t usage, KtDx11VertexBuffer* vb); // 0x1402f8db0
    virtual ~KtDx11VertexBufferWrapper();   // 0x1402f8e00 (SDD 0x1402f8e70)
    virtual void Destroy();                 // 0x1402f9420
    bool Lock(uint32_t startIdx);           // 0x1402f8f10
    void Unlock();                          // 0x1402f9210
    void WriteVertex(float x, float y, float u, float v, uint32_t color, float z); // 0x1402f9440
};
static_assert(sizeof(KtDx11VertexBufferWrapper) == 0x40, "KtDx11VertexBufferWrapper size");

class KtDx11Buffer : public KtRefObject {
public:
    uint64_t m_byteSize;                    // +0x10
    ID3D11Buffer* m_d3dBuf;                 // +0x18
    ID3D11ShaderResourceView* m_srv;        // +0x20
    ID3D11UnorderedAccessView* m_uav;       // +0x28
    uint8_t pad_30[0x1C];                   // +0x30
    uint32_t m_usage;                       // +0x4C
    KtDx11VertexBuffer* m_vb;               // +0x50
    uint8_t m_isAlias;                      // +0x58
    uint8_t pad_59[7];                      // +0x59

    KtDx11Buffer(uint64_t byteSize, uint32_t usage, ID3D11Buffer* buf,
                 ID3D11ShaderResourceView* srv, ID3D11UnorderedAccessView* uav, bool isAlias); // 0x1402ff310
    virtual ~KtDx11Buffer();
    virtual void Destroy();
};
static_assert(sizeof(KtDx11Buffer) == 0x60, "KtDx11Buffer size");

class KtDx11ConstantBuffer : public KtRefObject {
public:
    uint64_t m_byteSize;                    // +0x10
    ID3D11Buffer* m_d3dBuf;                 // +0x18
    void* m_unk20;                          // +0x20
    void* m_shadowData;                     // +0x28
    void* m_unk30;                          // +0x30
    uint32_t m_unk38;                       // +0x38
    uint32_t m_pad3C;                       // +0x3C

    KtDx11ConstantBuffer(uint64_t byteSize, ID3D11Buffer* buf); // 0x1402ff160
    virtual ~KtDx11ConstantBuffer();
    virtual void Destroy();
};
static_assert(sizeof(KtDx11ConstantBuffer) == 0x40, "KtDx11ConstantBuffer size");

class KtDx11IndexBuffer : public KtRefObject {
public:
    ID3D11Buffer* m_d3dBuf;                 // +0x10
    uint32_t m_dxgiFormat;                  // +0x18
    uint32_t m_count;                       // +0x1C
    uint32_t m_primType;                    // +0x20
    uint32_t m_minVertex;                   // +0x24
    uint32_t m_numVertices;                 // +0x28
    uint32_t m_lockOffset;                  // +0x2C
    uint32_t m_lockSize;                    // +0x30
    uint32_t m_lockMode;                    // +0x34
    ID3D11Buffer* m_stagingBuf;             // +0x38
    uint8_t m_isDynamic;                    // +0x40
    uint8_t pad_41[7];                      // +0x41

    KtDx11IndexBuffer(ID3D11Buffer* buf, uint64_t byteSize, int32_t fmtIdx, bool isDynamic); // 0x1402fafc0
    virtual ~KtDx11IndexBuffer();           // 0x1402fb030 (SDD 0x1402fb0a0)
    virtual void Destroy();                 // 0x1402fb150
    void LockAll(void** outPtr, int32_t mode); // 0x1402fb170
    void Lock(void** outPtr, int32_t mode, uint64_t offset, uint64_t size); // 0x1402fb1b0
    bool CalcIndexRange(uint32_t primType); // 0x1402fb5b0
    void Unlock();                          // 0x1402fb6e0
};
static_assert(sizeof(KtDx11IndexBuffer) == 0x48, "KtDx11IndexBuffer size");

// Texture objects
struct KtDx11TextureSubData {
    ID3D11Resource* res;                    // +0x00 (offset +0x10 in wrapper)
    ID3D11ShaderResourceView* srv0;         // +0x08 (+0x18)
    ID3D11ShaderResourceView* srv1;         // +0x10 (+0x20)
    ID3D11UnorderedAccessView* uav0;        // +0x18 (+0x28)
    ID3D11UnorderedAccessView* uav1;        // +0x20 (+0x30)
    void* unk28;                            // +0x28 (+0x38)
    uint16_t width;                         // +0x30 (+0x40)
    uint16_t height;                        // +0x32 (+0x42)
    uint16_t arraySize;                     // +0x34 (+0x44)
    union {
        uint16_t formatAndFlags;            // +0x36 (+0x46)
        struct {
            uint16_t bfFormat   : 7;        // bits 0..6
            uint16_t bfType     : 3;        // bits 7..9
            uint16_t bfMipCount : 5;        // bits 10..14
            uint16_t bfSrgb     : 1;        // bit 15
        };
    };
    union {
        uint8_t unk38[0x10];                // +0x38 (+0x48..+0x57)
        struct {
            uint16_t bfAddrU      : 2;      // +0x38 bits 0..1
            uint16_t bfAddrV      : 2;      // +0x38 bits 2..3
            uint16_t bfAddrW      : 2;      // +0x38 bits 4..5
            uint16_t bfMinLod     : 4;      // +0x38 bits 6..9
            uint16_t bfMagFilter  : 2;      // +0x38 bits 10..11
            uint16_t bfMinFilter  : 2;      // +0x38 bits 12..13
            uint16_t bfMipFilter  : 2;      // +0x38 bits 14..15
            uint16_t bfMaxAniso   : 3;      // +0x3A bits 0..2
            uint16_t bfCmpEnable  : 1;      // +0x3A bit 3
            uint16_t bfCmpFunc    : 3;      // +0x3A bits 4..6
            uint16_t bfPad3A      : 9;      // +0x3A bits 7..15
            float    bfMipLodBias;          // +0x3C
            uint8_t  bfDroppedMips;         // +0x40
            uint8_t  bfUnknown41;           // +0x41
            uint8_t  bfPad42[6];            // +0x42..+0x47
        };
    };

    uint64_t CalcMemSize();                 // 0x1402fcf80
};
static_assert(sizeof(KtDx11TextureSubData) == 0x48, "KtDx11TextureSubData size");

class KtDx11TextureCube : public KtRefObject {
public:
    KtDx11TextureSubData m_data;            // +0x10..+0x57
    KtDx11RenderTarget* m_rts;              // +0x58
    void* m_unk60;                          // +0x60
    uint8_t m_unk68;                        // +0x68
    uint8_t m_isClone;                      // +0x69
    uint8_t pad_6A[6];                      // +0x6A

    KtDx11TextureCube(ID3D11Texture2D* tex, ID3D11ShaderResourceView* srv0, ID3D11ShaderResourceView* srv1,
                      uint32_t size, uint32_t fmt, int32_t mips, uint32_t isSrgb,
                      KtDx11StagingSlot* staging, bool isDynamic, int32_t arraySize); // 0x1402fe130
    virtual ~KtDx11TextureCube();
    virtual void Destroy();
    uint64_t CalcMemSize();                 // 0x1402fe400
};
static_assert(sizeof(KtDx11TextureCube) == 0x70, "KtDx11TextureCube size");

class KtDx11Texture2D : public KtRefObject {
public:
    KtDx11TextureSubData m_data;            // +0x10..+0x57
    KtDx11RenderTarget* m_rts;              // +0x58
    ID3D11UnorderedAccessView** m_uavArray; // +0x60
    void* m_unk68;                          // +0x68
    uint8_t m_unk70;                        // +0x70
    uint8_t m_hasPerSliceRts;               // +0x71
    uint8_t m_isClone;                      // +0x72
    uint8_t pad_73[5];                      // +0x73

    KtDx11Texture2D(ID3D11Texture2D* tex, ID3D11ShaderResourceView* srv0, ID3D11ShaderResourceView* srv1,
                    ID3D11Resource* auxRes, uint32_t width, uint32_t height, uint32_t fmt, int32_t mips,
                    uint32_t isSrgb, KtDx11StagingSlot* staging, bool isDynamic, uint32_t arraySize); // 0x1402fd690
    virtual ~KtDx11Texture2D();
    virtual void Destroy();
    uint64_t CalcMemSize();                 // 0x1402fd9c0
};
static_assert(sizeof(KtDx11Texture2D) == 0x78, "KtDx11Texture2D size");

class KtDx11Texture3D : public KtRefObject {
public:
    KtDx11TextureSubData m_data;            // +0x10..+0x57
    void* m_unk58;                          // +0x58
    ID3D11UnorderedAccessView** m_uavArray; // +0x60
    uint8_t m_unk68;                        // +0x68
    uint8_t pad_69[7];                      // +0x69

    KtDx11Texture3D(ID3D11Texture3D* tex, ID3D11ShaderResourceView* srv0, ID3D11ShaderResourceView* srv1,
                    ID3D11Resource* auxRes, uint32_t width, uint32_t height, uint32_t depth,
                    uint32_t fmt, int32_t mips, uint32_t isSrgb, KtDx11StagingSlot* staging, bool isDynamic); // 0x1402fe970
    virtual ~KtDx11Texture3D();
    virtual void Destroy();
    uint64_t CalcMemSize();                 // 0x1402fec20
};
static_assert(sizeof(KtDx11Texture3D) == 0x70, "KtDx11Texture3D size");

class KtDx11TextureGroupData : public KtRefObject {
public:
    uint32_t m_count;                       // +0x10
    uint32_t m_pad14;                       // +0x14
    KtDx11TextureSubData m_entries[1];      // +0x18

    KtDx11TextureGroupData(int32_t count);  // 0x1402fcc60
    virtual ~KtDx11TextureGroupData();
    virtual void Destroy();
    static size_t CalcSize(int32_t count, uint32_t extraBytes); // 0x1402fd670
    void* GetExtraData();                   // 0x1402fd220
};

class KtDx11TextureGroup : public KtRefObject {
public:
    KtDx11TextureGroupData* m_data;         // +0x10
    uint64_t m_memSize;                     // +0x18
    uint32_t m_count;                       // +0x20
    uint32_t m_pad24;                       // +0x24
    KtDx11TextureSubData* m_ptrs[1];        // +0x28

    KtDx11TextureGroup(int32_t count, KtDx11TextureGroupData* data); // 0x1402fcc10
    virtual ~KtDx11TextureGroup();
    virtual void Destroy();
    void InitPointers();                    // 0x1402fd2a0
    static size_t CalcSize(int32_t count);  // 0x1402fd660
};

// State description keys
struct KtDx11BlendKey {
    uint32_t writeMasks;                    // +0x00 (4 bits x 8 RTs)
    uint32_t flagsAndRt0;                   // +0x04
    const uint32_t* extraRtBlend;           // +0x08 (7 dwords for RT1..RT7 when bit 30 set)
};

struct KtDx11DepthStencilKey {
    uint32_t depthAndMasks;                 // +0x00
    uint16_t frontFace;                     // +0x04
    uint16_t backFace;                      // +0x06
};

struct KtDx11RasterizerKey {
    uint32_t wireframe : 1;
    uint32_t cullMode : 2;
    uint32_t scissorEnable : 1;
    uint32_t multisampleEnable : 1;
    uint32_t antialiasedLineEnable : 1;
    int32_t  depthBias : 26;
    float    slopeScaledDepthBias;          // +0x04
};
static_assert(sizeof(KtDx11RasterizerKey) == 8, "KtDx11RasterizerKey size");

// Deferred release queue (0x20 bytes, allocated at end of KtDx11Device)
struct KtDeferredReleaseQueue {
    KtAllocator64* alloc;                   // +0x00
    uint64_t count;                         // +0x08
    uint64_t capacity;                      // +0x10
    void* data;                             // +0x18

    __forceinline KtDeferredReleaseQueue()
        : alloc(NULL), count(0), capacity(0), data(NULL)
    {}
};
static_assert(sizeof(KtDeferredReleaseQueue) == 0x20, "KtDeferredReleaseQueue size");

// GPU timestamp query ring entry (0x18 bytes)
struct KtGpuQueryEntry {
    ID3D11Query* beginQuery;                // +0x00
    ID3D11Query* endQuery;                  // +0x08
    ID3D11Query* disjointQuery;             // +0x10
};
static_assert(sizeof(KtGpuQueryEntry) == 0x18, "KtGpuQueryEntry size");

// Format callback types stored at KtDx11Device + 0x3350..0x3360
struct KtDx11FormatInfo {
    uint32_t texFmt;                        // +0x00
    uint32_t srvFmt0;                       // +0x04
    uint32_t srvFmt1;                       // +0x08
    uint32_t rtvFmt0;                       // +0x0C
    uint32_t rtvFmt1;                       // +0x10
    uint32_t uavFmt;                        // +0x14

    __forceinline KtDx11FormatInfo() {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(&texFmt), _mm_setzero_si128());
        rtvFmt1 = 0;
        uavFmt = 0;
    }
};
static_assert(sizeof(KtDx11FormatInfo) == 0x18, "KtDx11FormatInfo size");

struct KtDx11Tex2DCreateHookParam {
    ID3D11Device* device;                   // +0x00
    D3D11_TEXTURE2D_DESC desc;              // +0x08 (size 0x2C -> +0x34)
    uint32_t pad_34;                        // +0x34
    const D3D11_SUBRESOURCE_DATA* initData; // +0x38
};
static_assert(sizeof(KtDx11Tex2DCreateHookParam) == 0x40, "KtDx11Tex2DCreateHookParam size");

typedef int32_t (*KtDx11GetFormatInfoFn)(KtDx11FormatInfo* outInfo, const uint32_t* pKtFmt, void* user);
typedef int32_t (*KtDx11CheckFormatFn)(uint8_t* outFlag, const void* param, void* user);
typedef HRESULT (*KtDx11CreateTex2DFn)(ID3D11Texture2D** outTex, const KtDx11Tex2DCreateHookParam* param, void* user);

// ============================================================================
// KTGL DX11 Render Context & Device Class Hierarchy
// ============================================================================

struct KtFenceSlot {
    uint64_t* a;                            // +0x00
    uint64_t* b;                            // +0x08
    uint64_t  c;                            // +0x10
};
static_assert(sizeof(KtFenceSlot) == 0x18, "KtFenceSlot size");

struct KtCmdListEntry {
    uint32_t state;                         // +0x00
    uint32_t pad_04;                        // +0x04
    uint64_t fenceVal;                      // +0x08
};
static_assert(sizeof(KtCmdListEntry) == 0x10, "KtCmdListEntry size");

struct KtCmdListRing {
    KtCmdListEntry* entries;                // +0x00
    int32_t writeIdx;                       // +0x08
    int32_t readIdx;                        // +0x0C
};
static_assert(sizeof(KtCmdListRing) == 0x10, "KtCmdListRing size");

struct KtTimestampRing {
    ID3D11Query** queries;                  // +0x00
    uint8_t* flags;                         // +0x08
};
static_assert(sizeof(KtTimestampRing) == 0x10, "KtTimestampRing size");

// Base render context (vtable 0x1405bbd28, size 0x2b10)
class KtDx11ContextBase : public KtSyncRefObject {
public:
    ID3D11DeviceContext* m_d3dCtx;          // +0x10
    void* m_unk18;                          // +0x18
    KtDx11ContextBase* m_next;              // +0x20
    void* m_unk28;                          // +0x28
    KtCriticalSectionObj* m_lock;           // +0x30
    uint8_t pad_38[0x34];                   // +0x38
    uint32_t m_maxEventQueries;             // +0x6c
    uint8_t pad_70[0x05];                   // +0x70
    uint8_t m_useCmdBuf;                    // +0x75
    uint8_t pad_76[0x02];                   // +0x76
    uint32_t m_numPipeStats;                // +0x78
    uint8_t pad_7C[0x34];                   // +0x7c
    void* m_stateB0;                        // +0xb0
    uint8_t pad_B8[0x08];                   // +0xb8
    void* m_stateC0;                        // +0xc0
    uint8_t pad_C8[0x2C];                   // +0xc8
    uint32_t m_blendFuncs[8];               // +0xf4 (size 0x20 -> +0x114)
    uint8_t pad_114[0x1C];                  // +0x114
    uint32_t m_alphaTestFunc;               // +0x130
    uint32_t m_alphaTestRef;                // +0x134
    uint8_t pad_138[0x85];                  // +0x138
    uint8_t m_state1BD;                     // +0x1bd
    uint8_t m_unk1BE;                       // +0x1be
    uint8_t pad_1BF;                        // +0x1bf
    uint8_t m_unk1C0;                       // +0x1c0
    uint8_t pad_1C1[0x07];                  // +0x1c1
    uint8_t m_state1C8;                     // +0x1c8
    uint8_t pad_1C9[0x07];                  // +0x1c9
    uint8_t m_state1D0;                     // +0x1d0
    uint8_t pad_1D1[0x08];                  // +0x1d1
    uint8_t m_state1D9;                     // +0x1d9
    uint8_t pad_1DA;                        // +0x1da
    uint8_t m_state1DB;                     // +0x1db
    uint8_t pad_1DC[0x08];                  // +0x1dc
    uint32_t m_state1E4;                    // +0x1e4
    uint8_t pad_1E8[0x348];                 // +0x1e8
    void* m_boundTextures[6][128];          // +0x530 (size 0x1800 -> +0x1d30)
    uint64_t m_boundSamplers[6][16];        // +0x1d30 (size 0x300 -> +0x2030)
    uint8_t pad_2030[0x8A0];                // +0x2030
    uint32_t m_samplerCount;                // +0x28d0
    uint8_t pad_28D4[0x2C];                 // +0x28d4
    uint32_t m_rasterizerCount;             // +0x2900
    uint8_t pad_2904[0x2C];                 // +0x2904
    uint32_t m_blendCount;                  // +0x2930
    uint8_t pad_2934[0x3C];                 // +0x2934
    uint32_t m_depthStencilCount;           // +0x2970
    uint8_t pad_2974[0x5C];                 // +0x2974
    KtDx11PixelShader* m_gammaPS;           // +0x29d0
    uint8_t pad_29D8[0xC4];                 // +0x29d8
    uint32_t m_frameId;                     // +0x2a9c
    uint32_t m_numTimestamps;               // +0x2aa0
    uint32_t pad_2AA4;                      // +0x2aa4
    KtTimestampRing* m_tsRings;             // +0x2aa8
    uint64_t* m_tsResults;                  // +0x2ab0
    uint64_t m_tsFreq;                      // +0x2ab8
    KtTimestampRing* m_pipeRings;           // +0x2ac0
    D3D11_QUERY_DATA_PIPELINE_STATISTICS* m_pipeResults; // +0x2ac8
    uint8_t pad_2AD0[0x0C];                 // +0x2ad0
    uint32_t m_draw3DCount;                 // +0x2adc
    uint32_t m_draw2DCount;                 // +0x2ae0
    uint32_t m_dispatchCount;               // +0x2ae4
    uint8_t pad_2AE8[0x28];                 // +0x2ae8

    KtDx11ContextBase();                    // 0x1402ca690
    virtual ~KtDx11ContextBase();           // 0x1402cacd0
    virtual void Destroy();                 // 0x1402d6470
    virtual bool InitCreate(const KtDx11ContextCreateDesc* desc, void* a3, void* a4, void* a5); // +0x20 (0x1402d4dc0)
    virtual bool InitResources(const KtDx11CmdInitDesc* desc, KtDx11Device* dev, int32_t frameCount); // +0x28 (0x1402d7720)
    virtual void ShutdownContext();         // +0x30 (0x1402db580)
    virtual bool ResizeConstantBuffer(uint32_t stage, uint32_t slot, uint32_t oldSize, uint32_t newSize); // +0x38 (0x1402d3710)

    __forceinline bool InitContext(const void* param, KtAllocator64* alloc, KtCriticalSectionObj* lock, void* extraMem) {
        return InitCreate(reinterpret_cast<const KtDx11ContextCreateDesc*>(param), alloc, lock, extraMem);
    }
    __forceinline bool InitContext2(void* a2, KtDx11Device* dev, uint32_t a4) {
        return InitResources(reinterpret_cast<const KtDx11CmdInitDesc*>(a2), dev, static_cast<int32_t>(a4));
    }
};
static_assert(sizeof(KtDx11ContextBase) == 0x2b10, "KtDx11ContextBase size");
static_assert(offsetof(KtDx11ContextBase, m_lock) == 0x30, "m_lock");
static_assert(offsetof(KtDx11ContextBase, m_useCmdBuf) == 0x75, "m_useCmdBuf");
static_assert(offsetof(KtDx11ContextBase, m_boundTextures) == 0x530, "m_boundTextures");
static_assert(offsetof(KtDx11ContextBase, m_boundSamplers) == 0x1d30, "m_boundSamplers");
static_assert(offsetof(KtDx11ContextBase, m_frameId) == 0x2a9c, "m_frameId");

// Command-buffered context (vtable 0x1405bc220, size 0x2ec0)
class KtDx11CmdContext : public KtDx11ContextBase {
public:
    uint8_t pad_2B10[0x10];                 // +0x2b10
    uint32_t m_curBufIdx;                   // +0x2b20
    uint32_t pad_2B24;                      // +0x2b24
    KtDx11ContextBase* m_deferredContexts[1]; // +0x2b28
    uint32_t* m_fenceBufs[1];               // +0x2b30
    KtCmdListRing m_cmdListRings[1];        // +0x2b38
    uint32_t* m_cmdBufBase;                 // +0x2b48
    uint32_t* m_cmdBufEnd;                  // +0x2b50
    uint8_t* m_cmdBufCur;                   // +0x2b58
    uint32_t* m_cmdBufKick;                 // +0x2b60
    uint8_t pad_2B68[0x18];                 // +0x2b68
    void* m_boundTextureOwners[6][16];      // +0x2b80 (size 0x300 -> +0x2e80)
    KtFenceSlot* m_fenceSlots;              // +0x2e80
    uint32_t m_fenceEpoch;                  // +0x2e88
    uint32_t m_kickCountCur;                // +0x2e8c
    uint32_t m_kickCountPrev;               // +0x2e90
    uint32_t m_wrapCountCur;                // +0x2e94
    uint32_t m_wrapCountPrev;               // +0x2e98
    uint32_t m_stallCountCur;               // +0x2e9c
    uint32_t m_stallCountPrev;              // +0x2ea0
    uint32_t pad_2EA4;                      // +0x2ea4
    uint64_t m_waitTicks;                   // +0x2ea8
    uint32_t m_cmdBufUsedCur;               // +0x2eb0
    uint32_t m_cmdBufUsedMax;               // +0x2eb4
    uint32_t m_chunkCountCur;               // +0x2eb8
    uint32_t m_chunkCountPrev;              // +0x2ebc

    KtDx11CmdContext();                     // 0x1402de420
    virtual ~KtDx11CmdContext();            // 0x1402de560
    virtual bool InitCreate(const KtDx11ContextCreateDesc* desc, void* a3, void* a4, void* a5); // 0x1402e1b90
    virtual bool InitResources(const KtDx11CmdInitDesc* desc, KtDx11Device* dev, int32_t frameCount); // 0x1402e2080
    virtual void ShutdownContext();         // 0x1402e3ee0
    virtual bool ResizeConstantBuffer(uint32_t stage, uint32_t slot, uint32_t oldSize, uint32_t newSize); // 0x1402e1520

    // Methods in ktgl_dx11_cmd.cpp / ktgl_data.cpp
    bool Begin2D();                         // 0x1402de5f0
    bool PushRTsOnly(KtDx11Surface** rts, int32_t rtCount, bool keepVp, uint32_t clearFlags, uint32_t clearColor); // 0x1402dec10
    __forceinline bool PushRTsOnly(KtDx11RenderTarget** rts, int32_t rtCount, bool keepVp, uint32_t clearFlags, uint32_t clearColor) {
        return PushRTsOnly(reinterpret_cast<KtDx11Surface**>(rts), rtCount, keepVp, clearFlags, clearColor);
    }
    void Set2DShader(int32_t mode, KtDx11PixelShader* ps); // 0x14003e9f0
    __forceinline void SetTextureCmd(int32_t stage, int32_t slot, KtDx11TextureSubData* texData) {  // the game's copy (0x14003ed70, Base/DDrawManager.cpp)
        reinterpret_cast<CKtglContext*>(this)->SetTextureStage(stage, slot, reinterpret_cast<CKtglTexResource*>(texData));
    }
    void DrawLine(float x0, float y0, float x1, float y1, KtColor color, float z); // 0x140059f10
    void DrawQuadF(const float* pos, const float* uv, KtColor color, float z); // 0x1402dfd50
    __forceinline void DrawQuadF(const float* pos, const float* uv, uint32_t color, float z) {
        DrawQuadF(pos, uv, KtColor(color), z);
    }
    void DrawQuadI(const int32_t* pos, const float* uv, KtColor color, float z); // 0x1402e0400
    __forceinline void DrawQuadI(const int32_t* pos, const float* uv, uint32_t color, float z) {
        DrawQuadI(pos, uv, KtColor(color), z);
    }
    void End2D();                           // 0x1402e1020
    void PopRenderTargetCmd(uint32_t flags); // 0x1402e1430
    void KickCommandBuffer(bool finishCmdList); // 0x1402e1870
    __forceinline void KickCmdBuffer(bool force) {
        KickCommandBuffer(force);
    }
    KtFenceHandle InsertGpuFence();         // 0x1402e1c10
    KtFenceHandle InsertCmdFence();         // 0x1402e1dd0
    bool IsGpuFenceDone(KtFenceHandle fence); // 0x1402e1e40
    __forceinline bool IsFenceComplete(KtFenceHandle fence) {
        return IsGpuFenceDone(fence);
    }
    void ExecutePending(int32_t targetCount, bool endFrame, uint64_t* outWaitTicks); // 0x1402e15c0
    __forceinline void ExecuteCmdLists(int32_t targetIdx, bool a3, void* a4) {
        ExecutePending(targetIdx, a3, reinterpret_cast<uint64_t*>(a4));
    }
    void ResetForNextFrame(uint32_t bufIdx); // 0x1402e26a0
    void WaitGpuFence(KtFenceHandle fence); // 0x1402e39f0
    void WaitCmdFence(KtFenceHandle fence); // 0x1402e3c10

    // Methods in ktgl_dx11_shader.cpp
    void WaitFenceFlush(KtFenceHandle fence); // 0x1402e4220
    bool CheckFenceToken(uint64_t token);   // 0x1402e4240
    bool WaitFence(KtFenceHandle fence, bool flush); // 0x1402e42c0
    void UnbindTextureOwner(void* owner);   // 0x1402e4430
};
static_assert(sizeof(KtDx11CmdContext) == 0x2ec0, "KtDx11CmdContext size");
static_assert(offsetof(KtDx11CmdContext, m_curBufIdx) == 0x2b20, "m_curBufIdx");
static_assert(offsetof(KtDx11CmdContext, m_fenceBufs) == 0x2b30, "m_fenceBufs");
static_assert(offsetof(KtDx11CmdContext, m_cmdListRings) == 0x2b38, "m_cmdListRings");
static_assert(offsetof(KtDx11CmdContext, m_cmdBufBase) == 0x2b48, "m_cmdBufBase");
static_assert(offsetof(KtDx11CmdContext, m_cmdBufCur) == 0x2b58, "m_cmdBufCur");
static_assert(offsetof(KtDx11CmdContext, m_boundTextureOwners) == 0x2b80, "m_boundTextureOwners");
static_assert(offsetof(KtDx11CmdContext, m_fenceSlots) == 0x2e80, "m_fenceSlots");
static_assert(offsetof(KtDx11CmdContext, m_fenceEpoch) == 0x2e88, "m_fenceEpoch");

// Main DX11 Device (vtable 0x1405be988, size 0x3380)
struct KtDx11Device : public KtDx11CmdContext {
    KtAllocator64* m_allocator;             // +0x2ec0
    KtDx11InitParam m_initParam;            // +0x2ec8 (size 0x108 -> +0x2fd0)
    KtDx11SynergisticParam m_synParam;      // +0x2fd0 (size 0x78 -> +0x3048)
    KtDx11DisplayParam m_displayParam;      // +0x3048 (size 0x30 -> +0x3078)
    ID3D11Device* m_d3dDevice;              // +0x3078
    IDXGISwapChain* m_swapChain;            // +0x3080
    void* m_unk3088;                        // +0x3088
    KtDx11ContextBase* m_contextListHead;   // +0x3090
    float m_refreshRate;                    // +0x3098
    float m_gamma;                          // +0x309c
    uint32_t m_msaaQuality[3];              // +0x30a0..+0x30ab
    uint32_t m_pad30AC;                     // +0x30ac
    void* m_unk30B0;                        // +0x30b0
    KtDx11RenderTarget* m_backBufferRT;     // +0x30b8
    void* m_unk30C0;                        // +0x30c0
    KtDx11RenderTarget* m_depthStencilRT;   // +0x30c8
    void* m_unk30D0;                        // +0x30d0
    void* m_unk30D8;                        // +0x30d8
    uint8_t m_unk30E0;                      // +0x30e0
    uint8_t pad_30E1[7];                    // +0x30e1
    void* m_unk30E8;                        // +0x30e8
    KtDx11InputSignature* m_inputSigList;   // +0x30f0
    KtCriticalSectionObj* m_inputSigLock;   // +0x30f8
    void* m_unk3100;                        // +0x3100
    void* m_unk3108;                        // +0x3108
    void* m_unk3110;                        // +0x3110
    void* m_unk3118;                        // +0x3118
    void* m_unk3120;                        // +0x3120
    void* m_unk3128;                        // +0x3128
    void* m_unk3130;                        // +0x3130
    void* m_unk3138;                        // +0x3138
    void* m_unk3140;                        // +0x3140
    void* m_unk3148;                        // +0x3148
    void* m_unk3150;                        // +0x3150
    void* m_unk3158;                        // +0x3158
    void* m_unk3160;                        // +0x3160
    void* m_unk3168;                        // +0x3168
    KtDeferredReleaseQueue* m_releaseQueue; // +0x3170
    uint32_t m_cbufSizes[6][14];            // +0x3178..+0x32c7 (size 0x150)
    void* m_debugFont;                      // +0x32c8
    uint32_t m_unk32D0;                     // +0x32d0
    uint8_t m_unk32D4;                      // +0x32d4
    uint8_t pad_32D5[3];                    // +0x32d5
    uint64_t m_unk32D8;                     // +0x32d8
    uint64_t m_unk32E0;                     // +0x32e0
    uint64_t m_unk32E8;                     // +0x32e8
    uint64_t m_unk32F0;                     // +0x32f0
    uint32_t m_unk32F8;                     // +0x32f8
    uint32_t m_pad32FC;                     // +0x32fc
    KtGpuQueryEntry* m_gpuQueries;          // +0x3300
    uint32_t m_gpuQueryIdx;                 // +0x3308
    float m_gpuMs;                          // +0x330c
    uint64_t m_unk3310;                     // +0x3310
    uint64_t m_unk3318;                     // +0x3318
    uint64_t m_unk3320;                     // +0x3320
    volatile int64_t m_staticTexMemBytes;   // +0x3328
    volatile int64_t m_dynamicTexMemBytes;  // +0x3330
    volatile int64_t m_staticBufMemBytes;   // +0x3338
    volatile int64_t m_dynamicBufMemBytes;  // +0x3340
    volatile int64_t m_shaderMemBytes;      // +0x3348
    KtDx11GetFormatInfoFn m_getFormatInfoFn; // +0x3350
    KtDx11CheckFormatFn m_checkFormatFn;    // +0x3358
    KtDx11CreateTex2DFn m_createTex2DFn;    // +0x3360
    void* m_cbUser0;                        // +0x3368
    void* m_cbUser1;                        // +0x3370
    void* m_cbUser2;                        // +0x3378

    // Compiler-synthesized scalar deleting dtor: KTGL 0x1402e6710 (65B)
    KtDx11Device();                         // 0x1402e62e0
    virtual ~KtDx11Device() {}              // SDD 0x1402e6710
    virtual void Destroy();                 // 0x1402f6090

    // Inline format lookup helper
    __forceinline void GetFormatInfo(KtDx11FormatInfo* outInfo, uint32_t ktFmt) {
        m_getFormatInfoFn(outInfo, &ktFmt, m_cbUser0);
    }

    // Inline error notification helper
    __forceinline void NotifyError(HRESULT hr) {
        if (m_initParam.errCb) {
            HRESULT tmp = hr;
            m_initParam.errCb->OnError(&tmp);
        }
    }

    // Shader creation template helpers (ktgl_dx11_shader.cpp)
    template<typename TShader, typename TD3DShader>
    __forceinline TShader* CreateShaderImpl(const void* bytecode, size_t bytecodeSize,
                                            TD3DShader* d3dShader, int32_t stage,
                                            size_t extraSize, void** outExtra);

    KtDx11ComputeShader*  CreateShaderCS(const void* bytecode, size_t bytecodeSize, ID3D11ComputeShader* d3dShader, int32_t stage, size_t extraSize = 0, void** outExtra = NULL);  // 0x1402e4570
    KtDx11DomainShader*   CreateShaderDS(const void* bytecode, size_t bytecodeSize, ID3D11DomainShader* d3dShader, int32_t stage, size_t extraSize = 0, void** outExtra = NULL);   // 0x1402e4a00
    KtDx11GeometryShader* CreateShaderGS(const void* bytecode, size_t bytecodeSize, ID3D11GeometryShader* d3dShader, int32_t stage, size_t extraSize = 0, void** outExtra = NULL); // 0x1402e4e90
    KtDx11HullShader*     CreateShaderHS(const void* bytecode, size_t bytecodeSize, ID3D11HullShader* d3dShader, int32_t stage, size_t extraSize = 0, void** outExtra = NULL);     // 0x1402e5320
    KtDx11PixelShader*    CreateShaderPS(const void* bytecode, size_t bytecodeSize, ID3D11PixelShader* d3dShader, int32_t stage, size_t extraSize = 0, void** outExtra = NULL);    // 0x1402e57b0
    KtDx11VertexShader*   CreateShaderVS(const void* bytecode, size_t bytecodeSize, ID3D11VertexShader* d3dShader, int32_t stage, size_t extraSize = 0, void** outExtra = NULL);   // 0x1402e5c40

    template<typename TShader>
    __forceinline void InitClipPlaneImpl(TShader* shader);

    void InitClipPlaneDS(KtDx11DomainShader* shader);   // 0x1402e60e0
    void InitClipPlaneGS(KtDx11GeometryShader* shader); // 0x1402e6150
    void InitClipPlaneVS(KtDx11VertexShader* shader);   // 0x1402e61c0

    // Methods in ktgl_dx11_shader.cpp
    void BeginGpuTimestampQuery();          // 0x1402e6770
    void InitMsaaQualityLevels();           // 0x1402e67d0
    KtDx11TextureCube* CloneTextureCube(const KtDx11TextureCube* src); // 0x1402e68a0
    KtDx11TextureGroup* CloneTextureGroup(const KtDx11TextureGroup* src); // 0x1402e7080
    KtDx11Texture2D* CloneTexture2D(const KtDx11Texture2D* src); // 0x1402e7130
    KtDx11VertexBufferWrapper* CreateVertexBufferWrapper(uint32_t stride, uint32_t count, uint32_t usage); // 0x1402e7710
    ID3D11BlendState* CreateBlendState(const KtDx11BlendKey* key); // 0x1402e7810
    KtDx11Buffer* CreateBufferAlias(const KtDx11Buffer* src, int32_t fmtIdx, uint32_t bindFlags); // 0x1402e7c10
    KtDx11Buffer* CreateTypedBuffer(const void* initData, size_t byteSize, int32_t fmtIdx, int32_t usageIdx, uint32_t bindFlags, bool allowRaw); // 0x1402e7d30
    KtDx11Buffer* CreateBufferFromDesc(const D3D11_BUFFER_DESC* desc, const D3D11_SHADER_RESOURCE_VIEW_DESC* srvDesc, const D3D11_UNORDERED_ACCESS_VIEW_DESC* uavDesc, const void* initData, uint32_t usageIdx); // 0x1402e7ed0
    KtDx11Buffer* WrapD3DBuffer(ID3D11Buffer* d3dBuf, uint64_t byteSize, uint32_t usageIdx, const D3D11_SHADER_RESOURCE_VIEW_DESC* srvDesc, const D3D11_UNORDERED_ACCESS_VIEW_DESC* uavDesc, bool isAlias); // 0x1402e8020
    KtDx11Buffer* CreateRawBuffer(const void* initData, size_t byteSize, int32_t usageIdx, uint32_t bindFlags, bool allowIndirect); // 0x1402e8220
    KtDx11TextureGroup* CreateTextureGroupFromG1T(KtFileReaderDx11** readers, uint32_t count); // 0x1402e8380
    KtDx11ConstantBuffer* CreateConstantBuffer(const void* initData, size_t byteSize); // 0x1402e9260
    KtDx11TextureCube* CreateCubeTextureSimple(uint32_t size, uint32_t mips, uint32_t fmt, uint32_t usage); // 0x1402e93f0
    KtDx11TextureCube* CreateCubeTexture(uint32_t size, int32_t arraySize, uint32_t mips, uint32_t fmt, uint32_t usage); // 0x1402e9430
    ID3D11Texture2D* CreateD3DTexture2DRaw(uint32_t width, uint32_t height, uint32_t mips, DXGI_FORMAT dxgiFmt, uint32_t ktFmt, int32_t msaaMode, uint32_t bindFlags, uint32_t usage, uint32_t cpuAccess, const D3D11_SUBRESOURCE_DATA* initData, uint32_t arraySize, uint32_t miscFlags); // 0x1402e96c0
    ID3D11Texture2D* CreateD3DTexture2DWithFmtLookup(uint32_t width, uint32_t height, uint32_t mips, uint32_t ktFmt, uint32_t msaaMode, uint32_t unused6, uint32_t bindFlags, uint32_t usage, uint32_t cpuAccess, const D3D11_SUBRESOURCE_DATA* initData, uint32_t arraySize, uint32_t miscFlags); // 0x1402e9830
    ID3D11Texture2D* CreateD3DCubeTexSimple(uint32_t size, int32_t arraySize, uint32_t mips, uint32_t ktFmt, uint32_t msaaMode); // 0x1402e9950
    ID3D11Texture2D* CreateD3DCubeRenderTargetTex(uint32_t size, int32_t arraySize, uint32_t mips, uint32_t ktFmt, uint32_t msaaMode, uint32_t unk); // 0x1402e99d0
    ID3D11Texture2D* CreateD3D2DRenderTargetTex(uint32_t width, uint32_t height, uint32_t mips, DXGI_FORMAT dxgiFmt, uint32_t ktFmt, uint32_t msaaMode, bool uav, uint32_t arraySize); // 0x1402e9b00
    ID3D11Texture2D* CreateD3D2DRenderTargetTexLookup(uint32_t width, uint32_t height, uint32_t mips, uint32_t ktFmt, uint32_t msaaMode, uint32_t unused6, bool uav, uint32_t arraySize); // 0x1402e9c20
    ID3D11Texture2D* CreateD3D2DMsaaTex(uint32_t width, uint32_t height, uint32_t ktFmt, int32_t msaaMode, uint32_t colorSpace); // 0x1402e9d00
    ID3D11Texture2D* CreateD3D2DTextureRaw(uint32_t width, uint32_t height, uint32_t mips, DXGI_FORMAT dxgiFmt, uint32_t ktFmt, bool dynamic, bool uav, uint32_t arraySize); // 0x1402e9f30
    ID3D11Texture2D* CreateD3D2DTextureLookup(uint32_t width, uint32_t height, uint32_t mips, uint32_t ktFmt, uint32_t unused5, bool dynamic, bool uav, uint32_t arraySize); // 0x1402e9ff0
    ID3D11Texture3D* CreateD3DTexture3D(uint32_t width, uint32_t height, uint32_t depth, uint32_t mips, int32_t ktFmt, uint32_t unused6, uint32_t usage, const D3D11_SUBRESOURCE_DATA* initData, bool uav); // 0x1402ea120
    KtDx11ContextBase* CreateDeferredContext(const uint32_t* pCount, void* param2, bool noRegister); // 0x1402ea260
    ID3D11DepthStencilState* CreateDepthStencilState(const KtDx11DepthStencilKey* key); // 0x1402ea540
    bool SyncExternalRenderTargets();       // 0x1402ea710
    KtDx11ComputeShader* CreateComputeShader(const void* bytecode, size_t bytecodeSize); // 0x1402eb090
    KtDx11DomainShader* CreateDomainShader(const void* bytecode, size_t bytecodeSize); // 0x1402eb160
    KtDx11GeometryShader* CreateGeometryShader(const void* bytecode, size_t bytecodeSize); // 0x1402eb290
    KtDx11GeometryShader* CreateGeometryShaderWithStreamOutput(const void* bytecode, size_t bytecodeSize, const KtSoDeclEntry* soDecls, uint32_t numEntries, const uint32_t* strides, uint32_t numStrides); // 0x1402eb400
    KtDx11HullShader* CreateHullShader(const void* bytecode, size_t bytecodeSize); // 0x1402eb660
    KtDx11PixelShader* CreatePixelShader(const void* bytecode, size_t bytecodeSize); // 0x1402eb760
    KtDx11VertexShader* CreateVertexShader(const void* bytecode, size_t bytecodeSize); // 0x1402eb850
    KtDx11IndexBuffer* CreateIndexBuffer(const void* initData, size_t byteSize, int32_t fmtIdx, uint32_t usage); // 0x1402eba10
    KtDx11InputSignature* CreateInputSignature(ID3D11ShaderReflection* refl); // 0x1402ebc20
    ID3D11RasterizerState* CreateRasterizerState(const KtDx11RasterizerKey* key); // 0x1402ebd30
    KtDx11TextureCube* CreateRenderTargetCubeSimple(uint32_t size, uint32_t mips, uint32_t ktFmt, uint32_t msaaMode, uint32_t unk); // 0x1402ebe70
    KtDx11TextureCube* CreateRenderTargetCube(uint32_t size, int32_t arraySize, uint32_t mips, uint32_t ktFmt, uint32_t msaaMode, uint32_t unk); // 0x1402ebec0

    // Methods in ktgl_dx11_device.cpp
    KtDx11Texture2D* CreateRenderTargetTex2DSimple(uint32_t width, uint32_t height, uint32_t mips, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace); // 0x1402ec560
    KtDx11Texture2D* CreateRenderTargetTex2DArraySimple(uint32_t width, uint32_t height, uint32_t arraySize, uint32_t mips, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace, bool perSlice); // 0x1402ec5d0
    KtDx11Texture2D* CreateRenderTargetTex2DEx(uint32_t width, uint32_t height, uint32_t mips, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace, bool uav, uint32_t arraySize, bool perSlice); // 0x1402ec650
    KtDx11Texture2D* CreateRenderTargetTex2D(uint32_t width, uint32_t height, uint32_t mips, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace, bool uav, uint32_t arraySize, bool perSlice, KtDx11CheckFormatFn checkFn, void* checkUser); // 0x1402ec6e0
    KtDx11Texture2D* CreateRenderTargetTex2DUavSimple(uint32_t width, uint32_t height, uint32_t mips, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace); // 0x1402ed310
    KtDx11Texture2D* CreateRenderTargetTex2DArrayUavSimple(uint32_t width, uint32_t height, uint32_t arraySize, uint32_t mips, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace, bool perSlice); // 0x1402ed380
    KtDx11Texture2D* CreateTexture2DUavSimple(uint32_t w, uint32_t h, uint32_t mips, uint32_t fmt, uint32_t usage); // 0x1402ed400
    KtDx11Texture2D* CreateTexture2DArrayUavSimple(uint32_t w, uint32_t h, uint32_t arraySize, uint32_t mips, uint32_t fmt, uint32_t usage); // 0x1402ed440
    KtDx11Texture3D* CreateTexture3DUavSimple(uint32_t w, uint32_t h, uint32_t d, uint32_t mips, uint32_t fmt, uint32_t usage); // 0x1402ed480
    ID3D11SamplerState* CreateSamplerState(const void* key); // 0x1402ed4c0
    ID3D11ShaderResourceView* CreateTex2DSRV(ID3D11Texture2D* tex, DXGI_FORMAT fmt, uint32_t mostDetailedMip, uint32_t mipLevels, bool isArray); // 0x1402ed6b0
    ID3D11ShaderResourceView* CreateTex2DSRVByKtFmt(ID3D11Texture2D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels, bool isArray); // 0x1402ed7f0
    ID3D11ShaderResourceView* CreateTexCubeSRV(ID3D11Texture2D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels, bool isCubeArray); // 0x1402ed820
    ID3D11ShaderResourceView* CreateTex3DSRV(ID3D11Texture3D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels); // 0x1402ed960
    ID3D11ShaderResourceView* CreateSubMipSRV(ID3D11ShaderResourceView* srcSrv, uint32_t mostDetailedMip, uint32_t maxMip); // 0x1402eda20
    KtDx11VertexBuffer* CreateStreamOutVertexBuffer(const void* initData, size_t byteSize, uint32_t usage); // 0x1402edb50
    KtDx11Buffer* CreateStructuredBuffer(const void* initData, size_t byteSize, size_t elemStride, int32_t usageIdx, uint32_t bindFlags); // 0x1402edb70
    KtDx11RenderTarget* CreateBackBufferRT(uint32_t width, uint32_t height, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace, ID3D11Texture2D* tex); // 0x1402edcc0
    KtDx11RenderTarget* CreateRenderTargetWrap(uint32_t width, uint32_t height, uint32_t fmt, uint32_t msaaMode, uint32_t unk, ID3D11Texture2D* tex, void* view); // 0x1402edde0
    KtDx11RenderTarget* CreateRenderTargetMsaa(uint32_t width, uint32_t height, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace); // 0x1402edf20
    bool CreateSwapChain(const KtDx11DisplayParam* disp); // 0x1402edff0
    bool LoadG1TCubeArray(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags); // 0x1402ee700
    bool LoadG1TCubeData(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr); // 0x1402ee7d0
    bool InitG1TCubeHeader(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, KtG1tTexHeader texHdr, const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags); // 0x1402eeee0
    bool LoadG1TCubeSingle(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags); // 0x1402ef0f0
    bool LoadG1TCubeSingleData(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr); // 0x1402ef210
    bool InitG1TCubeSingleHeader(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, KtG1tTexHeader texHdr, const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags); // 0x1402ef250
    bool LoadG1T2DArray(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags); // 0x1402ef2d0
    bool LoadG1T2DArrayData(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr); // 0x1402ef3c0
    bool InitG1TTextureHeader(KtFileReaderDx11* reader, KtDx11TextureSubData* dst, KtG1tTexHeader texHdr, KtG1tExtHeader extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags); // 0x1402efae0
    bool LoadG1T2D(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags); // 0x1402efd00
    bool LoadG1T2DData(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr); // 0x1402efdf0
    bool InitG1T2DHeader(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, KtG1tTexHeader texHdr, KtG1tExtHeader extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags); // 0x1402f05c0
    bool LoadG1T3D(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags); // 0x1402f07c0
    bool LoadG1T3DData(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, const KtG1tTexHeader* texHdr); // 0x1402f0880
    bool InitG1T3DHeader(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, KtG1tTexHeader texHdr, const KtG1tExtHeader* extHdr, uint32_t skipMips, uint32_t maxMipLog2, uint32_t loadFlags); // 0x1402f0f70
    void* CreateTex2DRTVOrDSV(ID3D11Texture2D* tex, DXGI_FORMAT fmt, int32_t ktFmt, uint32_t mipSlice, uint32_t firstArraySlice, uint32_t arraySize); // 0x1402f11a0
    void* CreateTex2DRTVOrDSVWithLookup(ID3D11Texture2D* tex, uint32_t ktFmt, uint32_t colorSpace, uint32_t mipSlice, uint32_t firstArraySlice, uint32_t arraySize); // 0x1402f13e0
    void* CreateCubeFaceRTVOrDSV(ID3D11Texture2D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t arrayIdx, uint32_t faceIdx, uint32_t mipSlice); // 0x1402f14b0
    KtDx11TextureGroup* AllocTextureGroupEmpty(uint32_t count); // 0x1402f16e0
    KtDx11TextureGroup* LoadTextureGroupFromG1TDefault(KtFileReaderDx11* reader); // 0x1402f1790
    KtDx11TextureGroup* LoadTextureGroupFromG1T(KtFileReaderDx11* reader, uint32_t skipMips, uint32_t maxMipLog2); // 0x1402f17b0
    KtDx11TextureGroup* LoadTextureGroupInto(KtDx11TextureGroup* group, KtFileReaderDx11* reader); // 0x1402f18f0
    bool LoadTextureGroupBody(KtDx11TextureGroup* group, const uint32_t* offsets, KtFileReaderDx11* reader, uint32_t skipMips, uint32_t maxMipLog2, const KtG1tFileHeader* fileHdr, uint32_t loadFlags, uint32_t* outLoadedCount); // 0x1402f1a00
    KtDx11TextureGroupData* AllocTextureGroupData(uint32_t count, uint32_t extraBytes); // 0x1402f20b0
    KtDx11TextureGroup** LoadTextureGroupHeaderOnlyDefault(KtDx11TextureGroup** outGroup, KtFileReaderDx11* reader); // 0x1402f2130
    KtDx11TextureGroup** LoadTextureGroupHeaderOnly(KtDx11TextureGroup** outGroup, KtFileReaderDx11* reader, uint32_t skipMips, uint32_t maxMipLog2); // 0x1402f2160
    KtDx11TextureGroup* AllocTextureGroup(uint32_t count, uint32_t dataCount, uint32_t extraBytes); // 0x1402f2350
    KtDx11Texture2D* CreateTexture2DSimple(uint32_t w, uint32_t h, uint32_t mips, uint32_t fmt, uint32_t usage); // 0x1402f2430
    KtDx11Texture2D* CreateTexture2DArraySimple(uint32_t w, uint32_t h, uint32_t arraySize, uint32_t mips, uint32_t fmt, uint32_t usage); // 0x1402f2470
    KtDx11Texture2D* CreateTexture2D(uint32_t w, uint32_t h, uint32_t mips, uint32_t fmt, uint32_t usage, bool uav, uint32_t arraySize); // 0x1402f24b0
    ID3D11UnorderedAccessView* CreateTex2DUAVRaw(ID3D11Texture2D* tex, DXGI_FORMAT fmt, uint32_t mipSlice, uint32_t arraySize); // 0x1402f2920
    ID3D11UnorderedAccessView* CreateTex2DUAV(ID3D11Texture2D* tex, uint32_t ktFmt, uint32_t mipSlice, uint32_t arraySize); // 0x1402f29e0
    ID3D11UnorderedAccessView* CreateTex3DUAV(ID3D11Texture3D* tex, int32_t ktFmt, uint32_t mipSlice, uint32_t firstWSlice, uint32_t wSize); // 0x1402f2a70
    KtDx11VertexDecl* CreateVertexDecl(const KtDx11VertexElem* elems, uint32_t count); // 0x1402f2b20
    KtDx11VertexDecl* ExtendVertexDecl(const KtDx11VertexDecl* base, const KtDx11VertexElem* extra, uint32_t extraCount); // 0x1402f2ce0
    KtDx11VertexBuffer* CreateVertexBufferSimple(const void* initData, size_t byteSize, uint32_t usage); // 0x1402f2db0
    KtDx11VertexBuffer* WrapD3DVertexBuffer(ID3D11Buffer* buf, uint64_t byteSize, bool isDynamic, bool allowStreamOut); // 0x1402f2dd0
    KtDx11VertexBuffer* CreateVertexBuffer(const void* initData, size_t byteSize, uint32_t usage, bool allowStreamOut); // 0x1402f2ed0
    KtDx11Texture3D* CreateTexture3DSimple(uint32_t w, uint32_t h, uint32_t d, uint32_t mips, uint32_t fmt, uint32_t usage); // 0x1402f3040
    KtDx11Texture3D* CreateTexture3D(uint32_t w, uint32_t h, uint32_t d, uint32_t mips, uint32_t fmt, uint32_t usage, bool uav); // 0x1402f3080
    void EnqueueDeferredRelease(int32_t type, void* ptr); // 0x1402f5a40
    bool ResizeStageConstantBuffer(int32_t stage, uint32_t slot, uint32_t newSize); // 0x1402f5bc0
    KtDx11InputSignature* FindInputSignature(ID3D11ShaderReflection* refl); // 0x1402f5c80
    bool LoadD3D9PerfMarkers(void** outBegin, void** outEnd); // 0x1402f5d20
    uint32_t AdjustG1TMipLevels(KtG1tTexHeader* hdr, uint32_t skipMips, uint32_t maxMipLog2, KtG1tExtHeader* extHdr); // 0x1402f5df0
    bool CheckRenderTargetSupport(int32_t type, int32_t ktFmt, int32_t msaaMode, int32_t viewIdx); // 0x1402f60e0
    bool CheckTexture2DSupport(int8_t ktFmt, int8_t srvFmt); // 0x1402f61b0
    bool CheckMsaaSupport(int32_t ktFmt, int32_t msaaMode, int32_t viewIdx); // 0x1402f63a0
    bool CheckFormatSupport(int32_t type, int32_t ktFmt); // 0x1402f6420
    bool LoadG1TMips(KtFileReaderDx11* reader, KtDx11TextureSubData* sub, D3D11_SUBRESOURCE_DATA* outSubs, const KtG1tTexHeader* texHdr, const KtG1tExtHeader* extHdr, uint32_t* pSliceBase); // 0x1402f64f0
    void Present(const KtDx11PresentParam* param); // 0x1402f68a0
    bool ReadG1TFileHeader(KtFileReaderDx11* reader, KtG1tFileHeader* outHeader); // 0x1402f6ac0
    bool SetBackBufferColorSpace(int32_t colorSpace); // 0x1402f7980
    void SetDefaultTexture(KtSyncRefObject* tex); // 0x1402f7e20
    void BlitOffscreenToBackBuffer(); // 0x1402f85e0
    static LRESULT CALLBACK WndProcHook(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam); // 0x1402f8a00
    void DestroyVertexBufferWrapper(KtDx11VertexBufferWrapper* p); // 0x1402f35a0
    void DestroyBuffer(KtDx11Buffer* p); // 0x1402f3610
    void DestroyConstantBuffer(KtDx11ConstantBuffer* p); // 0x1402f3690
    void DestroyTextureCube(KtDx11TextureCube* p); // 0x1402f36f0
    void DestroyDeferredContext(KtDx11ContextBase* p); // 0x1402f3780
    void DestroyDevice(); // 0x1402f37d0
    void DestroyShaderCS(KtDx11ComputeShader* p); // 0x1402f3a70
    void DestroyShaderDS(KtDx11DomainShader* p); // 0x1402f3ad0
    void DestroyShaderGS(KtDx11GeometryShader* p); // 0x1402f3b30
    void DestroyShaderHS(KtDx11HullShader* p); // 0x1402f3b90
    void DestroyShaderPS(KtDx11PixelShader* p); // 0x1402f3bf0
    void DestroyShaderVS(KtDx11VertexShader* p); // 0x1402f3c50
    void DestroyIndexBuffer(KtDx11IndexBuffer* p); // 0x1402f3cb0
    void DestroyInputSignature(KtDx11InputSignature* p); // 0x1402f3d40
    void DestroyRenderTarget(KtDx11RenderTarget* p); // 0x1402f3e00
    void DestroyTextureGroup(KtDx11TextureGroup* p); // 0x1402f3e80
    void DestroyTextureGroupData(KtDx11TextureGroupData* p); // 0x1402f3ee0
    void DestroyTexture2D(KtDx11Texture2D* p); // 0x1402f3f30
    void DestroyVertexDecl(KtDx11VertexDecl* p); // 0x1402f3fd0
    void DestroyVertexBuffer(KtDx11VertexBuffer* p); // 0x1402f40f0
    void DestroyTexture3D(KtDx11Texture3D* p); // 0x1402f4170
    void FlushDeferredReleaseQueue(); // 0x1402f4200
    void DrawDebugOverlay(); // 0x1402f4480
    void EndGpuTimestampQueries(); // 0x1402f52b0
    bool Initialize(const KtDx11DisplayParam* disp, const KtDx11SynergisticParam* syn); // 0x1402f6bf0
    void Shutdown(); // 0x1402f82c0
};
static_assert(sizeof(KtDx11Device) == 0x3380, "KtDx11Device size");
static_assert(offsetof(KtDx11Device, m_allocator) == 0x2ec0, "m_allocator");
static_assert(offsetof(KtDx11Device, m_initParam) == 0x2ec8, "m_initParam");
static_assert(offsetof(KtDx11Device, m_synParam) == 0x2fd0, "m_synParam");
static_assert(offsetof(KtDx11Device, m_displayParam) == 0x3048, "m_displayParam");
static_assert(offsetof(KtDx11Device, m_d3dDevice) == 0x3078, "m_d3dDevice");
static_assert(offsetof(KtDx11Device, m_swapChain) == 0x3080, "m_swapChain");
static_assert(offsetof(KtDx11Device, m_contextListHead) == 0x3090, "m_contextListHead");
static_assert(offsetof(KtDx11Device, m_msaaQuality) == 0x30a0, "m_msaaQuality");
static_assert(offsetof(KtDx11Device, m_backBufferRT) == 0x30b8, "m_backBufferRT");
static_assert(offsetof(KtDx11Device, m_depthStencilRT) == 0x30c8, "m_depthStencilRT");
static_assert(offsetof(KtDx11Device, m_inputSigList) == 0x30f0, "m_inputSigList");
static_assert(offsetof(KtDx11Device, m_inputSigLock) == 0x30f8, "m_inputSigLock");
static_assert(offsetof(KtDx11Device, m_releaseQueue) == 0x3170, "m_releaseQueue");
static_assert(offsetof(KtDx11Device, m_cbufSizes) == 0x3178, "m_cbufSizes");
static_assert(offsetof(KtDx11Device, m_debugFont) == 0x32c8, "m_debugFont");
static_assert(offsetof(KtDx11Device, m_gpuQueries) == 0x3300, "m_gpuQueries");
static_assert(offsetof(KtDx11Device, m_staticTexMemBytes) == 0x3328, "m_staticTexMemBytes");
static_assert(offsetof(KtDx11Device, m_shaderMemBytes) == 0x3348, "m_shaderMemBytes");
static_assert(offsetof(KtDx11Device, m_getFormatInfoFn) == 0x3350, "m_getFormatInfoFn");
static_assert(offsetof(KtDx11Device, m_cbUser2) == 0x3378, "m_cbUser2");

// ============================================================================
// Globals & Constant Lookup Tables
// ============================================================================

// GLOBAL: KTGL 0x1442ce540
extern KtDx11Device* g_ktglDx11Device;

// Default format/texture callbacks (defined in ktgl_dx11_device.cpp)
int32_t KtDx11DefaultGetFormatInfo(KtDx11FormatInfo* outInfo, const uint32_t* pKtFmt, void* user); // 0x1402f3520
int32_t KtDx11DefaultCheckFormat(uint8_t* outFlag, const void* param, void* user);                 // 0x1402f34a0
HRESULT KtDx11DefaultCreateTex2D(ID3D11Texture2D** outTex, const KtDx11Tex2DCreateHookParam* param, void* user); // 0x1402f3480

// DX11 helper utilities (defined in ktgl_dx11_device_res.cpp)
char* KtDx11GetErrorString(HRESULT hr, char* buf, uint32_t bufSize);                             // 0x1402f94d0
uint32_t KtDx11FindSemanticIndex(const char* name, bool useAlt);                                 // 0x1402f9800
bool KtDx11SetDebugName(ID3D11DeviceChild* obj, const char* name);                               // 0x1402f9880
bool KtDx11SetDebugNameF(ID3D11DeviceChild* obj, const char* fmt, ...);                          // 0x1402f98c0
uint32_t KtDx11MapFilter(int32_t magF, int32_t minF, int32_t mipF, float* outMaxLod, bool comparison); // 0x1402f99a0

// Device singleton creation (ktgl_dx11_shader.cpp)
KtDx11Device* KtDx11CreateDevice(void* a1, const KtDx11InitParam* param, KtAllocator* alloc);      // 0x1402eaab0

// Shader parameter name pointers in .rdata (defined in ktgl_hud.cpp)
extern const char* const g_ktglClipPlaneName;      // 0x1405c0cb8 -> "ksgClipPlane"
extern const char* const g_ktglAlphaTestName;      // 0x1405c0d00 -> "vATest"
extern const char* const g_ktglPointSizeName;      // 0x1405c0d88 -> "ktglPointSize"
extern const char* const g_ktglPointScaleName;     // 0x1405c0d90 -> "ktglPointScale"
extern const char* const g_ktglPointSpriteName;    // 0x1405c0d98 -> "ktglPointSpriteEnable"

// Constant DX11 lookup tables in .rdata
struct KtDx11FmtPair {
    uint32_t fmt0;
    uint32_t fmt1;
};

struct KtDx11BufFmtEntry {
    uint32_t dxgiFmt;
    uint32_t stride;
};

struct KtDx11SemanticEntry {
    const char* name;
    const char* altName;
};

struct KtDx11VertexFmtEntry {
    uint32_t dxgiFmt;
    uint32_t byteSize;
    const char* name;
};
static_assert(sizeof(KtDx11VertexFmtEntry) == 16, "KtDx11VertexFmtEntry size");

extern const KtDx11VertexFmtEntry g_ktglVertexFmtTable[]; // 0x1405bf020
extern const uint32_t g_ktglIndexDxgiFmt[];        // 0x1405bf210
extern const uint64_t g_ktglIndexElemSize[];       // 0x1405bf220
extern const KtDx11FmtPair g_ktglSrvFmtTable[];    // 0x1405bf260 (125 entries)
extern const uint32_t g_ktglBlendOpTable[];        // 0x1405bf648
extern const KtDx11FmtPair g_ktglRtvFmtTable[];    // 0x1405bf660 (125 entries)
extern const uint32_t g_ktglStencilOpTable[];      // 0x1405bfa48
extern const uint32_t g_ktglTexResFmtTable[];      // 0x1405bfa60 (125 entries)
extern const uint32_t g_ktglCmpFuncTable[];        // 0x1405bfc58
extern const uint32_t g_ktglInputSlotClassTable[]; // 0x1405bfc78
extern const uint32_t g_ktglFmtBppTable[];         // 0x1405bfc80 (125 entries)
extern const uint32_t g_ktglMsaaSampleCounts[];    // 0x1405bfe78
extern const uint32_t g_ktglAddrModeTable[];       // 0x1405bfe88
extern const KtDx11SemanticEntry g_ktglSemanticTableBase[]; // 0x1405bfea0
extern const uint32_t g_ktglBlendColorTable[];     // 0x1405bff80
extern const uint32_t g_ktglBlendAlphaTable[];     // 0x1405bffb0
extern const uint32_t g_ktglCullModeTable[];       // 0x1405bfff0
extern const uint32_t g_ktglAnisoTable[];          // 0x1405c0000
extern const uint32_t g_ktglMapTypeTable[];        // 0x1405c0020
extern const uint32_t g_ktglStagingCpuAccessTable[]; // 0x1405c0030
extern const uint32_t g_ktglBufUsageTable[];       // 0x1405c0040
extern const uint32_t g_ktglBufCpuAccessTable[];   // 0x1405c0050
extern const KtDx11BufFmtEntry g_ktglBufFmtTable[]; // 0x1405c0060
