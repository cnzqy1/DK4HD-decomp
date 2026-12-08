#pragma once

#include "Sprite.h"
#include "Texture.h"

struct SSimpleVertex {
    float x;
    float y;
    float z;
    DWORD color;
    float u;
    float v;

    void SetPos(int nx, int ny);                                                 // 0x140068820
    void Set(int nx, int ny, DWORD dwColor);                                     // 0x140068860
    void Set(int nx, int ny, DWORD dwColor, int nu, int nv, const SIZE& sizeTex); // 0x1400688f0
};
static_assert(sizeof(SSimpleVertex) == 0x18, "SSimpleVertex size");

class CModelSolidLineSprite : public CSolidSprite {
public:
    CModelSolidLineSprite();                                                     // 0x140066520
    virtual ~CModelSolidLineSprite();                                            // 0x140066ac0
    virtual BOOL IsVisible();                                                    // 0x140068660
    virtual BOOL DrawSolid(CRenderTarget* pTgt);                                 // 0x140067700

    void Init(SSimpleVertex* pVerts, int nCount, DWORD dwPriority);              // 0x140067e20
    void Term();                                                                 // 0x140068de0

    BOOL m_bAttached;          // +0x38
    int m_nCount;              // +0x3C
    SSimpleVertex* m_pVerts;   // +0x40
};
static_assert(sizeof(CModelSolidLineSprite) == 0x48, "CModelSolidLineSprite size");

class CSolidLineSprite : public CModelSolidLineSprite {
public:
    CSolidLineSprite();                                                          // 0x140066800
    virtual ~CSolidLineSprite();                                                 // 0x140066c90

    void Init(const POINT* pPts, int nCount, DWORD dwPriority, DWORD dwColor);   // 0x140067c20
    void Term();                                                                 // 0x140068ee0

    SSimpleVertex* m_pOwnedVerts; // +0x48
};
static_assert(sizeof(CSolidLineSprite) == 0x50, "CSolidLineSprite size");

class CModelQuadSolidSprite : public CSolidSprite {
public:
    CModelQuadSolidSprite();                                                     // 0x1400664b0
    virtual ~CModelQuadSolidSprite();                                            // 0x140066a70
    virtual BOOL IsVisible();                                                    // 0x140068640
    virtual BOOL DrawSolid(CRenderTarget* pTgt);                                 // 0x140067480
    virtual CTexture* GetTexture();                                              // 0x140067960
    virtual int GetPrimType();                                                   // 0x140067a30

    void Init(const POINT* pPts, DWORD dwPriority, const RECT* pRcSrc, int nBright, int nAlpha); // 0x140067a40
    void Init(const POINT* pPts, DWORD dwPriority, const RECT* pRcSrc, DWORD dwColor);           // 0x140067ec0
    void SetTexPoints(const POINT* pPts);                                        // 0x1400689f0
    void SetTexRect(const RECT& rcSrc);                                          // 0x140068b20
    void SetDestPoints(const POINT* pPts);                                       // 0x140068bc0
    void Term();                                                                 // 0x140068d70

    BOOL m_bAttached;             // +0x38
    SSimpleVertex m_aVerts[4];    // +0x3C..+0x9B
};
static_assert(sizeof(CModelQuadSolidSprite) == 0xA0, "CModelQuadSolidSprite size");

class CModelSquareSolidSprite : public CModelQuadSolidSprite {
public:
    CModelSquareSolidSprite();                                                   // 0x1400665a0
    virtual ~CModelSquareSolidSprite();                                          // 0x140066b30

    void Init(const RECT& rcDest, DWORD dwPriority, const RECT* pRcSrc, int nBright, int nAlpha); // 0x140067ae0
    void Init(const RECT& rcDest, DWORD dwPriority, const RECT* pRcSrc, DWORD dwColor);           // 0x140068540
    void MovePos(const POINT& ptPos);                                            // 0x140068680
    void SetDestRect(const RECT& rcDest);                                        // 0x140068ca0

    RECT m_rcDest; // +0xA0
};
static_assert(sizeof(CModelSquareSolidSprite) == 0xB0, "CModelSquareSolidSprite size");

class CQuadSolidSprite : public virtual CModelQuadSolidSprite {
public:
    CQuadSolidSprite();                                                          // 0x140066600
    virtual ~CQuadSolidSprite();                                                 // 0x140066b80
    virtual CTexture* GetTexture();                                              // 0x140067980

    void Init(const POINT* pPts, CTexture* pTex, DWORD dwPriority, const RECT* pRcSrc, int nBright); // 0x140067b80
    void Term();                                                                 // 0x140068e70

    CTexture* m_pTexture; // +0x08
};
static_assert(sizeof(CQuadSolidSprite) == 0xB8, "CQuadSolidSprite size");

class CSquareSolidSprite : public virtual CModelSquareSolidSprite {
public:
    CSquareSolidSprite();                                                        // 0x140066870
    virtual ~CSquareSolidSprite();                                               // 0x140066d00
    virtual CTexture* GetTexture();                                              // 0x1400679e0

    void Init(const RECT& rcDest, CTexture* pTex, DWORD dwPriority, const RECT* pRcSrc, int nBright); // 0x140067d80
    void Term();                                                                 // 0x140068f60

    CTexture* m_pTexture; // +0x08
};
static_assert(sizeof(CSquareSolidSprite) == 0xC8, "CSquareSolidSprite size");

class CQuadTextureSprite : public CTexture, public virtual CModelQuadSolidSprite {
public:
    CQuadTextureSprite();                                                        // 0x1400666f0
    virtual ~CQuadTextureSprite();                                               // 0x140066be0
    virtual CTexture* GetTexture();                                              // 0x1400679b0
};
static_assert(sizeof(CQuadTextureSprite) == 0x128, "CQuadTextureSprite size");

class CSquareTextureSprite : public CTexture, public virtual CModelSquareSolidSprite {
public:
    CSquareTextureSprite();                                                      // 0x140066960
    virtual ~CSquareTextureSprite();                                             // 0x140066d60
    virtual CTexture* GetTexture();                                              // 0x140067a10
};
static_assert(sizeof(CSquareTextureSprite) == 0x138, "CSquareTextureSprite size");

POINT GetRectBottomLeft(const RECT& rc);   // 0x140067880
POINT GetRectBottomRight(const RECT& rc);  // 0x1400678f0
