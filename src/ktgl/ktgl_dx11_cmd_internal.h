#pragma once

#include "ktgl_internal.h"
#include <d3d11.h>
#include <dxgi.h>
#include <stdio.h>
#include <stdarg.h>
#include <process.h>

// ============================================================================
// KTGL 2.7.6 DX11 Command Context & Dispatcher Internal Definitions
// Range: 0x1402cc000 .. 0x1402e4178 (324 functions)
// ============================================================================

struct KtDx11Device;
struct KtDx11Surface;
struct KtDx11Texture;
struct KtDx11TextureSubData;
struct KtDx11TextureContainer;
struct KtDx11BlendKey;
struct KtDx11DepthStencilKey;
struct KtDx11RasterizerKey;
class KtDx11ConstantBuffer;
class KtDx11VertexBuffer;
class KtDx11IndexBuffer;
class KtDx11ShaderBase;
class KtDx11VertexShader;
class KtDx11PixelShader;
class KtDx11GeometryShader;
class KtDx11HullShader;
class KtDx11DomainShader;
class KtDx11ComputeShader;
class KtDx11VertexDecl;
struct KtDx11InputLayout;
class KtDx11ContextBase;
class KtDx11CmdContext;

// GLOBAL: KTGL 0x1442ce540
extern KtDx11Device* g_ktglDx11Device;

// Error callback interface at KtDx11Device + 0x2f40
struct KtDx11ErrorHandler {
    virtual ~KtDx11ErrorHandler() {}
    virtual void OnError(const HRESULT& hr) = 0; // +0x08
};

// x64 ABI-accurate allocator view (Alloc/AllocAligned take size_t in x64 KTGL)
struct KtDx11Allocator {
    virtual ~KtDx11Allocator() {}                                                   // +0x00
    virtual void vfunc_08() = 0;                                                    // +0x08
    virtual void vfunc_10() = 0;                                                    // +0x10
    virtual void vfunc_18() = 0;                                                    // +0x18
    virtual void vfunc_20() = 0;                                                    // +0x20
    virtual void* Alloc(size_t size, const KtAllocHint& hint = KtAllocHint()) = 0;  // +0x28
    virtual void* Alloc2(size_t size, const KtAllocHint& hint = KtAllocHint()) = 0; // +0x30
    virtual void vfunc_38() = 0;                                                    // +0x38
    virtual void* AllocAligned(size_t size, uint32_t align, const KtAllocHint& hint = KtAllocHint()) = 0; // +0x40
    virtual void vfunc_48() = 0;                                                    // +0x48
    virtual void vfunc_50() = 0;                                                    // +0x50
    virtual void Free(void* ptr) = 0;                                               // +0x58
    virtual void vfunc_60() = 0;                                                    // +0x60
    virtual void vfunc_68() = 0;                                                    // +0x68
    virtual void vfunc_70() = 0;                                                    // +0x70
    virtual void vfunc_78() = 0;                                                    // +0x78
    virtual bool IsValid() = 0;                                                     // +0x80
};

struct KtColor {
    uint32_t rgba;
    KtColor() {}
    KtColor(uint32_t c) : rgba(c) {}
};
static_assert(sizeof(KtColor) == 4, "KtColor size");

struct KtDx11Device {
    uint8_t pad_00[0x2ec0];                      // +0x0000
    KtDx11Allocator* m_allocator;                // +0x2ec0
    uint8_t pad_2ec8[0x30];                      // +0x2ec8
    KtDx11Allocator* m_cbAllocator;              // +0x2ef8
    uint8_t pad_2f00[0x40];                      // +0x2f00
    KtDx11ErrorHandler* m_errorHandler;          // +0x2f40
    uint8_t pad_2f48[0x90];                      // +0x2f48
    uint32_t m_frameBufferCount;                 // +0x2fd8
    uint8_t pad_2fdc[0x9c];                      // +0x2fdc
    ID3D11Device* m_d3dDevice;                   // +0x3078
    uint8_t pad_3080[0x38];                      // +0x3080
    KtDx11Surface* m_backBuffer;                 // +0x30b8
    uint8_t pad_30c0[0x08];                      // +0x30c0
    KtDx11Surface* m_depthBuffer;                // +0x30c8
    uint8_t pad_30d0[0x28];                      // +0x30d0
    void* m_inputLayoutCache;                    // +0x30f8
    KtDx11VertexShader* m_default2DVS;           // +0x3100
    uint32_t m_2dViewportCBParam;                // +0x3108
    uint32_t m_2dFactorCBParam;                  // +0x310c
    KtDx11PixelShader* m_default2DPS[10];        // +0x3110 (0x50 -> +0x3160)
    KtSyncRefObject* m_quadIB;                   // +0x3160
    ID3D11SamplerState* m_defaultSampler;        // +0x3168
    uint8_t pad_3170[0x198];                     // +0x3170
    uint32_t m_frameIndex;                       // +0x3308

    // Canonical methods defined in ktgl_dx11_shader.cpp / ktgl_dx11_device.cpp
    void BeginGpuTimestampQuery();                                                                                     // 0x1402e6770
    ID3D11BlendState* CreateBlendState(const KtDx11BlendKey* key);                                                     // 0x1402e7810
    KtDx11ContextBase* CreateDeferredContext(const uint32_t* pCount, void* param2, bool noRegister);                   // 0x1402ea260
    ID3D11DepthStencilState* CreateDepthStencilState(const KtDx11DepthStencilKey* key);                                // 0x1402ea540
    bool SyncExternalRenderTargets();                                                                                  // 0x1402ea710
    KtDx11IndexBuffer* CreateIndexBuffer(const void* initData, size_t byteSize, int32_t fmtIdx, uint32_t usage);       // 0x1402eba10
    ID3D11RasterizerState* CreateRasterizerState(const KtDx11RasterizerKey* key);                                      // 0x1402ebd30
    ID3D11SamplerState* CreateSamplerState(const void* key);                                                           // 0x1402ed4c0
    ID3D11ShaderResourceView* CreateTex2DSRVByKtFmt(ID3D11Texture2D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels, bool isArray); // 0x1402ed7f0
    ID3D11ShaderResourceView* CreateTexCubeSRV(ID3D11Texture2D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels, bool isCubeArray);  // 0x1402ed820
    ID3D11ShaderResourceView* CreateTex3DSRV(ID3D11Texture3D* tex, int32_t ktFmt, int32_t viewIdx, uint32_t mipLevels);                      // 0x1402ed960
    KtDx11VertexBuffer* CreateVertexBufferSimple(const void* initData, size_t byteSize, uint32_t usage);               // 0x1402f2db0
    void DestroyDeferredContext(KtDx11ContextBase* p);                                                                 // 0x1402f3780
    void DrawDebugOverlay();                                                                                           // 0x1402f4480
    void EndGpuTimestampQueries();                                                                                     // 0x1402f52b0
    bool LoadD3D9PerfMarkers(void** outBegin, void** outEnd);                                                          // 0x1402f5d20
    void BlitOffscreenToBackBuffer();                                                                                  // 0x1402f85e0
};
static_assert(offsetof(KtDx11Device, m_errorHandler) == 0x2f40, "KtDx11Device::m_errorHandler");
static_assert(offsetof(KtDx11Device, m_frameBufferCount) == 0x2fd8, "KtDx11Device::m_frameBufferCount");
static_assert(offsetof(KtDx11Device, m_d3dDevice) == 0x3078, "KtDx11Device::m_d3dDevice");
static_assert(offsetof(KtDx11Device, m_backBuffer) == 0x30b8, "KtDx11Device::m_backBuffer");
static_assert(offsetof(KtDx11Device, m_depthBuffer) == 0x30c8, "KtDx11Device::m_depthBuffer");
static_assert(offsetof(KtDx11Device, m_inputLayoutCache) == 0x30f8, "KtDx11Device::m_inputLayoutCache");
static_assert(offsetof(KtDx11Device, m_frameIndex) == 0x3308, "KtDx11Device::m_frameIndex");

struct KtRect {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
};
static_assert(sizeof(KtRect) == 0x10, "KtRect size");

struct KtViewportDesc {
    int32_t w;                                   // +0x00
    int32_t h;                                   // +0x04
    int32_t x;                                   // +0x08
    int32_t y;                                   // +0x0c
    float minDepth;                              // +0x10
    float maxDepth;                              // +0x14
};
static_assert(sizeof(KtViewportDesc) == 0x18, "KtViewportDesc size");

struct KtDx11Surface {
    uint8_t pad_00[0x10];                        // +0x00
    ID3D11Resource* m_resource;                  // +0x10
    ID3D11Texture2D* m_resolveTex;               // +0x18
    void* m_view;                                // +0x20 (ID3D11RenderTargetView* or ID3D11DepthStencilView*)
    uint8_t pad_28[0x10];                        // +0x28
    ID3D11ShaderResourceView* m_copySrv;         // +0x38
    uint8_t m_copySrvSrgb;                       // +0x40
    uint8_t m_copySrvIsArray;                    // +0x41
    uint16_t pad_42;                             // +0x42
    uint32_t m_subresource;                      // +0x44
    uint32_t m_format;                           // +0x48
    uint32_t m_depthClipFlag;                    // +0x4c
    uint32_t m_width;                            // +0x50
    uint32_t m_height;                           // +0x54
    uint32_t pad_58;                             // +0x58
    int32_t m_arraySize;                         // +0x5c
    uint32_t m_isSrgb;                           // +0x60
    uint32_t m_clearParam1[4];                   // +0x64 (scissorRects)
    uint8_t pad_74[0xf0];                        // +0x74
    uint32_t m_clearParam0[4];                   // +0x164 (viewports)
};
static_assert(offsetof(KtDx11Surface, m_resource) == 0x10, "KtDx11Surface::m_resource");
static_assert(offsetof(KtDx11Surface, m_resolveTex) == 0x18, "KtDx11Surface::m_resolveTex");
static_assert(offsetof(KtDx11Surface, m_view) == 0x20, "KtDx11Surface::m_view");
static_assert(offsetof(KtDx11Surface, m_subresource) == 0x44, "KtDx11Surface::m_subresource");
static_assert(offsetof(KtDx11Surface, m_depthClipFlag) == 0x4c, "KtDx11Surface::m_depthClipFlag");
static_assert(offsetof(KtDx11Surface, m_width) == 0x50, "KtDx11Surface::m_width");
static_assert(offsetof(KtDx11Surface, m_arraySize) == 0x5c, "KtDx11Surface::m_arraySize");
static_assert(offsetof(KtDx11Surface, m_clearParam1) == 0x64, "KtDx11Surface::m_clearParam1");
static_assert(offsetof(KtDx11Surface, m_clearParam0) == 0x164, "KtDx11Surface::m_clearParam0");

struct KtDx11RtStackEntry {
    int32_t rtCount;                             // +0x00
    uint32_t vpCount;                            // +0x04
    KtDx11Surface* dsSurface;                    // +0x08
    KtDx11Surface* rtSurfaces[8];                // +0x10
    KtDx11Surface* primarySurface;               // +0x50
    KtRect* scissorRects;                        // +0x58
    KtRect* viewports;                           // +0x60
    KtRect localScissors[16];                    // +0x68 (0x100 -> +0x168)
    KtRect localViewports[16];                   // +0x168 (0x100 -> +0x268)

    void Setup(KtDx11Surface** rts, KtDx11Surface* ds, int32_t count, bool useSurfaceRects); // 0x1402d8920
};
static_assert(sizeof(KtDx11RtStackEntry) == 0x268, "KtDx11RtStackEntry size");
static_assert(offsetof(KtDx11RtStackEntry, localScissors) == 0x68, "localScissors");
static_assert(offsetof(KtDx11RtStackEntry, localViewports) == 0x168, "localViewports");

struct KtDx11ShaderCBBinding {
    ID3D11Buffer* d3dBuf;                        // +0x00
    uint32_t size;                               // +0x08
    uint32_t slot;                               // +0x0c
};
static_assert(sizeof(KtDx11ShaderCBBinding) == 0x10, "KtDx11ShaderCBBinding size");

class KtDx11ShaderBase : public KtRefObject {
public:
    uint8_t pad_10[0x0c];                        // +0x10
    uint32_t m_cbBindingCount;                   // +0x1c
    KtDx11ShaderCBBinding* m_cbBindings;         // +0x20
    ID3D11DeviceChild* m_d3dShader;              // +0x28
};
static_assert(offsetof(KtDx11ShaderBase, m_cbBindingCount) == 0x1c, "m_cbBindingCount");
static_assert(offsetof(KtDx11ShaderBase, m_d3dShader) == 0x28, "m_d3dShader");

class KtDx11VertexShader : public KtDx11ShaderBase {
public:
    uint8_t pad_30[0x10];                        // +0x30
    void* m_inputSig;                            // +0x40
    uint32_t pad_48;                             // +0x48
    uint32_t m_clipPlaneCount;                   // +0x4c
};
static_assert(offsetof(KtDx11VertexShader, m_inputSig) == 0x40, "VS::m_inputSig");
static_assert(offsetof(KtDx11VertexShader, m_clipPlaneCount) == 0x4c, "VS::m_clipPlaneCount");

class KtDx11PixelShader : public KtDx11ShaderBase {
public:
    uint32_t m_alphaTestCBParam;                 // +0x30
};
static_assert(offsetof(KtDx11PixelShader, m_alphaTestCBParam) == 0x30, "PS::m_alphaTestCBParam");

class KtDx11HullShader : public KtDx11ShaderBase {
public:
    uint32_t m_patchControlPoints;               // +0x30
};

class KtDx11DomainShader : public KtDx11ShaderBase {
public:
    uint32_t pad_30;                             // +0x30
    uint32_t m_clipPlaneCount;                   // +0x34
};

class KtDx11GeometryShader : public KtDx11ShaderBase {
public:
    uint32_t m_pointSizeCBParam;                 // +0x30
    uint32_t m_invViewportCBParam;               // +0x34
    uint32_t m_pointSpriteModeCBParam;           // +0x38
    uint32_t pad_3c;                             // +0x3c
    uint32_t m_clipPlaneCount;                   // +0x40
};

class KtDx11ComputeShader : public KtDx11ShaderBase {
public:
};

class KtDx11VertexBuffer : public KtRefObject {
public:
    ID3D11Buffer* m_d3dBuf;                      // +0x10
    uint8_t pad_18[0x08];                        // +0x18
    uint32_t m_lastStride;                       // +0x20
    uint32_t m_inputSlotFlag;                    // +0x24
};

class KtDx11IndexBuffer : public KtRefObject {
public:
    ID3D11Buffer* m_d3dBuf;                      // +0x10
    DXGI_FORMAT m_format;                        // +0x18
    uint32_t m_indexCount;                       // +0x1c
};

struct KtDx11StructuredBuffer {
    uint8_t pad_00[0x18];                        // +0x00
    ID3D11Buffer* m_d3dBuf;                      // +0x18
    ID3D11ShaderResourceView* m_srv;             // +0x20
};

struct KtDx11BlendKey {
    uint32_t colorMask;                          // +0x00 (+0x2798)
    uint32_t flags;                              // +0x04 (+0x279c)
    uint32_t* rtFuncsPtr;                        // +0x08 (+0x27a0)
    uint32_t rtFuncs[7];                         // +0x10 (+0x27a8)
    uint32_t pad_2c;                             // +0x2c
};
static_assert(sizeof(KtDx11BlendKey) == 0x30, "KtDx11BlendKey size");

struct KtDx11DepthStencilKey {
    uint32_t flags;                              // +0x00 (+0x27c8)
    uint16_t frontOp;                            // +0x04 (+0x27cc)
    uint16_t backOp;                             // +0x06 (+0x27ce)
};
static_assert(sizeof(KtDx11DepthStencilKey) == 8, "KtDx11DepthStencilKey size");

struct KtDx11Annotation {
    virtual ~KtDx11Annotation() {}               // +0x00
    virtual void vfunc_08() = 0;                 // +0x08
    virtual void vfunc_10() = 0;                 // +0x10
    virtual void vfunc_18() = 0;                 // +0x18
    virtual void EndEvent() = 0;                 // +0x20
};

struct KtDx11SubTextureEntry {
    uint8_t pad_00[0x30];                        // +0x00
    ID3D11ShaderResourceView* m_srv;             // +0x30
    uint8_t pad_38[0x230];                       // +0x38
};
static_assert(sizeof(KtDx11SubTextureEntry) == 0x268, "KtDx11SubTextureEntry size");

struct KtDx11Texture {
    ID3D11Resource* m_resource;                  // +0x00
    ID3D11ShaderResourceView* m_srv;             // +0x08
    ID3D11ShaderResourceView* m_srgbSrv;         // +0x10
    ID3D11ShaderResourceView* m_altSrv;          // +0x18
    uint64_t m_pad_20;                           // +0x20
    uint64_t m_pad_28;                           // +0x28
    uint32_t m_pad_30;                           // +0x30
    uint16_t m_pad_34;                           // +0x34
    uint16_t m_flags;                            // +0x36
    uint64_t m_samplerKey;                       // +0x38
    uint8_t field_40;                            // +0x40
    uint8_t m_altFormat;                         // +0x41
    uint16_t m_pad_42;                           // +0x42
    uint32_t m_pad_44;                           // +0x44
    uint64_t m_pad_48;                           // +0x48
};
static_assert(sizeof(KtDx11Texture) == 0x50, "KtDx11Texture size");
static_assert(offsetof(KtDx11Texture, m_altSrv) == 0x18, "KtDx11Texture::m_altSrv");
static_assert(offsetof(KtDx11Texture, m_flags) == 0x36, "KtDx11Texture::m_flags");
static_assert(offsetof(KtDx11Texture, m_samplerKey) == 0x38, "KtDx11Texture::m_samplerKey");
static_assert(offsetof(KtDx11Texture, m_altFormat) == 0x41, "KtDx11Texture::m_altFormat");

struct KtDx11TextureHolder {
    uint8_t pad_00[0x10];                        // +0x00
    KtDx11Texture m_tex;                         // +0x10 (m_srv at +0x18)
    uint8_t pad_60_missing[0x08];                // +0x60 -> wait: m_tex is 0x50 bytes? Let's place subEntries at +0x58!
};

struct KtDx11TextureWithSlices {
    uint8_t pad_00[0x10];                        // +0x00
    KtDx11Texture m_tex;                         // +0x10 (+0x18 is m_tex.m_srv)
    // m_tex ends at +0x60; Wait: in 0x1402e2e70, r9+0x58 is KtDx11SubTextureEntry*!
};

struct KtDx11TextureSliceObj {
    uint8_t pad_00[0x10];                        // +0x00
    ID3D11Resource* m_resource;                  // +0x10 (passed as KtDx11Texture* to SetTexture)
    ID3D11ShaderResourceView* m_srv;             // +0x18
    uint8_t pad_20[0x38];                        // +0x20
    KtDx11SubTextureEntry* m_slices;             // +0x58
};
static_assert(offsetof(KtDx11TextureSliceObj, m_srv) == 0x18, "KtDx11TextureSliceObj::m_srv");
static_assert(offsetof(KtDx11TextureSliceObj, m_slices) == 0x58, "KtDx11TextureSliceObj::m_slices");

struct KtFloat4 {
    float x;
    float y;
    float z;
    float w;
};
static_assert(sizeof(KtFloat4) == 0x10, "KtFloat4 size");

struct KtDx11CallbackContext {
    ID3D11DeviceContext* d3dCtx;
    KtDx11ContextBase* ctx;
};
static_assert(sizeof(KtDx11CallbackContext) == 0x10, "KtDx11CallbackContext size");

class KtDx11ConstantBuffer {
public:
    uint8_t pad_00[0x10];                        // +0x00
    uint64_t m_size;                             // +0x10
    ID3D11Buffer* m_d3dBuf;                      // +0x18
    uint8_t pad_20[0x08];                        // +0x20
    void* m_cpuData;                             // +0x28
    uint32_t m_dirtySeq;                         // +0x30
    uint32_t m_uploadedSeq;                      // +0x34
};
static_assert(offsetof(KtDx11ConstantBuffer, m_size) == 0x10, "KtDx11ConstantBuffer::m_size");
static_assert(offsetof(KtDx11ConstantBuffer, m_d3dBuf) == 0x18, "KtDx11ConstantBuffer::m_d3dBuf");
static_assert(offsetof(KtDx11ConstantBuffer, m_cpuData) == 0x28, "KtDx11ConstantBuffer::m_cpuData");
static_assert(offsetof(KtDx11ConstantBuffer, m_dirtySeq) == 0x30, "KtDx11ConstantBuffer::m_dirtySeq");

struct KtDx11ContextCreateDesc {
    int32_t rtStackCapacity;                     // +0x00
    uint32_t samplerCacheMax;                    // +0x04
    uint32_t rsCacheMax;                         // +0x08
    uint32_t bsCacheMax;                         // +0x0c
    uint32_t dsCacheMax;                         // +0x10

    KtDx11ContextCreateDesc()
        : rtStackCapacity(0x20), samplerCacheMax(100), rsCacheMax(100), bsCacheMax(100), dsCacheMax(100) {}
};
static_assert(sizeof(KtDx11ContextCreateDesc) == 0x14, "KtDx11ContextCreateDesc size");

struct KtDx11CmdInitDesc {
    uint32_t field_00;                           // +0x00 (0x400)
    uint32_t field_04;                           // +0x04 (0x10)
    uint32_t cmdBufSize;                         // +0x08 (0x400000)
    uint32_t cmdBufWrapThreshold;                // +0x0c (0x40000)
    uint32_t drawKickInterval;                   // +0x10 (0x20)
    uint32_t kickRingCapacity;                   // +0x14 (0x80)
    int32_t threadPriorityIdx;                   // +0x18 (3)
    uint32_t threadStackSize;                    // +0x1c (0x10000)
    uint32_t fenceCountPerFrame;                 // +0x20 (8)
    uint32_t execQueueCapacity;                  // +0x24 (0x400)
    uint8_t useImmediateEvents;                  // +0x28 (0)
    uint8_t useImmediateContext;                 // +0x29 (0)
    uint8_t pad_2a[2];                           // +0x2a
    uint32_t field_2c;                           // +0x2c

    KtDx11CmdInitDesc()
        : field_00(0x400), field_04(0x10), cmdBufSize(0x400000), cmdBufWrapThreshold(0x40000),
          drawKickInterval(0x20), kickRingCapacity(0x80), threadPriorityIdx(3), threadStackSize(0x10000),
          fenceCountPerFrame(8), execQueueCapacity(0x400) {}
};
static_assert(sizeof(KtDx11CmdInitDesc) == 0x30, "KtDx11CmdInitDesc size");

struct KtDx11QueryPool {
    ID3D11Query** queries;                       // +0x00
    uint8_t* flags;                              // +0x08
};
static_assert(sizeof(KtDx11QueryPool) == 0x10, "KtDx11QueryPool size");

struct KtDx11FencePool {
    ID3D11Query** queries;                       // +0x00
    uint64_t* cmdFences;                         // +0x08
    uint32_t usedCount;                          // +0x10
    uint32_t pad_14;                             // +0x14
};
static_assert(sizeof(KtDx11FencePool) == 0x18, "KtDx11FencePool size");

struct KtDx11ExecItem {
    int32_t type;                                // +0x00
    uint32_t pad_04;                             // +0x04
    void* ptr;                                   // +0x08
};
static_assert(sizeof(KtDx11ExecItem) == 0x10, "KtDx11ExecItem size");

struct KtDx11ExecQueue {
    KtDx11ExecItem* items;                       // +0x00
    uint32_t count;                              // +0x08
    uint32_t executed;                           // +0x0c
};
static_assert(sizeof(KtDx11ExecQueue) == 0x10, "KtDx11ExecQueue size");

struct KtDx11KickEntry {
    uint32_t* start;                             // +0x00
    uint32_t* end;                               // +0x08
    KtDx11ContextBase* ctx;                      // +0x10
    ID3D11CommandList** outCmdList;              // +0x18
};
static_assert(sizeof(KtDx11KickEntry) == 0x20, "KtDx11KickEntry size");

struct KtDx11StateMapBase {
    void* m_root;                                // +0x00
    void* m_freeList;                            // +0x08
    void* m_blockList;                           // +0x10
    KtAllocator* m_allocator;                    // +0x18
    void* m_field_20;                            // +0x20
    uint32_t m_count;                            // +0x28
    uint32_t m_pad_2c;                           // +0x2c
};
static_assert(sizeof(KtDx11StateMapBase) == 0x30, "KtDx11StateMapBase size");

typedef uint32_t* (*KtDx11CmdHandler)(KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header);
extern KtDx11CmdHandler const g_ktglDx11CmdHandlers[105];

// ============================================================================
// External functions in other KTGL TUs
// ============================================================================

// From ktgl_core.cpp (0x1402b1bb0)
__forceinline uint64_t KtGetPerformanceCounter() {
    return static_cast<uint64_t>(KtglContext::GetTime());
}

// From ktgl_fs.cpp (tail of KtDx11ContextBase .obj)
void KtDx11ContextBase_FlushVS(KtDx11ContextBase* ctx, KtDx11VertexShader* vs, int32_t stage);   // 0x1402ca600
void KtDx11ContextBase_FlushGS(KtDx11ContextBase* ctx, KtDx11GeometryShader* gs, int32_t stage); // 0x1402ca570
void KtDx11ContextBase_FlushDS(KtDx11ContextBase* ctx, KtDx11DomainShader* ds, int32_t stage);   // 0x1402ca4e0
void KtDx11ContextBase_Begin2DBatch(KtDx11ContextBase* ctx);                           // 0x1402cb0b0
bool KtDx11ContextBase_BeginFrame(KtDx11ContextBase* ctx);                             // 0x1402cb3e0
void KtDx11ContextBase_FuncCB470(KtDx11ContextBase* ctx, uint32_t val);                // 0x1402cb470
void KtDx11ContextBase_BeginEvent(KtDx11ContextBase* ctx, uint32_t color, const char* name); // 0x1402cb500
void KtDx11ContextBase_BeginScene(KtDx11ContextBase* ctx, uint32_t flags, uint32_t color, float depth, uint32_t stencil); // 0x1402cb6a0

struct KtFenceHandle {
    uint64_t value;
    KtFenceHandle() : value(0) {}
    KtFenceHandle(uint64_t v) : value(v) {}
};
static_assert(sizeof(KtFenceHandle) == 8, "KtFenceHandle size");

class KtDx11InputSignature {
public:
    ID3D11InputLayout* GetInputLayout(KtDx11VertexDecl* decl, const KtDx11VertexShader* vs, const uint32_t* stepRates, KtCriticalSectionObj* lock); // 0x1402fa8c0
};

// From ktgl_dx11_device.cpp
bool KtDx11SetDebugNameF(ID3D11DeviceChild* obj, const char* fmt, ...);                // 0x1402f98c0

// Canonical __forceinline wrappers forwarding to KtDx11Device / KtDx11InputSignature methods
__forceinline void KtDx11Device_BeginFrameStats(KtDx11Device* dev) {
    dev->BeginGpuTimestampQuery();
}
__forceinline ID3D11BlendState* KtDx11Device_CreateBlendState(KtDx11Device* dev, const KtDx11BlendKey* key) {
    return dev->CreateBlendState(key);
}
__forceinline KtDx11ContextBase* KtDx11Device_CreateDeferredContext(
    KtDx11Device* dev, const KtDx11ContextCreateDesc* ctxDesc,
    const KtDx11CmdInitDesc* initDesc, bool deferred) {
    return dev->CreateDeferredContext(reinterpret_cast<const uint32_t*>(ctxDesc), const_cast<KtDx11CmdInitDesc*>(initDesc), deferred);
}
__forceinline ID3D11DepthStencilState* KtDx11Device_CreateDepthStencilState(KtDx11Device* dev, const KtDx11DepthStencilKey* key) {
    return dev->CreateDepthStencilState(key);
}
__forceinline bool KtDx11Device_EnsureExternalDevice(KtDx11Device* dev) {
    return dev->SyncExternalRenderTargets();
}
__forceinline KtDx11IndexBuffer* KtDx11Device_CreateIndexBuffer(KtDx11Device* dev, const void* initData, size_t byteSize, uint32_t fmt, uint32_t usage) {
    return dev->CreateIndexBuffer(initData, byteSize, static_cast<int32_t>(fmt), usage);
}
__forceinline ID3D11RasterizerState* KtDx11Device_CreateRasterizerState(KtDx11Device* dev, const uint64_t* key) {
    return dev->CreateRasterizerState(reinterpret_cast<const KtDx11RasterizerKey*>(key));
}
__forceinline ID3D11SamplerState* KtDx11Device_CreateSamplerState(KtDx11Device* dev, const uint64_t* key) {
    return dev->CreateSamplerState(key);
}
__forceinline ID3D11ShaderResourceView* KtDx11Device_CreateSrv2D(
    KtDx11Device* dev, ID3D11Resource* res, uint32_t fmt, uint32_t flags, uint32_t mips, bool isArray) {
    return dev->CreateTex2DSRVByKtFmt(static_cast<ID3D11Texture2D*>(res), static_cast<int32_t>(fmt), static_cast<int32_t>(flags), mips, isArray);
}
__forceinline ID3D11ShaderResourceView* KtDx11Device_CreateSrvCube(
    KtDx11Device* dev, ID3D11Resource* res, uint32_t fmt, uint32_t flags, uint32_t mips, bool isArray) {
    return dev->CreateTexCubeSRV(static_cast<ID3D11Texture2D*>(res), static_cast<int32_t>(fmt), static_cast<int32_t>(flags), mips, isArray);
}
__forceinline ID3D11ShaderResourceView* KtDx11Device_CreateSrv3D(
    KtDx11Device* dev, ID3D11Resource* res, uint32_t fmt, uint32_t flags, uint32_t mips) {
    return dev->CreateTex3DSRV(static_cast<ID3D11Texture3D*>(res), static_cast<int32_t>(fmt), static_cast<int32_t>(flags), mips);
}
__forceinline KtDx11VertexBuffer* KtDx11Device_CreateVertexBuffer(KtDx11Device* dev, const void* initData, size_t byteSize, uint32_t usage) {
    return dev->CreateVertexBufferSimple(initData, byteSize, usage);
}
__forceinline void KtDx11Device_DestroyContext(KtDx11Device* dev, KtDx11ContextBase* ctx) {
    dev->DestroyDeferredContext(ctx);
}
__forceinline void KtDx11Device_DrawStatsOverlay(KtDx11Device* dev) {
    dev->DrawDebugOverlay();
}
__forceinline void KtDx11Device_EndFrameQueries(KtDx11Device* dev) {
    dev->EndGpuTimestampQueries();
}
__forceinline bool KtDx11Device_InitPixFunctions(KtDx11Device* dev, void** outBegin, void (**outEnd)()) {
    return dev->LoadD3D9PerfMarkers(outBegin, reinterpret_cast<void**>(outEnd));
}
__forceinline void KtDx11Device_UpscalePass(KtDx11Device* dev) {
    dev->BlitOffscreenToBackBuffer();
}
__forceinline ID3D11InputLayout* KtDx11GetInputLayout(void* inputSig, void* ib, KtDx11VertexShader* vs, uint32_t* vbInputFlags, void* cache) {
    return reinterpret_cast<KtDx11InputSignature*>(inputSig)->GetInputLayout(
        reinterpret_cast<KtDx11VertexDecl*>(ib), vs, vbInputFlags, reinterpret_cast<KtCriticalSectionObj*>(cache));
}

// ============================================================================
// KtDx11ContextBase (vtable 0x1405bbd28, size 0x2b10)
// ============================================================================
class KtDx11ContextBase : public KtSyncRefObject {
public:
    ID3D11DeviceContext* m_d3dCtx;               // +0x0010
    KtDx11Allocator* m_allocator;                // +0x0018
    ID3D11Device* m_d3dDevice;                   // +0x0020
    uint8_t m_isDeferred;                        // +0x0028
    uint8_t pad_29[7];                           // +0x0029
    KtCriticalSectionObj* m_cs;                  // +0x0030
    KtDx11ContextCreateDesc m_ctxDesc;           // +0x0038 (0x14 bytes -> +0x4c)
    KtDx11CmdInitDesc m_initDesc;                // +0x004c (0x30 bytes -> +0x7c)
    uint32_t m_ownerThreadId;                    // +0x007c
    KtDx11RtStackEntry* m_rtStack;               // +0x0080
    int32_t m_rtStackCapacity;                   // +0x0088
    int32_t m_rtStackTop;                        // +0x008c
    KtDx11IndexBuffer* m_inputLayout;            // +0x0090 (actually current IB!)
    void* m_indexBuffer;                         // +0x0098 (actually current VertexDecl/Layout!)
    void* m_field_a0;                            // +0x00a0
    KtDx11VertexShader* m_vertexShader;          // +0x00a8
    KtDx11VertexShader* m_savedVertexShader;     // +0x00b0
    KtDx11PixelShader* m_pixelShader;            // +0x00b8
    KtDx11PixelShader* m_pixelShaderOverride;    // +0x00c0
    KtDx11HullShader* m_hullShader;              // +0x00c8
    KtDx11DomainShader* m_domainShader;          // +0x00d0
    KtDx11GeometryShader* m_geometryShader;      // +0x00d8
    KtDx11ComputeShader* m_computeShader;        // +0x00e0
    uint32_t m_cullMode;                         // +0x00e8
    uint32_t m_fillMode;                         // +0x00ec
    uint32_t m_field_f0;                         // +0x00f0
    uint32_t m_blendFunc[8];                     // +0x00f4 (0x20 -> +0x114)
    uint32_t m_stencilFront[3];                  // +0x0114 (0x0c -> +0x120)
    uint32_t m_stencilBack[3];                   // +0x0120 (0x0c -> +0x12c)
    uint32_t m_stencilRef;                       // +0x012c
    uint32_t m_alphaTestFunc;                    // +0x0130
    uint32_t m_alphaTestRef;                     // +0x0134
    uint32_t m_depthFunc;                        // +0x0138
    float m_vpMinDepth[16];                      // +0x013c (0x40 -> +0x17c)
    float m_vpMaxDepth[16];                      // +0x017c (0x40 -> +0x1bc)
    bool m_depthClipEnable;                      // +0x01bc
    bool m_stencilEnable;                        // +0x01bd
    bool m_alphaTestEnable;                      // +0x01be
    bool m_depthTestEnable;                      // +0x01bf
    bool m_blendEnable[8];                       // +0x01c0
    uint8_t m_colorWriteRGB[8];                  // +0x01c8
    bool m_colorWriteAlpha[8];                   // +0x01d0
    bool m_depthWriteEnable;                     // +0x01d8
    bool m_scissorEnable;                        // +0x01d9
    uint8_t m_field_1da;                         // +0x01da
    bool m_depthBiasEnable;                      // +0x01db
    uint8_t pad_1dc[4];                          // +0x01dc
    uint32_t m_field_1e0;                        // +0x01e0
    int32_t m_fixedPsMode;                       // +0x01e4
    float m_depthBias;                           // +0x01e8
    float m_slopeScaledDepthBias;                // +0x01ec
    uint32_t m_clipPlaneMask;                    // +0x01f0
    uint8_t pad_1f4[0x0c];                       // +0x01f4
    float m_clipPlanes[8][4];                    // +0x0200 (0x80 -> +0x280)
    uint32_t m_pointSpriteMode;                  // +0x0280
    float m_pointSize;                           // +0x0284
    void* m_field_288[3];                        // +0x0288 (0x18 -> +0x2a0)
    uint32_t m_field_2a0[3];                     // +0x02a0 (0x0c -> +0x2ac)
    uint32_t pad_2ac;                            // +0x02ac
    KtDx11VertexBuffer* m_vertexBuffers[32];     // +0x02b0 (0x100 -> +0x3b0)
    uint32_t m_vbStrides[32];                    // +0x03b0 (0x80 -> +0x430)
    uint32_t m_vbOffsets[32];                    // +0x0430 (0x80 -> +0x4b0)
    uint32_t m_vbInputFlags[32];                 // +0x04b0 (0x80 -> +0x530)
    ID3D11ShaderResourceView* m_srvs[6][128];    // +0x0530 (0x1800 -> +0x1d30)
    uint64_t m_samplerKeys[6][16];               // +0x1d30 (0x300 -> +0x2030)
    uint32_t m_srvDirty[6];                      // +0x2030 (sampler batch depth)
    uint32_t m_samplerDirty[6];                  // +0x2048 (sampler dirty bitmask)
    ID3D11UnorderedAccessView* m_csUavs[8];      // +0x2060
    ID3D11UnorderedAccessView* m_omUavs[8];      // +0x20a0
    uint32_t m_field_20e0;                       // +0x20e0 (omUavCount)
    uint32_t pad_20e4;                           // +0x20e4
    ID3D11Buffer* m_d3dCBs[6][14];               // +0x20e8 (0x2a0 -> +0x2388)
    uint8_t* m_cbShadowBufs[6][14];              // +0x2388 (0x2a0 -> +0x2628)
    uint32_t m_cbDirtyMask[6];                   // +0x2628 (0x18 -> +0x2640)
    uint32_t m_cbSizes[6][14];                   // +0x2640 (0x150 -> +0x2790)
    uint64_t m_rsKey;                            // +0x2790
    KtDx11BlendKey m_bsKey;                      // +0x2798 (0x30 -> +0x27c8)
    KtDx11DepthStencilKey m_dsKey;               // +0x27c8 (0x08 -> +0x27d0)
    int32_t m_primTopology;                      // +0x27d0
    uint8_t pad_27d4[0x0c];                      // +0x27d4
    float m_clipPlanesActive[8][4];              // +0x27e0 (0x80 -> +0x2860)
    float m_alphaTestRefFloat;                   // +0x2860
    uint32_t pad_2864;                           // +0x2864
    ID3D11Buffer* m_soBuffers[4];                // +0x2868
    uint32_t m_soOffsets[4];                     // +0x2888
    uint32_t m_field_2898;                       // +0x2898 (patchControlPoints)
    uint32_t m_stateDirty;                       // +0x289c
    ID3D11SamplerState* m_defaultSampler;        // +0x28a0
    KtDx11StateMapBase m_samplerMap;             // +0x28a8 (0x30 -> +0x28d8)
    KtDx11StateMapBase m_rsMap;                  // +0x28d8 (0x30 -> +0x2908)
    KtDx11StateMapBase m_bsMap;                  // +0x2908 (0x30 -> +0x2938)
    void* m_field_2938;                          // +0x2938
    uint32_t m_field_2940;                       // +0x2940
    uint32_t pad_2944;                           // +0x2944
    KtDx11StateMapBase m_dsMap;                  // +0x2948 (0x30 -> +0x2978)
    uint8_t m_in2DBatch;                         // +0x2978
    uint8_t pad_2979[7];                         // +0x2979
    KtDx11VertexShader* m_default2DVS;           // +0x2980
    KtDx11PixelShader* m_default2DPS[10];        // +0x2988 (0x50 -> +0x29d8)
    uint32_t m_2dViewportCBParam;                // +0x29d8
    uint32_t m_2dFactorCBParam;                  // +0x29dc
    float m_2dScaleX;                            // +0x29e0
    float m_2dScaleY;                            // +0x29e4
    uint64_t pad_29e8;                           // +0x29e8
    KtFloat4 m_2dFactor;                         // +0x29f0 (0x10 -> +0x2a00)
    KtSyncRefObject* m_quadIB;                   // +0x2a00
    KtDx11VertexBuffer* m_dynVB;                 // +0x2a08
    KtDx11IndexBuffer* m_dynIB;                  // +0x2a10
    uint32_t m_dynVBMaxVerts;                    // +0x2a18
    uint32_t m_dynIBMaxIndices;                  // +0x2a1c
    void* m_batchVertCount;                      // +0x2a20 (mappedVB ptr!)
    void* m_mappedIB;                            // +0x2a28
    uint32_t m_dynVBStart;                       // +0x2a30
    uint32_t m_dynIBStart;                       // +0x2a34
    uint32_t m_dynVBCur;                         // +0x2a38
    uint32_t m_dynIBCur;                         // +0x2a3c
    uint32_t m_batchPrimType;                    // +0x2a40
    uint32_t pad_2a44;                           // +0x2a44
    KtDx11IndexBuffer* m_quadListIB;             // +0x2a48
    uint32_t m_quadListMax;                      // +0x2a50
    uint32_t pad_2a54;                           // +0x2a54
    KtDx11IndexBuffer* m_triFanIB;               // +0x2a58
    uint32_t m_triFanMax;                        // +0x2a60
    uint32_t pad_2a64;                           // +0x2a64
    bool m_saved2DDepthTest;                     // +0x2a68
    uint8_t pad_2a69[3];                         // +0x2a69
    uint32_t m_saved2DCullMode;                  // +0x2a6c
    void* m_saved2DIB;                           // +0x2a70
    KtDx11VertexBuffer* m_saved2DVB0;            // +0x2a78
    uint32_t m_saved2DVB0Offset;                 // +0x2a80
    uint32_t m_saved2DVB0Stride;                 // +0x2a84
    KtDx11IndexBuffer* m_saved2DInputLayout;     // +0x2a88
    uint32_t m_saved2DClipPlaneMask;             // +0x2a90
    uint32_t pad_2a94;                           // +0x2a94
    uint8_t m_field_2a98;                        // +0x2a98
    uint8_t pad_2a99[3];                         // +0x2a99
    uint32_t m_curFrameSlot;                     // +0x2a9c
    uint32_t m_tsCountPerFrame;                  // +0x2aa0
    uint32_t pad_2aa4;                           // +0x2aa4
    KtDx11QueryPool* m_tsPools;                  // +0x2aa8
    void* m_tsResults;                           // +0x2ab0
    uint8_t pad_2ab8[0x08];                      // +0x2ab8
    KtDx11QueryPool* m_psPools;                  // +0x2ac0
    void* m_psResults;                           // +0x2ac8
    uint32_t m_curStatDrawCalls;                 // +0x2ad0
    uint32_t m_curStatPrims;                     // +0x2ad4
    uint32_t m_curStatVerts;                     // +0x2ad8
    uint32_t m_statDrawCalls;                    // +0x2adc
    uint32_t m_statPrims;                        // +0x2ae0
    uint32_t m_statVerts;                        // +0x2ae4
    uint8_t m_pixEventEnabled;                   // +0x2ae8
    uint8_t pad_2ae9[7];                         // +0x2ae9
    void* m_pixBeginEvent;                       // +0x2af0
    void (*m_pixEndEvent)();                     // +0x2af8
    KtDx11Annotation* m_annotation;              // +0x2b00
    uint8_t pad_2b08[8];                         // +0x2b08

    KtDx11ContextBase();                                                         // 0x1402ca690 (ktgl_fs.cpp)
    virtual ~KtDx11ContextBase();                                                // 0x1402cacd0 (ktgl_fs.cpp)
    virtual void Destroy();                                                      // 0x1402d6470
    virtual bool InitCreate(const KtDx11ContextCreateDesc* desc, void* a3, void* a4, void* a5); // 0x1402d4dc0
    virtual bool InitResources(const KtDx11CmdInitDesc* desc, KtDx11Device* dev, int32_t frameCount); // 0x1402d7720
    virtual void ShutdownContext();                                              // 0x1402db580
    virtual bool ResizeConstantBuffer(uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5); // 0x1402d3710

    // Base context methods referenced by KtDx11CmdContext & handlers
    __declspec(noinline) bool PushRTsAndDSBase(KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount, bool resetVp, uint32_t clearFlags, uint32_t clearColor, float clearDepth, uint32_t clearStencil); // 0x1402cc000
    __declspec(noinline) void UpdateAlphaTestConst();                                                            // 0x1402cc110
    __declspec(noinline) void UpdateClipPlanesConst();                                                           // 0x1402cc220
    __declspec(noinline) void UpdateDepthBias();                                                                 // 0x1402cc370
    __declspec(noinline) int64_t ReadbackSurface(void* dst, int32_t rtIdx, uint32_t rowPitch);                   // 0x1402cc4f0
    __declspec(noinline) void BindShaderCBs(uint32_t stage, KtDx11ShaderBase* shader);                           // 0x1402cc840
    __declspec(noinline) bool ValidateRTStackPush(KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount);      // 0x1402cc8d0
    __declspec(noinline) bool ResetAllBindings();                                                                // 0x1402cc990
    __declspec(noinline) void ClearTargets(uint32_t flags, uint32_t color, float depth, uint32_t stencil);       // 0x1402ccd80
    __declspec(noinline) void CopyResourceBase(void* dst, void* src);                                            // 0x1402cd870
    __declspec(noinline) void CopyRenderTargetBase(int32_t rtIdx, const KtRect* srcRect, KtDx11Surface* dstSurf, const KtRect* dstRect); // 0x1402cd890
    __declspec(noinline) void CopyDepthTargetBase(const KtRect* srcRect, KtDx11Surface* dstSurf, const KtRect* dstRect); // 0x1402ce330
    __declspec(noinline) bool CreateQuadListIB(uint32_t quadCount);                                              // 0x1402cf1e0
    __declspec(noinline) bool CreateTriFanIB(uint32_t vertCount);                                                // 0x1402cf390
    __declspec(noinline) void Dispatch(uint32_t x, uint32_t y, uint32_t z);                                      // 0x1402d1370
    __declspec(noinline) void DrawLineBase(float x0, float y0, float x1, float y1, KtColor color, float z);      // 0x1402d1400
    __declspec(noinline) void DrawQuadBase(const float* pos, const float* uv, KtColor color, float z);           // 0x1402d1580
    __declspec(noinline) void DrawQuad8Base(const float* pos, const float* uv, KtColor color, float z);          // 0x1402d1670
    __declspec(noinline) void DrawQuadIBase(const int32_t* pos, const float* uv, KtColor color, float z);        // 0x1402d16b0
    __declspec(noinline) void DrawQuad4CIBase(const int32_t* pos, const float* uv, const KtColor* colors, float z); // 0x1402d17b0
    __declspec(noinline) void DrawQuad8IBase(const int32_t* pos, const float* uv, KtColor color, float z);       // 0x1402d1860
    __declspec(noinline) void DrawQuad4CBase(const float* pos, const float* uv, const KtColor* colors, float z); // 0x1402d1930
    __declspec(noinline) void Draw2DBatchCmd(void* arg, uint32_t a3, uint32_t a4);                               // 0x1402d1b80
    __declspec(noinline) void DrawTri3CBase(const float* pos, const float* uv, const KtColor* colors, float z);  // 0x1402d1d70
    __declspec(noinline) void DrawTriBase(const float* pos, const float* uv, KtColor color, float z);            // 0x1402d1d80
    __declspec(noinline) void DrawTri3CIBase(const int32_t* pos, const float* uv, const KtColor* colors, float z); // 0x1402d1de0
    __declspec(noinline) void DrawTriIBase(const int32_t* pos, const float* uv, KtColor color, float z);         // 0x1402d1ea0
    __declspec(noinline) void DrawTri3CFBase(const float* pos, const float* uv, const KtColor* colors, float z); // 0x1402d1f70
    __declspec(noinline) void DrawAuto2(uint32_t primType);                                                      // 0x1402d2170
    __declspec(noinline) void DrawIndexed(uint32_t primType, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6); // 0x1402d21b0
    __declspec(noinline) void DrawIndexedInstanced(uint32_t primType, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7); // 0x1402d2200
    __declspec(noinline) void DrawAuto(uint32_t primType, uint32_t count);                                       // 0x1402d2260
    __declspec(noinline) void DrawIndexedInstancedIndirect(uint32_t primType, void* buf, uint32_t offset);       // 0x1402d22d0
    __declspec(noinline) void Draw(uint32_t primType, uint32_t count, uint32_t start);                           // 0x1402d2330
    __declspec(noinline) void DrawInstanced(uint32_t primType, uint32_t vCount, uint32_t iCount, uint32_t vStart, uint32_t iStart); // 0x1402d2390
    __declspec(noinline) void DrawInstancedIndirect(uint32_t primType, void* buf, uint32_t offset);              // 0x1402d2400
    __declspec(noinline) void DrawUserPrimitivesBase(uint32_t primType, uint32_t count, const void* verts, uint32_t stride); // 0x1402d2460
    __declspec(noinline) void SetBlendEnable(int32_t rtIdx, bool enable);                                        // 0x1402d2650
    __declspec(noinline) void SetAlphaTestEnable(bool enable);                                                   // 0x1402d26f0
    __declspec(noinline) void SetAlphaToCoverageEnable(bool enable);                                             // 0x1402d2790
    __declspec(noinline) void SetMultisampleEnable(bool enable);                                                 // 0x1402d2830
    __declspec(noinline) void SetClipPlaneMask(uint32_t mask);                                                   // 0x1402d28b0
    __declspec(noinline) void SetDepthBiasEnable(bool enable);                                                   // 0x1402d2950
    __declspec(noinline) void SetDepthClipEnable(bool enable);                                                   // 0x1402d29b0
    __declspec(noinline) bool SetPixEnabled(bool enable);                                                        // 0x1402d2a20
    __declspec(noinline) void SetColorWriteMaskRGB(int32_t rtIdx, uint8_t rgb, bool a);                          // 0x1402d2ab0
    __declspec(noinline) void SetColorWriteMask(int32_t rtIdx, uint8_t r, uint8_t g, uint8_t b, bool a);         // 0x1402d2ae0
    __declspec(noinline) void SetDepthWriteEnable(bool enable);                                                  // 0x1402d2be0
    __declspec(noinline) void SetScissorEnable(bool enable);                                                     // 0x1402d2c50
    __declspec(noinline) void SetStencilEnable(bool enable);                                                     // 0x1402d2cc0
    __declspec(noinline) void SetDepthTestEnable(bool enable);                                                   // 0x1402d2d30
    __declspec(noinline) void End2DBatch();                                                                      // 0x1402d2da0
    __declspec(noinline) void DispatchIndirectOrSync(uint32_t flags);                                            // 0x1402d3060
    __declspec(noinline) bool EndPipelineStatsBase(uint32_t idx);                                                // 0x1402d3070
    __declspec(noinline) void FuncD30F0(uint32_t val);                                                           // 0x1402d30f0
    __declspec(noinline) void EndEvent();                                                                        // 0x1402d31e0
    __declspec(noinline) void EndSceneBase(uint32_t flags);                                                      // 0x1402d3250
    __declspec(noinline) void PopRenderTargetBase(uint32_t flags);                                               // 0x1402d3480
    __declspec(noinline) void PopRenderTargetImpl(uint32_t flags);                                               // 0x1402d3490
    __declspec(noinline) ID3D11BlendState* GetOrCreateBlendState(const KtDx11BlendKey* key);                     // 0x1402d3c70
    __declspec(noinline) ID3D11DepthStencilState* GetOrCreateDepthStencilState(const KtDx11DepthStencilKey* key); // 0x1402d3e20
    __declspec(noinline) ID3D11RasterizerState* GetOrCreateRasterizerState(const uint64_t* key);                 // 0x1402d3fa0
    __declspec(noinline) ID3D11SamplerState* GetOrCreateSamplerState(const uint64_t* key);                       // 0x1402d4120
    __declspec(noinline) void Flush2DBatch();                                                                    // 0x1402d42b0
    __declspec(noinline) void FlushStageCBs(int32_t stage, KtDx11ShaderBase* shader);                            // 0x1402d44e0
    __declspec(noinline) KtDx11Surface* GetCurrentDepthSurface();                                                // 0x1402d4740
    __declspec(noinline) KtDx11Device* GetDevice();                                                              // 0x1402d47d0
    __declspec(noinline) KtViewportDesc* GetCurrentViewport(KtViewportDesc* outVp);                              // 0x1402d4920
    __declspec(noinline) bool MapDynamicBuffers();                                                               // 0x1402d6490
    __declspec(noinline) void SetSamplerBorderColor(uint32_t slot, uint32_t color);                              // 0x1402d65d0
    __declspec(noinline) void SetSamplerMaxAnisotropy(uint32_t slot, uint32_t aniso);                            // 0x1402d66a0
    __declspec(noinline) void SetSamplerMipLodBias(uint32_t slot, float bias);                                   // 0x1402d6780
    __declspec(noinline) void SetSamplerFilter(uint32_t slot, uint32_t minF, uint32_t magF, uint32_t mipF);      // 0x1402d68a0
    __declspec(noinline) void SetSamplerAddress(uint32_t slot, uint32_t u, uint32_t v, uint32_t w);              // 0x1402d69e0
    __declspec(noinline) void PopRenderTarget();                                                                 // 0x1402d6b20
    __declspec(noinline) bool PrepareDraw(uint32_t primType);                                                    // 0x1402d6b90
    __declspec(noinline) KtDx11RtStackEntry* PushRenderTarget(
        KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount);                                                // 0x1402d6e30
    __declspec(noinline) void RestoreDeferredState();                                                            // 0x1402d6ef0
    __declspec(noinline) bool Init2DResources(const KtDx11CmdInitDesc* desc, KtDx11Device* dev);                 // 0x1402d74e0
    __declspec(noinline) void ClearCachedBindings();                                                             // 0x1402d7c20
    __declspec(noinline) void Set2DFactor(const KtFloat4* factor);                                               // 0x1402d8210
    __declspec(noinline) void SetSavedVertexShader(void* vs);                                                    // 0x1402d8300
    __declspec(noinline) void Set2DDepthRange(float a, float b);                                                 // 0x1402d83d0
    __declspec(noinline) void SetFixedPixelShader(int32_t mode, void* ps);                                       // 0x1402d84b0
    __declspec(noinline) void Update2DViewportConst(const KtRect* vp);                                           // 0x1402d8560
    __declspec(noinline) void SetBlendFuncAll(uint32_t func);                                                    // 0x1402d8620
    __declspec(noinline) void SetBlendFunc(int32_t rtIdx, uint32_t func);                                        // 0x1402d8710
    __declspec(noinline) void SetAlphaTestFunc(uint32_t func, uint32_t ref);                                     // 0x1402d8860
    __declspec(noinline) void SetStructuredBuffer(uint32_t stage, uint32_t slot, void* buf);                     // 0x1402d89d0
    __declspec(noinline) void SetComputeUav(uint32_t slot, void* uav);                                           // 0x1402d8a90
    __declspec(noinline) void SetClipPlane(int32_t idx, const float* plane);                                     // 0x1402d8b30
    __declspec(noinline) void SetConstantBuffer(uint32_t stage, uint32_t slot, KtDx11ConstantBuffer* cb);        // 0x1402d8c30
    __declspec(noinline) void SetCullMode(uint32_t mode);                                                        // 0x1402d8d10
    __declspec(noinline) void SetDepthBias(float bias, float slope);                                             // 0x1402d8d50
    __declspec(noinline) void SetFillMode(uint32_t mode);                                                        // 0x1402d8dd0
    __declspec(noinline) void SetComputeShader(void* cs);                                                        // 0x1402d8e50
    __declspec(noinline) void SetDomainShader(void* ds);                                                         // 0x1402d8ee0
    __declspec(noinline) void SetGeometryShader(void* gs);                                                       // 0x1402d8f90
    __declspec(noinline) void SetHullShader(void* hs);                                                           // 0x1402d9160
    __declspec(noinline) void SetPixelShader(void* ps);                                                          // 0x1402d9220
    __declspec(noinline) void SetVertexShader(void* vs);                                                         // 0x1402d9310
    __declspec(noinline) void SetInputLayout(void* il);                                                          // 0x1402d93f0
    __declspec(noinline) void ResetDefault2DStatesBase();                                                        // 0x1402d9440
    __declspec(noinline) void ResetStatesBase();                                                                 // 0x1402d9700
    __declspec(noinline) void SetSamplerState(uint32_t slot, void* sampler);                                     // 0x1402d9a90
    __declspec(noinline) void SetSampleMaskOrFactor(float val);                                                  // 0x1402d9ba0
    __declspec(noinline) void SetAlphaToCoverage(uint32_t val);                                                  // 0x1402d9c20
    __declspec(noinline) void ApplyRenderTargets();                                                              // 0x1402d9c80
    __declspec(noinline) void SetScissorRect(const KtRect* rect);                                                // 0x1402d9e60
    __declspec(noinline) void SetScissorRects(uint32_t count, const KtRect* rects);                              // 0x1402d9ef0
    __declspec(noinline) void ApplyScissorRects(uint32_t count, const KtRect* rects);                            // 0x1402d9fc0
    __declspec(noinline) void SetStencilFront(uint32_t a, uint32_t b, uint32_t c);                               // 0x1402da0a0
    __declspec(noinline) void SetStencilBack(uint32_t a, uint32_t b, uint32_t c);                                // 0x1402da190
    __declspec(noinline) void SetTextureSliceBase(uint32_t stage, uint32_t slot, KtDx11TextureSliceObj* texObj, int32_t sliceIdx); // 0x1402da2c0
    __declspec(noinline) void SetStencilRef(uint32_t ref);                                                       // 0x1402da340
    __declspec(noinline) void SetStreamOutBuffer(uint32_t slot, void* buf, uint32_t offset);                     // 0x1402da3b0
    __declspec(noinline) void SetTexture(uint32_t stage, uint32_t slot, KtDx11Texture* tex);                     // 0x1402da420
    __declspec(noinline) void SetTextureWithFormatBase(uint32_t stage, uint32_t slot, KtDx11Texture* tex, uint32_t fmt); // 0x1402da630
    __declspec(noinline) void SetTextureWithSampler(uint32_t stage, uint32_t slot, void* tex);                   // 0x1402da8f0
    __declspec(noinline) bool WriteTimestampBase(uint32_t idx);                                                  // 0x1402da9d0
    __declspec(noinline) void SetIndexBuffer(void* ib);                                                          // 0x1402daa50
    __declspec(noinline) void SetVertexBuffer(uint32_t slot, void* vb, uint32_t stride, uint32_t offset, uint32_t flag); // 0x1402daa70
    __declspec(noinline) void SetViewport(const KtViewportDesc* vp);                                             // 0x1402daba0
    __declspec(noinline) void SetViewports(uint32_t count, const KtViewportDesc* vps);                           // 0x1402dad70
    __declspec(noinline) void ApplyViewports(uint32_t count, const KtRect* vps);                                 // 0x1402db1a0
    __declspec(noinline) void SetDepthFunc(uint32_t func);                                                       // 0x1402db510
    __declspec(noinline) void UnbindResourceFromSrvs(ID3D11Resource* res);                                       // 0x1402dbc20
};
static_assert(sizeof(KtDx11ContextBase) == 0x2b10, "KtDx11ContextBase size");
static_assert(offsetof(KtDx11ContextBase, m_ctxDesc) == 0x38, "m_ctxDesc");
static_assert(offsetof(KtDx11ContextBase, m_initDesc) == 0x4c, "m_initDesc");
static_assert(offsetof(KtDx11ContextBase, m_ownerThreadId) == 0x7c, "m_ownerThreadId");
static_assert(offsetof(KtDx11ContextBase, m_rtStack) == 0x80, "m_rtStack");
static_assert(offsetof(KtDx11ContextBase, m_srvs) == 0x530, "m_srvs");
static_assert(offsetof(KtDx11ContextBase, m_samplerKeys) == 0x1d30, "m_samplerKeys");
static_assert(offsetof(KtDx11ContextBase, m_d3dCBs) == 0x20e8, "m_d3dCBs");
static_assert(offsetof(KtDx11ContextBase, m_cbShadowBufs) == 0x2388, "m_cbShadowBufs");
static_assert(offsetof(KtDx11ContextBase, m_cbDirtyMask) == 0x2628, "m_cbDirtyMask");
static_assert(offsetof(KtDx11ContextBase, m_samplerMap) == 0x28a8, "m_samplerMap");
static_assert(offsetof(KtDx11ContextBase, m_dsMap) == 0x2948, "m_dsMap");
static_assert(offsetof(KtDx11ContextBase, m_curFrameSlot) == 0x2a9c, "m_curFrameSlot");
static_assert(offsetof(KtDx11ContextBase, m_pixEventEnabled) == 0x2ae8, "m_pixEventEnabled");

// ============================================================================
// KtDx11CmdContext (vtable 0x1405bc220, size 0x2ec0)
// Compiler-synthesized scalar deleting dtor: KTGL 0x1402de590 (73B)
// ============================================================================
class KtDx11CmdContext : public KtDx11ContextBase {
public:
    HANDLE m_threadHandle;                       // +0x2b10
    HANDLE m_semaphore;                          // +0x2b18
    uint32_t m_activeBufferIdx;                  // +0x2b20
    uint32_t pad_2b24;                           // +0x2b24
    KtDx11ContextBase* m_deferredContexts[1];    // +0x2b28
    uint32_t* m_cmdBufBases[1];                  // +0x2b30
    KtDx11ExecQueue m_execQueues[1];             // +0x2b38 (0x10 -> +0x2b48)
    uint32_t* m_cmdKickStart;                    // +0x2b48
    uint32_t* m_cmdBufEnd;                       // +0x2b50
    uint32_t* m_cmdPtr;                          // +0x2b58
    uint32_t* m_cmdChunkStart;                   // +0x2b60
    uint32_t m_drawsUntilKick;                   // +0x2b68
    uint32_t pad_2b6c;                           // +0x2b6c
    KtDx11KickEntry* m_kickRing;                 // +0x2b70
    uint32_t m_kickWriteIdx;                     // +0x2b78
    uint32_t m_kickReadIdx;                      // +0x2b7c
    KtDx11Texture* m_boundTextures[6][16];       // +0x2b80 (0x300 -> +0x2e80)
    KtDx11FencePool* m_fencePools;               // +0x2e80
    uint32_t m_frameSeq;                         // +0x2e88
    uint32_t m_kickCountCur;                     // +0x2e8c
    uint32_t m_kickCountPrev;                    // +0x2e90
    uint32_t m_wrapCountCur;                     // +0x2e94
    uint32_t m_wrapCountPrev;                    // +0x2e98
    uint32_t m_stallCountCur;                    // +0x2e9c
    uint32_t m_stallCountPrev;                   // +0x2ea0
    uint32_t pad_2ea4;                           // +0x2ea4
    uint64_t m_field_2ea8;                       // +0x2ea8
    uint64_t m_field_2eb0;                       // +0x2eb0
    uint32_t m_chunkCount;                       // +0x2eb8
    uint32_t m_field_2ebc;                       // +0x2ebc

    KtDx11CmdContext();                                                          // 0x1402de420
    virtual ~KtDx11CmdContext();                                                 // 0x1402de560 (SDD: 0x1402de590)
    virtual bool InitCreate(const KtDx11ContextCreateDesc* desc, void* a3, void* a4, void* a5); // 0x1402e1b90
    virtual bool InitResources(const KtDx11CmdInitDesc* desc, KtDx11Device* dev, int32_t frameCount); // 0x1402e2080
    virtual void ShutdownContext();                                              // 0x1402e3ee0
    virtual bool ResizeConstantBuffer(uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5); // 0x1402e1520

    bool Begin2D();                                                              // 0x1402de5f0
    bool BeginPipelineStats(uint32_t idx);                                       // 0x1402de710
    bool BeginEventFmt(uint32_t color, const char* fmt, ...);                    // 0x1402de820
    bool BeginEventFmtNoColor(const char* fmt, ...);                             // 0x1402de850
    bool BeginEvent(uint32_t color, const char* name);                           // 0x1402de880
    bool BeginEventV(uint32_t color, const char* fmt, va_list args);             // 0x1402de9f0
    bool BeginScene(uint32_t flags, uint32_t color, float depth, uint32_t stencil); // 0x1402deab0
    bool PushRTsOnly(KtDx11Surface** rts, int32_t rtCount, bool keepVp, uint32_t clearFlags, uint32_t clearColor); // 0x1402dec10
    bool PushRTsAndDS(KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount, bool keepVp, uint32_t clearFlags, uint32_t clearColor, float clearDepth, uint32_t clearStencil); // 0x1402ded60
    bool PushDSOnly(KtDx11Surface* ds, bool keepVp, uint32_t clearFlags, float clearDepth, uint32_t clearStencil); // 0x1402deed0
    __declspec(noinline) bool PushRenderTargetCmd(KtDx11Surface** rts, KtDx11Surface* ds, int32_t rtCount, bool keepVp, uint32_t clearFlags, uint32_t clearColor, float clearDepth, uint32_t clearStencil); // 0x1402def60
    int64_t CaptureSurface(void* dst, uint32_t a3, uint32_t a4);                 // 0x1402df1d0
    void CheckPartialClear(uint32_t clearFlags);                                 // 0x1402df240
    bool ClearAllBindings();                                                     // 0x1402df370
    void CopyRenderTarget(int32_t rtIdx, const KtRect* srcRect, KtDx11Surface* dstSurf, const KtRect* dstRect); // 0x1402df710
    void CopyDepthTarget(const KtRect* srcRect, KtDx11Surface* dstSurf, const KtRect* dstRect); // 0x1402df8c0
    void DispatchEntry(KtDx11KickEntry* entry);                                  // 0x1402dfc30
    __declspec(noinline) void DrawQuadF(const float* pos, const float* uv, KtColor color, float z);  // 0x1402dfd50
    __declspec(noinline) void DrawQuad4CF(const float* pos, const float* uv, const KtColor* colors, float z); // 0x1402dfed0
    __declspec(noinline) void DrawQuad8F(const float* pos, const float* uv, KtColor color, float z); // 0x1402e0180
    void DrawQuadI(const int32_t* pos, const float* uv, KtColor color, float z); // 0x1402e0400
    void DrawQuad4CI(const int32_t* pos, const float* uv, const KtColor* colors, float z); // 0x1402e0470
    void DrawQuad8I(const int32_t* pos, const float* uv, KtColor color, float z); // 0x1402e0520
    void DrawTri3CF(const float* pos, const float* uv, const KtColor* colors, float z); // 0x1402e05d0
    void DrawTriF(const float* pos, const float* uv, KtColor color, float z);    // 0x1402e07f0
    void DrawTri3CI(const int32_t* pos, const float* uv, const KtColor* colors, float z); // 0x1402e09f0
    void DrawTriI(const int32_t* pos, const float* uv, uint32_t color, float z); // 0x1402e0c20
    void DrawUserPrimitives(uint32_t primType, uint32_t primCount, const void* verts, uint32_t stride); // 0x1402e0e30
    bool EnablePixEvents(bool enable);                                           // 0x1402e0fb0
    void End2D();                                                                // 0x1402e1020
    bool EndPipelineStats(uint32_t idx);                                         // 0x1402e1100
    void EndEventCmd();                                                          // 0x1402e1220
    void EndScene(uint32_t flags);                                               // 0x1402e12c0
    void PopRenderTargetCmd(uint32_t flags);                                     // 0x1402e1430
    void ExecutePending(int32_t targetCount, bool endFrame, uint64_t* outWaitTicks); // 0x1402e15c0
    __declspec(noinline) void KickCommandBuffer(bool finishCmdList);             // 0x1402e1870
    __declspec(noinline) KtFenceHandle InsertGpuFence();                         // 0x1402e1c10
    __declspec(noinline) KtFenceHandle InsertCmdFence();                         // 0x1402e1dd0
    bool IsGpuFenceDone(KtFenceHandle fence);                                    // 0x1402e1e40
    bool IsCmdFenceDone(KtFenceHandle fence);                                    // 0x1402e2020
    void SetConstantBufferCmd(uint32_t stage, uint32_t slot, KtDx11ConstantBuffer* cb); // 0x1402e25b0
    __declspec(noinline) void ResetForNextFrame(uint32_t bufIdx);                // 0x1402e26a0
    void ResetDefault2DStates();                                                 // 0x1402e29e0
    void SetScissorRectsCmd(uint32_t count, const KtRect* rects);                // 0x1402e2d50
    void SetTextureSlice(int32_t stage, int32_t slot, KtDx11TextureSliceObj* texObj, int32_t sliceIdx); // 0x1402e2e70
    void SetTextureWithFormat(int32_t stage, int32_t slot, KtDx11Texture* tex, uint32_t fmt); // 0x1402e2f40
    bool WriteTimestamp(uint32_t idx);                                           // 0x1402e3110
    void SetViewportCmd(const KtViewportDesc* vp);                               // 0x1402e3220
    void SetViewportsCmd(uint32_t count, const KtViewportDesc* vps);             // 0x1402e3360
    __declspec(noinline) void WaitGpuFence(KtFenceHandle fence);                 // 0x1402e39f0
    __declspec(noinline) void WaitCmdFence(KtFenceHandle fence);                 // 0x1402e3c10
    unsigned int WorkerThreadMain();                                             // 0x1402e3ce0
    static unsigned int __stdcall WorkerThreadProc(void* arg);                   // 0x1402e3ed0

    // Methods in ktgl_dx11_shader.cpp / ktgl_data.cpp
    bool WaitFence(KtFenceHandle fence, bool flush);                             // 0x1402e42c0
    void UnbindTextureOwner(void* owner);                                        // 0x1402e4430
    __forceinline void SetTextureCmd(int32_t stage, int32_t slot, KtDx11TextureSubData* texData) {  // the game's copy (0x14003ed70, Base/DDrawManager.cpp)
        reinterpret_cast<CKtglContext*>(this)->SetTextureStage(stage, slot, reinterpret_cast<CKtglTexResource*>(texData));
    }
};
static_assert(sizeof(KtDx11CmdContext) == 0x2ec0, "KtDx11CmdContext size");
static_assert(offsetof(KtDx11CmdContext, m_threadHandle) == 0x2b10, "m_threadHandle");
static_assert(offsetof(KtDx11CmdContext, m_execQueues) == 0x2b38, "m_execQueues");
static_assert(offsetof(KtDx11CmdContext, m_cmdPtr) == 0x2b58, "m_cmdPtr");
static_assert(offsetof(KtDx11CmdContext, m_kickRing) == 0x2b70, "m_kickRing");
static_assert(offsetof(KtDx11CmdContext, m_boundTextures) == 0x2b80, "m_boundTextures");
static_assert(offsetof(KtDx11CmdContext, m_fencePools) == 0x2e80, "m_fencePools");
static_assert(offsetof(KtDx11CmdContext, m_frameSeq) == 0x2e88, "m_frameSeq");
static_assert(offsetof(KtDx11CmdContext, m_chunkCount) == 0x2eb8, "m_chunkCount");

// __forceinline wrappers forwarding to KtDx11CmdContext methods
__forceinline bool KtDx11CheckDeviceValid(KtDx11CmdContext* ctx, KtFenceHandle fence, bool flag) {
    return ctx->WaitFence(fence, flag);
}
__forceinline void KtDx11UnbindSurfaceFromSrvs(KtDx11CmdContext* ctx, void* resource) {
    ctx->UnbindTextureOwner(resource);
}
__forceinline void KtDx11CmdContext_SetTexture(KtDx11CmdContext* ctx, int32_t stage, int32_t slot, KtDx11Texture* tex) {
    ctx->SetTextureCmd(stage, slot, reinterpret_cast<KtDx11TextureSubData*>(tex));
}

// Constant buffer update helpers called by CMD[56..67]
uint32_t* KtDx11UpdateCBInline(int32_t stage, KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header);   // 0x1402dfa50
uint32_t* KtDx11UpdateCBStrided(int32_t stage, KtDx11ContextBase* ctx, uint32_t* cmd, uint32_t header);  // 0x1402dfb00

// Helper for float <-> uint32 bit-reinterpretation in command stream
__forceinline uint32_t KtFloatBits(float f) {
    union { float f; uint32_t u; } v;
    v.f = f;
    return v.u;
}
__forceinline float KtBitsFloat(uint32_t u) {
    union { uint32_t u; float f; } v;
    v.u = u;
    return v.f;
}
