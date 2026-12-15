#include "Sprite.h"
#include "DisplayManager.h"

static const RECT c_rcEmpty = { 0, 0, 0, 0 };

// FUNCTION: DK4HD 0x14005e780
CFlatSimpleSprite::CFlatSimpleSprite() {
}

// FUNCTION: DK4HD 0x14005e7e0
CFlatSprite::CFlatSprite() {
}

// FUNCTION: DK4HD 0x14005e840
CSolidSprite::CSolidSprite() {
    m_rcBound = *(const CRect*)&c_rcEmpty;
}

// FUNCTION: DK4HD 0x14005e8c0
CSprite::CSprite() {
    m_dwPriority = 0;
    m_bVisible = TRUE;
    m_pManager = NULL;
}

// FUNCTION: DK4HD 0x14005e940
CSpriteManager::CSpriteManager() {
}

// FUNCTION: DK4HD 0x14005e9a0
CFlatSimpleSprite::~CFlatSimpleSprite() {
}

// FUNCTION: DK4HD 0x14005e9f0
CFlatSprite::~CFlatSprite() {
}

// FUNCTION: DK4HD 0x14005ea40
CSolidSprite::~CSolidSprite() {
}

// FUNCTION: DK4HD 0x14005ea90
CSprite::~CSprite() {
}

// FUNCTION: DK4HD 0x14005eae0
CSpriteManager::~CSpriteManager() {
    while (GetHead() != NULL) {
        CSprite* pSprite = (CSprite*)GetHead();
        pSprite->Detach();
    }
}

// FUNCTION: DK4HD 0x14005edb0
BOOL CSpriteManager::CheckUpdateForward(CRenderTarget* pTarget) {
    BOOL bUpdated = FALSE;
    CSprite* pSprite = (CSprite*)GetHead();
    while (pSprite != NULL) {
        if (pSprite->IsDrawable()) {
            if (pTarget->AddUpdateRect(pSprite->GetDestRect())) {
                bUpdated = TRUE;
            }
        }
        pSprite = (CSprite*)GetNext(pSprite);
    }
    return bUpdated;
}

// FUNCTION: DK4HD 0x14005eeb0
BOOL CSpriteManager::CheckUpdateBackward(CRenderTarget* pTarget) {
    BOOL bUpdated = FALSE;
    CSprite* pSprite = (CSprite*)GetTail();
    while (pSprite != NULL) {
        if (pSprite->IsDrawable()) {
            if (pTarget->AddUpdateRect(pSprite->GetDestRect())) {
                bUpdated = TRUE;
            }
        }
        pSprite = (CSprite*)GetPrev(pSprite);
    }
    return bUpdated;
}

// FUNCTION: DK4HD 0x14005efb0
BOOL CSpriteManager::Add(CSprite* pSprite, DWORD dwPriority) {
    if (pSprite != NULL) {
        pSprite->m_dwPriority = dwPriority;
        CSprite* pCur = (CSprite*)GetHead();
        if (pCur == NULL || dwPriority < pCur->GetPriority()) {
            AddHead(pSprite);
        } else {
            while (GetNext(pCur) != NULL) {
                CSprite* pNext = (CSprite*)GetNext(pCur);
                if (dwPriority < pNext->GetPriority()) {
                    break;
                }
                pCur = pNext;
            }
            InsertAfter(pSprite, pCur);
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005f0d0
BOOL CSprite::Attach(DWORD dwPriority) {
    if (m_pManager != NULL) {
        Detach();
    }
    m_pManager = g_DisplayManager.GetCurrentSpriteScreen();
    if (m_pManager != NULL) {
        m_pManager->Add(this, dwPriority);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005f170
void CSprite::SetPriority(DWORD dwPriority) {
    if (IsAttached() && m_dwPriority == dwPriority) {
        return;
    }
    if (m_pManager != NULL) {
        m_pManager->Remove(this);
        m_pManager->Add(this, dwPriority);
    }
    Invalidate();
}

// FUNCTION: DK4HD 0x14005f220
BOOL CSolidSprite::Draw(CRenderTarget* pTarget) {
    BOOL bRet = DrawSolid(pTarget);
    return bRet;
}

// FUNCTION: DK4HD 0x14005f280
BOOL CSpriteManager::Draw(CRenderTarget* pTarget) {
    BOOL bDrawn = FALSE;
    CSprite* pSprite = (CSprite*)GetHead();
    while (pSprite != NULL) {
        if (pSprite->IsDrawable()) {
            if (pSprite->Draw(pTarget)) {
                bDrawn = TRUE;
            }
        }
        pSprite = (CSprite*)GetNext(pSprite);
    }
    return bDrawn;
}

// FUNCTION: DK4HD 0x14005f340
void CSpriteManager::Update() {
    CSprite* pSprite = (CSprite*)GetTail();
    while (pSprite != NULL) {
        pSprite->Update();
        pSprite = (CSprite*)GetPrev(pSprite);
    }
}

// FUNCTION: DK4HD 0x14005f420
CRect CFlatSimpleSprite::GetDestRect() {
    return m_rcDest;
}

// FUNCTION: DK4HD 0x14005f460
CRect CSolidSprite::GetDestRect() {
    return m_rcBound;
}

// FUNCTION: DK4HD 0x14005f4a0
BOOL CSolidSprite::IsSolid() {
    return TRUE;
}

// FUNCTION: DK4HD 0x14005f500
void CFlatSimpleSprite::SetRect(const RECT& rc) {
    m_rcDest = *(const CRect*)&rc;
    Invalidate();
}

// FUNCTION: DK4HD 0x14005f570
void CSolidSprite::SetBoundPoints(const POINT* pPts, int nCount) {
    m_rcBound.left = pPts[0].x;
    m_rcBound.right = pPts[0].x;
    m_rcBound.top = pPts[0].y;
    m_rcBound.bottom = pPts[0].y;
    for (int i = 1; i < nCount; i++) {
        if (m_rcBound.left > pPts[i].x) {
            m_rcBound.left = pPts[i].x;
        }
        if (m_rcBound.right < pPts[i].x) {
            m_rcBound.right = pPts[i].x;
        }
        if (m_rcBound.top > pPts[i].y) {
            m_rcBound.top = pPts[i].y;
        }
        if (m_rcBound.bottom < pPts[i].y) {
            m_rcBound.bottom = pPts[i].y;
        }
    }
    Invalidate();
}

// FUNCTION: DK4HD 0x14005f750
BOOL CSprite::IsVisible() {
    return TRUE;
}

// FUNCTION: DK4HD 0x14005f760
BOOL CSprite::Detach() {
    if (m_pManager != NULL) {
        m_pManager->Remove(this);
        m_pManager = NULL;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14005f7d0
BOOL CSpriteManager::Remove(CSprite* pSprite) {
    return CSimpleList::Remove(pSprite);
}

// FUNCTION: DK4HD 0x14005f820
void CFlatSimpleSprite::Invalidate() {
    g_DisplayManager.AddRect(m_rcDest);
}

// FUNCTION: DK4HD 0x14005f870
void CSolidSprite::Invalidate() {
    if (m_rcBound.left < m_rcBound.right && m_rcBound.top < m_rcBound.bottom) {
        g_DisplayManager.AddRect(m_rcBound);
    }
}

// FUNCTION: DK4HD 0x14005f8f0
void CSprite::SetVisible(BOOL bVisible) {
    if (IsAttached() && m_bVisible != bVisible) {
        Invalidate();
    }
    m_bVisible = bVisible;
}

// FUNCTION: DK4HD 0x14005f970
void CSpriteManager::ReattachAll() {
    CSprite* pSprite = (CSprite*)GetTail();
    while (pSprite != NULL) {
        CSprite* pPrev = (CSprite*)GetPrev(pSprite);
        pSprite->Detach();
        pSprite->Attach(pSprite->GetPriority());
        pSprite = pPrev;
    }
}
