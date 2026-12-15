#include "DDrawManager.h"
#include "App.h"
#include "Config.h"
#include "Dk4Mouse.h"
#include "MainWindow.h"
#include "Surface.h"

extern CConfig g_Config;                                             // 0x144296780
extern std::map<std::string, SKtglTextureContainer*> g_texCacheMap;  // 0x1442969e0
extern void KtglReleaseColorTexture();                               // 0x140056be0

class CSound {
public:
    void Reload(); // 0x140242780
};
extern CSound g_Sound; // 0x14429f990

struct KtColor {
    uint32_t rgba;
    KtColor() {}
    KtColor(uint32_t c) : rgba(c) {}
};
struct KtDx11PresentParam;
class KtSoundSystem;
class KtDx11CmdContext {
public:
    bool Begin2D();                                                                // 0x1402de5f0
    bool BeginScene(uint32_t flags, uint32_t color, float depth, uint32_t stencil);// 0x1402deab0
    void DrawQuadF(const float* pos, const float* uv, KtColor color, float z);     // 0x1402dfd50
    void End2D();                                                                  // 0x1402e1020
    void EndScene(uint32_t flags);                                                 // 0x1402e12c0
};
struct KtDx11Device : public KtDx11CmdContext {
    void Present(const KtDx11PresentParam* param);                                 // 0x1402f68a0
};
extern void KtSound_PresentBridge(KtDx11Device* dev, KtSoundSystem* sys, void* param); // 0x140304030

#define VPAD1(n) virtual void vpad_##n() = 0;
#define VPAD8(b) VPAD1(b##_0) VPAD1(b##_1) VPAD1(b##_2) VPAD1(b##_3) VPAD1(b##_4) VPAD1(b##_5) VPAD1(b##_6) VPAD1(b##_7)
#define VPAD32(b) VPAD8(b##_0) VPAD8(b##_1) VPAD8(b##_2) VPAD8(b##_3)

struct IKtglMoviePlayer {
    VPAD32(0) VPAD32(1) VPAD32(2) VPAD32(3) VPAD32(4) VPAD32(5) VPAD32(6)
    VPAD8(7_0) VPAD1(7_1_0) VPAD1(7_1_1) VPAD1(7_1_2) VPAD1(7_1_3) VPAD1(7_1_4) VPAD1(7_1_5) VPAD1(7_1_6)
    virtual ktgl_bool IsPlaying() = 0; // slot 239 (+0x778)
};

struct SKtglMovieInfo {
    IKtglMoviePlayer* m_pObj00; // +0x00
    void* m_pObj08;             // +0x08
    void* m_pObj10;             // +0x10
    void* m_pObj18;             // +0x18
    void* m_pObj20;             // +0x20

    ktgl_bool IsPlaying();      // 0x14003e8c0
};
static_assert(sizeof(SKtglMovieInfo) == 0x28, "SKtglMovieInfo size");

struct CKtglMovie {
    uint8_t pad_00[0x38];
    IKtglMoviePlayer* m_pInfo0; // +0x38
    void* m_pInfo1;             // +0x40
    void* m_pInfo2;             // +0x48
    void* m_pInfo3;             // +0x50
    void* m_pInfo4;             // +0x58

    SKtglMovieInfo GetInfo(); // 0x14003e5e0
};

extern KtSoundSystem* g_ktglSoundSystems[8]; // 0x1442ce570 (canonical singleton in ktgl_data.cpp)

static CKtglMovie* GetKtglMovie(int nIdx);
void WriteCmdPtr64(uint32_t* pDst, void* pVal);
void WriteCmdU64(uint32_t* pDst, uint64_t uVal);

// FUNCTION: DK4HD 0x14003d0c0
CDDrawManager::CDDrawManager() {
    m_bInitialized = FALSE;
    m_bInactive = FALSE;
    m_bIconic = FALSE;
    m_nWidth = g_Config.m_nScreenWidth;
    m_nHeight = g_Config.m_nScreenHeight;
    m_pPrimarySurface = NULL;
    m_pBackBuffer = NULL;
    m_pMouse = NULL;
    m_hCursor = NULL;
    m_bShowSystemCursor = FALSE;
    m_pPalette = NULL;
}

// FUNCTION: DK4HD 0x14003d330
CDDrawManager::~CDDrawManager() {
    Release();
}

// FUNCTION: DK4HD 0x14003d790
void CDDrawManager::RestoreSurfaces(HWND hWnd) {
    if (!g_MainWindow.IsRunning()) {
        return;
    }
    if (g_Config.m_nField18 != 0) {
        if (IsInitialized()) {
            CheckAll();
        }
    }
}

// FUNCTION: DK4HD 0x14003d810
BOOL CDDrawManager::CopyPrimaryToBack() {
    HRESULT hr = BltSurfaceEx(m_pBackBuffer, NULL, m_pPrimarySurface, NULL, 0x01000000, NULL, 0, 0xFF, 0);
    return (hr == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14003d8c0
BOOL CDDrawManager::Init(int nParam) {
    m_nWidth = g_Config.m_nScreenWidth;
    m_nHeight = g_Config.m_nScreenHeight;
    m_bInitialized = FALSE;
    if (nParam != 0) {
    } else {
        g_MainWindow.ResizeClient(m_nWidth, m_nHeight);
    }
    if (g_Config.m_nCursorMode == 0) {
        m_pMouse = new CDk4Mouse();
        m_pMouse->Create();
        m_hCursor = NULL;
        m_bShowSystemCursor = FALSE;
        SetCursor(NULL);
        ShowCursor(FALSE);
    } else {
        m_pMouse = NULL;
        m_hCursor = LoadCursorA(g_hInstance, MAKEINTRESOURCEA(0x70));
        m_bShowSystemCursor = TRUE;
        ShowCursor(TRUE);
    }
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    m_pPrimarySurface = KtglCreateRenderTexture(pCtx, m_nWidth, m_nHeight);
    if (m_pPrimarySurface == NULL) {
        return FALSE;
    }
    m_pBackBuffer = KtglCreateRenderTexture(pCtx, m_nWidth, m_nHeight);
    if (m_pBackBuffer == NULL) {
        return FALSE;
    }
    m_bInitialized = TRUE;
    return TRUE;
}

// FUNCTION: DK4HD 0x14003db10
CKtglTexture* CDDrawManager::CreateSurface(const CSize* pSize, int* pOutType, int nFlag) {
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    CKtglTexture* pTex = KtglCreateRenderTexture(pCtx, pSize->cx, pSize->cy);
    if (pTex == NULL) {
        return NULL;
    }
    return pTex;
}

// FUNCTION: DK4HD 0x14003dba0
void CDDrawManager::Release() {
    if (m_pBackBuffer != NULL) {
        m_pBackBuffer->Release();
        m_pBackBuffer = NULL;
    }
    if (m_pPrimarySurface != NULL) {
        m_pPrimarySurface->Release();
        m_pPrimarySurface = NULL;
    }
    KtglReleaseColorTexture();
    if (g_texCacheMap.size() > 0) {
        std::map<std::string, SKtglTextureContainer*>::iterator iterContextMap = g_texCacheMap.begin();
        while (iterContextMap != g_texCacheMap.end()) {
            CKtglTexture* pTex = (CKtglTexture*)iterContextMap->second;
            if (pTex != NULL) {
                pTex->Release();
                pTex = NULL;
            }
            iterContextMap = g_texCacheMap.erase(iterContextMap);
        }
    }
    if (m_pPalette != NULL) {
        delete[] m_pPalette;
        m_pPalette = NULL;
    }
    m_bInitialized = FALSE;
    m_bInactive = FALSE;
    m_bIconic = FALSE;
    m_nWidth = g_Config.m_nScreenWidth;
    m_nHeight = g_Config.m_nScreenHeight;
    if (m_pMouse != NULL) {
        m_pMouse->Term();
        delete m_pMouse;
        m_pMouse = NULL;
    }
    if (m_hCursor != NULL) {
        DestroyCursor(m_hCursor);
    }
}

// FUNCTION: DK4HD 0x14003dea0
void CKtglContext::SetRenderFlag(uint32_t nFlag, ktgl_bool bEnable) {
    if (m_abRenderFlags[nFlag] != bEnable) {
        WriteCmdHeader(((nFlag & 0xFF) << 16) | 0x0B | ((int)bEnable << 24));
        m_abRenderFlags[nFlag] = bEnable;
    }
}

// FUNCTION: DK4HD 0x14003df50
BOOL CDDrawManager::Flip() {
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    if (pCtx != NULL) {
        if (!IsFullscreenMode()) {
            BltSurfaceEx(m_pPrimarySurface, NULL, m_pBackBuffer, NULL, 0x01000000, NULL, 0, 0xFF, 0);
        }
        if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->BeginScene(0x3F, 0, 1.0f, 0)) {
            GetRenderQueue()->Execute();
            if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->Begin2D()) {
                pCtx->SetRenderFlag(0, 1);
                pCtx->SetShaderMode(3, NULL);
                SKtglColor color;
                color.r = 0xFF;
                color.g = 0xFF;
                color.b = 0xFF;
                color.a = 0xFF;
                SKtglFloatRect uv;
                uv.left = 0.0f;
                uv.top = 0.0f;
                uv.right = 1.0f;
                uv.bottom = 1.0f;
                SKtglFloatRect rc;
                rc.left = 0.0f;
                rc.top = 0.0f;
                rc.right = (float)m_pPrimarySurface->GetWidth();
                rc.bottom = (float)m_pPrimarySurface->GetHeight();
                pCtx->SetTexture(0, m_pPrimarySurface);
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->DrawQuadF(&rc.left, &uv.left, *reinterpret_cast<KtColor*>(&color), 0.0f);
                if (m_pMouse != NULL) {
                    m_pMouse->SetState(0);
                    if (m_pMouse->IsVisibleFlag()) {
                        RECT rcMouseDst;
                        RECT rcMouseSrc;
                        if (m_pMouse->GetClipRects(&rcMouseDst, &rcMouseSrc)) {
                            SKtglFloatRect uvMouse;
                            uvMouse.left = (float)rcMouseSrc.left / (float)((CKtglTexture*)m_pMouse->GetMouseTexture())->GetWidth();
                            uvMouse.top = (float)rcMouseSrc.top / (float)((CKtglTexture*)m_pMouse->GetMouseTexture())->GetHeight();
                            uvMouse.right = (float)rcMouseSrc.right / (float)((CKtglTexture*)m_pMouse->GetMouseTexture())->GetWidth();
                            uvMouse.bottom = (float)rcMouseSrc.bottom / (float)((CKtglTexture*)m_pMouse->GetMouseTexture())->GetHeight();
                            rc = { (float)rcMouseDst.left, (float)rcMouseDst.top, (float)rcMouseDst.right, (float)rcMouseDst.bottom };
                            pCtx->SetTexture(0, (CKtglTexture*)m_pMouse->GetMouseTexture());
                            reinterpret_cast<KtDx11CmdContext*>(pCtx)->DrawQuadF(&rc.left, &uvMouse.left, *reinterpret_cast<KtColor*>(&color), 0.0f);
                            m_pMouse->SetState(1);
                        }
                    }
                }
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->End2D();
            }
            reinterpret_cast<KtDx11CmdContext*>(pCtx)->EndScene(1);
        }
        CKtglMovie* pMovie = GetKtglMovie(0);
        if (pMovie != NULL) {
            if (pMovie->GetInfo().IsPlaying()) {
                g_Sound.Reload();
            }
            KtSound_PresentBridge(reinterpret_cast<KtDx11Device*>(pCtx), reinterpret_cast<KtSoundSystem*>(pMovie), NULL);
        } else {
            reinterpret_cast<KtDx11Device*>(pCtx)->Present(NULL);
        }
        GetRenderQueue()->Clear();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14003e5b0
void CDDrawManager::OnRestoreHelper(int nArg) {
}

// FUNCTION: DK4HD 0x14003e5c0
int CKtglTexture::GetHeight() {
    return m_wHeight;
}

// FUNCTION: DK4HD 0x14003e5e0
SKtglMovieInfo CKtglMovie::GetInfo() {
    SKtglMovieInfo r;
    r.m_pObj00 = m_pInfo0;
    r.m_pObj08 = m_pInfo1;
    r.m_pObj10 = m_pInfo2;
    r.m_pObj18 = m_pInfo3;
    r.m_pObj20 = m_pInfo4;
    return r;
}

// FUNCTION: DK4HD 0x14003e6d0
BOOL CDk4Mouse::GetClipRects(RECT* pDst, RECT* pSrc) {
    return CalcClipRect(&m_ptCur, pDst, pSrc);
}

// FUNCTION: DK4HD 0x14003e740
void** CKtglTexResource::GetHandle() {
    void** pHandle = (m_bUseAltHandle == 1) ? &m_pHandle10 : &m_pHandle08;
    return pHandle;
}

// FUNCTION: DK4HD 0x14003e7d0
static CKtglMovie* GetKtglMovie(int nIdx) {
    return reinterpret_cast<CKtglMovie*>(g_ktglSoundSystems[nIdx]);
}

// FUNCTION: DK4HD 0x14003e7f0
CKtglTexResource* CKtglTexture::GetResource() {
    return &m_Resource;
}

// FUNCTION: DK4HD 0x14003e810
void* CDk4Mouse::GetMouseTexture() {
    return m_pTexture;
}

// FUNCTION: DK4HD 0x14003e830
int CKtglTexture::GetWidth() {
    return m_wWidth;
}

// FUNCTION: DK4HD 0x14003e850
void CKtglContext::AdvanceCmdBuf(uint32_t nDwords) {
    m_pCmdBuf += nDwords;
}

// FUNCTION: DK4HD 0x14003e890
CRenderQueue* GetRenderQueue() {
    return &g_RenderQueue;
}

// FUNCTION: DK4HD 0x14003e8a0
BOOL CDDrawManager::IsInitialized() {
    return m_bInitialized;
}

// FUNCTION: DK4HD 0x14003e8c0
ktgl_bool SKtglMovieInfo::IsPlaying() {
    return (m_pObj00 != NULL) ? m_pObj00->IsPlaying() : 0;
}

// FUNCTION: DK4HD 0x14003e940
BOOL CDk4Mouse::IsVisibleFlag() {
    return m_nVisible;
}

// FUNCTION: DK4HD 0x14003e960
uint32_t CKtglTexture::Release() {
    uint32_t nRef = --m_nRefCount;
    if (nRef == 0) {
        Destroy();
    }
    return nRef;
}

// FUNCTION: DK4HD 0x14003e9e0
void CDDrawManager::OnDeactivate(HWND hWnd) {
}

// FUNCTION: DK4HD 0x14003e9f0
void CKtglContext::SetShaderMode(int nMode, void* pParam) {
    if (m_nShaderMode != nMode || m_pShaderParam != pParam) {
        WriteCmdPtr((nMode << 16) | 0x46, pParam);
        m_nShaderMode = nMode;
        m_pShaderParam = pParam;
    }
}

// FUNCTION: DK4HD 0x14003eaa0
void CDk4Mouse::SetState(int nState) {
    m_nState = nState;
}

// FUNCTION: DK4HD 0x14003ead0
void CDDrawManager::OnActivate(BOOL bActive) {
    if (!IsInitialized()) {
        return;
    }
    if (m_bInactive != bActive) {
        m_bInactive = bActive;
        if (!m_bIconic) {
            if (m_bInactive) {
                RestoreSurfaces(g_MainWindow.GetHwnd());
                OnRestoreHelper(1);
            } else {
                OnDeactivate(g_MainWindow.GetHwnd());
            }
        }
    }
}

// FUNCTION: DK4HD 0x14003ebe0
void CDDrawManager::OnDisplayModeChange(BOOL bFlag) {
    if (!IsInitialized()) {
        return;
    }
    if (m_bIconic != bFlag) {
        m_bIconic = bFlag;
        if (m_bIconic) {
            if (!m_bInactive) {
                RestoreSurfaces(g_MainWindow.GetHwnd());
            }
            OnRestoreHelper(1);
        } else {
            if (!m_bInactive) {
                OnDeactivate(g_MainWindow.GetHwnd());
            }
        }
    }
}

// FUNCTION: DK4HD 0x14003ed00
void CKtglContext::SetTexture(int nSlot, CKtglTexture* pTex) {
    SetTextureStage(4, nSlot, pTex->GetResource());
}

// FUNCTION: DK4HD 0x14003ed70
void CKtglContext::SetTextureStage(int nStage, int nSlot, CKtglTexResource* pRes) {
    uint64_t uId;
    void* pHandle;
    void* pObj;
    if (pRes != NULL) {
        uId = pRes->m_uId38;
        pHandle = *pRes->GetHandle();
        pObj = pRes->m_pObj00;
    } else {
        uId = (uint64_t)-1;
        pHandle = NULL;
        pObj = NULL;
    }
    void** apHandles = m_apTexHandle[nStage];
    void** apObjs = m_apTexObj[nStage];
    uint64_t* auIds = m_auTexId[nStage];
    if (apHandles[nSlot] != pHandle || auIds[nSlot] != uId) {
        m_pCmdBuf[0] = (nStage << 16) | 0x1E | (nSlot << 24);
        WriteCmdU64(&m_pCmdBuf[1], uId);
        WriteCmdPtr64(&m_pCmdBuf[3], pHandle);
        AdvanceCmdBuf(5);
        auIds[nSlot] = uId;
        apHandles[nSlot] = pHandle;
        apObjs[nSlot] = pObj;
    }
}

// FUNCTION: DK4HD 0x14003efb0
void CDDrawManager::UpdateCursor() {
    if (m_hCursor != NULL && m_bShowSystemCursor) {
        SetCursor(m_hCursor);
        ShowCursor(m_bShowSystemCursor);
    } else {
        SetCursor(NULL);
    }
}

// FUNCTION: DK4HD 0x14003f030
void WriteCmdPtr64(uint32_t* pDst, void* pVal) {
    pDst[0] = (uint32_t)(uintptr_t)pVal;
    pDst[1] = (uint32_t)((uintptr_t)pVal >> 32);
}

// FUNCTION: DK4HD 0x14003f080
void CKtglContext::WriteCmdHeader(uint32_t dwCmd) {
    m_pCmdBuf[0] = dwCmd;
    AdvanceCmdBuf(1);
}

// FUNCTION: DK4HD 0x14003f0f0
void CKtglContext::WriteCmdPtr(uint32_t dwOpcode, void* pPtr) {
    m_pCmdBuf[0] = dwOpcode;
    WriteCmdPtr64(&m_pCmdBuf[1], pPtr);
    AdvanceCmdBuf(3);
}

// FUNCTION: DK4HD 0x14003f190
void WriteCmdU64(uint32_t* pDst, uint64_t uVal) {
    pDst[0] = (uint32_t)uVal;
    pDst[1] = (uint32_t)(uVal >> 32);
}
