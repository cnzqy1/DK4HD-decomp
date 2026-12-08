#include "Font.h"
#include "D3DManager.h"

#include <cmath>
#include <stdlib.h>
#include <string.h>

// Internal KTGL helper structures for Base/Font.cpp
struct CKtglTexResource {
    uint8_t pad_00[0x38];          // +0x00..+0x37
    uint16_t m_unk0_9 : 10;        // +0x38 bits 0..9
    uint16_t m_magFilter : 2;      // +0x38 bits 10..11
    uint16_t m_minFilter : 2;      // +0x38 bits 12..13
    uint16_t m_mipFilter : 2;      // +0x38 bits 14..15
};
static_assert(sizeof(CKtglTexResource) == 0x3A, "CKtglTexResource size");

struct SKtglTextureContainer {
    uint8_t pad_00[0x20];          // +0x00..+0x1F
    int m_nTextureCount;           // +0x20
    uint32_t pad_24;               // +0x24
    CKtglTexResource* m_apEntries[1]; // +0x28

    CKtglTexResource* GetTexture(int nIdx);
    int GetTextureCount();
    void SetFilter(int nIdx, int nMag, int nMin, int nMip);
};
static_assert(offsetof(SKtglTextureContainer, m_nTextureCount) == 0x20, "SKtglTextureContainer::m_nTextureCount");
static_assert(offsetof(SKtglTextureContainer, m_apEntries) == 0x28, "SKtglTextureContainer::m_apEntries");

class CRenderQueue {
public:
    KTBOOL IsExecuting();          // 0x140049e60

    uint8_t pad_00[0x20];          // +0x00..+0x1F (m_cmdList, m_releaseList)
    uint8_t m_bExecuting;          // +0x20
};
static_assert(offsetof(CRenderQueue, m_bExecuting) == 0x20, "CRenderQueue::m_bExecuting");

// Vertex layout used for vertical alpha-gradient glyph draws
struct SSimpleVertex {
    float x;       // +0x00
    float y;       // +0x04
    float z;       // +0x08
    DWORD color;   // +0x0C
    float u;       // +0x10
    float v;       // +0x14
};
static_assert(sizeof(SSimpleVertex) == 0x18, "SSimpleVertex size");

// Canonical KTGL / Base classes & helpers
class CKtglTexture {
public:
    uint32_t Release(); // 0x14003e960
};
class CKtglContext {
public:
    void SetRenderFlag(uint32_t nFlag, signed char bEnable);              // 0x14003dea0
    void AdvanceCmdBuf(uint32_t nDwords);                                 // 0x14003e850
    void SetShaderMode(int nMode, void* pParam);                          // 0x14003e9f0
    void SetTextureStage(int nStage, int nSlot, CKtglTexResource* pRes);  // 0x14003ed70
    void CheckFlush();                                                    // 0x140048720
    void DrawVertexBuffer(KtDx11VertexBufferWrapper* pVB, int nStart, int nCount);      // 0x140049090
    void SetTexture(int nSlot, SKtglTextureContainer* pPack, int nIdx);   // 0x14004ca70

    uint8_t pad_00[0x2B58];        // +0x0000..+0x2B57
    uint32_t* m_pCmdBuf;           // +0x2B58
    uint8_t pad_2B60[0x08];        // +0x2B60..+0x2B67
    int m_nKickCount;              // +0x2B68
};
static_assert(offsetof(CKtglContext, m_pCmdBuf) == 0x2B58, "CKtglContext::m_pCmdBuf");
static_assert(offsetof(CKtglContext, m_nKickCount) == 0x2B68, "CKtglContext::m_nKickCount");
struct KtColor {
    uint32_t rgba;
    KtColor() {}
    KtColor(uint32_t c) : rgba(c) {}
};
class KtDx11VertexBufferWrapper {
public:
    bool Lock(uint32_t startIdx);                                         // 0x1402f8f10
    void Unlock();                                                        // 0x1402f9210
    void WriteVertex(float x, float y, float u, float v, uint32_t color, float z); // 0x1402f9440
};
class KtDx11CmdContext {
public:
    void DrawQuadF(const float* pos, const float* uv, KtColor color, float z); // 0x1402dfd50
    void KickCommandBuffer(bool finishCmdList);                                // 0x1402e1870
};
struct KtDx11Device : public KtDx11CmdContext {
    KtDx11VertexBufferWrapper* CreateVertexBufferWrapper(uint32_t stride, uint32_t count, uint32_t usage); // 0x1402e7710
};

extern SKtglTextureContainer* KtglLoadG1T(CKtglContext* pCtx, const char* pszPath, int nIdx, signed char bCache); // 0x140053560
extern CRenderQueue* GetRenderQueue();                                                                     // 0x14003e890
extern void WriteCmdPtr64(uint32_t* pDst, void* pVal);                                                     // 0x14003f030

extern SIZE GetRectSize(const RECT& rc);                                                          // 0x140035c20
extern POINT GetRectTopLeft(const RECT& rc);                                                      // 0x14002fca0
extern POINT operator-(const POINT& a, const POINT& b);                                           // 0x14002c590
extern POINT operator/(const SIZE& a, int nDiv);                                                  // 0x140033f30
extern POINT operator+(const POINT& a, const POINT& b);                                           // 0x14002c620
extern RECT MakeRectSize(const POINT& pt, const POINT& sz);                                       // 0x1400308a0

// Forward declarations for Font.cpp helpers
static KTBOOL IsHalfChar(int c);
static KTBOOL IsKinsokuHead(const char* pszStr);
static KTBOOL IsKinsokuTail(const char* pszStr);
WORD GetCharCode(const unsigned char** ppStr, int* pCharSize);
WORD GetCharCodeAlphaNum(const unsigned char** ppStr, int* pCharSize);

// Static data tables owned by Font.cpp

// GLOBAL: DK4HD 0x14052a3d8
static const RECT c_rcZero = { 0, 0, 0, 0 };

// GLOBAL: DK4HD 0x14052a3f0
static const int c_anAsciiWidth[96] = {
    32, 16, 17, 26, 25, 31, 29, 11, 17, 17, 24, 28, 12, 28, 12, 18,
    22, 16, 22, 23, 22, 22, 22, 20, 23, 21, 11, 11, 23, 26, 24, 23,
    28, 28, 25, 25, 28, 23, 23, 27, 28, 13, 21, 25, 24, 30, 29, 29,
    22, 28, 26, 21, 26, 28, 27, 32, 28, 24, 23, 16, 26, 16, 19, 20,
    11, 20, 22, 19, 22, 19, 15, 21, 22, 13, 15, 21, 13, 32, 23, 21,
    22, 21, 16, 17, 15, 22, 20, 27, 20, 21, 19, 14, 11, 14, 24, 27,
};

// GLOBAL: DK4HD 0x140684080
static const char* s_aszKinsokuHead[25] = {
    "\x00\x20", "\x00\x29", "\x00\x2c", "\x00\x2e", "\x00\x3e", "\x00\x5d", "\x00\x7d",
    "\x81\x40", "\x81\x41", "\x81\x42", "\x81\x43", "\x81\x44", "\x81\x45", "\x81\x48",
    "\x81\x49", "\x81\x6a", "\x81\x6c", "\x81\x6e", "\x81\x72", "\x81\x74", "\x81\x76",
    "\x81\x78", "\x81\x7a", "\x81\x84", "\x81\xe2",
};

// GLOBAL: DK4HD 0x140684150
static const char* s_aszKinsokuTail[14] = {
    "\x00\x28", "\x00\x3c", "\x00\x5b", "\x00\x7b",
    "\x81\x69", "\x81\x6b", "\x81\x6d", "\x81\x71", "\x81\x73",
    "\x81\x75", "\x81\x77", "\x81\x79", "\x81\x83", "\x81\xe1",
};

// GLOBAL: DK4HD 0x1406841c0
static unsigned char s_abHanToZen[256][2] = {
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x81, 0x49 }, { 0x81, 0x11 }, { 0x81, 0x94 }, { 0x81, 0x90 }, { 0x81, 0x93 }, { 0x81, 0x95 }, { 0x81, 0x66 },
    { 0x81, 0x69 }, { 0x81, 0x6a }, { 0x81, 0x7e }, { 0x81, 0x7b }, { 0x81, 0x43 }, { 0x81, 0x5d }, { 0x81, 0x44 }, { 0x81, 0x5e },
    { 0x82, 0x4f }, { 0x82, 0x50 }, { 0x82, 0x51 }, { 0x82, 0x52 }, { 0x82, 0x53 }, { 0x82, 0x54 }, { 0x82, 0x55 }, { 0x82, 0x56 },
    { 0x82, 0x57 }, { 0x82, 0x58 }, { 0x81, 0x46 }, { 0x81, 0x47 }, { 0x81, 0x83 }, { 0x81, 0x81 }, { 0x81, 0x84 }, { 0x81, 0x48 },
    { 0x81, 0x97 }, { 0x82, 0x60 }, { 0x82, 0x61 }, { 0x82, 0x62 }, { 0x82, 0x63 }, { 0x82, 0x64 }, { 0x82, 0x65 }, { 0x82, 0x66 },
    { 0x82, 0x67 }, { 0x82, 0x68 }, { 0x82, 0x69 }, { 0x82, 0x6a }, { 0x82, 0x6b }, { 0x82, 0x6c }, { 0x82, 0x6d }, { 0x82, 0x6e },
    { 0x82, 0x6f }, { 0x82, 0x70 }, { 0x82, 0x71 }, { 0x82, 0x72 }, { 0x82, 0x73 }, { 0x82, 0x74 }, { 0x82, 0x75 }, { 0x82, 0x76 },
    { 0x82, 0x77 }, { 0x82, 0x78 }, { 0x82, 0x79 }, { 0x81, 0x6d }, { 0x81, 0x8f }, { 0x81, 0x6e }, { 0x81, 0x4f }, { 0x81, 0x51 },
    { 0x81, 0x4d }, { 0x82, 0x81 }, { 0x82, 0x82 }, { 0x82, 0x83 }, { 0x82, 0x84 }, { 0x82, 0x85 }, { 0x82, 0x86 }, { 0x82, 0x87 },
    { 0x82, 0x88 }, { 0x82, 0x89 }, { 0x82, 0x8a }, { 0x82, 0x8b }, { 0x82, 0x8c }, { 0x82, 0x8d }, { 0x82, 0x8e }, { 0x82, 0x8f },
    { 0x82, 0x90 }, { 0x82, 0x91 }, { 0x82, 0x92 }, { 0x82, 0x93 }, { 0x82, 0x94 }, { 0x82, 0x95 }, { 0x82, 0x96 }, { 0x82, 0x97 },
    { 0x82, 0x98 }, { 0x82, 0x99 }, { 0x82, 0x9a }, { 0x81, 0x6f }, { 0x81, 0x62 }, { 0x81, 0x70 }, { 0x81, 0x60 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x81, 0x42 }, { 0x81, 0x75 }, { 0x81, 0x76 }, { 0x81, 0x41 }, { 0x81, 0x45 }, { 0x83, 0x92 }, { 0x83, 0x40 },
    { 0x83, 0x42 }, { 0x83, 0x44 }, { 0x83, 0x46 }, { 0x83, 0x48 }, { 0x83, 0x83 }, { 0x83, 0x85 }, { 0x83, 0x87 }, { 0x83, 0x62 },
    { 0x81, 0x5b }, { 0x83, 0x41 }, { 0x83, 0x43 }, { 0x83, 0x45 }, { 0x83, 0x47 }, { 0x83, 0x49 }, { 0x83, 0x4a }, { 0x83, 0x4c },
    { 0x83, 0x4e }, { 0x83, 0x50 }, { 0x83, 0x52 }, { 0x83, 0x54 }, { 0x83, 0x56 }, { 0x83, 0x58 }, { 0x83, 0x5a }, { 0x83, 0x5c },
    { 0x83, 0x5e }, { 0x83, 0x60 }, { 0x83, 0x63 }, { 0x83, 0x65 }, { 0x83, 0x67 }, { 0x83, 0x69 }, { 0x83, 0x6a }, { 0x83, 0x6b },
    { 0x83, 0x6c }, { 0x83, 0x6d }, { 0x83, 0x6e }, { 0x83, 0x71 }, { 0x83, 0x74 }, { 0x83, 0x77 }, { 0x83, 0x7a }, { 0x83, 0x7d },
    { 0x83, 0x7e }, { 0x83, 0x80 }, { 0x83, 0x81 }, { 0x83, 0x82 }, { 0x83, 0x84 }, { 0x83, 0x86 }, { 0x83, 0x88 }, { 0x83, 0x89 },
    { 0x83, 0x8a }, { 0x83, 0x8b }, { 0x83, 0x8c }, { 0x83, 0x8d }, { 0x83, 0x8f }, { 0x83, 0x93 }, { 0x81, 0x4a }, { 0x81, 0x4b },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
    { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 }, { 0x00, 0x00 },
};

// FUNCTION: DK4HD 0x1400485c0
CFont::CFont() {
    m_pTexturePack = NULL;
    m_pVertexBuf = NULL;
    SetShadowType(0);
    m_bFlag14 = 0;
}

// FUNCTION: DK4HD 0x140048630
DWORD CalcOutlineColor(DWORD dwColor) {
    char r = (char)(dwColor & 0xFF);
    char g = (char)((dwColor >> 8) & 0xFF);
    char b = (char)((dwColor >> 16) & 0xFF);
    return ((((r + g + b) / 4) & 0xFF) << 24)
         | (((0xFF - b) & 0xFF) << 16)
         | (((0xFF - g) & 0xFF) << 8)
         | ((0xFF - r) & 0xFF);
}

// FUNCTION: DK4HD 0x140048720
void CKtglContext::CheckFlush() {
    if (--m_nKickCount == 0) {
        reinterpret_cast<KtDx11CmdContext*>(this)->KickCommandBuffer(false);
    }
}

// FUNCTION: DK4HD 0x140048790
KTBOOL CFont::Create() {
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    if (m_pTexturePack != NULL) {
        reinterpret_cast<CKtglTexture*>(m_pTexturePack)->Release();
        m_pTexturePack = NULL;
    }
    if (m_pVertexBuf != NULL) {
        reinterpret_cast<CKtglTexture*>(m_pVertexBuf)->Release();
        m_pVertexBuf = NULL;
    }
    m_pTexturePack = reinterpret_cast<SKtglTextureContainer*>(KtglLoadG1T(reinterpret_cast<CKtglContext*>(pCtx), "JP/font.g1t", 0, 0));
    if (m_pTexturePack == NULL) {
        return 0;
    }
    int nCount = m_pTexturePack->GetTextureCount();
    for (int i = 0; i < nCount; ++i) {
        m_pTexturePack->SetFilter(i, 1, 1, 0);
    }
    return 1;
}

// FUNCTION: DK4HD 0x1400488e0
void CFont::Release() {
    if (m_pTexturePack != NULL) {
        reinterpret_cast<CKtglTexture*>(m_pTexturePack)->Release();
        m_pTexturePack = NULL;
    }
    if (m_pVertexBuf != NULL) {
        reinterpret_cast<CKtglTexture*>(m_pVertexBuf)->Release();
        m_pVertexBuf = NULL;
    }
}

// FUNCTION: DK4HD 0x140048970
void CFont::DrawChar(const SKtglFloatRect* pDst, const SKtglFloatRect* pSrc, SKtglColor color, float fZ, KTBOOL bGradation) {
    if (!GetRenderQueue()->IsExecuting()) {
        return;
    }
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    if (bGradation) {
        SSimpleVertex lpvVertices[4];
        lpvVertices[0].x = pDst->left;
        lpvVertices[0].y = pDst->top;
        lpvVertices[0].z = 1.0f;
        lpvVertices[0].color = MakeColor(color.r, color.g, color.b, color.a);
        lpvVertices[0].u = pSrc->left;
        lpvVertices[0].v = pSrc->top;

        lpvVertices[1].x = pDst->right;
        lpvVertices[1].y = pDst->top;
        lpvVertices[1].z = 1.0f;
        lpvVertices[1].color = MakeColor(color.r, color.g, color.b, color.a);
        lpvVertices[1].u = pSrc->right;
        lpvVertices[1].v = pSrc->top;

        lpvVertices[2].x = pDst->left;
        lpvVertices[2].y = pDst->bottom;
        lpvVertices[2].z = 1.0f;
        lpvVertices[2].color = MakeColor(color.r, color.g, color.b, (BYTE)(color.a / 3));
        lpvVertices[2].u = pSrc->left;
        lpvVertices[2].v = pSrc->bottom;

        lpvVertices[3].x = pDst->right;
        lpvVertices[3].y = pDst->bottom;
        lpvVertices[3].z = 1.0f;
        lpvVertices[3].color = MakeColor(color.r, color.g, color.b, (BYTE)(color.a / 3));
        lpvVertices[3].u = pSrc->right;
        lpvVertices[3].v = pSrc->bottom;

        if (m_pVertexBuf != NULL) {
            reinterpret_cast<CKtglTexture*>(m_pVertexBuf)->Release();
            m_pVertexBuf = NULL;
        }
        m_pVertexBuf = reinterpret_cast<KtDx11VertexBufferWrapper*>(reinterpret_cast<KtDx11Device*>(pCtx)->CreateVertexBufferWrapper(4, 4, 0));
        if ((signed char)reinterpret_cast<KtDx11VertexBufferWrapper*>(m_pVertexBuf)->Lock(0)) {
            SKtglColor c;
            for (unsigned int i = 0; i < 4; ++i) {
                c.Set(
                      GetRValue(lpvVertices[i].color),
                      GetGValue(lpvVertices[i].color),
                      GetBValue(lpvVertices[i].color),
                      (BYTE)((lpvVertices[i].color >> 24) & 0xFF));
                reinterpret_cast<KtDx11VertexBufferWrapper*>(m_pVertexBuf)->WriteVertex(
                    lpvVertices[i].x, lpvVertices[i].y, lpvVertices[i].u, lpvVertices[i].v, c.dw, fZ);
            }
            reinterpret_cast<KtDx11VertexBufferWrapper*>(m_pVertexBuf)->Unlock();
        }
        pCtx->DrawVertexBuffer(m_pVertexBuf, 0, 4);
    } else {
        reinterpret_cast<KtDx11CmdContext*>(pCtx)->DrawQuadF(
            reinterpret_cast<const float*>(pDst), reinterpret_cast<const float*>(pSrc),
            *reinterpret_cast<KtColor*>(&color), fZ);
    }
}

// FUNCTION: DK4HD 0x140049090
void CKtglContext::DrawVertexBuffer(KtDx11VertexBufferWrapper* pVB, int nStart, int nCount) {
    m_pCmdBuf[0] = 0x48;
    m_pCmdBuf[1] = nStart;
    m_pCmdBuf[2] = nCount;
    WriteCmdPtr64(&m_pCmdBuf[3], pVB);
    AdvanceCmdBuf(5);
    CheckFlush();
}

// FUNCTION: DK4HD 0x140049190
RECT CFont::GetCenterRect(const RECT& rcBase, const char* pszText, CSize szFont, int nLineSpace) {
    if (pszText) {
        SIZE size = GetTextSize(pszText, szFont, nLineSpace, 0);
        POINT pos = reinterpret_cast<const SIZE&>(static_cast<const POINT&>(
            reinterpret_cast<const POINT&>(static_cast<const SIZE&>(GetRectSize(rcBase))) - reinterpret_cast<const POINT&>(size))) / 2;
        return MakeRectSize(GetRectTopLeft(rcBase) + pos, reinterpret_cast<const POINT&>(size));
    }
    return c_rcZero;
}

// FUNCTION: DK4HD 0x1400493b0
int CFont::GetShadowType() {
    return m_nEffectType;
}

// FUNCTION: DK4HD 0x1400493d0
int CFont::GetFontTexNo(WORD wCode) {
    int nTexNo = 0;
    if (wCode >= 0x8100 && wCode < 0xA000) {
        nTexNo = (wCode - 0x8100) / 0x100;
    } else if (wCode >= 0xE000 && wCode < 0xFD00) {
        nTexNo = (wCode - 0xC100) / 0x100;
    }
    return nTexNo;
}

// FUNCTION: DK4HD 0x140049490
CKtglTexResource* SKtglTextureContainer::GetTexture(int nIdx) {
    if (nIdx < 0 || nIdx >= m_nTextureCount) {
        return NULL;
    }
    return m_apEntries[nIdx];
}

// FUNCTION: DK4HD 0x1400494e0
int SKtglTextureContainer::GetTextureCount() {
    return m_nTextureCount;
}

// FUNCTION: DK4HD 0x140049500
SIZE CFont::GetTextSize(const char* pszText, CSize szFont, int nLineSpace, KTBOOL bVertical) {
    SIZE size;
    size.cx = 0;
    size.cy = 0;
    if (pszText) {
        char pchTemp[2048] = "";
        ConvertHanToZen(pchTemp, pszText);

        float fCharW = (float)(szFont.cx * 2);
        float fCharH = (float)szFont.cy;
        float fScale = fCharH / 32.0f;
        float fCurW = 0.0f;
        float fTotalH = fCharH;
        float fMaxW = 0.0f;
        float fLineStep = fTotalH + (float)nLineSpace * fScale;

        int nCharSize = 0;
        const unsigned char* pLetter = (const unsigned char*)pchTemp;
        while (*pLetter != '\0') {
            WORD wCode = GetCharCode(&pLetter, &nCharSize);
            if (bVertical) {
                fMaxW = fCharW;
                fTotalH += fLineStep;
            } else {
                if (wCode < 0x80 || (wCode >= 0xA1 && wCode <= 0xDF)) {
                    switch (wCode) {
                    case 0:
                        fCurW = fCurW + (fCharW / 2.0f);
                        break;
                    case 1:
                    case 2:
                        fTotalH += fLineStep;
                        fMaxW = (fCurW > fMaxW) ? fCurW : fMaxW;
                        fCurW = 0.0f;
                        break;
                    case 3:
                        break;
                    case '0': case '1': case '2': case '3': case '4':
                    case '5': case '6': case '7': case '8': case '9':
                    case '+': case '-': case '.': case '\'': case '"':
                    case '*': case '/': case '%': case '?': case ':':
                    case ' ':
                        fCurW = fCurW + (fCharW * 0.6f);
                        break;
                    default: {
                        int nIdx = (int)((wCode - ' ' <= 0)
                            ? 0
                            : (((wCode - ' ') >= (_countof(c_anAsciiWidth) - 1))
                                ? (_countof(c_anAsciiWidth) - 1)
                                : (wCode - ' ')));
                        int nPropW = c_anAsciiWidth[nIdx];
                        fCurW = fCurW + fCharW * ((float)nPropW / 32.0f);
                        break;
                    }
                    }
                } else {
                    fCurW += fCharW;
                }
            }
        }
        fMaxW = (fCurW > fMaxW) ? fCurW : fMaxW;
        if (fCurW == 0.0f && fTotalH > fCharH) {
            fTotalH -= fLineStep;
        }
        static_cast<SIZE&>(size) = SIZE{ (LONG)ceil(fMaxW), (LONG)ceil(fTotalH) };
    }
    return size;
}

// FUNCTION: DK4HD 0x140049bb0
static KTBOOL IsHalfChar(int c) {
    return ((BYTE)c < 0x80 || ((BYTE)c >= 0xA1 && (BYTE)c <= 0xDF)) ? (KTBOOL)1 : (KTBOOL)0;
}

// FUNCTION: DK4HD 0x140049c20
static KTBOOL IsKinsokuHead(const char* pszStr) {
    char szLetter[3] = { 0 };
    if (IsHalfChar((BYTE)*pszStr)) {
        strncpy_s(szLetter, pszStr, 1);
    } else {
        strncpy_s(szLetter, pszStr, 2);
    }
    int nCount = _countof(s_aszKinsokuHead);
    for (int i = 0; i < nCount; ++i) {
        if (strcmp(szLetter, s_aszKinsokuHead[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140049d40
static KTBOOL IsKinsokuTail(const char* pszStr) {
    char szLetter[3] = { 0 };
    if (IsHalfChar((BYTE)*pszStr)) {
        strncpy_s(szLetter, pszStr, 1);
    } else {
        strncpy_s(szLetter, pszStr, 2);
    }
    int nCount = _countof(s_aszKinsokuTail);
    for (int i = 0; i < nCount; ++i) {
        if (strcmp(szLetter, s_aszKinsokuTail[i]) == 0) {
            return 1;
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x140049e60
KTBOOL CRenderQueue::IsExecuting() {
    return m_bExecuting;
}

// FUNCTION: DK4HD 0x140049e80
const char* CFont::PrintWithEffect(int nEffectType, DWORD dwEffectColor, const char* pszText,
                                   float fX, float fY, float fZ, float fW, float fH,
                                   DWORD dwColor, CSize szFont, int nParam10, int nEffectOffset,
                                   KTBOOL bGradation, int nLineSpace, KTBOOL bKinsoku, KTBOOL bHalfAlnum) {
    m_nEffectType = nEffectType;
    m_dwEffectColor = dwEffectColor;
    m_nEffectOffset = nEffectOffset;
    const char* pRet = Print(pszText, fX, fY, fZ, fW, fH, dwColor, szFont, nParam10,
                             bGradation, nLineSpace, bKinsoku, bHalfAlnum);
    m_nEffectType = 0;
    m_dwEffectColor = 0xFF191919;
    return pRet;
}

// FUNCTION: DK4HD 0x14004a010
const char* CFont::Print(const char* pszText,
                         float fX, float fY, float fZ, float fW, float fH,
                         DWORD dwColor, CSize szFont, int nParam10,
                         KTBOOL bGradation, int nLineSpace, KTBOOL bKinsoku, KTBOOL bHalfAlnum) {
    if (pszText == NULL) {
        return "";
    }
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    int nCellSize = 32;
    float fCharW = (float)(szFont.cx * 2);
    float fCharH = (float)szFont.cy;
    float fScale = fCharH / 32.0f;
    float fCurX = fX;
    float fCurY = fY;
    float fCurZ = fZ;
    float fRight = fX + fW;
    float fBottom = fY + fH;
    float fLineSpace = (float)nLineSpace * fScale;

    const unsigned char* pLetter = (const unsigned char*)pszText;
    int nPrevCharSize = 0;
    int nNowCharSize = 0;

    while (*pLetter != '\0' && fBottom >= fCurY) {
        nPrevCharSize = nNowCharSize;
        WORD wCode;
        if (bHalfAlnum) {
            wCode = GetCharCodeAlphaNum(&pLetter, &nNowCharSize);
        } else {
            wCode = GetCharCode(&pLetter, &nNowCharSize);
        }

        switch (wCode) {
        case 0:
            fCurX = fCurX + (fCharW / 2.0f);
            break;
        case 1:
        case 2:
            fCurY = fCurY + (fCharH + fLineSpace);
            fCurX = fX;
            break;
        default: {
            float fDrawW;
            float fDrawH;
            SKtglFloatRect rcSrc;
            int nTexNo = 0;

            if (wCode < 0x80 || (wCode >= 0xA1 && wCode <= 0xDF)) {
                int nCol = wCode % 16;
                int nRow = wCode / 16;
                nTexNo = m_pTexturePack->GetTextureCount() - 1;
                if ((wCode >= '0' && wCode <= '9')
                    || wCode == '+' || wCode == '-' || wCode == '.'
                    || wCode == '\'' || wCode == '"' || wCode == '*'
                    || wCode == '/' || wCode == '%' || wCode == '?'
                    || wCode == ':' || wCode == ' ') {
                    fDrawW = fCharW * 0.6f;
                    fDrawH = fCharH;
                    rcSrc = SKtglFloatRect{
                        (float)(nCol * nCellSize) / 512.0f,
                        (float)(nRow * nCellSize) / 512.0f,
                        ((float)(nCol * nCellSize) + (float)nCellSize * 0.6f) / 512.0f,
                        (float)((nRow + 1) * nCellSize) / 512.0f
                    };
                } else {
                    int nIdx = (int)((wCode - ' ' <= 0)
                        ? 0
                        : (((wCode - ' ') >= (_countof(c_anAsciiWidth) - 1))
                            ? (_countof(c_anAsciiWidth) - 1)
                            : (wCode - ' ')));
                    int nPropW = c_anAsciiWidth[nIdx];
                    fDrawW = fCharW * ((float)nPropW / 32.0f);
                    fDrawH = fCharH;
                    rcSrc = SKtglFloatRect{
                        (float)(nCol * nCellSize) / 512.0f,
                        (float)(nRow * nCellSize) / 512.0f,
                        (float)(nCol * nCellSize + nPropW) / 512.0f,
                        (float)((nRow + 1) * nCellSize) / 512.0f
                    };
                }
            } else {
                fDrawW = fCharW;
                fDrawH = fCharH;
                nTexNo = GetFontTexNo(wCode);
                int nCol = (wCode & 0xFF) % 16;
                int nRow = (wCode & 0xFF) / 16;
                rcSrc = SKtglFloatRect{
                    (float)(nCol * nCellSize) / 512.0f,
                    (float)(nRow * nCellSize) / 512.0f,
                    (float)((nCol + 1) * nCellSize) / 512.0f,
                    (float)((nRow + 1) * nCellSize) / 512.0f
                };
            }

            if ((int)(fCurX + fDrawW) > (int)fRight) {
                int bWrap = 1;
                if (bKinsoku) {
                    if (IsKinsokuTail((const char*)(pLetter - nNowCharSize - nPrevCharSize))) {
                        bWrap = 0;
                    } else if (IsKinsokuHead((const char*)(pLetter - nNowCharSize))) {
                        bWrap = 0;
                    } else if (*pLetter == '\n') {
                        bWrap = 0;
                    }
                }
                if (bWrap) {
                    fCurY = fCurY + (fCharH + fLineSpace);
                    fCurX = fX;
                }
            }

            pCtx->SetTexture(0, m_pTexturePack, nTexNo);
            reinterpret_cast<CKtglContext*>(pCtx)->SetShaderMode(3, NULL);

            DWORD dwDrawColor = dwColor;
            SKtglFloatRect rcDst;
            rcDst.left = fCurX;
            rcDst.top = fCurY;
            rcDst.right = fCurX + fDrawW;
            rcDst.bottom = fCurY + fDrawH;

            SKtglColor _col;
            _col.dw = dwDrawColor;

            if (GetShadowType() == 3 && m_nEffectOffset < 2) {
                m_nEffectType = 2;
            }

            if (GetShadowType() == 1) {
                SKtglColor _col2;
                _col2.dw = m_dwEffectColor;
                SKtglFloatRect rcDstShadow;
                rcDstShadow.left = fCurX + (float)m_nEffectOffset;
                rcDstShadow.top = fCurY + (float)m_nEffectOffset;
                rcDstShadow.right = (fCurX + (float)m_nEffectOffset) + fDrawW;
                rcDstShadow.bottom = (fCurY + (float)m_nEffectOffset) + fDrawH;
                DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);
            } else if (GetShadowType() == 2) {
                SKtglColor _col2;
                _col2.dw = m_dwEffectColor;
                SKtglFloatRect rcDstShadow;
                rcDstShadow.left = fCurX + (float)m_nEffectOffset;
                rcDstShadow.top = fCurY + (float)m_nEffectOffset;
                rcDstShadow.right = (fCurX + (float)m_nEffectOffset) + fDrawW;
                rcDstShadow.bottom = (fCurY + (float)m_nEffectOffset) + fDrawH;
                DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);

                rcDstShadow.left = fCurX - (float)m_nEffectOffset;
                rcDstShadow.right = (fCurX - (float)m_nEffectOffset) + fDrawW;
                DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);

                rcDstShadow.left = fCurX + (float)m_nEffectOffset;
                rcDstShadow.right = (fCurX + (float)m_nEffectOffset) + fDrawW;
                rcDstShadow.top = fCurY - (float)m_nEffectOffset;
                rcDstShadow.bottom = (fCurY - (float)m_nEffectOffset) + fDrawH;
                DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);

                rcDstShadow.left = fCurX - (float)m_nEffectOffset;
                rcDstShadow.right = (fCurX - (float)m_nEffectOffset) + fDrawW;
                rcDstShadow.top = fCurY - (float)m_nEffectOffset;
                rcDstShadow.bottom = (fCurY - (float)m_nEffectOffset) + fDrawH;
                DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);
            } else if (GetShadowType() == 3) {
                for (int i = m_nEffectOffset; i > 0; --i) {
                    SKtglColor _col2;
                    _col2.dw = 0xFF00FFFF;
                    int nPow = (m_nEffectOffset < 3) ? m_nEffectOffset : 3;
                    _col2.a = (BYTE)((double)_col2.a * pow(m_nEffectOffset + 1 - i, nPow) / pow(m_nEffectOffset + 1, nPow));

                    SKtglFloatRect rcDstShadow;
                    rcDstShadow.left = fCurX + (float)i;
                    rcDstShadow.top = fCurY + (float)i;
                    rcDstShadow.right = (fCurX + (float)i) + fDrawW;
                    rcDstShadow.bottom = (fCurY + (float)i) + fDrawH;
                    DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);

                    rcDstShadow.left = fCurX;
                    rcDstShadow.right = fCurX + fDrawW;
                    rcDstShadow.top = fCurY + (float)i;
                    rcDstShadow.bottom = (fCurY + (float)i) + fDrawH;
                    DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);

                    rcDstShadow.left = fCurX - (float)i;
                    rcDstShadow.right = (fCurX - (float)i) + fDrawW;
                    rcDstShadow.top = fCurY + (float)i;
                    rcDstShadow.bottom = (fCurY + (float)i) + fDrawH;
                    DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);

                    rcDstShadow.left = fCurX - (float)i;
                    rcDstShadow.right = (fCurX - (float)i) + fDrawW;
                    rcDstShadow.top = fCurY;
                    rcDstShadow.bottom = fCurY + fDrawW;
                    DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);

                    rcDstShadow.left = fCurX + (float)i;
                    rcDstShadow.right = (fCurX + (float)i) + fDrawW;
                    rcDstShadow.top = fCurY - (float)i;
                    rcDstShadow.bottom = (fCurY - (float)i) + fDrawH;
                    DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);

                    rcDstShadow.left = fCurX;
                    rcDstShadow.right = fCurX + fDrawW;
                    rcDstShadow.top = fCurY - (float)i;
                    rcDstShadow.bottom = (fCurY - (float)i) + fDrawH;
                    DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);

                    rcDstShadow.left = fCurX - (float)i;
                    rcDstShadow.right = (fCurX - (float)i) + fDrawW;
                    rcDstShadow.top = fCurY - (float)i;
                    rcDstShadow.bottom = (fCurY - (float)i) + fDrawH;
                    DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);

                    rcDstShadow.left = fCurX + (float)i;
                    rcDstShadow.right = (fCurX + (float)i) + fDrawW;
                    rcDstShadow.top = fCurY;
                    rcDstShadow.bottom = fCurY + fDrawW;
                    DrawChar(&rcDstShadow, &rcSrc, _col2, fCurZ + 0.0f, bGradation);
                }

                SKtglColor _col3;
                _col3.dw = 0xFF191919;
                int nFrameOff = 1;
                SKtglFloatRect rcDstFrame;
                rcDstFrame.left = fCurX + (float)nFrameOff;
                rcDstFrame.top = fCurY + (float)nFrameOff;
                rcDstFrame.right = (fCurX + (float)nFrameOff) + fDrawW;
                rcDstFrame.bottom = (fCurY + (float)nFrameOff) + fDrawH;
                DrawChar(&rcDstFrame, &rcSrc, _col3, fCurZ + 0.0f, bGradation);

                rcDstFrame.left = fCurX - (float)nFrameOff;
                rcDstFrame.right = (fCurX - (float)nFrameOff) + fDrawW;
                DrawChar(&rcDstFrame, &rcSrc, _col3, fCurZ + 0.0f, bGradation);

                rcDstFrame.left = fCurX + (float)nFrameOff;
                rcDstFrame.right = (fCurX + (float)nFrameOff) + fDrawW;
                rcDstFrame.top = fCurY - (float)nFrameOff;
                rcDstFrame.bottom = (fCurY - (float)nFrameOff) + fDrawH;
                DrawChar(&rcDstFrame, &rcSrc, _col3, fCurZ + 0.0f, bGradation);

                rcDstFrame.left = fCurX - (float)nFrameOff;
                rcDstFrame.right = (fCurX - (float)nFrameOff) + fDrawW;
                rcDstFrame.top = fCurY - (float)nFrameOff;
                rcDstFrame.bottom = (fCurY - (float)nFrameOff) + fDrawH;
                DrawChar(&rcDstFrame, &rcSrc, _col3, fCurZ + 0.0f, bGradation);
            }

            DrawChar(&rcDst, &rcSrc, _col, fCurZ, bGradation);
            fCurX += fDrawW;
            break;
        }
        }
    }

    if (*pLetter != '\0') {
        return (const char*)pLetter;
    }
    return "";
}

// FUNCTION: DK4HD 0x14004be10
DWORD MakeColor(BYTE r, BYTE g, BYTE b, BYTE a) {
    SKtglColor col;
    return col.Set(r, g, b, a).dw;
}

// FUNCTION: DK4HD 0x14004bea0
const char* CFont::DrawString(const char* pszText,
                              float fX, float fY, float fZ, float fW, float fH,
                              DWORD dwColor, CSize szFont, int nParam10, int nEffectType,
                              KTBOOL bGradation, DWORD dwEffectColor, int nEffectOffset,
                              int nLineSpace, KTBOOL bKinsoku, KTBOOL bHalfAlnum) {
    if (pszText == NULL) {
        return "";
    }
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    reinterpret_cast<CKtglContext*>(pCtx)->SetRenderFlag(0, 1);
    char pchTemp[2048] = "";
    ConvertHanToZen(pchTemp, pszText);
    if (nEffectType != 0) {
        return PrintWithEffect(nEffectType, dwEffectColor, pchTemp, fX, fY, fZ, fW, fH,
                               dwColor, szFont, nParam10, nEffectOffset,
                               bGradation, nLineSpace, bKinsoku, bHalfAlnum);
    } else {
        return Print(pchTemp, fX, fY, fZ, fW, fH,
                     dwColor, szFont, nParam10,
                     bGradation, nLineSpace, bKinsoku, bHalfAlnum);
    }
    return "";
}

// FUNCTION: DK4HD 0x14004c1d0
void CFont::ConvertHanToZen(char* pszDst, const char* pszSrc) {
    while (*pszSrc != '\0' && *pszSrc != '\0') {
        BYTE c = (BYTE)*pszSrc;
        if (c < 0x80) {
            *pszDst = *pszSrc;
            ++pszDst;
            ++pszSrc;
        } else if (c >= 0xA1 && c <= 0xDF) {
            int nSkip = 1;
            BYTE cNext = (BYTE)*(pszSrc + 1);
            char* pOut = pszDst;
            if (cNext == 0xDE) {
                switch (c) {
                case 0xB3: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x94; break;
                case 0xB6: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x4B; break;
                case 0xB7: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x4D; break;
                case 0xB8: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x4F; break;
                case 0xB9: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x51; break;
                case 0xBA: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x53; break;
                case 0xBB: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x55; break;
                case 0xBC: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x57; break;
                case 0xBD: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x59; break;
                case 0xBE: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x5B; break;
                case 0xBF: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x5D; break;
                case 0xC0: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x5F; break;
                case 0xC1: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x61; break;
                case 0xC2: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x64; break;
                case 0xC3: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x66; break;
                case 0xC4: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x68; break;
                case 0xCA: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x6F; break;
                case 0xCB: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x72; break;
                case 0xCC: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x75; break;
                case 0xCD: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x78; break;
                case 0xCE: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x7B; break;
                }
            } else if (cNext == 0xDF) {
                switch (c) {
                case 0xCA: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x70; break;
                case 0xCB: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x73; break;
                case 0xCC: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x76; break;
                case 0xCD: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x79; break;
                case 0xCE: ++nSkip; *pOut = (char)0x83; *(pOut + 1) = (char)0x7C; break;
                }
            } else {
                *pOut = (char)s_abHanToZen[c][0];
                *(pOut + 1) = (char)s_abHanToZen[c][1];
            }
            pszSrc += nSkip;
            pszDst += 2;
        } else if (c == 0xFF) {
            *pszDst = *pszSrc;
            ++pszDst;
            ++pszSrc;
        } else {
            *pszDst = *pszSrc;
            ++pszDst;
            ++pszSrc;
            *pszDst = *pszSrc;
            ++pszDst;
            ++pszSrc;
        }
    }
    *pszDst = '\0';
}

// FUNCTION: DK4HD 0x14004c940
void CFont::SetShadowType(char cType) {
    m_nEffectType = cType;
}

// FUNCTION: DK4HD 0x14004c960
void SKtglTextureContainer::SetFilter(int nIdx, int nMag, int nMin, int nMip) {
    CKtglTexResource* pTex = m_apEntries[nIdx];
    pTex->m_magFilter = (uint16_t)nMag;
    pTex->m_minFilter = (uint16_t)nMin;
    pTex->m_mipFilter = (uint16_t)nMip;
}

// FUNCTION: DK4HD 0x14004ca70
void CKtglContext::SetTexture(int nSlot, SKtglTextureContainer* pPack, int nIdx) {
    SetTextureStage(4, nSlot, pPack->GetTexture(nIdx));
}

// FUNCTION: DK4HD 0x14004cae0
WORD GetCharCode(const unsigned char** ppStr, int* pCharSize) {
    WORD wCode = 0;
    if (**ppStr < 0x80) {
        if (**ppStr == '\n') {
            wCode = 2;
            ++(*ppStr);
            *pCharSize = 1;
        } else if ((*ppStr + 1) != NULL && **ppStr == '\\' && *(*ppStr + 1) == 'n') {
            wCode = 1;
            *ppStr += 2;
            *pCharSize = 2;
        } else if (**ppStr >= 0x10 && **ppStr < 0x80) {
            wCode = **ppStr;
            ++(*ppStr);
            *pCharSize = 1;
        } else {
            ++(*ppStr);
            *pCharSize = 1;
        }
    } else if (**ppStr >= 0xA1 && **ppStr <= 0xDF) {
        wCode = **ppStr;
        ++(*ppStr);
    } else {
        wCode = (WORD)((**ppStr << 8) | *(*ppStr + 1));
        *ppStr += 2;
        *pCharSize = 2;
    }
    return wCode;
}

// FUNCTION: DK4HD 0x14004cd40
WORD GetCharCodeAlphaNum(const unsigned char** ppStr, int* pCharSize) {
    WORD wCode = 0;
    if (**ppStr >= 0x80) {
        wCode = (WORD)((**ppStr << 8) | *(*ppStr + 1));
        if (wCode == 0x8140) {
            *ppStr += 2;
            *pCharSize = 1;
            return 0;
        } else if (wCode == 0x817C) {
            wCode = '-';
            *ppStr += 2;
            *pCharSize = 1;
            return wCode;
        } else if (wCode == 0x8195) {
            wCode = '&';
            *ppStr += 2;
            *pCharSize = 1;
            return wCode;
        } else if ((wCode >= 0x824F && wCode <= 0x8258) || (wCode >= 0x8260 && wCode <= 0x8279)) {
            wCode -= 0x821F;
            *ppStr += 2;
            *pCharSize = 1;
            return wCode;
        } else if (wCode >= 0x8281 && wCode <= 0x829A) {
            wCode -= 0x8220;
            *ppStr += 2;
            *pCharSize = 1;
            return wCode;
        }
    }
    return GetCharCode(ppStr, pCharSize);
}
