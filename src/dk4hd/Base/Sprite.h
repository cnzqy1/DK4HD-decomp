#pragma once

#include "SimpleList.h"

class CSpriteManager;
class CKtglVertexBuffer;

struct SMeshDrawParam {
    void* pVertexShader;      // +0x00
    CKtglVertexBuffer* pVB0;  // +0x08
    CKtglVertexBuffer* pVB1;  // +0x10
    void* pPixelShader;       // +0x18
    int nPrimCount;           // +0x20
    uint8_t pad_24[0x0C];     // +0x24..+0x2F
    float mWorld[16];         // +0x30..+0x6F
};
static_assert(sizeof(SMeshDrawParam) == 0x70, "SMeshDrawParam size");

class CRenderTarget {
public:
    virtual void SetTexture(class CTexture* pTex, BOOL bColorKey) = 0;                                          // slot 0 (+0x00)
    virtual void ClearTexture() = 0;                                                                            // slot 1 (+0x08)
    virtual BOOL DrawPrimitive(int nPrimType, int nVertType, const struct SSimpleVertex* pVerts, DWORD dwCount) = 0; // slot 2 (+0x10)
    virtual BOOL DrawMesh(const RECT* pRect, const struct SMeshDrawParam* pParam) = 0;                          // slot 3 (+0x18)
    virtual BOOL SetRenderState(int nState) = 0;                                                                // slot 4 (+0x20)
    virtual BOOL SetClipRect(const RECT* pRect) = 0;                                                            // slot 5 (+0x28)
    virtual BOOL FillRect(const RECT* pRect, DWORD dwColor, int nAlpha) = 0;                                    // slot 6 (+0x30)
    virtual BOOL Blt(class CSurfaceBase* pSurf, const RECT* pDst, const RECT* pSrc, DWORD dwFlags, void* pEx) = 0; // slot 7 (+0x38)
    virtual BOOL AddUpdateRect(const RECT& rc) = 0;                                                             // slot 8 (+0x40)
    virtual BOOL IntersectClipRect(const RECT& rcIn, RECT* pOut) = 0;                                           // slot 9 (+0x48)
};
static_assert(sizeof(CRenderTarget) == 0x08, "CRenderTarget size");

class CSprite : public CSimpleLink {
public:
    CSprite();
    virtual ~CSprite();                         // slot 0 (+0x00)
    virtual BOOL IsVisible();                   // slot 1 (+0x08, 0x14005f750)
    virtual CRect GetDestRect() = 0;            // slot 2 (+0x10, _purecall)
    virtual BOOL Draw(CRenderTarget* pTgt) = 0; // slot 3 (+0x18, _purecall)
    virtual void Update();                      // slot 4 (+0x20, 0x14002f950)
    virtual BOOL IsSolid() = 0;                 // slot 5 (+0x28, _purecall)
    virtual void Invalidate() = 0;              // slot 6 (+0x30, _purecall)

    BOOL Attach(DWORD dwPriority);              // 0x14005f0d0
    void SetPriority(DWORD dwPriority);         // 0x14005f170
    BOOL Detach();                              // 0x14005f760
    void SetVisible(BOOL bVisible);             // 0x14005f8f0

    DWORD GetPriority() {                       // 0x14005f400
        return m_dwPriority;
    }
    BOOL IsAttached() {                         // 0x140035fb0
        return m_pManager != NULL;
    }
    BOOL IsDrawable() {                         // 0x140036050
        return m_bVisible && IsVisible();
    }

    DWORD m_dwPriority;         // +0x18
    BOOL m_bVisible;            // +0x1C
    CSpriteManager* m_pManager; // +0x20
};
static_assert(sizeof(CSprite) == 0x28, "CSprite size");

class CFlatSprite : public CSprite {
public:
    CFlatSprite();
    virtual ~CFlatSprite();                     // slot 0 (+0x00)
    virtual BOOL IsSolid();                     // slot 5 (+0x28, 0x14002ff60)
};
static_assert(sizeof(CFlatSprite) == 0x28, "CFlatSprite size");

class CFlatSimpleSprite : public CFlatSprite {
public:
    CFlatSimpleSprite();
    virtual ~CFlatSimpleSprite();               // slot 0 (+0x00)
    virtual CRect GetDestRect();                // slot 2 (+0x10, 0x14005f420)
    virtual void Invalidate();                  // slot 6 (+0x30, 0x14005f820)

    void SetRect(const RECT& rc);               // 0x14005f500

    CRect m_rcDest; // +0x28
};
static_assert(sizeof(CFlatSimpleSprite) == 0x38, "CFlatSimpleSprite size");

class CSolidSprite : public CSprite {
public:
    CSolidSprite();
    virtual ~CSolidSprite();                    // slot 0 (+0x00)
    virtual CRect GetDestRect();                // slot 2 (+0x10, 0x14005f460)
    virtual BOOL Draw(CRenderTarget* pTgt);     // slot 3 (+0x18, 0x14005f220)
    virtual BOOL IsSolid();                     // slot 5 (+0x28, 0x14005f4a0)
    virtual void Invalidate();                  // slot 6 (+0x30, 0x14005f870)
    virtual BOOL DrawSolid(CRenderTarget* pTgt) = 0; // slot 7 (+0x38, _purecall)

    void SetBoundPoints(const POINT* pPts, int nCount); // 0x14005f570

    CRect m_rcBound; // +0x28
};
static_assert(sizeof(CSolidSprite) == 0x38, "CSolidSprite size");

class CSpriteManager : public CSimpleList {
public:
    CSpriteManager();
    virtual ~CSpriteManager();                  // slot 0 (+0x00)

    BOOL CheckUpdateForward(CRenderTarget* pTarget);  // 0x14005edb0
    BOOL CheckUpdateBackward(CRenderTarget* pTarget); // 0x14005eeb0
    BOOL Add(CSprite* pSprite, DWORD dwPriority);     // 0x14005efb0
    BOOL Draw(CRenderTarget* pTarget);                // 0x14005f280
    void Update();                                    // 0x14005f340
    BOOL Remove(CSprite* pSprite);                    // 0x14005f7d0
    void ReattachAll();                               // 0x14005f970
};
static_assert(sizeof(CSpriteManager) == 0x18, "CSpriteManager size");
