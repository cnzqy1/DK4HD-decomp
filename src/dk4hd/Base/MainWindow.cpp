#include "MainWindow.h"
#include "Config.h"
#include <shlobj.h>
#include <io.h>
#include <string.h>
#include <cstdlib>
#include <stdlib.h>

// The original's wrapper of the CRT labs (one function; the ternary Abs of View.h is 0x1400856a0). It calls labs
// (0x14048d288, between _access_s and strcpy_s), not abs (0x1404abc74, after _abs64 0x1404abc64, which the six
// direct abs calls of OceanScene.cpp and TownInformationView.cpp reach): the two have the same code, so only their
// addresses tell them apart.
// FUNCTION: DK4HD 0x14005cf10
int AbsCrt(int nVal) {
    return labs(nVal);
}


// External globals
extern CConfig g_Config; // 0x144296780

// External helpers
extern LRESULT CALLBACK MainWndProc(HWND hWnd, UINT uMsg, WPARAM wParam, LPARAM lParam); // 0x140140f30
extern RECT MakeRectLTRB(int l, int t, int r, int b);                                    // 0x1400307c0
extern SIZE MakeSize(int cx, int cy);                                                    // 0x1400360c0
extern RECT MakeRectFromSize(const SIZE& size);                                          // 0x140036130
extern SIZE GetRectSize(const RECT& rc);                                                 // 0x140035c20
extern POINT operator-(const POINT& a, const POINT& b);                                  // 0x14002c590
extern POINT operator/(const SIZE& a, int nDiv);                                         // 0x140033f30
extern void WriteCmdPtr64(uint32_t* pDst, void* pVal);                                   // 0x14003f030

// Canonical KTGL / Base classes
struct KtColor {
    uint32_t rgba;
    KtColor() {}
    KtColor(uint32_t c) : rgba(c) {}
};
struct KtViewportDesc;
struct KtDx11Surface;
struct KtDx11DisplayParam;
struct KtDx11SynergisticParam;
class KtDx11ContextBase {
public:
    KtViewportDesc* GetCurrentViewport(KtViewportDesc* outVp);        // 0x1402d4920
};
class KtDx11CmdContext : public KtDx11ContextBase {
public:
    bool Begin2D();                                                   // 0x1402de5f0
    bool PushRTsOnly(KtDx11Surface** rts, int32_t rtCount, bool keepVp, uint32_t clearFlags, uint32_t clearColor); // 0x1402dec10
    void CheckPartialClear(uint32_t clearFlags);                      // 0x1402df240
    void DrawQuadI(const int32_t* pos, const float* uv, KtColor color, float z); // 0x1402e0400
    void End2D();                                                     // 0x1402e1020
    void PopRenderTargetCmd(uint32_t flags);                          // 0x1402e1430
    void SetViewportCmd(const KtViewportDesc* vp);                    // 0x1402e3220
};
struct KtDx11Device : public KtDx11CmdContext {
    bool Initialize(const KtDx11DisplayParam* disp, const KtDx11SynergisticParam* syn); // 0x1402f6bf0
};

class CFont {
public:
    const char* DrawString(
        const char* pszText,
        float fX,
        float fY,
        float fZ,
        float fW,
        float fH,
        DWORD dwColor,
        CSize szFont,
        int nParam10,
        int nEffectType,
        char bGradation,
        DWORD dwEffectColor,
        int nEffectOffset,
        int nLineSpace,
        char bKinsoku,
        char bHalfAlnum); // 0x14004bea0
};
extern CFont* GetFont(); // 0x140035f20

// Window style tables (0x14052c5b8, 0x14052c5c0)
static const DWORD c_adwWindowStyle[2] = {
    0x90CA0000,
    0x90020000,
};

static const DWORD c_adwWindowExStyle[2] = {
    0x00040000,
    0x00000008,
};

// GLOBAL: DK4HD 0x1442969f8
CMainWindow g_MainWindow;
// GLOBAL: DK4HD 0x144296a28
CRenderQueue g_RenderQueue;

// FUNCTION: DK4HD 0x140057110
CMainWindow::CMainWindow() {
    m_hWnd = NULL;
    m_bCreated = 0;
}

// FUNCTION: DK4HD 0x140057160
CMainWindow::~CMainWindow() {
    Release();
}

// FUNCTION: DK4HD 0x140057230
void CMainWindow::ResizeClient(int nWidth, int nHeight) {
    RECT rc;
    SetRect(&rc, 0, 0, nWidth, nHeight);
    AdjustWindowRectEx(
        &rc,
        GetWindowLongA(m_hWnd, GWL_STYLE),
        GetMenu(m_hWnd) != NULL,
        GetWindowLongA(m_hWnd, GWL_EXSTYLE));

    SetWindowPos(
        m_hWnd,
        NULL,
        0,
        0,
        rc.right - rc.left,
        rc.bottom - rc.top,
        SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);

    SetWindowPos(
        m_hWnd,
        HWND_NOTOPMOST,
        0,
        0,
        0,
        0,
        SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);

    RECT rcWork;
    SystemParametersInfoA(SPI_GETWORKAREA, 0, &rcWork, 0);
    GetWindowRect(m_hWnd, &rc);
    if (rc.left < rcWork.left) {
        rc.left = rcWork.left;
    }
    if (rc.top < rcWork.top) {
        rc.top = rcWork.top;
    }

    SetWindowPos(
        m_hWnd,
        NULL,
        rc.left,
        rc.top,
        0,
        0,
        SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);

    UpdateClientRect();
}

// FUNCTION: DK4HD 0x1400574d0
void CMainWindow::ChangeDisplayMode(int bFullscreen) {
    m_bFullscreen = bFullscreen;

    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    if (pCtx) {
        SKtglGraphicDeviceParam gdp = *pCtx->GetDisplayParams();
        SKtglResetParams resetParams = pCtx->GetInitParams()->resetParams;
        gdp.m_nWidth = g_Config.m_nScreenWidth;
        gdp.m_nHeight = g_Config.m_nScreenHeight;
        if (bFullscreen && g_Config.m_nScreenMode == 1) {
            resetParams.bWindowed = (uint8_t)bFullscreen;
            if (!(signed char)reinterpret_cast<KtDx11Device*>(pCtx)->Initialize(
                    reinterpret_cast<const KtDx11DisplayParam*>(&gdp),
                    reinterpret_cast<const KtDx11SynergisticParam*>(&resetParams))) {
                return;
            }
        }
        resetParams.bWindowed = !bFullscreen;
        if (!(signed char)reinterpret_cast<KtDx11Device*>(pCtx)->Initialize(
                reinterpret_cast<const KtDx11DisplayParam*>(&gdp),
                reinterpret_cast<const KtDx11SynergisticParam*>(&resetParams))) {
            return;
        }
    }

    int nMode = g_Config.m_nScreenMode;
    DWORD dwStyle = c_adwWindowStyle[nMode];
    DWORD dwExStyle = c_adwWindowExStyle[nMode];
    SetWindowLongA(m_hWnd, GWL_STYLE, dwStyle);
    SetWindowLongA(m_hWnd, GWL_EXSTYLE, dwExStyle);

    HMENU hMenu = GetMenu(m_hWnd);
    if (hMenu) {
        SetMenu(m_hWnd, NULL);
        DestroyMenu(hMenu);
    }
}

// FUNCTION: DK4HD 0x1400577a0
void CMainWindow::UpdateClientRect() {
    if (m_bFullscreen) {
        m_rcClient = MakeRectLTRB(0, 0, g_Config.m_nScreenWidth, g_Config.m_nScreenHeight);
    } else {
        GetClientRect(m_hWnd, &m_rcClient);
        ClientToScreen(m_hWnd, (LPPOINT)&m_rcClient.left);
        ClientToScreen(m_hWnd, (LPPOINT)&m_rcClient.right);
    }
}

// FUNCTION: DK4HD 0x1400578f0
INT_PTR CMainWindow::Create(HINSTANCE hInstance, int nCmdShow, int bFullscreen) {
    WNDCLASSA wc;
    wc.style = CS_VREDRAW | CS_HREDRAW | CS_DBLCLKS;
    wc.lpfnWndProc = MainWndProc;
    wc.cbClsExtra = 0;
    wc.cbWndExtra = 0;
    wc.hInstance = hInstance;
    wc.hIcon = LoadIconA(hInstance, MAKEINTRESOURCEA(101));
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
    wc.lpszMenuName = NULL;
    wc.lpszClassName = "KT_DK4_PK_HD_WINDOW_NAME";

    if (!RegisterClassA(&wc)) {
        return FALSE;
    }

    int nMode = g_Config.m_nScreenMode;
    DWORD dwStyle = c_adwWindowStyle[nMode];
    DWORD dwExStyle = c_adwWindowExStyle[nMode];

    POINT pos;
    pos.x = CW_USEDEFAULT;
    pos.y = CW_USEDEFAULT;

    SIZE sizeScreen;
    sizeScreen.cx = GetSystemMetrics(SM_CXSCREEN);
    sizeScreen.cy = GetSystemMetrics(SM_CYSCREEN);

    SIZE sizeClient;
    sizeClient = MakeSize(g_Config.m_nScreenWidth, g_Config.m_nScreenHeight);
    RECT rcWindow;
    rcWindow = MakeRectFromSize(sizeClient);
    AdjustWindowRectEx(&rcWindow, dwStyle, nMode ? FALSE : TRUE, dwExStyle);

    pos = reinterpret_cast<const SIZE&>(static_cast<const POINT&>(
        reinterpret_cast<const POINT&>(sizeScreen) - reinterpret_cast<const POINT&>(static_cast<const SIZE&>(GetRectSize(rcWindow))))) / 2;

    m_hWnd = CreateWindowExA(
        dwExStyle,
        "KT_DK4_PK_HD_WINDOW_NAME",
        (g_Config.m_uCodePage == 936) ? "\xb4\xf3\xba\xbd\xba\xa3\xca\xb1\xb4\xfa\xa2\xf4 \xcd\xfe\xc1\xa6\xbc\xd3\xc7\xbf\xb0\xe6\xcc\xd7\xd7\xb0 HD Version" :
        (g_Config.m_uCodePage == 950) ? "\xa4\x6a\xaf\xe8\xae\xfc\xae\xc9\xa5\x4e\xa2\xbc with \xab\xc2\xa4\x4f\xa5\x5b\xb1\x6a\xaa\xa9 HD Version" :
        (g_Config.m_uCodePage == 949) ? "\xb4\xeb\xc7\xd7\xc7\xd8\xbd\xc3\xb4\xeb""4 with \xc6\xc4\xbf\xf6\xbe\xf7\xc5\xb0\xc6\xae HD Version" :
        (g_Config.m_uCodePage == 932) ? "\x91\xe5\x8d\x71\x8a\x43\x8e\x9e\x91\xe3\x87\x57 with \x83\x70\x83\x8f\x81\x5b\x83\x41\x83\x62\x83\x76\x83\x4c\x83\x62\x83\x67 HD Version" :
        "Uncharted Waters IV HD Version",
        dwStyle,
        pos.x,
        pos.y,
        g_Config.m_nScreenWidth,
        g_Config.m_nScreenHeight,
        NULL,
        NULL,
        hInstance,
        NULL);

    if (!m_hWnd) {
        return FALSE;
    }

    ChangeDisplayMode(bFullscreen);
    ShowWindow(m_hWnd, nCmdShow);
    UpdateWindow(m_hWnd);
    UpdateClientRect();
    m_bCreated = 1;
    return TRUE;
}

// FUNCTION: DK4HD 0x140057e60
SKtglGraphicDeviceParam* CKtglContext::GetDisplayParams() {
    return &m_displayParams;
}

// FUNCTION: DK4HD 0x140057e80
SKtglInitParams* CKtglContext::GetInitParams() {
    return &m_initParams;
}

// FUNCTION: DK4HD 0x140057ea0
bool CMainWindow::GetSaveDataPath(char* pszPath) {
    if (!pszPath) {
        return false;
    }
    if (!SHGetSpecialFolderPathA(NULL, pszPath, CSIDL_PERSONAL, TRUE)) {
        return false;
    }
    strcat_s(pszPath, 0x400, "\\KoeiTecmo\\DK4HD\\Savedata\\ja\\");
    if (_access(pszPath, 0) == 0) {
        return true;
    }
    if (SHCreateDirectoryExA(NULL, pszPath, NULL) == ERROR_SUCCESS) {
        return true;
    }
    return false;
}

// FUNCTION: DK4HD 0x140057f60
void CMainWindow::Release() {
    m_bCreated = 0;
}

// FUNCTION: DK4HD 0x1400592a0
SRenderCmdClear::SRenderCmdClear() {
    nType = 7;
}

// FUNCTION: DK4HD 0x1400592c0
CRenderQueue::CRenderQueue() {
    m_bExecuting = false;
    ClearLists();
}

// FUNCTION: DK4HD 0x140059540
CRenderQueue::~CRenderQueue() {
}

// FUNCTION: DK4HD 0x140059ac0
void CRenderQueue::PushCommand(SRenderCmdBase* pCmd) {
    m_cmdList.push_back(pCmd);
}

// FUNCTION: DK4HD 0x140059b10
void CRenderQueue::AddReleaseSurface(CKtglTexture* pTex) {
    std::list<CKtglTexture*>::iterator itor = m_releaseList.begin();
    while (itor != m_releaseList.end()) {
        if (*itor == pTex) {
            return;
        }
        itor++;
    }
    m_releaseList.push_back(pTex);
}

// FUNCTION: DK4HD 0x140059c00
uint32_t CRenderQueue::ConvertColor(uint32_t dwColor) {
    char r = dwColor & 0xFF;
    char g = (dwColor >> 8) & 0xFF;
    char b = (dwColor >> 16) & 0xFF;
    return ((((r + g + b) / 4) & 0xFF) << 24)
        | (((0xFF - b) & 0xFF) << 16)
        | (((0xFF - g) & 0xFF) << 8)
        | ((0xFF - r) & 0xFF);
}

// FUNCTION: DK4HD 0x140059cf0
void CRenderQueue::ClearLists() {
    if (m_cmdList.size() > 0) {
        m_cmdList.clear();
    }
    if (m_releaseList.size() > 0) {
        m_releaseList.clear();
    }
}

// FUNCTION: DK4HD 0x140059d80
void CKtglContext::Clear(uint32_t dwFlags, uint32_t dwColor, float fDepth, uint32_t dwStencil) {
    WriteCmd3((dwFlags << 16) | 4 | ((dwStencil & 0xFF) << 24), dwColor, KtglFloatToU32(fDepth));
    reinterpret_cast<KtDx11CmdContext*>(this)->CheckPartialClear(dwFlags);
}

// FUNCTION: DK4HD 0x140059e20
void CRenderQueue::Release() {
    Clear();
}

// FUNCTION: DK4HD 0x140059e60
void CKtglContext::DrawLine2D(int x1, int y1, int x2, int y2, uint32_t dwColor, float fZ) {
    DrawLine2DF((float)x1, (float)y1, (float)x2, (float)y2, dwColor, fZ);
}

// FUNCTION: DK4HD 0x140059f10
void CKtglContext::DrawLine2DF(float x1, float y1, float x2, float y2, uint32_t dwColor, float fZ) {
    WriteCmd7(0x4E, KtglFloatToU32(x1), KtglFloatToU32(y1), KtglFloatToU32(x2), KtglFloatToU32(y2), dwColor, KtglFloatToU32(fZ));
    CheckFlush();
}

// FUNCTION: DK4HD 0x14005a010
void CKtglContext::DrawPrimitive(uint32_t dwPrimType, uint32_t dwMinVert, uint32_t dwNumVerts, uint32_t dwStartVert, uint32_t dwPrimCount) {
    WriteCmd3((dwPrimType << 16) | 0x2E, dwStartVert, dwPrimCount);
    CheckFlush();
}

// FUNCTION: DK4HD 0x14005a090
int CKtglVertexBuffer::GetType() {
    return m_nType;
}

// FUNCTION: DK4HD 0x14005a0b0
CKtglSurface* CKtglTexture::GetSurface(int nIdx) {
    return m_pSurfaces ? &m_pSurfaces[nIdx] : NULL;
}

// FUNCTION: DK4HD 0x14005a130
int CKtglVertexBuffer::GetVertexCount() {
    return m_nVertexCount;
}

// FUNCTION: DK4HD 0x14005a150
void CRenderQueue::PushClearCommand(CKtglTexture* pTarget) {
    if (!pTarget) {
        return;
    }
    SRenderCmdClear* pCmd = new SRenderCmdClear();
    if (pCmd) {
        pCmd->pTarget = pTarget;
        PushCommand(pCmd);
    }
}

// FUNCTION: DK4HD 0x14005a220
void CRenderQueue::Clear() {
    if (m_releaseList.size() > 0) {
        std::list<CKtglTexture*>::iterator itor = m_releaseList.begin();
        while (itor != m_releaseList.end()) {
            CKtglTexture* pTex = *itor;
            if (pTex) {
                pTex->Release();
                pTex = NULL;
            }
            itor++;
        }
    }
    if (m_cmdList.size() > 0) {
        std::list<SRenderCmdBase*>::iterator itor = m_cmdList.begin();
        while (itor != m_cmdList.end()) {
            SRenderCmdBase* pCmd = *itor;
            delete pCmd;
            pCmd = NULL;
            itor++;
        }
    }
    ClearLists();
}

// FUNCTION: DK4HD 0x14005a420
void CRenderQueue::Execute() {
    m_bExecuting = true;

    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    CKtglSurface* pColorArray[1];
    SKtglColor tc;

    std::list<SRenderCmdBase*>::iterator itor = m_cmdList.begin();
    while (itor != m_cmdList.end()) {
        SRenderCmdBase* pBase = *itor;
        switch (pBase->nType) {
        case 0: {
            SRenderCmdBlt* pCmd = (SRenderCmdBlt*)pBase;
            pColorArray[0] = pCmd->pTarget->GetSurface(0);
            if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->PushRTsOnly(reinterpret_cast<KtDx11Surface**>(&pColorArray[0]), 1, true, 0, 0)) {
                if (pCmd->bClearOnly) {
                    SViewportData viewData;
                    reinterpret_cast<KtDx11ContextBase*>(pCtx)->GetCurrentViewport(reinterpret_cast<KtViewportDesc*>(&viewData));
                    viewData.nX = pCmd->rcDest.left;
                    viewData.nY = pCmd->rcDest.top;
                    viewData.nWidth = pCmd->rcDest.right - pCmd->rcDest.left;
                    viewData.nHeight = pCmd->rcDest.bottom - pCmd->rcDest.top;
                    reinterpret_cast<KtDx11CmdContext*>(pCtx)->SetViewportCmd(reinterpret_cast<const KtViewportDesc*>(&viewData));
                    pCtx->Clear(0x3F, 0, 1.0f, 0);
                } else {
                    if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->Begin2D()) {
                        pCtx->SetRenderFlag(0, 1);
                        if (pCmd->bUseBlendState) {
                            uint32_t dwBlendState = 0x854100;
                            pCtx->SetBlendState(dwBlendState);
                        }
                        pCtx->SetShaderMode(3, NULL);
                        pCtx->SetTexture(0, pCmd->pSrcTex);
                        reinterpret_cast<KtDx11CmdContext*>(pCtx)->DrawQuadI(
                            reinterpret_cast<const int32_t*>(&pCmd->rcDest),
                            reinterpret_cast<const float*>(&pCmd->rcUV),
                            *reinterpret_cast<KtColor*>(&pCmd->color), 0.0f);
                        reinterpret_cast<KtDx11CmdContext*>(pCtx)->End2D();
                        if (pCmd->bUseBlendState) {
                            uint32_t dwBlendState = 0x854440;
                            pCtx->SetBlendState(dwBlendState);
                        }
                    }
                }
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->PopRenderTargetCmd(1);
            }
            break;
        }
        case 1: {
            SRenderCmdBltSub* pCmd = (SRenderCmdBltSub*)pBase;
            pColorArray[0] = pCmd->pTarget->GetSurface(0);
            if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->PushRTsOnly(reinterpret_cast<KtDx11Surface**>(&pColorArray[0]), 1, true, 0, 0)) {
                if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->Begin2D()) {
                    pCtx->SetRenderFlag(0, 1);
                    pCtx->SetShaderMode(3, NULL);
                    pCtx->SetTexture(0, reinterpret_cast<SKtglTextureContainer*>(pCmd->pSrcTexArray), pCmd->nSubIdx);
                    reinterpret_cast<KtDx11CmdContext*>(pCtx)->DrawQuadI(
                        reinterpret_cast<const int32_t*>(&pCmd->rcDest),
                        reinterpret_cast<const float*>(&pCmd->rcUV),
                        *reinterpret_cast<KtColor*>(&tc.Set(0xFF, 0xFF, 0xFF, 0xFF)), 0.0f);
                    reinterpret_cast<KtDx11CmdContext*>(pCtx)->End2D();
                }
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->PopRenderTargetCmd(1);
            }
            break;
        }
        case 2: {
            SRenderCmdBlend* pCmd = (SRenderCmdBlend*)pBase;
            RECT rDestRectOrigin;
            rDestRectOrigin.left = 0;
            rDestRectOrigin.top = 0;
            rDestRectOrigin.right = pCmd->pTarget->GetWidth();
            rDestRectOrigin.bottom = pCmd->pTarget->GetHeight();

            RECT rSrcRectOrigin;
            rSrcRectOrigin.left = 0;
            rSrcRectOrigin.top = 0;
            rSrcRectOrigin.right = pCmd->pSrcTex->GetWidth();
            rSrcRectOrigin.bottom = pCmd->pSrcTex->GetHeight();

            pColorArray[0] = pCmd->pTarget->GetSurface(0);
            if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->PushRTsOnly(reinterpret_cast<KtDx11Surface**>(&pColorArray[0]), 1, true, 0, 0)) {
                if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->Begin2D()) {
                    pCtx->SetRenderFlag(0, 1);
                    pCtx->SetShaderMode(3, NULL);
                    pCtx->SetTexture(0, (pCmd->bSwapOrder == 0) ? pCmd->pTarget : pCmd->pSrcTex);
                    reinterpret_cast<KtDx11CmdContext*>(pCtx)->DrawQuadI(
                        reinterpret_cast<const int32_t*>(&((pCmd->bSwapOrder == 0) ? rDestRectOrigin : rSrcRectOrigin)),
                        reinterpret_cast<const float*>(&static_cast<const SKtglFloatRect&>(SKtglFloatRect{ 0.0f, 0.0f, 1.0f, 1.0f })),
                        *reinterpret_cast<KtColor*>(&tc.Set(0xFF, 0xFF, 0xFF, 0xFF)),
                        0.0f);
                    pCtx->SetTexture(0, (pCmd->bSwapOrder == 0) ? pCmd->pSrcTex : pCmd->pTarget);
                    pCtx->DrawVertexBuffer(reinterpret_cast<KtDx11VertexBufferWrapper*>(pCmd->pVB), 0, pCmd->pVB->GetVertexCount());
                    reinterpret_cast<KtDx11CmdContext*>(pCtx)->End2D();
                }
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->PopRenderTargetCmd(1);
            }
            break;
        }
        case 3: {
            SRenderCmdText* pCmd = (SRenderCmdText*)pBase;
            pColorArray[0] = pCmd->pTarget->GetSurface(0);
            if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->PushRTsOnly(reinterpret_cast<KtDx11Surface**>(&pColorArray[0]), 1, true, 0, 0)) {
                if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->Begin2D()) {
                    GetFont()->DrawString(
                        pCmd->szText,
                        pCmd->fPosX,
                        pCmd->fPosY,
                        0.0f,
                        pCmd->fWidth,
                        pCmd->fHeight,
                        pCmd->color.dw,
                        pCmd->sizeFont,
                        0,
                        pCmd->nOutlineType,
                        pCmd->bShadow,
                        pCmd->dwSubColor,
                        pCmd->nOutlineWidth,
                        pCmd->nLineSpace,
                        pCmd->bWrap,
                        pCmd->bAlign);
                    reinterpret_cast<KtDx11CmdContext*>(pCtx)->End2D();
                }
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->PopRenderTargetCmd(1);
            }
            break;
        }
        case 4: {
            SRenderCmdDrawVB* pCmd = (SRenderCmdDrawVB*)pBase;
            pColorArray[0] = pCmd->pTarget->GetSurface(0);
            if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->PushRTsOnly(reinterpret_cast<KtDx11Surface**>(&pColorArray[0]), 1, true, 0, 0)) {
                SViewportData viewData;
                reinterpret_cast<KtDx11ContextBase*>(pCtx)->GetCurrentViewport(reinterpret_cast<KtViewportDesc*>(&viewData));
                viewData.nX = pCmd->rcViewport.left;
                viewData.nY = pCmd->rcViewport.top;
                viewData.nWidth = pCmd->rcViewport.right - pCmd->rcViewport.left;
                viewData.nHeight = pCmd->rcViewport.bottom - pCmd->rcViewport.top;
                viewData.fMinZ = 0.0f;
                viewData.fMaxZ = 1.0f;
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->SetViewportCmd(reinterpret_cast<const KtViewportDesc*>(&viewData));
                if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->Begin2D()) {
                    pCtx->SetRenderFlag(0, 1);
                    pCtx->SetShaderMode(pCmd->nShaderMode, NULL);
                    if (pCmd->pSrcTex) {
                        pCtx->SetTexture(0, pCmd->pSrcTex);
                    }
                    pCtx->DrawVertexBuffer(reinterpret_cast<KtDx11VertexBufferWrapper*>(pCmd->pVB), 0, pCmd->nVertCount);
                    reinterpret_cast<KtDx11CmdContext*>(pCtx)->End2D();
                }
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->PopRenderTargetCmd(1);
            }
            break;
        }
        case 5: {
            SRenderCmdMesh* pCmd = (SRenderCmdMesh*)pBase;
            pColorArray[0] = pCmd->pTarget->GetSurface(0);
            if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->PushRTsOnly(reinterpret_cast<KtDx11Surface**>(&pColorArray[0]), 1, true, 0, 0)) {
                GetKtglWrapper()->BeginDraw(&pCmd->rcViewport, &pCmd->mWorld);
                if (pCmd->pSrcTex) {
                    pCtx->SetTexture(0, pCmd->pSrcTex);
                }
                pCtx->SetVertexShader(pCmd->pVertexShader);
                pCtx->SetPixelShader(pCmd->pPixelShader);
                pCtx->SetVertexBuffer(0, pCmd->pVB0, 16, 0);
                pCtx->SetVertexBuffer(1, pCmd->pVB1, 12, 0);
                pCtx->DrawPrimitive(4, 0, pCmd->nPrimCount, 0, pCmd->nPrimCount);
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->PopRenderTargetCmd(1);
            }
            break;
        }
        case 6: {
            SRenderCmdLine* pCmd = (SRenderCmdLine*)pBase;
            pColorArray[0] = pCmd->pTarget->GetSurface(0);
            if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->PushRTsOnly(reinterpret_cast<KtDx11Surface**>(&pColorArray[0]), 1, true, 0, 0)) {
                if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->Begin2D()) {
                    pCtx->SetRenderFlag(0, 1);
                    pCtx->SetShaderMode(0, NULL);
                    for (int i = 0; i < pCmd->nPointCount - 1; i++) {
                        pCtx->DrawLine2D(
                            pCmd->aPoints[i].x,
                            pCmd->aPoints[i].y,
                            pCmd->aPoints[i + 1].x,
                            pCmd->aPoints[i + 1].y,
                            pCmd->dwColor,
                            1.0f);
                        int dx = AbsCrt(pCmd->aPoints[i + 1].x - pCmd->aPoints[i].x);
                        int dy = AbsCrt(pCmd->aPoints[i + 1].y - pCmd->aPoints[i].y);
                        if (dx > dy) {
                            pCtx->DrawLine2D(
                                pCmd->aPoints[i].x,
                                pCmd->aPoints[i].y - 1,
                                pCmd->aPoints[i + 1].x,
                                pCmd->aPoints[i + 1].y - 1,
                                pCmd->dwColor,
                                1.0f);
                        } else {
                            pCtx->DrawLine2D(
                                pCmd->aPoints[i].x + 1,
                                pCmd->aPoints[i].y,
                                pCmd->aPoints[i + 1].x + 1,
                                pCmd->aPoints[i + 1].y,
                                pCmd->dwColor,
                                1.0f);
                        }
                    }
                    reinterpret_cast<KtDx11CmdContext*>(pCtx)->End2D();
                }
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->PopRenderTargetCmd(1);
            }
            break;
        }
        case 7: {
            SRenderCmdClear* pCmd = (SRenderCmdClear*)pBase;
            pColorArray[0] = pCmd->pTarget->GetSurface(0);
            if ((signed char)reinterpret_cast<KtDx11CmdContext*>(pCtx)->PushRTsOnly(reinterpret_cast<KtDx11Surface**>(&pColorArray[0]), 1, true, 0x0F, 0)) {
                reinterpret_cast<KtDx11CmdContext*>(pCtx)->PopRenderTargetCmd(1);
            }
            break;
        }
        }
        itor++;
    }

    m_bExecuting = false;
}

// FUNCTION: DK4HD 0x14005ba30
void CKtglContext::SetVertexShader(void* pVS) {
    if (m_pVertexShader != pVS) {
        WriteCmdPtr(0x29, pVS);
        m_pVertexShader = pVS;
    }
}

// FUNCTION: DK4HD 0x14005bab0
void CKtglContext::SetPixelShader(void* pPS) {
    if (m_pPixelShader != pPS) {
        WriteCmdPtr(0x2A, pPS);
        m_pPixelShader = pPS;
    }
}

// FUNCTION: DK4HD 0x14005bb30
void CKtglContext::SetVertexBuffer(int nSlot, CKtglVertexBuffer* pVB, uint32_t dwStride, uint32_t dwOffset) {
    if (m_apVB[nSlot] != pVB || m_anVBOffset[nSlot] != dwOffset || m_anVBStride[nSlot] != dwStride) {
        int bFlag = (pVB && pVB->GetType() == 0) ? 1 : 0;
        m_pCmdBuf[0] = ((nSlot & 0x1F) << 16) | 0x28 | (bFlag << 21) | (dwStride << 24);
        m_pCmdBuf[1] = dwOffset;
        WriteCmdPtr64(&m_pCmdBuf[2], pVB);
        AdvanceCmdBuf(4);
        m_apVB[nSlot] = pVB;
        m_anVBStride[nSlot] = dwStride;
        m_anVBOffset[nSlot] = dwOffset;
    }
}

// FUNCTION: DK4HD 0x14005bd00
void CKtglContext::WriteCmd3(uint32_t w0, uint32_t w1, uint32_t w2) {
    m_pCmdBuf[0] = w0;
    m_pCmdBuf[1] = w1;
    m_pCmdBuf[2] = w2;
    AdvanceCmdBuf(3);
}

// FUNCTION: DK4HD 0x14005bdc0
void CKtglContext::WriteCmd7(uint32_t w0, uint32_t w1, uint32_t w2, uint32_t w3, uint32_t w4, uint32_t w5, uint32_t w6) {
    m_pCmdBuf[0] = w0;
    m_pCmdBuf[1] = w1;
    m_pCmdBuf[2] = w2;
    m_pCmdBuf[3] = w3;
    m_pCmdBuf[4] = w4;
    m_pCmdBuf[5] = w5;
    m_pCmdBuf[6] = w6;
    AdvanceCmdBuf(7);
}
