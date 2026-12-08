#pragma once

#include "BaseTypes.h"
#include "D3DManager.h"
#include <xmmintrin.h>
#include <map>
#include <string>

typedef signed char ktgl_bool;

// 16-byte aligned 4-component float vector used by KTGL clip planes & 3D math
struct SKtglVector4 {
    union {
        __m128 v;
        struct {
            float x;
            float y;
            float z;
            float w;
        };
    };

    ktgl_bool operator==(const SKtglVector4& rhs) const;
    ktgl_bool operator!=(const SKtglVector4& rhs) const;
};
static_assert(sizeof(SKtglVector4) == 0x10, "SKtglVector4 size");

// 4x4 float matrix (64 bytes, 4 SKtglVector4 rows + scalar aliases)
struct SKtglMatrix44 {
    union {
        struct {
            float _11, _12, _13, _14;
            float _21, _22, _23, _24;
            float _31, _32, _33, _34;
            float _41, _42, _43, _44;
        };
        struct {
            SKtglVector4 r0;
            SKtglVector4 r1;
            SKtglVector4 r2;
            SKtglVector4 r3;
        };
    };

    static const SKtglMatrix44& Identity();
};
static_assert(sizeof(SKtglMatrix44) == 0x40, "SKtglMatrix44 size");

// 8x4-bit packed clip plane state bitfield (4 bytes)
struct SKtglClipState {
    union {
        uint32_t m_raw;
        struct {
            uint32_t m_nPlane0 : 4;
            uint32_t m_nPlane1 : 4;
            uint32_t m_nPlane2 : 4;
            uint32_t m_nPlane3 : 4;
            uint32_t m_nPlane4 : 4;
            uint32_t m_nPlane5 : 4;
            uint32_t m_nPlane6 : 4;
            uint32_t m_nPlane7 : 4;
        };
    };

    SKtglClipState(uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3,
                   uint32_t p4, uint32_t p5, uint32_t p6, uint32_t p7);
};
static_assert(sizeof(SKtglClipState) == 4, "SKtglClipState size");

// KTGL graphic device creation / display mode parameter block (0x30 bytes)
struct SKtglGraphicDeviceParam {
    int m_nWidth;        // +0x00
    int m_nHeight;       // +0x04
    int m_nBufferCount;  // +0x08
    int m_nColorFmt;     // +0x0C
    int m_nRefreshFmt;   // +0x10
    int m_nSyncInterval; // +0x14
    int m_nDepthFmt;     // +0x18
    int m_nFlag7;        // +0x1C
    int m_nBackWidth;    // +0x20
    int m_nBackHeight;   // +0x24
    int m_nWindowed;     // +0x28
    int m_nFlag11;       // +0x2C

    SKtglGraphicDeviceParam(int nWidth, int nHeight, int nBufferCount, int nColorFmt,
                            int nRefreshFmt, int nSyncInterval, int nDepthFmt, int nFlag7,
                            int nBackWidth, int nBackHeight, ktgl_bool bFlag10, int nFlag11);
};
static_assert(sizeof(SKtglGraphicDeviceParam) == 0x30, "SKtglGraphicDeviceParam size");

struct SKtglResetParams {
    uint8_t pad_00[0x3C]; // +0x00..+0x3B
    uint8_t bWindowed;    // +0x3C
    uint8_t pad_3D[0x3B]; // +0x3D..+0x77
};
static_assert(sizeof(SKtglResetParams) == 0x78, "SKtglResetParams size");
static_assert(offsetof(SKtglResetParams, bWindowed) == 0x3C, "SKtglResetParams::bWindowed");

struct SKtglInitParams {
    uint8_t pad_00[0x80];         // +0x00..+0x7F
    SKtglResetParams resetParams; // +0x80..+0xF7
};
static_assert(offsetof(SKtglInitParams, resetParams) == 0x80, "SKtglInitParams::resetParams");

// KTGL allocator request parameter (0x10 bytes)
struct SKtglAllocParam {
    uint16_t m_nAlign; // +0x00
    uint16_t m_nFlags; // +0x02
    void* m_pTag;      // +0x08

    SKtglAllocParam(uint16_t nAlign, uint16_t nFlags, void* pTag);
};
static_assert(sizeof(SKtglAllocParam) == 0x10, "SKtglAllocParam size");

// KTGL allocator interface (vtable slots: +0x28 Alloc, +0x58 Free)
struct IKtglAllocator {
    virtual void vfunc_00() = 0;
    virtual void vfunc_08() = 0;
    virtual void vfunc_10() = 0;
    virtual void vfunc_18() = 0;
    virtual void vfunc_20() = 0;
    virtual void* Alloc(size_t nSize, const SKtglAllocParam& param) = 0; // +0x28
    virtual void vfunc_30() = 0;
    virtual void vfunc_38() = 0;
    virtual void vfunc_40() = 0;
    virtual void vfunc_48() = 0;
    virtual void vfunc_50() = 0;
    virtual void Free(void* pMem) = 0; // +0x58
};

// KTGL core system object (+0x20 = allocator)
struct SKtglSystem {
    uint8_t pad_00[0x20];
    IKtglAllocator* m_pAllocator; // +0x20

    IKtglAllocator* GetAllocator();
};

// KTGL shader interface (vtable +0x20 = GetConstantLocation)
struct IKtglShader {
    virtual void vfunc_00() = 0;
    virtual void vfunc_08() = 0;
    virtual void vfunc_10() = 0;
    virtual void vfunc_18() = 0;
    virtual uint32_t GetConstantLocation(const char* pszName) = 0; // +0x20
};

// KTGL render surface, texture, and vertex buffer objects
struct CKtglSurface {
    uint8_t pad_00[0x268];
};
static_assert(sizeof(CKtglSurface) == 0x268, "CKtglSurface size");

struct CKtglTexResource {
    void** GetHandle();                  // 0x14003e740

    void* m_pObj00;                      // +0x00
    void* m_pHandle08;                   // +0x08
    void* m_pHandle10;                   // +0x10
    uint8_t pad_18[0x18];                // +0x18..+0x2F
    uint16_t m_wWidth;                   // +0x30 (CKtglTexture +0x40)
    uint16_t m_wHeight;                  // +0x32 (CKtglTexture +0x42)
    uint8_t pad_34[2];                   // +0x34..+0x35
    uint16_t m_flags36 : 15;             // +0x36 bits 0..14
    uint16_t m_bUseAltHandle : 1;        // +0x36 bit 15
    union {
        uint64_t m_uId38;                // +0x38 (CKtglTexture +0x48): sampler state key
        struct {
            uint16_t m_unk0_9 : 10;      // +0x38 bits 0..9
            uint16_t m_magFilter : 2;    // +0x38 bits 10..11
            uint16_t m_minFilter : 2;    // +0x38 bits 12..13
            uint16_t m_mipFilter : 2;    // +0x38 bits 14..15
            uint16_t pad_3A;             // +0x3A
            float m_fMipLodBias;         // +0x3C
        };
    };
};
static_assert(sizeof(CKtglTexResource) == 0x40, "CKtglTexResource size");
static_assert(offsetof(CKtglTexResource, m_uId38) == 0x38, "CKtglTexResource::m_uId38");

class CKtglTexture {
public:
    virtual void vfunc_00() = 0;         // +0x00
    virtual void vfunc_08() = 0;         // +0x08
    virtual void vfunc_10() = 0;         // +0x10
    virtual void Destroy() = 0;          // +0x18 (slot 3)

    uint32_t Release();                  // 0x14003e960
    int GetWidth();                      // 0x14003e830
    int GetHeight();                     // 0x14003e5c0
    CKtglTexResource* GetResource();     // 0x14003e7f0
    CKtglSurface* GetSurface(int nIdx);  // 0x14005a0b0

    int m_nRefCount;                     // +0x08
    int pad_0C;                          // +0x0C
    union {
        CKtglTexResource m_Resource;     // +0x10..+0x4F
        struct {
            uint8_t pad_10[0x30];        // +0x10..+0x3F
            uint16_t m_wWidth;           // +0x40
            uint16_t m_wHeight;          // +0x42
            uint8_t pad_44[0x0C];        // +0x44..+0x4F
        };
    };
    uint8_t pad_50[0x08];                // +0x50..+0x57
    CKtglSurface* m_pSurfaces;           // +0x58
};
static_assert(offsetof(CKtglTexture, m_wWidth) == 0x40, "CKtglTexture::m_wWidth");
static_assert(offsetof(CKtglTexture, m_wHeight) == 0x42, "CKtglTexture::m_wHeight");
static_assert(offsetof(CKtglTexture, m_pSurfaces) == 0x58, "CKtglTexture::m_pSurfaces");

class CKtglVertexBuffer {
public:
    int GetVertexCount(); // 0x14005a130
    int GetType();        // 0x14005a090

    uint8_t pad_00[0x20]; // +0x00..+0x1F
    int m_nVertexCount;   // +0x20
    int m_nType;          // +0x24
};
static_assert(offsetof(CKtglVertexBuffer, m_nVertexCount) == 0x20, "CKtglVertexBuffer::m_nVertexCount");
static_assert(offsetof(CKtglVertexBuffer, m_nType) == 0x24, "CKtglVertexBuffer::m_nType");

// KTGL G1T texture container (its entries are CKtglTexResource)
struct SKtglTextureContainer {
    uint8_t pad_00[0x20];
    int m_nTextureCount;               // +0x20
    uint8_t pad_24[4];
    CKtglTexResource* m_apEntries[1];  // +0x28

    int GetTextureCount();             // 0x1400494e0 (Font.cpp)
};

// KTGL GPU fence handle (non-POD 8B struct returned via hidden pointer)
struct SKtglFence {
    SKtglFence();
    uint64_t m_value;
};
static_assert(sizeof(SKtglFence) == 8, "SKtglFence size");

// Unified KTGL DX11 rendering context
class KtDx11VertexBufferWrapper;

class CKtglContext {
public:
    // Methods implemented in KtglWrapper.cpp
    float GetRefreshRate();                                              // 0x14004e2c0
    void SetClipState(SKtglClipState state);                             // 0x14004e210
    void SetBlendState(uint32_t nBlend);                                 // 0x14004eb60
    void SetClipPlane(int nIdx, const SKtglVector4* pPlane);             // 0x14004ec00
    void SetShaderPS(void* pShader);                                     // 0x14004ef60
    void SetShaderVS(void* pShader);                                     // 0x14004efe0
    void SetVertexShaderMatrix(uint32_t nReg, const SKtglMatrix44* pMat);// 0x14004f060
    void SetVertexShaderMatrixInner(uint32_t nReg, const SKtglMatrix44* pMat); // 0x14004dd40
    void WriteMatrixCmd(uint32_t nReg, const SKtglMatrix44* pMat);       // 0x14004dc70
    void WriteCmd1(uint32_t nCmd, uint32_t nArg0);                       // 0x14004f1f0
    void WriteCmd4(uint32_t nCmd, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3); // 0x14004f290

    // Methods implemented in MainWindow.cpp
    SKtglGraphicDeviceParam* GetDisplayParams();                         // 0x140057e60
    SKtglInitParams* GetInitParams();                                    // 0x140057e80
    void Clear(uint32_t dwFlags, uint32_t dwColor, float fDepth, uint32_t dwStencil); // 0x140059d80
    void DrawLine2D(int x1, int y1, int x2, int y2, uint32_t dwColor, float fZ);      // 0x140059e60
    void DrawLine2DF(float x1, float y1, float x2, float y2, uint32_t dwColor, float fZ); // 0x140059f10
    void DrawPrimitive(uint32_t dwPrimType, uint32_t dwMinVert, uint32_t dwNumVerts, uint32_t dwStartVert, uint32_t dwPrimCount); // 0x14005a010
    void SetVertexShader(void* pVS);                                     // 0x14005ba30
    void SetPixelShader(void* pPS);                                      // 0x14005bab0
    void SetVertexBuffer(int nSlot, CKtglVertexBuffer* pVB, uint32_t dwStride, uint32_t dwOffset); // 0x14005bb30
    void WriteCmd3(uint32_t w0, uint32_t w1, uint32_t w2);               // 0x14005bd00
    void WriteCmd7(uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6); // 0x14005bdc0

    // External KTGL / Base methods
    SKtglFence GetFence();                                               // 0x1402e1c10
    signed char ResetDevice(const SKtglGraphicDeviceParam* pDisplay, const SKtglResetParams* pReset); // 0x1402f6bf0
    void GetViewport(SViewportData* pView);                              // 0x1402d4920
    void SetViewport(const SViewportData* pView);                        // 0x1402e3220
    signed char PushRenderTarget(CKtglSurface** ppColor, int nCount, uint8_t bFlag, int nClearFlags, int nUnused); // 0x1402dec10
    void PopRenderTarget(int nCount);                                    // 0x1402e1430
    signed char Begin2D();                                               // 0x1402de5f0
    void End2D();                                                        // 0x1402e1020
    void FlushClear(uint32_t dwFlags);                                   // 0x1402df240
    void Draw2DQuad(const RECT& rDest, const SKtglFloatRect& rUV, SKtglColor color, float fZ); // 0x1402e0400
    void Draw2DQuadF(const SKtglFloatRect* pDest, const SKtglFloatRect* pUV, SKtglColor color, float fZ); // 0x1402dfd50
    ktgl_bool BeginFrame(uint32_t dwFlags, uint32_t dwColor, float fDepth, uint32_t dwStencil); // 0x1402deab0
    void EndFrame(int nFlag);                                            // 0x1402e12c0
    void Present(int nFlag);                                             // 0x1402f68a0
    void PresentMovie(void* pMovie, int nFlag);                          // 0x140304030
    void SetRenderFlag(uint32_t nFlag, ktgl_bool bEnable);               // 0x14003dea0
    void SetShaderMode(int nMode, void* pParam);                         // 0x14003e9f0
    void SetTexture(int nSlot, CKtglTexture* pTex);                      // 0x14003ed00
    void SetTextureStage(int nCmd, int nSlot, CKtglTexResource* pRes);   // 0x14003ed70
    void SetTextureStage0(int nSlot, CKtglTexture* pTex);                // 0x140046910
    void SetTexture(int nSlot, SKtglTextureContainer* pPack, int nIdx); // 0x14004ca70 (Font.cpp)
    void DrawVertexBuffer(KtDx11VertexBufferWrapper* pVB, int nStart, int nCount);     // 0x140049090 (Font.cpp)
    void WriteCmdHeader(uint32_t dwCmd);                                 // 0x14003f080
    void WriteCmdPtr(uint32_t dwOpcode, void* pPtr);                     // 0x14003f0f0
    void AdvanceCmdBuf(uint32_t nDwords);                                // 0x14003e850
    void CheckFlush();                                                   // 0x140048720 (Font.cpp)

    uint8_t pad_00[0x90];               // +0x0000..+0x008F
    void* m_pVertexShader;              // +0x0090
    void* m_pPixelShader;               // +0x0098
    uint8_t pad_A0[0x08];               // +0x00A0..+0x00A7
    void* m_pCurVertexShader;           // +0x00A8
    uint8_t pad_B0[0x08];               // +0x00B0..+0x00B7
    void* m_pCurPixelShader;            // +0x00B8
    void* m_pShaderParam;               // +0x00C0
    uint8_t pad_C8[0x2C];               // +0x00C8..+0x00F3
    union {
        uint32_t m_nBlendState;         // +0x00F4
        uint32_t m_aBlendState[8];      // +0x00F4..+0x0113
    };
    uint8_t pad_114[0xAC];              // +0x0114..+0x01BF
    ktgl_bool m_abRenderFlags[0x24];    // +0x01C0..+0x01E3
    int m_nShaderMode;                  // +0x01E4
    uint8_t pad_1E8[0x08];              // +0x01E8..+0x01EF
    uint32_t m_nClipState;              // +0x01F0
    uint8_t pad_1F4[0x0C];              // +0x01F4..+0x01FF
    SKtglVector4 m_aClipPlanes[8];      // +0x0200..+0x027F
    uint8_t pad_280[0x30];              // +0x0280..+0x02AF
    CKtglVertexBuffer* m_apVB[32];      // +0x02B0..+0x03AF
    uint32_t m_anVBStride[32];          // +0x03B0..+0x042F
    uint32_t m_anVBOffset[32];          // +0x0430..+0x04AF
    uint8_t pad_4B0[0x80];              // +0x04B0..+0x052F
    void* m_apTexHandle[6][128];        // +0x0530..+0x1D2F
    uint64_t m_auTexId[6][16];          // +0x1D30..+0x202F
    uint8_t pad_2030[0xB28];            // +0x2030..+0x2B57
    uint32_t* m_pCmdBuf;                // +0x2B58
    uint8_t pad_2B60[0x20];             // +0x2B60..+0x2B7F
    void* m_apTexObj[6][16];            // +0x2B80..+0x2E7F
    uint8_t pad_2E80[0x48];             // +0x2E80..+0x2EC7
    SKtglInitParams m_initParams;       // +0x2EC8..+0x2FBF
    uint8_t pad_2FC0[0x88];             // +0x2FC0..+0x3047
    SKtglGraphicDeviceParam m_displayParams; // +0x3048..+0x3077
    uint8_t pad_3078[0x20];             // +0x3078..+0x3097
    float m_fRefreshRate;               // +0x3098
};
static_assert(offsetof(CKtglContext, m_pShaderParam) == 0xC0, "CKtglContext::m_pShaderParam");
static_assert(offsetof(CKtglContext, m_abRenderFlags) == 0x1C0, "CKtglContext::m_abRenderFlags");
static_assert(offsetof(CKtglContext, m_nShaderMode) == 0x1E4, "CKtglContext::m_nShaderMode");
static_assert(offsetof(CKtglContext, m_apTexHandle) == 0x530, "CKtglContext::m_apTexHandle");
static_assert(offsetof(CKtglContext, m_auTexId) == 0x1D30, "CKtglContext::m_auTexId");
static_assert(offsetof(CKtglContext, m_apTexObj) == 0x2B80, "CKtglContext::m_apTexObj");
static_assert(offsetof(CKtglContext, m_pVertexShader) == 0x90, "CKtglContext::m_pVertexShader");
static_assert(offsetof(CKtglContext, m_pPixelShader) == 0x98, "CKtglContext::m_pPixelShader");
static_assert(offsetof(CKtglContext, m_pCurVertexShader) == 0xA8, "CKtglContext::m_pCurVertexShader");
static_assert(offsetof(CKtglContext, m_pCurPixelShader) == 0xB8, "CKtglContext::m_pCurPixelShader");
static_assert(offsetof(CKtglContext, m_aBlendState) == 0xF4, "CKtglContext::m_aBlendState");
static_assert(offsetof(CKtglContext, m_nClipState) == 0x1F0, "CKtglContext::m_nClipState");
static_assert(offsetof(CKtglContext, m_aClipPlanes) == 0x200, "CKtglContext::m_aClipPlanes");
static_assert(offsetof(CKtglContext, m_apVB) == 0x2B0, "CKtglContext::m_apVB");
static_assert(offsetof(CKtglContext, m_anVBStride) == 0x3B0, "CKtglContext::m_anVBStride");
static_assert(offsetof(CKtglContext, m_anVBOffset) == 0x430, "CKtglContext::m_anVBOffset");
static_assert(offsetof(CKtglContext, m_pCmdBuf) == 0x2B58, "CKtglContext::m_pCmdBuf");
static_assert(offsetof(CKtglContext, m_initParams) == 0x2EC8, "CKtglContext::m_initParams");
static_assert(offsetof(CKtglContext, m_displayParams) == 0x3048, "CKtglContext::m_displayParams");
static_assert(offsetof(CKtglContext, m_fRefreshRate) == 0x3098, "CKtglContext::m_fRefreshRate");

// KTGL synchronous file stream (0x10 bytes; two pointers so /GS is not triggered)
struct SKtglFileStream {
    void* m_pVtbl;
    void* m_pHandle;

    SKtglFileStream();
    ~SKtglFileStream();
    ktgl_bool Open(const char* pszPath, int nMode, int nFlags, void* pAsync);
    size_t GetSize();
    void Read(void* pBuf, size_t nOffset, size_t nSize);
    void Close();
};
static_assert(sizeof(SKtglFileStream) == 0x10, "SKtglFileStream size");

// LinkBin archive parser (0x18 bytes)
class CLinkBin {
public:
    CLinkBin();
    ~CLinkBin();

    void Release();
    uint32_t GetCount() const;
    const uint8_t* GetEntryPtr(uint32_t nIdx) const;
    uint32_t GetEntryOffset(uint32_t nIdx) const;
    uint32_t GetEntrySize(uint32_t nIdx) const;
    ktgl_bool IsValid() const;
    void Init(int nMode, const void* pData);

    const uint8_t* m_pData;   // +0x00
    uint32_t m_nHeaderDwords; // +0x08
    uint32_t m_nStrideDwords; // +0x0C
    ktgl_bool m_bInitialized; // +0x10
    ktgl_bool m_bFlag11;      // +0x11
};
static_assert(sizeof(CLinkBin) == 0x18, "CLinkBin size");

// Top-level KTGL wrapper singleton (global at 0x1442969a8)
class CKtglWrapper {
public:
    CKtglWrapper();

    ktgl_bool Init(HINSTANCE hInst, HWND hWnd, const char* pszVS, const char* pszPS);
    ktgl_bool LoadShaders(const char* pszVS, const char* pszPS);
    ktgl_bool InitDevice(HINSTANCE hInst, HWND hWnd);
    ktgl_bool ReadFileToBuffer(void* pBuf, const char* pszPath, size_t* pOutSize);
    ktgl_bool SetupVideoMode();
    void Release();
    void BeginDraw(const SKtglFloatRect* pViewport, const SKtglMatrix44* pMat);
    IKtglAllocator* GetAllocator();

    SKtglSystem* m_pSystem;       // +0x00
    IKtglShader* m_pVertexShader; // +0x08
    IKtglShader* m_pPixelShader;  // +0x10
    uint32_t m_nMatL2C;           // +0x18
};

extern CKtglWrapper g_KtglWrapper;        // 0x1442969a8
extern CKtglWrapper* GetKtglWrapper();    // 0x140032bf0

// Free helper functions in KtglWrapper.cpp
uint32_t KtglFloatToU32(float fVal);
SKtglVector4* KtglPlaneFromPointNormal(SKtglVector4* pOut, const SKtglVector4* pPoint, const SKtglVector4* pNormal);
void KtglSetupClipPlanes(CKtglContext* pCtx);
void KtglCopyDwords(void* pDst, const void* pSrc, uint32_t nCount);
CKtglTexture* KtglCreateRenderTexture(CKtglContext* pCtx, int nWidth, int nHeight);
CKtglTexture* KtglCreateDepthTexture(CKtglContext* pCtx, int nWidth, int nHeight);
SKtglTextureContainer* KtglLoadG1T(CKtglContext* pCtx, const char* pszPath, int nIdx, ktgl_bool bCache);
SKtglMatrix44 KtglMakePerspective(float fNear, float fFar, float fFovDeg);
void* KtglLoadLinkBinEntry(const char* pszPath, int nEntryIdx, void* pBuf, int nMaxSize);
void KtglSetTextureMipLodBias(SKtglTextureContainer* pTex, int nIdx, float fBias);
float KtglVec3Dot(const SKtglVector4* pA, const SKtglVector4* pB);
SKtglVector4* KtglVec3Normalize(SKtglVector4* pOut, const SKtglVector4* pIn);
SKtglVector4* KtglVec3Cross(SKtglVector4* pOut, const SKtglVector4* pA, const SKtglVector4* pB);
SKtglVector4* KtglVec4Sub(SKtglVector4* pOut, const SKtglVector4* pA, const SKtglVector4* pB);
SKtglMatrix44 KtglMakeLookAt(const SKtglVector4* pEye, const SKtglVector4* pAt, const SKtglVector4* pUp);
CKtglTexture* KtglGetColorTexture(CKtglContext* pCtx);
void KtglReleaseColorTexture();
