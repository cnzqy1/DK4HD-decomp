#pragma once

#include "KtglWrapper.h"
#include <list>

class CMainWindow {
public:
    CMainWindow();
    virtual ~CMainWindow();

    void ResizeClient(int nWidth, int nHeight);
    void ChangeDisplayMode(int bFullscreen);
    void UpdateClientRect();
    INT_PTR Create(HINSTANCE hInstance, int nCmdShow, int bFullscreen);
    bool GetSaveDataPath(char* pszPath);
    void Release();
    HWND GetHwnd();     // 0x140032c00
    BOOL IsRunning();   // 0x140032e10

    HWND m_hWnd;       // +0x08
    RECT m_rcClient;   // +0x10
    int m_bCreated;    // +0x20
    int m_bFullscreen; // +0x24
};
static_assert(sizeof(CMainWindow) == 0x28, "CMainWindow size");
static_assert(offsetof(CMainWindow, m_hWnd) == 0x08, "CMainWindow::m_hWnd");
static_assert(offsetof(CMainWindow, m_rcClient) == 0x10, "CMainWindow::m_rcClient");
static_assert(offsetof(CMainWindow, m_bCreated) == 0x20, "CMainWindow::m_bCreated");
static_assert(offsetof(CMainWindow, m_bFullscreen) == 0x24, "CMainWindow::m_bFullscreen");

extern CMainWindow g_MainWindow; // 0x1442969f8

// 2D / Offscreen Render Command Queue (0x144296a28)
struct SRenderCmdBase {
    int nType;             // +0x00
    CKtglTexture* pTarget; // +0x08
};
static_assert(sizeof(SRenderCmdBase) == 0x10, "SRenderCmdBase size");

struct SRenderCmdBlt : public SRenderCmdBase {
    RECT rcDest;            // +0x10
    CKtglTexture* pSrcTex;  // +0x20
    SKtglFloatRect rcUV;    // +0x28
    char bClearOnly;        // +0x38
    char bUseBlendState;    // +0x39
    uint8_t pad_3A[2];      // +0x3A
    SKtglColor color;       // +0x3C
};
static_assert(offsetof(SRenderCmdBlt, color) == 0x3C, "SRenderCmdBlt::color");

struct SRenderCmdBltSub : public SRenderCmdBase {
    SRenderCmdBltSub();     // 0x140052d60 (defined in KtglWrapper.cpp)

    RECT rcDest;            // +0x10
    void* pSrcTexArray;     // +0x20
    int nSubIdx;            // +0x28
    SKtglFloatRect rcUV;    // +0x2C
};
static_assert(sizeof(SRenderCmdBltSub) == 0x40, "SRenderCmdBltSub size");
static_assert(offsetof(SRenderCmdBltSub, rcUV) == 0x2C, "SRenderCmdBltSub::rcUV");

struct SRenderCmdBlend : public SRenderCmdBase {
    CKtglTexture* pSrcTex;     // +0x10
    CKtglVertexBuffer* pVB;    // +0x18
    int bSwapOrder;            // +0x20
};
static_assert(offsetof(SRenderCmdBlend, bSwapOrder) == 0x20, "SRenderCmdBlend::bSwapOrder");

struct SRenderCmdText : public SRenderCmdBase {
    char szText[0x800];    // +0x10
    float fPosX;           // +0x810
    float fPosY;           // +0x814
    float fPosZ;           // +0x818 (not drawn: DrawString gets 0.0f)
    float fWidth;          // +0x81C
    float fHeight;         // +0x820
    SKtglColor color;      // +0x824
    CSize sizeFont;        // +0x828
    int nOutlineType;      // +0x830
    uint32_t dwSubColor;   // +0x834
    int nOutlineWidth;     // +0x838
    uint8_t bShadow;       // +0x83C
    uint8_t pad_83D[3];    // +0x83D
    int nLineSpace;        // +0x840
    uint8_t bWrap;         // +0x844
    uint8_t bAlign;        // +0x845
};
static_assert(offsetof(SRenderCmdText, fPosX) == 0x810, "SRenderCmdText::fPosX");
static_assert(offsetof(SRenderCmdText, bAlign) == 0x845, "SRenderCmdText::bAlign");

struct SRenderCmdDrawVB : public SRenderCmdBase {
    SRenderCmdDrawVB();     // 0x140043bb0 (defined in DisplayManager.cpp)

    RECT rcViewport;        // +0x10
    CKtglTexture* pSrcTex;  // +0x20
    void* pVB;              // +0x28
    int nPrimType;          // +0x30
    int nShaderMode;        // +0x34
    const void* pVerts;     // +0x38
    int nVertCount;         // +0x40
};
static_assert(offsetof(SRenderCmdDrawVB, nVertCount) == 0x40, "SRenderCmdDrawVB::nVertCount");

struct SRenderCmdMesh : public SRenderCmdBase {
    SRenderCmdMesh();          // 0x140043b90 (defined in DisplayManager.cpp)

    SKtglFloatRect rcViewport; // +0x10
    CKtglTexture* pSrcTex;     // +0x20
    int nPrimCount;            // +0x28
    uint32_t pad_2C;           // +0x2C
    SKtglMatrix44 mWorld;      // +0x30
    void* pVertexShader;       // +0x70
    CKtglVertexBuffer* pVB0;   // +0x78
    CKtglVertexBuffer* pVB1;   // +0x80
    void* pPixelShader;        // +0x88
};
static_assert(offsetof(SRenderCmdMesh, mWorld) == 0x30, "SRenderCmdMesh::mWorld");
static_assert(offsetof(SRenderCmdMesh, pPixelShader) == 0x88, "SRenderCmdMesh::pPixelShader");

struct SRenderCmdLine : public SRenderCmdBase {
    POINT aPoints[6];  // +0x10
    int nPointCount;   // +0x40
    uint32_t dwColor;  // +0x44
};
static_assert(offsetof(SRenderCmdLine, dwColor) == 0x44, "SRenderCmdLine::dwColor");

struct SRenderCmdClear : public SRenderCmdBase {
    SRenderCmdClear(); // 0x1400592a0
};
static_assert(sizeof(SRenderCmdClear) == 0x10, "SRenderCmdClear size");

class CRenderQueue {
public:
    CRenderQueue();
    ~CRenderQueue();

    void PushCommand(SRenderCmdBase* pCmd);
    void AddReleaseSurface(CKtglTexture* pTex);
    uint32_t ConvertColor(uint32_t dwColor);
    void ClearLists();
    void Release();
    void PushClearCommand(CKtglTexture* pTarget);
    void Clear();
    void Execute();

    std::list<SRenderCmdBase*> m_cmdList;    // +0x00
    std::list<CKtglTexture*> m_releaseList;  // +0x10
    bool m_bExecuting;                       // +0x20
};
static_assert(sizeof(CRenderQueue) == 0x28, "CRenderQueue size");
static_assert(offsetof(CRenderQueue, m_cmdList) == 0x00, "CRenderQueue::m_cmdList");
static_assert(offsetof(CRenderQueue, m_releaseList) == 0x10, "CRenderQueue::m_releaseList");
static_assert(offsetof(CRenderQueue, m_bExecuting) == 0x20, "CRenderQueue::m_bExecuting");

extern CRenderQueue g_RenderQueue;      // 0x144296a28
extern CRenderQueue* GetRenderQueue();  // 0x14003e890
