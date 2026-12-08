#include "D3DManager.h"
#include "Config.h"
#include "MainWindow.h"

// Canonical KTGL / Base classes & helpers
class CKtglContext;
class CKtglTexture;
struct KtViewportDesc;
class KtDx11ContextBase {
public:
    KtViewportDesc* GetCurrentViewport(KtViewportDesc* outVp); // 0x1402d4920
};
class KtDx11CmdContext : public KtDx11ContextBase {
public:
    void SetViewportCmd(const KtViewportDesc* vp);             // 0x1402e3220
};

extern CKtglTexture* KtglCreateRenderTexture(CKtglContext* pCtx, int nWidth, int nHeight); // 0x1400531d0
extern CConfig g_Config;             // 0x144296780
struct KtDx11Device;
extern KtDx11Device* g_ktglDx11Device; // 0x1442ce540 (canonical singleton in ktgl_data.cpp)

// FUNCTION: DK4HD 0x14003c7f0
CD3DManager::CD3DManager() {
    m_bD3DInitialized = 0;
}

// FUNCTION: DK4HD 0x14003c860
CD3DManager::~CD3DManager() {
    Release();
}

// FUNCTION: DK4HD 0x14003c940
BOOL CD3DManager::Init(int nParam) {
    m_bD3DInitialized = 0;
    if (!CDDrawManager::Init(nParam)) {
        return FALSE;
    }
    SetViewport(NULL);
    InitRenderState();
    m_bD3DInitialized = 1;
    return TRUE;
}

// FUNCTION: DK4HD 0x14003c9d0
void CD3DManager::InitRenderState() {
}

// FUNCTION: DK4HD 0x14003c9e0
void* CD3DManager::CreateTextureSurface(const CSize* pSize, int nFlag) {
    void* pCtx = GetKtglContext(0);
    return KtglCreateRenderTexture(reinterpret_cast<CKtglContext*>(pCtx), pSize->cx, pSize->cy);
}

// FUNCTION: DK4HD 0x14003ca50
void CD3DManager::Release() {
    m_bD3DInitialized = 0;
    CDDrawManager::Release();
}

// FUNCTION: DK4HD 0x14003caa0
void CD3DManager::Present() {
    g_MainWindow.ChangeDisplayMode(g_Config.m_nFullScreen);
}

// FUNCTION: DK4HD 0x14003caf0
void* GetKtglContext(int nIdx) {
    return g_ktglDx11Device;
}

// FUNCTION: DK4HD 0x14003cb10
BOOL CD3DManager::IsInitialized() {
    return m_bD3DInitialized;
}

// FUNCTION: DK4HD 0x14003cb30
void CD3DManager::ApplyViewport() {
    void* pCtx = GetKtglContext(0);
    SViewportData viewData;
    reinterpret_cast<KtDx11ContextBase*>(pCtx)->GetCurrentViewport(reinterpret_cast<KtViewportDesc*>(&viewData));
    viewData.nX = m_rcViewport.left;
    viewData.nY = m_rcViewport.top;
    viewData.nWidth = m_rcViewport.right - m_rcViewport.left;
    viewData.nHeight = m_rcViewport.bottom - m_rcViewport.top;
    viewData.fMinZ = 0.0f;
    viewData.fMaxZ = 1.0f;
    reinterpret_cast<KtDx11CmdContext*>(pCtx)->SetViewportCmd(reinterpret_cast<const KtViewportDesc*>(&viewData));
}

// FUNCTION: DK4HD 0x14003cc60
BOOL CD3DManager::SetViewport(const RECT* pRect) {
    if (pRect) {
        m_rcViewport.left = pRect->left;
        m_rcViewport.top = pRect->top;
        m_rcViewport.right = pRect->right;
        m_rcViewport.bottom = pRect->bottom;
    } else {
        m_rcViewport.left = 0;
        m_rcViewport.top = 0;
        m_rcViewport.right = m_nWidth;
        m_rcViewport.bottom = m_nHeight;
    }
    return TRUE;
}
