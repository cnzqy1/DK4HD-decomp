#include "KtglWrapper.h"
#include "Config.h"
#include "MainWindow.h"
#include <cmath>
#include <cstring>

// External globals
extern CConfig g_Config; // 0x144296780

// Globals owned by KtglWrapper.cpp
// GLOBAL: DK4HD 0x1442969a8
CKtglWrapper g_KtglWrapper;
// GLOBAL: DK4HD 0x1442969d0
CKtglTexture* g_pColorTexture = NULL;
// GLOBAL: DK4HD 0x1442969e0
std::map<std::string, SKtglTextureContainer*> g_texCacheMap;
// GLOBAL: DK4HD 0x1442969d8
std::map<std::string, SKtglTextureContainer*>::iterator g_texCacheItor;

// Static identity matrix (.rdata 0x1405bb750)
static const SKtglMatrix44 s_IdentityMatrix = {
    { {
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 1.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f
    } }
};

// Canonical Base / KTGL declarations
class CFont {
public:
    char Create();  // 0x140048790
    void Release(); // 0x1400488e0
};
class CKtglRefObject {
public:
    int Release(); // 0x1400420e0
};

struct KtglInitParam;
struct KtglContext {
    static KtglContext* InitWithBuffer(void* buf, size_t bufSize, const KtglInitParam* param); // 0x1402b18f0
};

class KtFsFileReader {
public:
    void* m_handle;

    KtFsFileReader();                                                                  // 0x1402b5a10
    virtual ~KtFsFileReader();                                                         // 0x1402b5a50
    virtual void Close();                                                              // 0x1402b5ac0
    virtual uint64_t Skip(uint64_t bytes);                                             // 0x1402b5c50
    virtual uint64_t ReadByte(uint8_t* dst);                                           // 0x1402b5c80
    virtual uint64_t Read(void* dst, uint64_t offset, uint64_t size);                  // 0x1402b5d10
    uint64_t GetSize();                                                                // 0x1402b5b30
    bool Open(const char* path, uint32_t flags, uint32_t mode, void* ext);             // 0x1402b5b50
};
static_assert(sizeof(KtFsFileReader) == 0x10, "KtFsFileReader size");

struct KtFenceHandle {
    uint64_t value;
};
struct KtViewportDesc;
struct KtDx11InitParam;
struct KtDx11DisplayParam;
struct KtDx11SynergisticParam;
struct KtAllocator;
struct KtFileReaderDx11;
class KtDx11PixelShader;
class KtDx11VertexShader;
class KtDx11Texture2D;
class KtDx11TextureGroup;

class KtDx11ContextBase {
public:
    KtViewportDesc* GetCurrentViewport(KtViewportDesc* outVp);                         // 0x1402d4920
};
class KtDx11CmdContext : public KtDx11ContextBase {
public:
    bool EnablePixEvents(bool enable);                                                 // 0x1402e0fb0
    KtFenceHandle InsertGpuFence();                                                    // 0x1402e1c10
    void ResetDefault2DStates();                                                       // 0x1402e29e0
    void SetViewportCmd(const KtViewportDesc* vp);                                     // 0x1402e3220
    void WaitGpuFence(KtFenceHandle fence);                                            // 0x1402e39f0
};
struct KtDx11Device : public KtDx11CmdContext {
    KtDx11PixelShader* CreatePixelShader(const void* bytecode, size_t bytecodeSize);   // 0x1402eb760
    KtDx11VertexShader* CreateVertexShader(const void* bytecode, size_t bytecodeSize); // 0x1402eb850
    KtDx11Texture2D* CreateRenderTargetTex2DSimple(uint32_t width, uint32_t height, uint32_t mips, uint32_t fmt, uint32_t msaaMode, uint32_t colorSpace); // 0x1402ec560
    KtDx11TextureGroup* LoadTextureGroupFromG1TDefault(KtFileReaderDx11* reader);      // 0x1402f1790
    bool CheckRenderTargetSupport(int32_t type, int32_t ktFmt, int32_t msaaMode, int32_t viewIdx); // 0x1402f60e0
    bool Initialize(const KtDx11DisplayParam* disp, const KtDx11SynergisticParam* syn);// 0x1402f6bf0
};

extern CFont* GetFont();                                                               // 0x140035f20
extern const char* ConvertFileName(const char* pszFileName);                           // 0x140047b30
extern void KtDebugPrintf(const char* fmt, ...);                                       // 0x1402afb10
extern uint32_t KtSetAllocCheckFlags(bool a, bool b, bool c, bool queryOnly);          // 0x1402b09a0
extern KtDx11Device* KtDx11CreateDevice(void* a1, const KtDx11InitParam* param, KtAllocator* alloc); // 0x1402eaab0

// FUNCTION: DK4HD 0x14004dc70
void CKtglContext::WriteMatrixCmd(uint32_t nReg, const SKtglMatrix44* pMat) {
    const uint32_t nDwords = 16;
    uint32_t* pBuf = m_pCmdBuf;
    pBuf[0] = 0x100038;
    pBuf[1] = nReg;
    KtglCopyDwords(&pBuf[2], pMat, nDwords);
    AdvanceCmdBuf(nDwords + 2);
}

// FUNCTION: DK4HD 0x14004dd40
void CKtglContext::SetVertexShaderMatrixInner(uint32_t nReg, const SKtglMatrix44* pMat) {
    WriteMatrixCmd(nReg, pMat);
}

// FUNCTION: DK4HD 0x14004dd90
CKtglWrapper::CKtglWrapper() {
    m_pSystem = NULL;
    m_pVertexShader = NULL;
    m_pPixelShader = NULL;
}

// FUNCTION: DK4HD 0x14004ddd0
SKtglClipState::SKtglClipState(uint32_t p0, uint32_t p1, uint32_t p2, uint32_t p3,
                               uint32_t p4, uint32_t p5, uint32_t p6, uint32_t p7) {
    m_nPlane0 = p0;
    m_nPlane1 = p1;
    m_nPlane2 = p2;
    m_nPlane3 = p3;
    m_nPlane4 = p4;
    m_nPlane5 = p5;
    m_nPlane6 = p6;
    m_nPlane7 = p7;
}

// FUNCTION: DK4HD 0x14004df40
SKtglGraphicDeviceParam::SKtglGraphicDeviceParam(
    int nWidth, int nHeight, int nBufferCount, int nColorFmt,
    int nRefreshFmt, int nSyncInterval, int nDepthFmt, int nFlag7,
    int nBackWidth, int nBackHeight, ktgl_bool bFlag10, int nFlag11)
    : m_nWidth(nWidth)
    , m_nHeight(nHeight)
    , m_nBufferCount(nBufferCount)
    , m_nColorFmt(nColorFmt)
    , m_nRefreshFmt(nRefreshFmt)
    , m_nSyncInterval(nSyncInterval)
    , m_nDepthFmt(nDepthFmt)
    , m_nFlag7(nFlag7)
    , m_nBackWidth((nBackWidth < nWidth) ? nWidth : nBackWidth)
    , m_nBackHeight((nBackHeight < nHeight) ? nHeight : nBackHeight)
    , m_nWindowed(bFlag10)
    , m_nFlag11(nFlag11) {
}

// FUNCTION: DK4HD 0x14004e080
SKtglAllocParam::SKtglAllocParam(uint16_t nAlign, uint16_t nFlags, void* pTag) {
    m_nAlign = nAlign;
    m_nFlags = nFlags;
    m_pTag = pTag;
}

// FUNCTION: DK4HD 0x14004e0e0
ktgl_bool SKtglVector4::operator==(const SKtglVector4& rhs) const {
    return (x == rhs.x && y == rhs.y && z == rhs.z && w == rhs.w);
}

// FUNCTION: DK4HD 0x14004e1a0
ktgl_bool SKtglVector4::operator!=(const SKtglVector4& rhs) const {
    return !(*this == rhs);
}

// FUNCTION: DK4HD 0x14004e210
void CKtglContext::SetClipState(SKtglClipState state) {
    if (m_nClipState != state.m_raw) {
        WriteCmd1(0x24, state.m_raw);
        m_nClipState = state.m_raw;
    }
}

// FUNCTION: DK4HD 0x14004e290
uint32_t KtglFloatToU32(float fVal) {
    return *(uint32_t*)&fVal;
}

// FUNCTION: DK4HD 0x14004e2a0
IKtglAllocator* SKtglSystem::GetAllocator() {
    return m_pAllocator;
}

// FUNCTION: DK4HD 0x14004e2c0
float CKtglContext::GetRefreshRate() {
    return m_fRefreshRate;
}

// FUNCTION: DK4HD 0x14004e300
ktgl_bool CKtglWrapper_Init(
    CKtglWrapper* pThis,
    void* pObj,
    void* pParam,
    const char* pszVS,
    const char* pszPS,
    const char*,
    const char*,
    const char*,
    const char*,
    const char*) {
    if (!pThis->InitDevice(reinterpret_cast<HINSTANCE>(pObj), reinterpret_cast<HWND>(pParam))) {
        return 0;
    }
    if (!GetFont()->Create()) {
        return 0;
    }
    if (!pThis->LoadShaders(pszVS, pszPS)) {
        return 0;
    }
    return 1;
}

// FUNCTION: DK4HD 0x14004e3b0
ktgl_bool CKtglWrapper::LoadShaders(const char* pszVS, const char* pszPS) {
    void* pBuf = m_pSystem->GetAllocator()->Alloc(0xfa000, SKtglAllocParam(0x30, 0, NULL));
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    size_t fileSize;
    if (!ReadFileToBuffer(pBuf, pszVS, &fileSize)) {
        return 0;
    }
    m_pVertexShader = reinterpret_cast<IKtglShader*>(reinterpret_cast<KtDx11Device*>(pCtx)->CreateVertexShader(pBuf, fileSize));
    if (!ReadFileToBuffer(pBuf, pszPS, &fileSize)) {
        return 0;
    }
    m_pPixelShader = reinterpret_cast<IKtglShader*>(reinterpret_cast<KtDx11Device*>(pCtx)->CreatePixelShader(pBuf, fileSize));
    m_pSystem->GetAllocator()->Free(pBuf);
    if (!m_pVertexShader || !m_pPixelShader) {
        return 0;
    }
    m_nMatL2C = m_pVertexShader->GetConstantLocation("g_matL2C");
    return 1;
}

// FUNCTION: DK4HD 0x14004e5e0
ktgl_bool CKtglWrapper::InitDevice(HINSTANCE hInst, HWND hWnd) {
    KtSetAllocCheckFlags(true, true, true, false);
    m_pSystem = reinterpret_cast<SKtglSystem*>(KtglContext::InitWithBuffer(hInst, 0x3200000, NULL));
    CKtglContext* pCtx = reinterpret_cast<CKtglContext*>(KtDx11CreateDevice(NULL, reinterpret_cast<const KtDx11InitParam*>(hWnd), NULL));
    if (!SetupVideoMode()) {
        if (pCtx) {
            reinterpret_cast<CKtglRefObject*>(pCtx)->Release();
            pCtx = NULL;
        }
        return 0;
    }
    KtDebugPrintf("####VSync RefreshRate %f\n", pCtx->GetRefreshRate());
    return 1;
}

// FUNCTION: DK4HD 0x14004e6d0
ktgl_bool CKtglWrapper::ReadFileToBuffer(void* pBuf, const char* pszPath, size_t* pOutSize) {
    KtFsFileReader sfis;
    if ((signed char)sfis.Open(ConvertFileName(pszPath), 0, 2, NULL)) {
        if (pOutSize) {
            *pOutSize = sfis.GetSize();
        }
        sfis.Read(pBuf, 0, sfis.GetSize());
        sfis.Close();
        return 1;
    }
    KtDebugPrintf("##### file open error1 [%s]\n", pszPath);
    return 0;
}

// FUNCTION: DK4HD 0x14004e830
SKtglVector4* KtglPlaneFromPointNormal(SKtglVector4* pOut, const SKtglVector4* pPoint, const SKtglVector4* pNormal) {
    SKtglVector4 vPlane;
    vPlane.x = pNormal->x;
    vPlane.y = pNormal->y;
    vPlane.z = pNormal->z;
    vPlane.w = -(pNormal->x * pPoint->x + pNormal->y * pPoint->y + pNormal->z * pPoint->z);
    *pOut = vPlane;
    return pOut;
}

// FUNCTION: DK4HD 0x14004e940
ktgl_bool CKtglWrapper::SetupVideoMode() {
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    int videoMode[7] = { 9, 8, 6, 3, 2, 0, 1 };
    for (uint32_t i = 0; i < sizeof(videoMode) / sizeof(videoMode[0]); ++i) {
        if ((signed char)reinterpret_cast<KtDx11Device*>(pCtx)->Initialize(
                reinterpret_cast<const KtDx11DisplayParam*>(&static_cast<const SKtglGraphicDeviceParam&>(SKtglGraphicDeviceParam(
                    g_Config.m_nScreenWidth, g_Config.m_nScreenHeight, 2, 0x21, 5, 1, videoMode[i],
                    0, 0, 0, 0, 0))),
                NULL)) {
            reinterpret_cast<KtDx11CmdContext*>(pCtx)->ResetDefault2DStates();
            reinterpret_cast<KtDx11CmdContext*>(pCtx)->EnablePixEvents(true);
            uint32_t nBlend = 0x854440;
            pCtx->SetBlendState(nBlend);
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x14004eb60
void CKtglContext::SetBlendState(uint32_t nBlend) {
    if (m_nBlendState != nBlend) {
        WriteCmd1(0xff000a, nBlend);
        for (uint32_t i = 0; i < 8; ++i) {
            m_aBlendState[i] = nBlend;
        }
    }
}

// FUNCTION: DK4HD 0x14004ec00
void CKtglContext::SetClipPlane(int nIdx, const SKtglVector4* pPlane) {
    if (m_aClipPlanes[nIdx] != *pPlane) {
        WriteCmd4(
            (nIdx << 16) | 0x25,
            KtglFloatToU32(pPlane->x),
            KtglFloatToU32(pPlane->y),
            KtglFloatToU32(pPlane->z),
            KtglFloatToU32(pPlane->w));
        m_aClipPlanes[nIdx] = *pPlane;
    }
}

// FUNCTION: DK4HD 0x14004ed30
void KtglSetupClipPlanes(CKtglContext* pCtx) {
    SKtglVector4 clipPlanePoint1;
    clipPlanePoint1.x = 0.9f;
    clipPlanePoint1.y = 0.0f;
    clipPlanePoint1.z = 0.0f;
    clipPlanePoint1.w = 1.0f;

    SKtglVector4 clipPlanePoint2;
    clipPlanePoint2.x = -0.9f;
    clipPlanePoint2.y = 0.0f;
    clipPlanePoint2.z = 0.0f;
    clipPlanePoint2.w = 1.0f;

    SKtglVector4 clipPlaneNormal1;
    clipPlaneNormal1.x = -1.0f;
    clipPlaneNormal1.y = 0.0f;
    clipPlaneNormal1.z = 0.0f;
    clipPlaneNormal1.w = 0.0f;

    SKtglVector4 clipPlaneNormal2;
    clipPlaneNormal2.x = 1.0f;
    clipPlaneNormal2.y = 0.0f;
    clipPlaneNormal2.z = 0.0f;
    clipPlaneNormal2.w = 0.0f;

    pCtx->SetClipState(SKtglClipState(2, 2, 0, 0, 0, 0, 0, 0));

    SKtglVector4 clipPlane;
    pCtx->SetClipPlane(0, KtglPlaneFromPointNormal(&clipPlane, &clipPlanePoint1, &clipPlaneNormal1));
    pCtx->SetClipPlane(1, KtglPlaneFromPointNormal(&clipPlane, &clipPlanePoint2, &clipPlaneNormal2));
}

// FUNCTION: DK4HD 0x14004ef60
void CKtglContext::SetShaderPS(void* pShader) {
    if (m_pCurPixelShader != pShader) {
        WriteCmdPtr(0x0e, pShader);
        m_pCurPixelShader = pShader;
    }
}

// FUNCTION: DK4HD 0x14004efe0
void CKtglContext::SetShaderVS(void* pShader) {
    if (m_pCurVertexShader != pShader) {
        WriteCmdPtr(0x0d, pShader);
        m_pCurVertexShader = pShader;
    }
}

// FUNCTION: DK4HD 0x14004f060
void CKtglContext::SetVertexShaderMatrix(uint32_t nReg, const SKtglMatrix44* pMat) {
    SetVertexShaderMatrixInner(nReg, pMat);
}

// FUNCTION: DK4HD 0x14004f0b0
void CKtglWrapper::Release() {
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    if (pCtx) {
        reinterpret_cast<KtDx11CmdContext*>(pCtx)->WaitGpuFence(reinterpret_cast<KtDx11CmdContext*>(pCtx)->InsertGpuFence());
    }
    GetFont()->Release();
    GetRenderQueue()->Release();
    if (m_pVertexShader) {
        reinterpret_cast<CKtglTexture*>(m_pVertexShader)->Release();
        m_pVertexShader = NULL;
    }
    if (m_pPixelShader) {
        reinterpret_cast<CKtglTexture*>(m_pPixelShader)->Release();
        m_pPixelShader = NULL;
    }
    if (pCtx) {
        reinterpret_cast<CKtglRefObject*>(pCtx)->Release();
        pCtx = NULL;
    }
    if (m_pSystem) {
        reinterpret_cast<CKtglRefObject*>(m_pSystem)->Release();
        m_pSystem = NULL;
    }
}

// FUNCTION: DK4HD 0x14004f1f0
void CKtglContext::WriteCmd1(uint32_t nCmd, uint32_t nArg0) {
    m_pCmdBuf[0] = nCmd;
    m_pCmdBuf[1] = nArg0;
    AdvanceCmdBuf(2);
}

// FUNCTION: DK4HD 0x14004f290
void CKtglContext::WriteCmd4(uint32_t nCmd, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3) {
    m_pCmdBuf[0] = nCmd;
    m_pCmdBuf[1] = a0;
    m_pCmdBuf[2] = a1;
    m_pCmdBuf[3] = a2;
    m_pCmdBuf[4] = a3;
    AdvanceCmdBuf(5);
}

// FUNCTION: DK4HD 0x14004f390
void KtglCopyDwords(void* pDst, const void* pSrc, uint32_t nCount) {
    memmove(pDst, pSrc, (size_t)nCount << 2);
}

// FUNCTION: DK4HD 0x14004f3f0
void CKtglWrapper::BeginDraw(const SKtglFloatRect* pViewport, const SKtglMatrix44* pMat) {
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    SViewportData viewData;
    reinterpret_cast<KtDx11ContextBase*>(pCtx)->GetCurrentViewport(reinterpret_cast<KtViewportDesc*>(&viewData));
    viewData.nX = (int)pViewport->left;
    viewData.nY = (int)pViewport->top;
    viewData.nWidth = (int)(pViewport->right - pViewport->left);
    viewData.nHeight = (int)(pViewport->bottom - pViewport->top);
    viewData.fMinZ = 0.0f;
    viewData.fMaxZ = 1.0f;
    reinterpret_cast<KtDx11CmdContext*>(pCtx)->SetViewportCmd(reinterpret_cast<const KtViewportDesc*>(&viewData));
    pCtx->SetShaderVS(m_pVertexShader);
    pCtx->SetShaderPS(m_pPixelShader);
    pCtx->SetVertexShaderMatrix(m_nMatL2C, pMat);
}

// FUNCTION: DK4HD 0x140052d60
SRenderCmdBltSub::SRenderCmdBltSub() {
    nType = 1;
}

// FUNCTION: DK4HD 0x1400531d0
CKtglTexture* KtglCreateRenderTexture(CKtglContext* pCtx, int nWidth, int nHeight) {
    CKtglTexture* pTex = NULL;
    int nFmt =
        (signed char)reinterpret_cast<KtDx11Device*>(pCtx)->CheckRenderTargetSupport(0, 10, 0, 0) ? 10 :
        (signed char)reinterpret_cast<KtDx11Device*>(pCtx)->CheckRenderTargetSupport(0, 9, 0, 0)  ? 9  :
        (signed char)reinterpret_cast<KtDx11Device*>(pCtx)->CheckRenderTargetSupport(0, 1, 0, 0)  ? 1  :
        (signed char)reinterpret_cast<KtDx11Device*>(pCtx)->CheckRenderTargetSupport(0, 0, 0, 0)  ? 0  : 0x7d;
    if (nFmt != 0x7d) {
        pTex = reinterpret_cast<CKtglTexture*>(reinterpret_cast<KtDx11Device*>(pCtx)->CreateRenderTargetTex2DSimple(nWidth, nHeight, 1, nFmt, 0, 0));
    }
    GetRenderQueue()->PushClearCommand(pTex);
    return pTex;
}

// FUNCTION: DK4HD 0x1400533a0
CKtglTexture* KtglCreateDepthTexture(CKtglContext* pCtx, int nWidth, int nHeight) {
    CKtglTexture* pTex = NULL;
    int nFmt =
        (signed char)reinterpret_cast<KtDx11Device*>(pCtx)->CheckRenderTargetSupport(0, 0x15, 0, 0) ? 0x15 :
        (signed char)reinterpret_cast<KtDx11Device*>(pCtx)->CheckRenderTargetSupport(0, 0x13, 0, 0) ? 0x13 :
        (signed char)reinterpret_cast<KtDx11Device*>(pCtx)->CheckRenderTargetSupport(0, 0x14, 0, 0) ? 0x14 :
        (signed char)reinterpret_cast<KtDx11Device*>(pCtx)->CheckRenderTargetSupport(0, 5, 0, 0)    ? 5    : 0x7d;
    if (nFmt != 0x7d) {
        pTex = reinterpret_cast<CKtglTexture*>(reinterpret_cast<KtDx11Device*>(pCtx)->CreateRenderTargetTex2DSimple(nWidth, nHeight, 1, nFmt, 0, 0));
    }
    return pTex;
}

// FUNCTION: DK4HD 0x140053560
SKtglTextureContainer* KtglLoadG1T(CKtglContext* pCtx, const char* pszPath, int nIdx, ktgl_bool bCache) {
    std::string strFileName(pszPath);
    if (bCache) {
        g_texCacheItor = g_texCacheMap.find(strFileName);
        if (g_texCacheItor != g_texCacheMap.end()) {
            if (g_texCacheMap[strFileName]->GetTextureCount() <= nIdx) {
                return NULL;
            }
            return g_texCacheMap[strFileName];
        }
    }
    if (pszPath != NULL) {
        KtFsFileReader is;
        SKtglTextureContainer* pTex = NULL;
        const char* pszResolved = ConvertFileName(pszPath);
        if (!(signed char)is.Open(pszResolved, 0, 2, NULL)) {
            return NULL;
        } else {
            pTex = reinterpret_cast<SKtglTextureContainer*>(reinterpret_cast<KtDx11Device*>(pCtx)->LoadTextureGroupFromG1TDefault(reinterpret_cast<KtFileReaderDx11*>(&is)));
            is.Close();
            if (pTex == NULL) {
                return NULL;
            }
        }
        if (bCache) {
            g_texCacheMap[strFileName] = pTex;
        }
        if (pTex->GetTextureCount() <= nIdx) {
            return NULL;
        }
        return pTex;
    }
    return NULL;
}

// FUNCTION: DK4HD 0x140053940
IKtglAllocator* CKtglWrapper::GetAllocator() {
    return m_pSystem->GetAllocator();
}

// FUNCTION: DK4HD 0x140053980
SKtglMatrix44 KtglMakePerspective(float fNear, float fFar, float fFovDeg) {
    fFovDeg = fFovDeg * 0.5f * 3.14159265f / 180.0f;
    float fCos = std::cos(fFovDeg);
    float fSin = std::sin(fFovDeg);
    float fQ = fSin / (1.0f - fNear / fFar);
    float fAspect = 1.074074f;
    SKtglMatrix44 ret = SKtglMatrix44::Identity();
    ret._11 = fCos;
    ret._22 = fCos * fAspect;
    ret._33 = fQ;
    ret._43 = -fQ * fNear;
    ret._34 = fSin;
    ret._44 = 0.0f;
    return ret;
}

// FUNCTION: DK4HD 0x140053b60
void* KtglLoadLinkBinEntry(const char* pszPath, int nEntryIdx, void* pBuf, int nMaxSize) {
    KtFsFileReader sfis;
    void* pFileBuf;
    size_t nFileSize;
    if ((signed char)sfis.Open(ConvertFileName(pszPath), 0, 2, NULL)) {
        nFileSize = sfis.GetSize();
        pFileBuf = GetKtglWrapper()->GetAllocator()->Alloc(nFileSize, SKtglAllocParam(0x30, 0, NULL));
        sfis.Read(pFileBuf, 0, nFileSize);
        sfis.Close();
    } else {
        return NULL;
    }
    CLinkBin cLinkBin;
    cLinkBin.Init(0, pFileBuf);
    if (!cLinkBin.IsValid()) {
        GetKtglWrapper()->GetAllocator()->Free(pFileBuf);
        return NULL;
    }
    size_t nEntrySize = cLinkBin.GetEntrySize(nEntryIdx);
    if (nMaxSize > 0 && nEntrySize > (size_t)nMaxSize) {
        GetKtglWrapper()->GetAllocator()->Free(pFileBuf);
        return NULL;
    }
    void* pOut = (pBuf == NULL) ? new uint8_t[nEntrySize] : pBuf;
    memmove(pOut, cLinkBin.GetEntryPtr(nEntryIdx), nEntrySize);
    GetKtglWrapper()->GetAllocator()->Free(pFileBuf);
    return pOut;
}

// FUNCTION: DK4HD 0x140053f80
const SKtglMatrix44& SKtglMatrix44::Identity() {
    return s_IdentityMatrix;
}

// FUNCTION: DK4HD 0x140053f90
void KtglSetTextureMipLodBias(SKtglTextureContainer* pTex, int nIdx, float fBias) {
    CKtglTexResource* pEntry = pTex->m_apEntries[nIdx];
    pEntry->m_fMipLodBias = fBias;
}

// FUNCTION: DK4HD 0x140054000
float KtglVec3Dot(const SKtglVector4* pA, const SKtglVector4* pB) {
    return pA->x * pB->x + pA->y * pB->y + pA->z * pB->z;
}

// FUNCTION: DK4HD 0x140054090
SKtglVector4* KtglVec3Normalize(SKtglVector4* pOut, const SKtglVector4* pIn) {
    float fLenSq = pIn->x * pIn->x + pIn->y * pIn->y + pIn->z * pIn->z;
    float fInvLen = 1.0f / sqrtf(fLenSq);
    pOut->x = pIn->x * fInvLen;
    pOut->y = pIn->y * fInvLen;
    pOut->z = pIn->z * fInvLen;
    pOut->w = pIn->w;
    return pOut;
}

// FUNCTION: DK4HD 0x1400541d0
SKtglVector4* KtglVec3Cross(SKtglVector4* pOut, const SKtglVector4* pA, const SKtglVector4* pB) {
    float x = pA->y * pB->z - pA->z * pB->y;
    float y = pA->z * pB->x - pA->x * pB->z;
    float z = pA->x * pB->y - pA->y * pB->x;
    pOut->x = x;
    pOut->y = y;
    pOut->z = z;
    pOut->w = 0.0f;
    return pOut;
}

// FUNCTION: DK4HD 0x140054310
SKtglVector4* KtglVec4Sub(SKtglVector4* pOut, const SKtglVector4* pA, const SKtglVector4* pB) {
    pOut->x = pA->x - pB->x;
    pOut->y = pA->y - pB->y;
    pOut->z = pA->z - pB->z;
    pOut->w = pA->w - pB->w;
    return pOut;
}

// FUNCTION: DK4HD 0x1400543c0
SKtglMatrix44 KtglMakeLookAt(const SKtglVector4* pEye, const SKtglVector4* pAt, const SKtglVector4* pUp) {
    SKtglMatrix44 view = SKtglMatrix44::Identity();
    SKtglVector4 up;
    SKtglVector4 right;
    SKtglVector4 view_dir;

    KtglVec4Sub(&view_dir, pAt, pEye);
    KtglVec3Normalize(&view_dir, &view_dir);
    KtglVec3Cross(&right, pUp, &view_dir);
    KtglVec3Cross(&up, &view_dir, &right);
    KtglVec3Normalize(&right, &right);
    KtglVec3Normalize(&up, &up);

    view._11 = right.x;
    view._21 = right.y;
    view._31 = right.z;
    view._12 = up.x;
    view._22 = up.y;
    view._32 = up.z;
    view._13 = view_dir.x;
    view._23 = view_dir.y;
    view._33 = view_dir.z;
    view._41 = -KtglVec3Dot(&right, pEye);
    view._42 = -KtglVec3Dot(&up, pEye);
    view._43 = -KtglVec3Dot(&view_dir, pEye);
    return view;
}

// FUNCTION: DK4HD 0x140056590
CKtglTexture* KtglGetColorTexture(CKtglContext* pCtx) {
    if (g_pColorTexture == NULL) {
        g_pColorTexture = KtglCreateRenderTexture(pCtx, 1, 1);
        SKtglTextureContainer* pTex = KtglLoadG1T(pCtx, "res/color.g1t", 0, 1);
        if (pTex == NULL) {
            KtDebugPrintf("##### file open error [%s][%d]\n", "res/color.g1t", 0);
            return NULL;
        }
        KtglSetTextureMipLodBias(pTex, 0, -1.0f);
        RECT rDestRect = { 0, 0, 1, 1 };
        SKtglFloatRect rSrcUv = { 0.0f, 0.0f, 1.0f, 1.0f };
        SRenderCmdBltSub* pCmd = new SRenderCmdBltSub();
        if (pCmd != NULL) {
            pCmd->pTarget = g_pColorTexture;
            pCmd->rcDest = rDestRect;
            pCmd->pSrcTexArray = pTex;
            pCmd->rcUV = rSrcUv;
            pCmd->nSubIdx = 0;
            GetRenderQueue()->PushCommand(pCmd);
        }
    }
    return g_pColorTexture;
}

// FUNCTION: DK4HD 0x140056be0
void KtglReleaseColorTexture() {
    if (g_pColorTexture != NULL) {
        g_pColorTexture->Release();
        g_pColorTexture = NULL;
    }
}

// FUNCTION: DK4HD 0x140056d30
CLinkBin::CLinkBin() {
    m_pData = NULL;
    m_nHeaderDwords = 0;
    m_nStrideDwords = 0;
    m_bInitialized = 0;
    m_bFlag11 = 0;
}

// FUNCTION: DK4HD 0x140056d90
CLinkBin::~CLinkBin() {
    Release();
}

// FUNCTION: DK4HD 0x140056de0
void CLinkBin::Release() {
    if (m_bInitialized) {
        if (m_pData != NULL) {
            m_pData = NULL;
        }
        m_bInitialized = 0;
    }
}

// FUNCTION: DK4HD 0x140056e30
uint32_t CLinkBin::GetCount() const {
    return *(const uint32_t*)m_pData;
}

// FUNCTION: DK4HD 0x140056e50
const uint8_t* CLinkBin::GetEntryPtr(uint32_t nIdx) const {
    uint32_t nOffset = GetEntryOffset(nIdx);
    const uint8_t* pPtr = m_pData + nOffset;
    return pPtr;
}

// FUNCTION: DK4HD 0x140056ec0
uint32_t CLinkBin::GetEntryOffset(uint32_t nIdx) const {
    const uint32_t* pTable = (const uint32_t*)m_pData;
    pTable += m_nHeaderDwords;
    pTable += nIdx * m_nStrideDwords;
    return *pTable;
}

// FUNCTION: DK4HD 0x140056f50
uint32_t CLinkBin::GetEntrySize(uint32_t nIdx) const {
    const uint32_t* pTable = (const uint32_t*)m_pData;
    pTable += m_nHeaderDwords;
    pTable += nIdx * m_nStrideDwords;
    return *(pTable + 1);
}

// FUNCTION: DK4HD 0x140056fe0
ktgl_bool CLinkBin::IsValid() const {
    return (m_pData != NULL) ? 1 : 0;
}

// FUNCTION: DK4HD 0x140057040
void CLinkBin::Init(int nMode, const void* pData) {
    m_pData = (const uint8_t*)pData;
    switch (nMode) {
    case 0:
        m_nHeaderDwords = 1;
        m_nStrideDwords = 2;
        break;
    case 1:
        m_nHeaderDwords = 1;
        m_nStrideDwords = 1;
        break;
    case 2:
        m_nHeaderDwords = 0;
        m_nStrideDwords = 2;
        break;
    }
}
