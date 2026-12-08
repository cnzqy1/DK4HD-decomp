#include "Surface.h"
#include "DisplayManager.h"
#include <string.h>

static const SIZE c_sizeZero = { 0, 0 };    // 0x14052d520
static const SIZE c_sizeFontDef = { 6, 12 }; // 0x14052d528
static char s_szVPrintfBuf[0x400];            // 0x144296a60

// Minimal forward structs for KTGL / Font / RenderQueue interop
struct CKtglTexResource {
    uint8_t pad_00[0x30];
    uint16_t m_wWidth;  // +0x30
    uint16_t m_wHeight; // +0x32
};

struct SKtglTextureContainer {
    uint8_t pad_00[0x28];
    CKtglTexResource* m_apEntries[1]; // +0x28

    int GetHeight(int nIdx); // 0x1400635e0
    int GetWidth(int nIdx);  // 0x140063dd0
};

// Render commands pushed into the 2D draw queue (CRenderQueue, MainWindow.h), viewed flat
struct SRenderCmdBase;

struct SRenderCmdBlt {
    SRenderCmdBlt() { // 0x14005fad0
        nType = 0;
    }
    int nType;               // +0x00
    int pad_04;              // +0x04
    void* pTarget;           // +0x08
    RECT rcDest;             // +0x10
    void* pSrcTex;           // +0x20
    SKtglFloatRect rcUV;     // +0x28
    BYTE bClearOnly;         // +0x38
    BYTE bUseBlendState;     // +0x39
    BYTE pad_3A[2];          // +0x3A
    SKtglColor color;        // +0x3C
};
static_assert(sizeof(SRenderCmdBlt) == 0x40, "SRenderCmdBlt size");

struct SRenderCmdBltSub {
    SRenderCmdBltSub(); // 0x140052d60 (KtglWrapper.cpp)
    int nType;               // +0x00
    int pad_04;              // +0x04
    void* pTarget;           // +0x08
    RECT rcDest;             // +0x10
    void* pSrcTexArray;      // +0x20
    int nSubIdx;             // +0x28
    SKtglFloatRect rcUV;     // +0x2C
    int pad_3C;              // +0x3C
};
static_assert(sizeof(SRenderCmdBltSub) == 0x40, "SRenderCmdBltSub size");

struct SRenderCmdBlend {
    SRenderCmdBlend() { // 0x14005fab0
        nType = 2;
    }
    int nType;               // +0x00
    int pad_04;              // +0x04
    void* pTarget;           // +0x08
    void* pSrcTex;           // +0x10
    void* pVB;               // +0x18
    int bSwapOrder;          // +0x20
    int pad_24;              // +0x24
};
static_assert(sizeof(SRenderCmdBlend) == 0x28, "SRenderCmdBlend size");

struct SRenderCmdText {
    SRenderCmdText() { // 0x14005fd80
        nType = 3;
    }
    int nType;               // +0x00
    int pad_04;              // +0x04
    void* pTarget;           // +0x08
    char szText[0x800];      // +0x10
    float fPosX;             // +0x810
    float fPosY;             // +0x814
    float fPosZ;             // +0x818
    float fWidth;            // +0x81C
    float fHeight;           // +0x820
    SKtglColor color;        // +0x824
    CSize sizeFont;          // +0x828
    int nOutlineType;        // +0x830
    DWORD dwSubColor;        // +0x834
    int nOutlineWidth;       // +0x838
    BYTE bShadow;            // +0x83C
    BYTE pad_83D[3];         // +0x83D
    int nLineSpace;          // +0x840
    BYTE bWrap;              // +0x844
    BYTE bAlign;             // +0x845
    BYTE pad_846[2];         // +0x846
};
static_assert(sizeof(SRenderCmdText) == 0x848, "SRenderCmdText size");

class CKtglContext;
class CKtglTexture {
public:
    int GetHeight(); // 0x14003e5c0
    int GetWidth();  // 0x14003e830
};

class CRenderQueue {
public:
    void PushCommand(SRenderCmdBase* pCmd);          // 0x140059ac0
    void AddReleaseSurface(CKtglTexture* pTex);      // 0x140059b10
};

class CFont {
public:
    SIZE GetTextSize(const char* pszText, CSize sizeFont, int nLineSpace, char bVertical); // 0x140049500
    const char* DrawString(const char* pszText, float fX, float fY, float fZ, float fW, float fH,
                           DWORD dwColor, CSize szFont, int nParam10, int nEffectType,
                           char bGradation, DWORD dwEffectColor, int nEffectOffset,
                           int nLineSpace, char bKinsoku, char bHalfAlnum); // 0x14004bea0
    char IsFlag14(); // 0x140063e00

    uint8_t pad[0x14];
    char m_bFlag14; // +0x14
};

class KtDx11VertexBufferWrapper {
public:
    bool Lock(uint32_t startIdx); // 0x1402f8f10
    void Unlock();                // 0x1402f9210
    void WriteVertex(float x, float y, float u, float v, uint32_t color, float z); // 0x1402f9440
};
struct KtDx11Device {
    KtDx11VertexBufferWrapper* CreateVertexBufferWrapper(uint32_t stride, uint32_t count, uint32_t usage); // 0x1402e7710
};

// External helpers defined in other Base/ or game TUs
extern CRenderQueue* GetRenderQueue();                                                                    // 0x14003e890
extern CKtglTexture* KtglGetColorTexture(CKtglContext* pCtx);                                             // 0x140056590
extern CKtglTexture* KtglCreateRenderTexture(CKtglContext* pCtx, int nWidth, int nHeight);                // 0x1400531d0
extern SKtglTextureContainer* KtglLoadG1T(CKtglContext* pCtx, const char* pszPath, int nIdx, signed char bCache);// 0x140053560
extern void KtglSetTextureMipLodBias(SKtglTextureContainer* pTex, int nIdx, float fBias);                 // 0x140053f90
extern void KtDebugPrintf(const char* fmt, ...);                                                          // 0x1402afb10
extern CFont* GetFont();                                                                                  // 0x140035f20
extern DWORD CalcOutlineColor(DWORD dwColor);                                                             // 0x140048630

extern RECT MakeRectLTRB(int left, int top, int right, int bottom);        // 0x1400307c0
extern RECT MakeRect(const POINT& pt, const POINT& sz);                    // 0x1400306d0
extern SIZE MakeSize(int cx, int cy);                                      // 0x1400360c0
extern SIZE GetRectSize(const RECT& rc);                                   // 0x140035c20
extern POINT GetRectTopLeft(const RECT& rc);                               // 0x14002fca0
extern int GetRectWidth(const RECT& rc);                                   // 0x140035c00
extern POINT operator-(const POINT& a, const POINT& b);                    // 0x14002c590
extern POINT operator/(const SIZE& a, int d);                              // 0x140033f30
extern POINT operator+(const POINT& a, const POINT& b);                    // 0x14002c620

static void FastSinCos(float fRad, float* pSin, float* pCos);
static void FastSinCosImpl(float fRad, float* pSin, float* pCos);
BOOL operator==(const SIZE& a, const SIZE& b);
POINT GetRectTopRight(const RECT& rc);
BOOL IsSameMemoryType(int a, int b);

// FUNCTION: DK4HD 0x14005faf0
CSurface::CSurface() {
    m_nSurfaceType = 0;
    m_pBuffer = NULL;
    m_nFlag88 = 0;
}

// FUNCTION: DK4HD 0x14005fb80
CSurfaceBase::CSurfaceBase() {
    m_pTexture = NULL;
    m_nAlpha = 0xff;
    m_nFlag64 = 0;
    m_nColorKeyValid = 0;
    m_size = *(const CSize*)&c_sizeZero;
    g_DisplayManager.CSurfaceBaseManager::Add(this);
}

// FUNCTION: DK4HD 0x14005fc50
CSurfaceBaseManager::CSurfaceBaseManager() {
}

// FUNCTION: DK4HD 0x14005fcb0
CSurfaceTextArea::CSurfaceTextArea(CSurfaceBase* pSurface)
    : CTextArea(NULL, 0, NULL, 0) {
    m_pSurface = pSurface;
    m_nField40 = 0;
    m_dwTextColor = 0xffeaeaea;
    m_sizeFont = *(const CSize*)&c_sizeFontDef;
    InitArea();
}

// FUNCTION: DK4HD 0x14005fda0
CSurface::~CSurface() {
    Release();
}

// FUNCTION: DK4HD 0x14005fe10
CSurfaceBase::~CSurfaceBase() {
    g_DisplayManager.CSurfaceBaseManager::Remove(this);
    Release();
}

// FUNCTION: DK4HD 0x14005fe90
CSurfaceBaseManager::~CSurfaceBaseManager() {
}

// FUNCTION: DK4HD 0x14005fee0
CSurfaceTextArea::~CSurfaceTextArea() {
}

// FUNCTION: DK4HD 0x14005ff30
BOOL operator==(const SIZE& a, const SIZE& b) {
    return a.cx == b.cx && a.cy == b.cy;
}

// FUNCTION: DK4HD 0x140060170
BOOL CSurfaceBaseManager::Add(CSurfaceBase* pSurf) {
    return CSimpleList::Add(pSurf);
}

// FUNCTION: DK4HD 0x1400601c0
BOOL CSurface::vfunc_18() {
    return TRUE;
}

// FUNCTION: DK4HD 0x1400601d0
BOOL CSurfaceBase::vfunc_18() {
    return TRUE;
}

// FUNCTION: DK4HD 0x1400601e0
BOOL CSurfaceBaseManager::CheckAll() {
    BOOL bAllOk = TRUE;
    CSurfaceBase* pSurf = (CSurfaceBase*)GetHead();
    while (pSurf != NULL) {
        if (!pSurf->vfunc_18()) {
            bAllOk = FALSE;
        }
        pSurf = (CSurfaceBase*)GetNext(pSurf);
    }
    return bAllOk;
}

// FUNCTION: DK4HD 0x140060280
HRESULT BltSurfaceEx(void* pDstTex, const RECT* pDstRect, void* pSrcTex, const RECT* pSrcRect,
                     DWORD dwFlags, const DWORD* pColor, int nFlip, int nAlpha, int nFlag) {
    HRESULT hr = 0;
    void* pCtx = GetKtglContext(0);
    SKtglColor tc;
    BYTE bColorKey = 0;

    if ((dwFlags & 0x400) && pColor != NULL) {
        pSrcTex = KtglGetColorTexture(reinterpret_cast<CKtglContext*>(pCtx));
        if (*pColor == 0xff00ff) {
            bColorKey = 1;
        }
        tc.Set((BYTE)(*pColor & 0xff), (BYTE)((*pColor >> 8) & 0xff), (BYTE)((*pColor >> 16) & 0xff), (BYTE)nAlpha);
    } else if (pColor != NULL) {
        tc.Set((BYTE)(*pColor & 0xff), (BYTE)((*pColor >> 8) & 0xff), (BYTE)((*pColor >> 16) & 0xff), (BYTE)nAlpha);
    } else {
        tc.Set(0xff, 0xff, 0xff, (BYTE)nAlpha);
    }

    RECT rDestRectOrigin;
    rDestRectOrigin.left = 0;
    rDestRectOrigin.top = 0;
    rDestRectOrigin.right = reinterpret_cast<CKtglTexture*>(pDstTex)->GetWidth();
    rDestRectOrigin.bottom = reinterpret_cast<CKtglTexture*>(pDstTex)->GetHeight();

    RECT rDestRect;
    rDestRect.left = 0;
    rDestRect.top = 0;
    rDestRect.right = reinterpret_cast<CKtglTexture*>(pDstTex)->GetWidth();
    rDestRect.bottom = reinterpret_cast<CKtglTexture*>(pDstTex)->GetHeight();
    if (pDstRect != NULL) {
        rDestRect.left = pDstRect->left;
        rDestRect.top = pDstRect->top;
        rDestRect.right = pDstRect->right;
        rDestRect.bottom = pDstRect->bottom;
    }

    if (pSrcTex == NULL) {
        return 1;
    }

    RECT rSrcRect;
    rSrcRect.left = 0;
    rSrcRect.top = 0;
    rSrcRect.right = reinterpret_cast<CKtglTexture*>(pSrcTex)->GetWidth();
    rSrcRect.bottom = reinterpret_cast<CKtglTexture*>(pSrcTex)->GetHeight();
    if (pSrcRect != NULL) {
        rSrcRect.left = pSrcRect->left;
        rSrcRect.top = pSrcRect->top;
        rSrcRect.right = pSrcRect->right;
        rSrcRect.bottom = pSrcRect->bottom;
    }

    SKtglFloatRect rSrcUv;
    rSrcUv.left = nFlip ? ((float)rSrcRect.right / (float)reinterpret_cast<CKtglTexture*>(pSrcTex)->GetWidth())
                        : ((float)rSrcRect.left / (float)reinterpret_cast<CKtglTexture*>(pSrcTex)->GetWidth());
    rSrcUv.top = (float)rSrcRect.top / (float)reinterpret_cast<CKtglTexture*>(pSrcTex)->GetHeight();
    rSrcUv.right = nFlip ? ((float)rSrcRect.left / (float)reinterpret_cast<CKtglTexture*>(pSrcTex)->GetWidth())
                         : ((float)rSrcRect.right / (float)reinterpret_cast<CKtglTexture*>(pSrcTex)->GetWidth());
    rSrcUv.bottom = (float)rSrcRect.bottom / (float)reinterpret_cast<CKtglTexture*>(pSrcTex)->GetHeight();

    SRenderCmdBlt* pCmd = new SRenderCmdBlt();
    if (pCmd != NULL) {
        pCmd->pTarget = pDstTex;
        pCmd->rcDest = rDestRect;
        pCmd->pSrcTex = pSrcTex;
        pCmd->rcUV = rSrcUv;
        pCmd->bClearOnly = bColorKey;
        pCmd->bUseBlendState = (BYTE)nFlag;
        pCmd->color = tc;
        GetRenderQueue()->PushCommand(reinterpret_cast<SRenderCmdBase*>(pCmd));
    } else {
        hr = 1;
    }
    return hr;
}

// FUNCTION: DK4HD 0x1400609f0
HRESULT BltCircleEx(void* pDstTex, void* pSrcTex, int nCenterX, int nCenterY, int nRadius, int nMode) {
    HRESULT hr = 0;
    void* pCtx = GetKtglContext(0);
    SKtglColor tc;
    int nVertCount = 0x26;
    void* pVb = reinterpret_cast<KtDx11Device*>(pCtx)->CreateVertexBufferWrapper(5, nVertCount, 0);
    if ((signed char)reinterpret_cast<KtDx11VertexBufferWrapper*>(pVb)->Lock(0)) {
        reinterpret_cast<KtDx11VertexBufferWrapper*>(pVb)->WriteVertex(
            (float)nCenterX, (float)nCenterY, 0.5f, 0.5f,
            *reinterpret_cast<uint32_t*>(&tc.Set(0xff, 0xff, 0xff, 0xff)), 0.0f);
        float fStep = 6.2831854820251465f / ((float)nVertCount - 2.0f);
        for (int i = 1; i < nVertCount; i++) {
            float xx;
            float yy;
            FastSinCos(fStep * (float)i, &xx, &yy);
            float fUvScaleX = (float)nRadius / (float)(nMode == 0 ? reinterpret_cast<CKtglTexture*>(pSrcTex)->GetWidth() : reinterpret_cast<CKtglTexture*>(pDstTex)->GetWidth());
            float fUvScaleY = (float)nRadius / (float)(nMode == 0 ? reinterpret_cast<CKtglTexture*>(pSrcTex)->GetHeight() : reinterpret_cast<CKtglTexture*>(pDstTex)->GetHeight());
            reinterpret_cast<KtDx11VertexBufferWrapper*>(pVb)->WriteVertex(
                        (float)nCenterX + xx * (float)nRadius,
                        (float)nCenterY + yy * (float)nRadius,
                        0.5f + xx * fUvScaleX,
                        0.5f + yy * fUvScaleY,
                        *reinterpret_cast<uint32_t*>(&tc.Set(0xff, 0xff, 0xff, 0xff)),
                        0.0f);
        }
        reinterpret_cast<KtDx11VertexBufferWrapper*>(pVb)->Unlock();
    }

    SRenderCmdBlend* pCmd = new SRenderCmdBlend();
    if (pCmd != NULL) {
        pCmd->pTarget = pDstTex;
        pCmd->pSrcTex = pSrcTex;
        pCmd->pVB = pVb;
        pCmd->bSwapOrder = nMode;
        GetRenderQueue()->PushCommand(reinterpret_cast<SRenderCmdBase*>(pCmd));
    } else {
        hr = 1;
    }
    GetRenderQueue()->AddReleaseSurface(reinterpret_cast<CKtglTexture*>(pVb));
    return hr;
}

// FUNCTION: DK4HD 0x140060ee0
HRESULT BltG1tEx(void* pDstTex, const RECT* pDstRect, void* pG1tTex, const RECT* pSrcRect, int nG1tIdx, int nFlip) {
    HRESULT hr = 0;

    RECT rDestRectOrigin;
    rDestRectOrigin.left = 0;
    rDestRectOrigin.top = 0;
    rDestRectOrigin.right = reinterpret_cast<CKtglTexture*>(pDstTex)->GetWidth();
    rDestRectOrigin.bottom = reinterpret_cast<CKtglTexture*>(pDstTex)->GetHeight();

    RECT rDestRect;
    rDestRect.left = 0;
    rDestRect.top = 0;
    rDestRect.right = reinterpret_cast<CKtglTexture*>(pDstTex)->GetWidth();
    rDestRect.bottom = reinterpret_cast<CKtglTexture*>(pDstTex)->GetHeight();
    if (pDstRect != NULL) {
        rDestRect.left = pDstRect->left;
        rDestRect.top = pDstRect->top;
        rDestRect.right = pDstRect->right;
        rDestRect.bottom = pDstRect->bottom;
    }

    int nSrcW = ((SKtglTextureContainer*)pG1tTex)->GetWidth(nG1tIdx);
    int nSrcH = ((SKtglTextureContainer*)pG1tTex)->GetHeight(nG1tIdx);

    RECT rSrcRect;
    rSrcRect.left = 0;
    rSrcRect.top = 0;
    rSrcRect.right = nSrcW;
    rSrcRect.bottom = nSrcH;
    if (pSrcRect != NULL) {
        rSrcRect.left = pSrcRect->left;
        rSrcRect.top = pSrcRect->top;
        rSrcRect.right = pSrcRect->right;
        rSrcRect.bottom = pSrcRect->bottom;
    }

    SKtglFloatRect rSrcUv;
    rSrcUv.left = nFlip ? ((float)rSrcRect.right / (float)nSrcW) : ((float)rSrcRect.left / (float)nSrcW);
    rSrcUv.top = (float)rSrcRect.top / (float)nSrcH;
    rSrcUv.right = nFlip ? ((float)rSrcRect.left / (float)nSrcW) : ((float)rSrcRect.right / (float)nSrcW);
    rSrcUv.bottom = (float)rSrcRect.bottom / (float)nSrcH;

    SRenderCmdBltSub* pCmd = new SRenderCmdBltSub();
    if (pCmd != NULL) {
        pCmd->pTarget = pDstTex;
        pCmd->rcDest = rDestRect;
        pCmd->pSrcTexArray = pG1tTex;
        pCmd->rcUV = rSrcUv;
        pCmd->nSubIdx = nG1tIdx;
        GetRenderQueue()->PushCommand(reinterpret_cast<SRenderCmdBase*>(pCmd));
    } else {
        hr = 1;
    }
    return hr;
}

// FUNCTION: DK4HD 0x1400613c0
HRESULT BltFastEx(void* pDstTex, int nX, int nY, void* pSrcTex, const RECT* pSrcRect, DWORD dwFlags, int nAlpha) {
    DWORD dwBltFlags = 0;
    if (dwFlags & 1) {
        dwBltFlags |= 0x8000;
    }
    if (dwFlags & 2) {
        dwBltFlags |= 0x2000;
    }
    if (dwFlags & 0x10) {
        dwBltFlags |= 0x1000000;
    }
    dwBltFlags |= 0x2000;

    RECT SrcRect;
    void* pTex = pSrcTex;
    if (pSrcTex == NULL) {
        pTex = pDstTex;
    }
    ClipRectToTex(pTex, &SrcRect, pSrcRect);

    RECT DestRect;
    DestRect.left = nX;
    DestRect.top = nY;
    DestRect.right = (SrcRect.right - SrcRect.left) + nX;
    DestRect.bottom = (SrcRect.bottom - SrcRect.top) + nY;

    return BltSurfaceEx(pDstTex, &DestRect, pSrcTex, &SrcRect, dwBltFlags, NULL, 0, nAlpha, 0);
}

// FUNCTION: DK4HD 0x1400615f0
bool ClipRectToTex(void* pTex, RECT* pOutRect, const RECT* pInRect) {
    if (pOutRect == NULL) {
        return false;
    }
    int nW = reinterpret_cast<CKtglTexture*>(pTex)->GetWidth();
    int nH = reinterpret_cast<CKtglTexture*>(pTex)->GetHeight();
    if (nW == 0 || nH == 0) {
        return false;
    }
    if (pInRect != NULL) {
        pOutRect->left = pInRect->left;
        pOutRect->top = pInRect->top;
        pOutRect->right = pInRect->right;
        pOutRect->bottom = pInRect->bottom;
    } else {
        pOutRect->left = 0;
        pOutRect->top = 0;
        pOutRect->right = nW;
        pOutRect->bottom = nH;
    }
    if (pOutRect->left < 0) {
        pOutRect->left = 0;
    }
    if (pOutRect->top < 0) {
        pOutRect->top = 0;
    }
    if (pOutRect->left > nW) {
        pOutRect->left = nW;
    }
    if (pOutRect->right > nW) {
        pOutRect->right = nW;
    }
    if (pOutRect->top > nH) {
        pOutRect->top = nH;
    }
    if (pOutRect->bottom > nH) {
        pOutRect->bottom = nH;
    }
    return (pOutRect->left < pOutRect->right && pOutRect->top < pOutRect->bottom) ? true : false;
}

// FUNCTION: DK4HD 0x140061810
DWORD CSurface::ConvertColor(DWORD dwColor) {
    return g_DisplayManager.CDDrawManager::ConvertColor(dwColor);
}

// FUNCTION: DK4HD 0x140061860
DWORD CSurfaceBase::vfunc_28(void* a2, int a3) {
    return 0xff00ff;
}

// FUNCTION: DK4HD 0x140061880
BOOL CSurface::Create(const CSize* pSize) {
    BOOL bRet = CSurfaceBase::Create(pSize);
    if (!bRet) {
        return FALSE;
    }
    m_pTexture = g_DisplayManager.CreateSurface(pSize, &m_nSurfaceType, m_nFlag88);
    if (m_pTexture != NULL) {
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140061940
BOOL CSurfaceBase::Create(const CSize* pSize) {
    m_size = *pSize;
    return TRUE;
}

// FUNCTION: DK4HD 0x140061970
BOOL CSurfaceBase::LoadFromFile(const char* pszPath, int nIdx, int nFlip, int nFlag) {
    strcpy_s(m_szFileName, pszPath);
    void* pCtx = GetKtglContext(0);
    SKtglTextureContainer* pG1t = KtglLoadG1T(reinterpret_cast<CKtglContext*>(pCtx), pszPath, nIdx, 1);
    if (pG1t == NULL) {
        KtDebugPrintf("##### file open error [%s][%d]\n", pszPath, nIdx);
        return FALSE;
    }
    KtglSetTextureMipLodBias(pG1t, 0, -1.0f);
    CSize size;
    size.cx = pG1t->GetWidth(nIdx);
    size.cy = pG1t->GetHeight(nIdx);
    if (CSurfaceBase::Create(&size)) {
        m_pTexture = KtglCreateRenderTexture(reinterpret_cast<CKtglContext*>(pCtx), pG1t->GetWidth(nIdx), pG1t->GetHeight(nIdx));
        BltG1tEx(m_pTexture, NULL, pG1t, NULL, nIdx, nFlip);
    }
    m_nFlag64 = nFlag;
    return TRUE;
}

// FUNCTION: DK4HD 0x140061b60
BOOL CSurfaceBase::LoadG1TEx(const char* pszPath, int nIdx, const RECT* pDstRect, const RECT* pSrcRect, int nFlip, int nFlag) {
    strcpy_s(m_szFileName, pszPath);
    void* pCtx = GetKtglContext(0);
    SKtglTextureContainer* pG1t = KtglLoadG1T(reinterpret_cast<CKtglContext*>(pCtx), pszPath, nIdx, 1);
    if (pG1t == NULL) {
        KtDebugPrintf("##### file open error [%s][%d]\n", pszPath, nIdx);
        return FALSE;
    }
    KtglSetTextureMipLodBias(pG1t, 0, -1.0f);
    BltG1tEx(m_pTexture, pDstRect, pG1t, pSrcRect, nIdx, nFlip);
    m_nFlag64 = nFlag;
    return TRUE;
}

// FUNCTION: DK4HD 0x140061c90
void CSurface::Release() {
    if (m_pBuffer != NULL) {
        delete[] (char*)m_pBuffer;
        m_pBuffer = NULL;
    }
    CSurfaceBase::Release();
}

// FUNCTION: DK4HD 0x140061d20
void CSurfaceBase::Release() {
    if (m_pTexture != NULL) {
        void* pTex = m_pTexture;
        m_pTexture = NULL;
        GetRenderQueue()->AddReleaseSurface(reinterpret_cast<CKtglTexture*>(pTex));
    }
}

// FUNCTION: DK4HD 0x140061da0
BOOL CSurface::DrawBox(const RECT* pRect, DWORD dwColor, int nWidth) {
    RECT rcBox;
    if (pRect != NULL) {
        rcBox = *pRect;
    } else {
        rcBox = GetRect();
    }
    BOOL bRet = TRUE;
    RECT rcFill;
    HRESULT hr;

    rcFill = MakeRectLTRB(rcBox.left, rcBox.top, rcBox.right, rcBox.top + nWidth);
    hr = BltSurfaceEx(m_pTexture, &rcFill, NULL, NULL, 0x1000400, &dwColor, 0, 0xff, 0);
    if (hr == 0) {
        bRet = TRUE;
    }

    rcFill = MakeRectLTRB(rcBox.left, rcBox.bottom - nWidth, rcBox.right, rcBox.bottom);
    hr = BltSurfaceEx(m_pTexture, &rcFill, NULL, NULL, 0x1000400, &dwColor, 0, 0xff, 0);
    if (hr == 0) {
        bRet = TRUE;
    }

    rcFill = MakeRectLTRB(rcBox.left, rcBox.top, rcBox.left + nWidth, rcBox.bottom);
    hr = BltSurfaceEx(m_pTexture, &rcFill, NULL, NULL, 0x1000400, &dwColor, 0, 0xff, 0);
    if (hr == 0) {
        bRet = TRUE;
    }

    rcFill = MakeRectLTRB(rcBox.right - nWidth, rcBox.top, rcBox.right, rcBox.bottom);
    hr = BltSurfaceEx(m_pTexture, &rcFill, NULL, NULL, 0x1000400, &dwColor, 0, 0xff, 0);
    if (hr == 0) {
        bRet = TRUE;
    }

    return bRet;
}

// FUNCTION: DK4HD 0x140062290
const char* CSurfaceTextArea::DrawTextCenter(const char* pszText, BOOL bVertical, CPoint ptOffset, const STextStyle* pStyle) {
    if (pszText == NULL || strlen(pszText) == 0) {
        return "";
    }
    SIZE sizeText = GetFont()->GetTextSize(pszText, GetFontSize(), m_szMargin.cy, (char)bVertical);
    POINT pos = reinterpret_cast<const SIZE&>(static_cast<const POINT&>(
        reinterpret_cast<const POINT&>(static_cast<const SIZE&>(GetRectSize(m_rcArea))) - reinterpret_cast<const POINT&>(sizeText))) / 2;
    SetPos(GetRectTopLeft(m_rcArea) + pos + ptOffset);
    return DrawText(pszText, bVertical, pStyle);
}

// FUNCTION: DK4HD 0x1400624c0
BOOL CSurface::DrawHatch(const RECT* pRect, DWORD dwColor) {
    RECT rcBox;
    if (pRect != NULL) {
        rcBox = *pRect;
    } else {
        rcBox = GetRect();
    }
    BOOL bRet = FALSE;
    HRESULT hr;
    for (int y = rcBox.top; y < rcBox.bottom; y += 2) {
        RECT rcFill;
        rcFill = MakeRectLTRB(rcBox.left, y, rcBox.right, y + 1);
        hr = BltSurfaceEx(m_pTexture, &rcFill, NULL, NULL, 0x1000400, &dwColor, 0, 0xff, 0);
        if (hr == 0) {
            bRet = TRUE;
        }
    }
    for (int x = rcBox.left; x < rcBox.right; x += 2) {
        RECT rcFill;
        rcFill = MakeRectLTRB(x, rcBox.top, x + 1, rcBox.bottom);
        hr = BltSurfaceEx(m_pTexture, &rcFill, NULL, NULL, 0x1000400, &dwColor, 0, 0xff, 0);
        if (hr == 0) {
            bRet = TRUE;
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140062830
BOOL CSurface::FillRect(const RECT* pRect, DWORD dwColor) {
    HRESULT hr = BltSurfaceEx(m_pTexture, pRect, NULL, NULL, 0x1000400, &dwColor, 0, 0xff, 0);
    return (hr == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1400628f0
BOOL CSurface::FillRectAlpha(const RECT* pRect, DWORD dwColor, BYTE alpha) {
    HRESULT hr = BltSurfaceEx(m_pTexture, pRect, NULL, NULL, 0x1000400, &dwColor, 0, alpha, 0);
    return (hr == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1400629c0
void CSurfaceTextArea::PrintfEx(int nBufSize, const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    VPrintf(nBufSize, pszFmt, vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x140062a50
void CSurfaceTextArea::Printf(const char* pszFmt, ...) {
    va_list vl;
    va_start(vl, pszFmt);
    VPrintf(0x400, pszFmt, vl);
    va_end(vl);
}

// FUNCTION: DK4HD 0x140062ae0
void CSurfaceTextArea::VPrintf(int nBufSize, const char* pszFmt, va_list vl) {
    char* pBuf = s_szVPrintfBuf;
    BOOL bAlloc = FALSE;
    if (nBufSize > 0x400) {
        pBuf = new char[nBufSize];
        bAlloc = TRUE;
    }
    if (pBuf != NULL) {
        wvsprintfA(pBuf, pszFmt, vl);
        if (GetFont()->IsFlag14()) {
            DrawTextLegacyCenter(pBuf);
        } else {
            DrawText(pBuf, FALSE, NULL);
        }
    }
    if (bAlloc) {
        delete[] pBuf;
    }
}

// FUNCTION: DK4HD 0x140062c00
void CSurfaceTextArea::DrawTextLegacyCenter(const char* pszText) {
    m_ptPos.x = (GetRectWidth(m_rcArea) - GetFontSize().cx * lstrlenA(pszText)) / 2 + m_rcArea.left;
    DrawText(pszText, FALSE, NULL);
}

// FUNCTION: DK4HD 0x140062ce0
const char* CSurfaceTextArea::DrawTextRight(const char* pszText, const STextStyle* pStyle) {
    if (pszText == NULL || strlen(pszText) == 0) {
        return "";
    }
    SIZE sizeText = GetFont()->GetTextSize(pszText, GetFontSize(), m_szMargin.cy, 0);
    POINT pos = GetRectTopRight(m_rcArea);
    pos.x -= sizeText.cx;
    SetPos(pos);
    return DrawText(pszText, FALSE, pStyle);
}

// FUNCTION: DK4HD 0x140062e60
const char* CSurfaceTextArea::DrawText(const char* pszText, BOOL bVertical, const STextStyle* pStyle) {
    SKtglColor renderColor;
    BYTE r = (BYTE)(m_dwTextColor & 0xff);
    BYTE g = (BYTE)((m_dwTextColor >> 8) & 0xff);
    BYTE b = (BYTE)((m_dwTextColor >> 16) & 0xff);
    renderColor.Set(r, g, b, 0xff);

    SRenderCmdText* pCmd = new SRenderCmdText();
    if (pCmd != NULL) {
        pCmd->pTarget = m_pSurface->m_pTexture;
        strcpy_s(pCmd->szText, pszText);
        pCmd->fPosX = (float)m_ptPos.x;
        pCmd->fPosY = (float)m_ptPos.y;
        pCmd->fPosZ = 0.0f;
        if (bVertical) {
            SIZE sizeText = GetFont()->GetTextSize(pszText, GetFontSize(), m_szMargin.cy, (char)bVertical);
            pCmd->fWidth = (float)sizeText.cx;
            pCmd->fHeight = (float)sizeText.cy;
        } else {
            pCmd->fWidth = (float)(m_rcArea.right - m_rcArea.left);
            pCmd->fHeight = (float)(m_rcArea.bottom - m_rcArea.top);
        }
        pCmd->color = renderColor;
        pCmd->sizeFont = GetFontSize();
        if (pStyle != NULL) {
            pCmd->nOutlineType = pStyle->nOutlineType;
            pCmd->bShadow = pStyle->bShadow;
            pCmd->dwSubColor = pStyle->dwSubColor;
            pCmd->nOutlineWidth = pStyle->nOutlineWidth;
        } else {
            pCmd->nOutlineType = 2;
            pCmd->bShadow = 0;
            pCmd->dwSubColor = CalcOutlineColor(*(DWORD*)&renderColor);
            pCmd->nOutlineWidth = 1;
        }
        pCmd->nLineSpace = m_szMargin.cy;
        pCmd->bWrap = (BYTE)m_nLineHeight;
        pCmd->bAlign = (BYTE)m_nAlign;
        GetRenderQueue()->PushCommand(reinterpret_cast<SRenderCmdBase*>(pCmd));
        return GetFont()->DrawString(
            pszText,
            (float)m_ptPos.x,
            (float)m_ptPos.y,
            0.0f,
            (float)(m_rcArea.right - m_rcArea.left),
            (float)(m_rcArea.bottom - m_rcArea.top),
            *reinterpret_cast<DWORD*>(&renderColor),
            GetFontSize(),
            0, 0, 0, 0, 1,
            m_szMargin.cy,
            (char)m_nLineHeight,
            (char)m_nAlign);
    } else {
        return pszText;
    }
}

// FUNCTION: DK4HD 0x140063570
BOOL CSurfaceBase::GetColorKey(DWORD* pColor) {
    m_nColorKeyValid = 1;
    *pColor = 0xffffffff;
    return m_nColorKeyValid;
}

// FUNCTION: DK4HD 0x1400635b0
CSize CSurfaceTextArea::GetFontSize() {
    return m_sizeFont;
}

// FUNCTION: DK4HD 0x1400635e0
int SKtglTextureContainer::GetHeight(int nIdx) {
    return m_apEntries[nIdx]->m_wHeight;
}

// FUNCTION: DK4HD 0x140063610
BOOL CSurface::CopyFrom(CSurface* pSrc, const RECT* pDstRect, const RECT* pSrcRect) {
    BOOL bFast = FALSE;
    if (IsSameMemoryType(m_nSurfaceType, pSrc->m_nSurfaceType)) {
        SIZE sizeDst = GetSize();
        SIZE sizeSrc = pSrc->GetSize();
        if (pDstRect != NULL) {
            sizeDst = GetRectSize(*pDstRect);
        }
        if (pSrcRect != NULL) {
            sizeSrc = GetRectSize(*pSrcRect);
        }
        bFast = (sizeDst == sizeSrc);
    }
    if (bFast) {
        return BltFastFromSurface(pSrc, pDstRect, pSrcRect);
    } else {
        return BltFromSurface(pSrc, pDstRect, pSrcRect);
    }
}

// FUNCTION: DK4HD 0x1400637c0
BOOL CSurface::BltFromSurface(CSurfaceBase* pSrc, const RECT* pDstRect, const RECT* pSrcRect) {
    return BltFromTex(pSrc->m_pTexture, pSrc->m_nColorKeyValid, pDstRect, pSrcRect, pSrc->GetAlpha());
}

// FUNCTION: DK4HD 0x140063850
BOOL CSurface::BltFromTex(void* pSrcTex, BOOL bColorKey, const RECT* pDstRect, const RECT* pSrcRect, int nAlpha) {
    if (pSrcTex != NULL && m_pTexture != NULL) {
        HRESULT hr = 0;
        DWORD dwFlags = 0x1000000;
        if (bColorKey) {
            dwFlags |= 0x8000;
        }
        hr = BltSurfaceEx(m_pTexture, pDstRect, pSrcTex, pSrcRect, dwFlags, NULL, 0, nAlpha, 0);
        return (hr == 0) ? TRUE : FALSE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140063980
BOOL CSurface::BltFastFromSurface(CSurfaceBase* pSrc, const RECT* pDstRect, const RECT* pSrcRect) {
    return BltFastFromTex(pSrc->m_pTexture, pSrc->m_nColorKeyValid, pDstRect, pSrcRect, pSrc->GetAlpha());
}

// FUNCTION: DK4HD 0x140063a10
BOOL CSurface::BltFastFromTex(void* pSrcTex, BOOL bColorKey, const RECT* pDstRect, const RECT* pSrcRect, int nAlpha) {
    if (pSrcTex != NULL && m_pTexture != NULL) {
        POINT posDst = *(const POINT*)&c_sizeZero;
        if (pDstRect != NULL) {
            posDst = reinterpret_cast<const POINT&>(static_cast<const SIZE&>(MakeSize(pDstRect->left, pDstRect->top)));
        }
        RECT rcSrc;
        if (pSrcRect != NULL) {
            rcSrc = *pSrcRect;
        } else {
            rcSrc = MakeRectLTRB(0, 0, reinterpret_cast<CKtglTexture*>(pSrcTex)->GetWidth(), reinterpret_cast<CKtglTexture*>(pSrcTex)->GetHeight());
        }
        DWORD dwFlags = 0x10;
        if (bColorKey) {
            dwFlags |= 1;
        }
        HRESULT hr = BltFastEx(m_pTexture, posDst.x, posDst.y, pSrcTex, &rcSrc, dwFlags, nAlpha);
        return (hr == 0) ? TRUE : FALSE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140063ca0
RECT CSurfaceBase::GetRect() {
    return MakeRect(*(const POINT*)&c_sizeZero, reinterpret_cast<const POINT&>(m_size));
}

// FUNCTION: DK4HD 0x140063d60
POINT GetRectTopRight(const RECT& rc) {
    POINT pt;
    pt.x = rc.right;
    pt.y = rc.top;
    return pt;
}

// FUNCTION: DK4HD 0x140063dd0
int SKtglTextureContainer::GetWidth(int nIdx) {
    return m_apEntries[nIdx]->m_wWidth;
}

// FUNCTION: DK4HD 0x140063e00
char CFont::IsFlag14() {
    return m_bFlag14;
}

// FUNCTION: DK4HD 0x140063e20
BOOL IsSameMemoryType(int a, int b) {
    return (a && b) || (!a && !b);
}

// FUNCTION: DK4HD 0x140063e90
BOOL CSurfaceBaseManager::Remove(CSurfaceBase* pSurf) {
    return CSimpleList::Remove(pSurf);
}

// FUNCTION: DK4HD 0x140063ee0
BOOL CSurfaceBase::ClearColorKey() {
    m_nColorKeyValid = 1;
    return m_nColorKeyValid;
}

// FUNCTION: DK4HD 0x140063f10
void CSurfaceTextArea::InitArea() {
    if (m_pSurface != NULL) {
        SetRect(m_pSurface->GetRect());
    }
}

// FUNCTION: DK4HD 0x140063fa0
BOOL CSurface::Restore() {
    return TRUE;
}

// FUNCTION: DK4HD 0x140063fb0
BOOL CSurfaceBaseManager::RestoreAll() {
    BOOL bAllOk = TRUE;
    CSurfaceBase* pSurf = (CSurfaceBase*)GetHead();
    while (pSurf != NULL) {
        if (!pSurf->Restore()) {
            bAllOk = FALSE;
        }
        pSurf = (CSurfaceBase*)GetNext(pSurf);
    }
    return bAllOk;
}

// FUNCTION: DK4HD 0x140064050
BOOL CSurfaceBase::SetColorKey(DWORD dwColor) {
    m_nColorKeyValid = 1;
    return m_nColorKeyValid;
}

// FUNCTION: DK4HD 0x140064080
BOOL CSurfaceTextArea::SetFontSize(const CSize* pSize) {
    m_sizeFont = *pSize;
    return TRUE;
}

// FUNCTION: DK4HD 0x1400640e0
void CSurfaceTextArea::SetTextColor(DWORD dwColor) {
    m_dwTextColor = dwColor;
}

// FUNCTION: DK4HD 0x140064100
static void FastSinCos(float fRad, float* pSin, float* pCos) {
    FastSinCosImpl(fRad, pSin, pCos);
}

// FUNCTION: DK4HD 0x140064150
static void FastSinCosImpl(float fRad, float* pSin, float* pCos) {
    if (fRad == 0.0f) {
        *pSin = 0.0f;
        *pCos = 1.0f;
        return;
    }
    char bSinPos = 1;
    char bCosPos = 1;
    if (fRad < 0.0f) {
        fRad = -fRad;
        bSinPos = 0;
    }
    while (fRad >= 6.2831854820251465f) {
        fRad -= 6.2831854820251465f;
    }
    if (fRad >= 3.1415927410125732f) {
        fRad -= 3.1415927410125732f;
        bSinPos = !bSinPos;
        bCosPos = 0;
    }
    if (fRad >= 1.5707963705062866f) {
        fRad = 3.1415927410125732f - fRad;
        bCosPos = !bCosPos;
    }
    if (fRad >= 0.668318510055542f) {
        if (fRad >= 0.9083185195922852f) {
            fRad = 1.5707963705062866f - fRad;
            *pSin = fRad * fRad;
            *pCos = bCosPos
                ? (fRad * (20.0f * (6.0f - *pSin) + (*pSin * *pSin))) * 0.008333333767950535f
                : (fRad * (20.0f * (*pSin - 6.0f) - (*pSin * *pSin))) * 0.008333333767950535f;
            *pSin = bSinPos
                ? ((30.0f - *pSin) * (360.0f + (*pSin * *pSin)) - 10080.0f) * 0.0013888889225199819f
                : ((*pSin - 30.0f) * (360.0f + (*pSin * *pSin)) + 10080.0f) * 0.0013888889225199819f;
            return;
        }
        *pCos = fRad * fRad;
        *pCos = bCosPos
            ? ((30.0f - *pCos) * (360.0f + (*pCos * *pCos)) - 10080.0f) * 0.0013888889225199819f
            : ((*pCos - 30.0f) * (360.0f + (*pCos * *pCos)) + 10080.0f) * 0.0013888889225199819f;
        fRad = 1.5707963705062866f - fRad;
        *pSin = fRad * fRad;
        *pSin = bSinPos
            ? ((30.0f - *pSin) * (360.0f + (*pSin * *pSin)) - 10080.0f) * 0.0013888889225199819f
            : ((*pSin - 30.0f) * (360.0f + (*pSin * *pSin)) + 10080.0f) * 0.0013888889225199819f;
        return;
    } else {
        *pCos = fRad * fRad;
        *pSin = bSinPos
            ? (fRad * (20.0f * (6.0f - *pCos) + (*pCos * *pCos))) * 0.008333333767950535f
            : (fRad * (20.0f * (*pCos - 6.0f) - (*pCos * *pCos))) * 0.008333333767950535f;
        *pCos = bCosPos
            ? ((30.0f - *pCos) * (360.0f + (*pCos * *pCos)) - 10080.0f) * 0.0013888889225199819f
            : ((*pCos - 30.0f) * (360.0f + (*pCos * *pCos)) + 10080.0f) * 0.0013888889225199819f;
    }
}
