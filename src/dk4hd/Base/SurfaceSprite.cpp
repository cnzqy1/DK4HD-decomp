#include "SurfaceSprite.h"
#include "DisplayManager.h"

static const RECT c_rcEmpty = { 0, 0, 0, 0 };

// External helpers defined in other Base/ or game TUs
extern POINT GetRectTopLeft(const RECT& rc);                                                           // 0x14002fca0
extern SIZE GetRectSize(const RECT& rc);                                                               // 0x140035c20
extern RECT MakeRectSize(const POINT& pt, const POINT& sz);                                            // 0x1400308a0
extern BOOL CalcClippedSubRect(const RECT& rDest, const RECT& rClipDest, const RECT& rSrc, RECT* pOut);// 0x14003bed0

// FUNCTION: DK4HD 0x140064900
CModelFlatSprite::CModelFlatSprite() {
    m_rcDest = *(const CRect*)&c_rcEmpty;
    m_rcSrc = *(const CRect*)&c_rcEmpty;
    m_bAttached = 0;
}

// FUNCTION: DK4HD 0x1400649b0
CSimpleFlatSprite::CSimpleFlatSprite() {
}

// FUNCTION: DK4HD 0x140064a90
CSurfaceSprite::CSurfaceSprite() {
}

// FUNCTION: DK4HD 0x140064bb0
CModelFlatSprite::~CModelFlatSprite() {
}

// FUNCTION: DK4HD 0x140064c00
CSimpleFlatSprite::~CSimpleFlatSprite() {
}

// FUNCTION: DK4HD 0x140064c60
CSurfaceSprite::~CSurfaceSprite() {
}

// FUNCTION: DK4HD 0x140065050
BOOL CModelFlatSprite::Draw(CRenderTarget* pTarget) {
    RECT rcDest;
    if (pTarget->IntersectClipRect(GetDestRect(), &rcDest)) {
        RECT rcSurface;
        if (CalcClippedSubRect(GetDestRect(), rcDest, m_rcSrc, &rcSurface)) {
            if (GetSurface()->IsColorKeyValid()) {
                return pTarget->Blt(GetSurface(), &rcDest, &rcSurface, 0x1008000, NULL);
            } else {
                return pTarget->Blt(GetSurface(), &rcDest, &rcSurface, 0x1000000, NULL);
            }
        }
    }
    return 0;
}

// FUNCTION: DK4HD 0x1400652e0
CSurfaceBase* CSimpleFlatSprite::GetSurface() {
    return m_pSurface;
}

// FUNCTION: DK4HD 0x140065310
void CModelFlatSprite::Attach(const RECT& rcDest, int nPriority, const RECT* pSrcRect) {
    m_rcDest = (rcDest != c_rcEmpty) ? *(const CRect*)&rcDest : g_DisplayManager.GetPrimaryRect();
    if (GetSurface()) {
        *(RECT*)&m_rcSrc = pSrcRect ? *pSrcRect : GetSurface()->GetRect();
    }
    CSprite::Attach(nPriority);
    m_bAttached = 1;
    Invalidate();
}

// FUNCTION: DK4HD 0x140065550
void CModelFlatSprite::SetPos(const POINT& pt) {
    if (pt != GetRectTopLeft(m_rcDest)) {
        SIZE sizeDest = GetRectSize(m_rcDest);
        SetDestRect(MakeRectSize(pt, reinterpret_cast<const POINT&>(sizeDest)));
    }
}

// FUNCTION: DK4HD 0x140065680
void CModelFlatSprite::SetDestRect(const RECT& rc) {
    if (m_rcDest != rc) {
        Invalidate();
        m_rcDest = *(const CRect*)&rc;
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x140065720
void CModelFlatSprite::SetPattern(int nIndex, int nDiv) {
    if (nDiv > 0 && GetSurface()) {
        int nHeight = GetSurface()->GetSize().cy / nDiv;
        RECT rc;
        rc.left = m_rcSrc.left;
        rc.top = nHeight * nIndex;
        rc.right = m_rcSrc.right;
        rc.bottom = nHeight * (nIndex + 1);
        SetSrcRect(rc);
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x140065890
void CModelFlatSprite::SetSrcRect(const RECT& rc) {
    if (m_rcSrc != rc) {
        m_rcSrc = *(const CRect*)&rc;
        Invalidate();
    }
}

// FUNCTION: DK4HD 0x140065920
void CModelFlatSprite::Invalidate() {
    g_DisplayManager.AddRect(GetDestRect());
}

// FUNCTION: DK4HD 0x1400659b0
void CModelFlatSprite::Detach() {
    if (m_bAttached) {
        Invalidate();
        CSprite::Detach();
        m_bAttached = 0;
    }
}
