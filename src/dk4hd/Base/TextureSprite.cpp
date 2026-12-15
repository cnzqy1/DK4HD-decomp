#include "TextureSprite.h"

extern POINT GetRectTopLeft(const RECT& rc);                         // 0x14002fca0
extern POINT GetRectTopRight(const RECT& rc);                        // 0x140063d60
extern SIZE GetRectSize(const RECT& rc);                             // 0x140035c20
extern RECT MakeRectSize(const POINT& pt, const POINT& size);        // 0x1400308a0
extern DWORD MakeColor(BYTE r, BYTE g, BYTE b, BYTE a);              // 0x14004be10

static const SIZE c_sizeZero = { 0, 0 }; // 0x14052ea48

// FUNCTION: DK4HD 0x1400664b0
CModelQuadSolidSprite::CModelQuadSolidSprite() {
    m_bAttached = FALSE;
}

// FUNCTION: DK4HD 0x140066520
CModelSolidLineSprite::CModelSolidLineSprite() {
    m_bAttached = FALSE;
    m_nCount = 0;
    m_pVerts = NULL;
}

// FUNCTION: DK4HD 0x1400665a0
CModelSquareSolidSprite::CModelSquareSolidSprite() {
}

// FUNCTION: DK4HD 0x140066600
CQuadSolidSprite::CQuadSolidSprite() {
    m_pTexture = NULL;
}

// FUNCTION: DK4HD 0x1400666f0
CQuadTextureSprite::CQuadTextureSprite() {
}

// FUNCTION: DK4HD 0x140066800
CSolidLineSprite::CSolidLineSprite() {
    m_pOwnedVerts = NULL;
}

// FUNCTION: DK4HD 0x140066870
CSquareSolidSprite::CSquareSolidSprite() {
    m_pTexture = NULL;
}

// FUNCTION: DK4HD 0x140066960
CSquareTextureSprite::CSquareTextureSprite() {
}

// FUNCTION: DK4HD 0x140066a70
CModelQuadSolidSprite::~CModelQuadSolidSprite() {
}

// FUNCTION: DK4HD 0x140066ac0
CModelSolidLineSprite::~CModelSolidLineSprite() {
    Term();
}

// FUNCTION: DK4HD 0x140066b30
CModelSquareSolidSprite::~CModelSquareSolidSprite() {
}

// FUNCTION: DK4HD 0x140066b80
CQuadSolidSprite::~CQuadSolidSprite() {
}

// FUNCTION: DK4HD 0x140066be0
CQuadTextureSprite::~CQuadTextureSprite() {
}

// FUNCTION: DK4HD 0x140066c90
CSolidLineSprite::~CSolidLineSprite() {
    Term();
}

// FUNCTION: DK4HD 0x140066d00
CSquareSolidSprite::~CSquareSolidSprite() {
}

// FUNCTION: DK4HD 0x140066d60
CSquareTextureSprite::~CSquareTextureSprite() {
}

// FUNCTION: DK4HD 0x140067380
static void ConvertRectToPoints(const RECT& rc, POINT* pPts) {
    pPts[0] = GetRectTopLeft(rc);
    pPts[1] = GetRectTopRight(rc);
    pPts[2] = GetRectBottomRight(rc);
    pPts[3] = GetRectBottomLeft(rc);
}

// FUNCTION: DK4HD 0x140067480
BOOL CModelQuadSolidSprite::DrawSolid(CRenderTarget* pTgt) {
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcBound, &rcDest)) {
        pTgt->SetClipRect(&rcDest);
        if (GetTexture() != NULL) {
            pTgt->SetTexture(GetTexture(), GetTexture()->IsColorKeyValid());
        } else {
            pTgt->ClearTexture();
        }
        BOOL bRet = pTgt->DrawPrimitive(GetPrimType(), 3, m_aVerts, 4);
        pTgt->SetClipRect(NULL);
        return bRet;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140067700
BOOL CModelSolidLineSprite::DrawSolid(CRenderTarget* pTgt) {
    RECT rcDest;
    if (pTgt->IntersectClipRect(m_rcBound, &rcDest)) {
        pTgt->SetClipRect(&rcDest);
        pTgt->ClearTexture();
        BOOL bRet = pTgt->DrawPrimitive(2, 3, m_pVerts, m_nCount);
        pTgt->SetClipRect(NULL);
        return bRet;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140067880
POINT GetRectBottomLeft(const RECT& rc) {
    POINT pt;
    pt.x = rc.left;
    pt.y = rc.bottom;
    return pt;
}

// FUNCTION: DK4HD 0x1400678f0
POINT GetRectBottomRight(const RECT& rc) {
    POINT pt;
    pt.x = rc.right;
    pt.y = rc.bottom;
    return pt;
}

// FUNCTION: DK4HD 0x140067960
CTexture* CModelQuadSolidSprite::GetTexture() {
    return NULL;
}

// FUNCTION: DK4HD 0x140067980
CTexture* CQuadSolidSprite::GetTexture() {
    return m_pTexture;
}

// FUNCTION: DK4HD 0x1400679b0
CTexture* CQuadTextureSprite::GetTexture() {
    return this;
}

// FUNCTION: DK4HD 0x1400679e0
CTexture* CSquareSolidSprite::GetTexture() {
    return m_pTexture;
}

// FUNCTION: DK4HD 0x140067a10
CTexture* CSquareTextureSprite::GetTexture() {
    return this;
}

// FUNCTION: DK4HD 0x140067a30
int CModelQuadSolidSprite::GetPrimType() {
    return 5;
}

// FUNCTION: DK4HD 0x140067a40
void CModelQuadSolidSprite::Init(const POINT* pPts, DWORD dwPriority, const RECT* pRcSrc, int nBright, int nAlpha) {
    BYTE byBright = (BYTE)nBright;
    BYTE byAlpha = (BYTE)nAlpha;
    Init(pPts, dwPriority, pRcSrc, MakeColor(byBright, byBright, byBright, byAlpha));
}

// FUNCTION: DK4HD 0x140067ae0
void CModelSquareSolidSprite::Init(const RECT& rcDest, DWORD dwPriority, const RECT* pRcSrc, int nBright, int nAlpha) {
    BYTE byBright = (BYTE)nBright;
    BYTE byAlpha = (BYTE)nAlpha;
    Init(rcDest, dwPriority, pRcSrc, MakeColor(byBright, byBright, byBright, byAlpha));
}

// FUNCTION: DK4HD 0x140067b80
void CQuadSolidSprite::Init(const POINT* pPts, CTexture* pTex, DWORD dwPriority, const RECT* pRcSrc, int nBright) {
    m_pTexture = pTex;
    CModelQuadSolidSprite::Init(pPts, dwPriority, pRcSrc, nBright, 0xFF);
}

// FUNCTION: DK4HD 0x140067c20
void CSolidLineSprite::Init(const POINT* pPts, int nCount, DWORD dwPriority, DWORD dwColor) {
    if (nCount >= 2) {
        m_pOwnedVerts = new SSimpleVertex[nCount];
        for (int i = 0; i < nCount; ++i) {
            m_pOwnedVerts[i].Set(pPts[i].x, pPts[i].y, dwColor);
        }
        CModelSolidLineSprite::Init(m_pOwnedVerts, nCount, dwPriority);
        SetBoundPoints(pPts, nCount);
    }
}

// FUNCTION: DK4HD 0x140067d80
void CSquareSolidSprite::Init(const RECT& rcDest, CTexture* pTex, DWORD dwPriority, const RECT* pRcSrc, int nBright) {
    m_pTexture = pTex;
    CModelSquareSolidSprite::Init(rcDest, dwPriority, pRcSrc, nBright, 0xFF);
}

// FUNCTION: DK4HD 0x140067e20
void CModelSolidLineSprite::Init(SSimpleVertex* pVerts, int nCount, DWORD dwPriority) {
    if (nCount >= 2) {
        m_nCount = nCount;
        m_pVerts = pVerts;
        Attach(dwPriority);
        m_bAttached = TRUE;
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x140067ec0
void CModelQuadSolidSprite::Init(const POINT* pPts, DWORD dwPriority, const RECT* pRcSrc, DWORD dwColor) {
    if (GetTexture() != NULL && GetTexture()->IsValid() && pRcSrc != NULL) {
        SIZE size = GetTexture()->GetSize();
        m_aVerts[0].Set(pPts[0].x, pPts[0].y, dwColor, pRcSrc->left, pRcSrc->top, size);
        m_aVerts[1].Set(pPts[1].x, pPts[1].y, dwColor, pRcSrc->right, pRcSrc->top, size);
        m_aVerts[2].Set(pPts[2].x, pPts[2].y, dwColor, pRcSrc->right, pRcSrc->bottom, size);
        m_aVerts[3].Set(pPts[3].x, pPts[3].y, dwColor, pRcSrc->left, pRcSrc->bottom, size);
    } else {
        m_aVerts[0].Set(pPts[0].x, pPts[0].y, dwColor, 0, 0, c_sizeZero);
        m_aVerts[1].Set(pPts[1].x, pPts[1].y, dwColor, 1, 0, c_sizeZero);
        m_aVerts[2].Set(pPts[2].x, pPts[2].y, dwColor, 1, 1, c_sizeZero);
        m_aVerts[3].Set(pPts[3].x, pPts[3].y, dwColor, 0, 1, c_sizeZero);
    }
    SetBoundPoints(pPts, 4);
    Attach(dwPriority);
    m_bAttached = TRUE;
    Invalidate();
}

// FUNCTION: DK4HD 0x140068540
void CModelSquareSolidSprite::Init(const RECT& rcDest, DWORD dwPriority, const RECT* pRcSrc, DWORD dwColor) {
    m_rcDest = rcDest;
    POINT apos[4];
    ConvertRectToPoints(rcDest, apos);
    CModelQuadSolidSprite::Init(apos, dwPriority, pRcSrc, dwColor);
}

// FUNCTION: DK4HD 0x140068640
BOOL CModelQuadSolidSprite::IsVisible() {
    return m_bAttached;
}

// FUNCTION: DK4HD 0x140068660
BOOL CModelSolidLineSprite::IsVisible() {
    return m_bAttached;
}

// FUNCTION: DK4HD 0x140068680
void CModelSquareSolidSprite::MovePos(const POINT& ptPos) {
    if (ptPos != GetRectTopLeft(m_rcDest)) {
        Invalidate();
        SIZE sizeDest = GetRectSize(m_rcDest);
        m_rcDest = MakeRectSize(ptPos, *reinterpret_cast<const POINT*>(&sizeDest));
        SetDestRect(m_rcDest);
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x140068820
void SSimpleVertex::SetPos(int nx, int ny) {
    x = (float)nx;
    y = (float)ny;
}

// FUNCTION: DK4HD 0x140068860
void SSimpleVertex::Set(int nx, int ny, DWORD dwColor) {
    x = (float)nx;
    y = (float)ny;
    z = 0.0f;
    color = dwColor;
    u = 0.0f;
    v = 0.0f;
}

// FUNCTION: DK4HD 0x1400688f0
void SSimpleVertex::Set(int nx, int ny, DWORD dwColor, int nu, int nv, const SIZE& sizeTex) {
    x = (float)nx;
    y = (float)ny;
    z = 0.0f;
    color = dwColor;
    if (sizeTex.cx > 0) {
        u = (float)nu / (float)sizeTex.cx;
    } else {
        u = (float)nu;
    }
    if (sizeTex.cy > 0) {
        v = (float)nv / (float)sizeTex.cy;
    } else {
        v = (float)nv;
    }
}

// FUNCTION: DK4HD 0x1400689f0
void CModelQuadSolidSprite::SetTexPoints(const POINT* pPts) {
    CTexture* pTex = GetTexture();
    if (pTex != NULL) {
        SIZE size = pTex->GetSize();
        for (int i = 0; i < 4; ++i) {
            m_aVerts[i].u = (float)pPts[i].x / (float)size.cx;
            m_aVerts[i].v = (float)pPts[i].y / (float)size.cy;
        }
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x140068b20
void CModelQuadSolidSprite::SetTexRect(const RECT& rcSrc) {
    POINT apos[4];
    ConvertRectToPoints(rcSrc, apos);
    SetTexPoints(apos);
}

// FUNCTION: DK4HD 0x140068bc0
void CModelQuadSolidSprite::SetDestPoints(const POINT* pPts) {
    Invalidate();
    for (int i = 0; i < 4; ++i) {
        m_aVerts[i].x = (float)pPts[i].x;
        m_aVerts[i].y = (float)pPts[i].y;
    }
    SetBoundPoints(pPts, 4);
}

// FUNCTION: DK4HD 0x140068ca0
void CModelSquareSolidSprite::SetDestRect(const RECT& rcDest) {
    m_rcDest = rcDest;
    POINT apos[4];
    ConvertRectToPoints(rcDest, apos);
    SetDestPoints(apos);
}

// FUNCTION: DK4HD 0x140068d70
void CModelQuadSolidSprite::Term() {
    if (m_bAttached) {
        Invalidate();
        Detach();
        m_bAttached = FALSE;
    }
}

// FUNCTION: DK4HD 0x140068de0
void CModelSolidLineSprite::Term() {
    if (m_bAttached) {
        Invalidate();
        Detach();
        m_bAttached = FALSE;
    }
    m_pVerts = NULL;
    m_nCount = 0;
}

// FUNCTION: DK4HD 0x140068e70
void CQuadSolidSprite::Term() {
    CModelQuadSolidSprite::Term();
    m_pTexture = NULL;
}

// FUNCTION: DK4HD 0x140068ee0
void CSolidLineSprite::Term() {
    CModelSolidLineSprite::Term();
    if (m_pOwnedVerts != NULL) {
        delete[] m_pOwnedVerts;
        m_pOwnedVerts = NULL;
    }
}

// FUNCTION: DK4HD 0x140068f60
void CSquareSolidSprite::Term() {
    CModelSquareSolidSprite::Term();
    m_pTexture = NULL;
}
