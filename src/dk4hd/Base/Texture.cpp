#include "Texture.h"
#include "DisplayManager.h"

// External helpers
extern HRESULT BltSurfaceEx(void* pTex, const RECT* pDstRect, void* pSrcTex, const RECT* pSrcRect,
                            DWORD dwFlags, void* pColor, int a7, int nAlpha, int a9); // 0x140060280

// FUNCTION: DK4HD 0x140065d10
CTexture::CTexture() {
}

// FUNCTION: DK4HD 0x140065d70
CTextureSurface::CTextureSurface() {
}

// FUNCTION: DK4HD 0x140065dd0
CTexture::~CTexture() {
}

// FUNCTION: DK4HD 0x140065e20
CTextureSurface::~CTextureSurface() {
}

// FUNCTION: DK4HD 0x140065f50
DWORD CTextureSurface::ConvertColor(DWORD dwColor) {
    return g_DisplayManager.ConvertColor(dwColor);
}

// FUNCTION: DK4HD 0x140065fa0
BOOL CTexture::Create(const CSize* pSize) {
    if (pSize->cx != pSize->cy) {
    }
    if (!CTextureSurface::Create(pSize)) {
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140066010
BOOL CTextureSurface::Create(const CSize* pSize) {
    if (!CSurfaceBase::Create(pSize)) {
        return FALSE;
    }
    m_pTexture = g_DisplayManager.CreateTextureSurface(pSize, 0);
    return (m_pTexture != NULL) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1400660b0
void CTexture::Release() {
    CTextureSurface::Release();
}

// FUNCTION: DK4HD 0x1400660f0
void CTextureSurface::Release() {
    CSurfaceBase::Release();
}

// FUNCTION: DK4HD 0x140066130
BOOL CTextureSurface::FillRect(const RECT* pRect, DWORD dwColor) {
    if (!m_pTexture) {
        return FALSE;
    }
    HRESULT hr = BltSurfaceEx(m_pTexture, pRect, NULL, NULL, 0x1000400, &dwColor, 0, 0xff, 0);
    return (hr == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140066200
BOOL CTexture::GetColorKey(DWORD* pColor) {
    m_nColorKeyValid = 1;
    *pColor = 0xffffffff;
    return m_nColorKeyValid;
}

// FUNCTION: DK4HD 0x140066260
BOOL CTexture::IsValid() {
    return (CTextureSurface::IsValid() && m_pTexture != NULL) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1400662d0
BOOL CTextureSurface::IsValid() {
    return CSurfaceBase::IsValid();
}

// FUNCTION: DK4HD 0x140066310
BOOL CTexture::IsLost() {
    return FALSE;
}

// FUNCTION: DK4HD 0x140066320
BOOL CTexture::IsTextureReady() {
    if (!m_pTexture) {
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140066350
BOOL CTexture::ClearColorKey() {
    m_nColorKeyValid = 1;
    return m_nColorKeyValid;
}

// FUNCTION: DK4HD 0x140066380
BOOL CTexture::Restore() {
    if (!m_pTexture) {
        return FALSE;
    }
    return IsTextureReady();
}

// FUNCTION: DK4HD 0x1400663e0
BOOL CTextureSurface::Restore() {
    return TRUE;
}

// FUNCTION: DK4HD 0x1400663f0
BOOL CTexture::SetColorKey(DWORD dwColor) {
    m_nColorKeyValid = 1;
    return m_nColorKeyValid;
}

// FUNCTION: DK4HD 0x140066420
BOOL CTextureSurface::LoadFromG1T(const char* pszPath, int nIdx) {
    BOOL bRet = FALSE;
    bRet = LoadG1TEx(pszPath, nIdx, NULL, NULL, 0, 0);
    return bRet;
}
