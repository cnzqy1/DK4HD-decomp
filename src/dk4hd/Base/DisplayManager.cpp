#include "DisplayManager.h"
#include "Config.h"
#include "Dk4Mouse.h"
#include "InputManager.h"
#include "MainWindow.h"
#include "Texture.h"
#include "TextureSprite.h"

extern CConfig g_Config;                   // 0x144296780
extern CInputManager g_DInputManager;     // 0x1442968f0

class KtDx11VertexBufferWrapper {
public:
    bool Lock(uint32_t startIdx);          // 0x1402f8f10
    void Unlock();                         // 0x1402f9210
    void WriteVertex(float x, float y, float u, float v, uint32_t color, float z); // 0x1402f9440
};
struct KtDx11Device {
    KtDx11VertexBufferWrapper* CreateVertexBufferWrapper(uint32_t stride, uint32_t count, uint32_t usage); // 0x1402e7710
};

static const RECT c_rcZero = { 0, 0, 0, 0 }; // 0x140529590

// GLOBAL: DK4HD 0x1442967d0
CDisplayManager g_DisplayManager;

// FUNCTION: DK4HD 0x1400437a0
CDisplayManager::CDisplayManager() {
    m_pSylphidHead = NULL;
    m_bForceFullUpdate = FALSE;
    m_pCurrentTex = NULL;
    m_bFieldE0 = FALSE;
}

// FUNCTION: DK4HD 0x1400438c0
CRectLink::CRectLink(const RECT& rc) {
    m_rc = rc;
}

// FUNCTION: DK4HD 0x140043970
CSpriteScreen::CSpriteScreen(const SSpriteScreenState& state)
    : m_State(state) {
    m_dwConvertedBgColor = 0;
    m_dwConvertedBgColor = g_DisplayManager.CDDrawManager::ConvertColor(m_State.m_dwBgColor);
}

// FUNCTION: DK4HD 0x140043a50
CSpriteScreenManager::CSpriteScreenManager() {
}

// FUNCTION: DK4HD 0x140043ab0
CSylphid::CSylphid() {
    m_pNext = NULL;
    m_bRegistered = FALSE;
}

// FUNCTION: DK4HD 0x140043b00
CUpdateRectList::CUpdateRectList() {
    m_rcBound = c_rcZero;
    m_bFullUpdate = FALSE;
}

// FUNCTION: DK4HD 0x140043b90
SRenderCmdMesh::SRenderCmdMesh() {
    nType = 5;
}

// FUNCTION: DK4HD 0x140043bb0
SRenderCmdDrawVB::SRenderCmdDrawVB() {
    nType = 4;
}

// FUNCTION: DK4HD 0x140043bd0
SSpriteScreenState::SSpriteScreenState(const SSpriteScreenState& other) {
    m_bForceFullUpdate = other.m_bForceFullUpdate;
    m_bFillBg = other.m_bFillBg;
    m_dwBgColor = other.m_dwBgColor;
}

// FUNCTION: DK4HD 0x140043c40
SSpriteScreenState::SSpriteScreenState(BOOL bForceFull, BOOL bFillBg, DWORD dwBgColor) {
    m_bForceFullUpdate = bForceFull;
    m_bFillBg = bFillBg;
    m_dwBgColor = dwBgColor;
}

// FUNCTION: DK4HD 0x140043cb0
CDisplayManager::~CDisplayManager() {
    Release();
}

// FUNCTION: DK4HD 0x140043d80
CRectLink::~CRectLink() {
}

// FUNCTION: DK4HD 0x140043dd0
CSpriteScreen::~CSpriteScreen() {
}

// FUNCTION: DK4HD 0x140043e60
CSpriteScreenManager::~CSpriteScreenManager() {
}

// FUNCTION: DK4HD 0x140043eb0
CSylphid::~CSylphid() {
}

// FUNCTION: DK4HD 0x140043ed0
CUpdateRectList::~CUpdateRectList() {
    Clear();
}

// FUNCTION: DK4HD 0x140043f40
SSpriteScreenState::~SSpriteScreenState() {
}

// FUNCTION: DK4HD 0x140043fc0
bool operator==(const RECT& a, const RECT& b) {
    return a.left == b.left && a.top == b.top && a.right == b.right && a.bottom == b.bottom;
}

// FUNCTION: DK4HD 0x1400443e0
BOOL CDisplayManager::AddUpdateRect(const RECT& rc) {
    RECT rcRender;
    if (GetClipRect(rc, &rcRender)) {
        return AddRect(rcRender);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1400444a0
BOOL CSpriteScreenManager::Push(CSpriteScreen* pScreen) {
    return CSimpleList::AddHead(pScreen);
}

// FUNCTION: DK4HD 0x140044510
void CDisplayManager::AddSylphid(CSylphid* pSylphid) {
    if (pSylphid != NULL) {
        pSylphid->m_pNext = m_pSylphidHead;
        m_pSylphidHead = pSylphid;
    }
}

// FUNCTION: DK4HD 0x140044560
BOOL CUpdateRectList::AddRect(const RECT& rc) {
    if (IsFullUpdate()) {
        return FALSE;
    } else {
        RECT rcTarget;
        if (IntersectRectEx(&m_rcBound, &rc, &rcTarget)) {
            if (rcTarget == m_rcBound) {
                m_bFullUpdate = TRUE;
                return TRUE;
            }
            BOOL bIncluded = FALSE;
            CRectLink* pLink = (CRectLink*)GetHead();
            while (pLink != NULL) {
                if (IsRectContained(rcTarget, pLink->GetRect())) {
                    bIncluded = TRUE;
                    break;
                }
                CRectLink* pNext = (CRectLink*)GetNext(pLink);
                if (IsRectContained(pLink->GetRect(), rcTarget)) {
                    Remove(pLink);
                    delete pLink;
                }
                pLink = pNext;
            }
            if (!bIncluded) {
                CRectLink* pNew = new CRectLink(rcTarget);
                return Add(pNew);
            }
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140044880
BOOL CDisplayManager::Blt(CSurfaceBase* pSurf, const RECT* pDst, const RECT* pSrc, DWORD dwFlags, void* pEx) {
    HRESULT hr = BltSurfaceEx(m_pBackBuffer, pDst, pSurf->m_pTexture, pSrc, dwFlags, (const DWORD*)pEx, 0, pSurf->GetAlpha(), pSurf->m_nFlag64);
    return (hr == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140044970
void CUpdateRectList::Clear() {
    m_bFullUpdate = FALSE;
    for (;;) {
        CRectLink* pLink = (CRectLink*)GetHead();
        if (pLink != NULL) {
            Remove(pLink);
            delete pLink;
        } else {
            break;
        }
    }
}

// FUNCTION: DK4HD 0x140044a40
BOOL CDisplayManager::Init(int nParam, const SSpriteScreenState* pState) {
    BOOL bRet = CD3DManager::Init(nParam);
    if (bRet) {
        ResetBoundRect(GetPrimaryRect());
        m_pSylphidHead = NULL;
        PushSpriteScreen(pState);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140044b10
void CDisplayManager::Release() {
    ClearTexture();
    m_bFieldE0 = FALSE;
    m_pSylphidHead = NULL;
    while (m_SpriteScreenManager.GetCurrent() != NULL) {
        PopSpriteScreen();
    }
    CUpdateRectList::Clear();
    CD3DManager::Release();
}

// FUNCTION: DK4HD 0x140044bf0
void CDisplayManager::PopSpriteScreen() {
    CSpriteScreen* pCur = m_SpriteScreenManager.GetCurrent();
    m_SpriteScreenManager.Pop();
    delete pCur;
    SetFullUpdate();
}

// FUNCTION: DK4HD 0x140044cc0
BOOL CDisplayManager::DrawMesh(const RECT* pRect, const SMeshDrawParam* pParam) {
    SKtglFloatRect rcfRect;
    rcfRect.left = (float)pRect->left;
    rcfRect.top = (float)pRect->top;
    rcfRect.right = (float)pRect->right;
    rcfRect.bottom = (float)pRect->bottom;
    SRenderCmdMesh* pCmd = new SRenderCmdMesh();
    if (pCmd != NULL) {
        pCmd->pTarget = m_pBackBuffer;
        pCmd->rcViewport = rcfRect;
        pCmd->pSrcTex = m_pCurrentTex;
        pCmd->nPrimCount = pParam->nPrimCount;
        pCmd->mWorld = *(const SKtglMatrix44*)pParam->mWorld;
        pCmd->pVertexShader = pParam->pVertexShader;
        pCmd->pPixelShader = pParam->pPixelShader;
        pCmd->pVB0 = pParam->pVB0;
        pCmd->pVB1 = pParam->pVB1;
        GetRenderQueue()->PushCommand(pCmd);
    } else {
        return FALSE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140044f40
BOOL CDisplayManager::DrawPrimitive(int nPrimType, int nVertType, const SSimpleVertex* pVerts, DWORD dwCount) {
    BOOL bRet = TRUE;
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    if (pCtx != NULL) {
        CKtglVertexBuffer* pVB = reinterpret_cast<CKtglVertexBuffer*>(
            reinterpret_cast<KtDx11Device*>(pCtx)->CreateVertexBufferWrapper(nPrimType, dwCount, 0));
        if ((signed char)reinterpret_cast<KtDx11VertexBufferWrapper*>(pVB)->Lock(0)) {
            SKtglColor c;
            for (DWORD i = 0; i < dwCount; ++i) {
                c.Set(GetRValue(pVerts->color), GetGValue(pVerts->color), GetBValue(pVerts->color), (BYTE)((pVerts->color >> 24) & 0xFF));
                reinterpret_cast<KtDx11VertexBufferWrapper*>(pVB)->WriteVertex(
                    pVerts->x - (float)m_rcViewport.left, pVerts->y - (float)m_rcViewport.top, pVerts->u, pVerts->v, *reinterpret_cast<uint32_t*>(&c), 0.0f);
                pVerts++;
            }
            reinterpret_cast<KtDx11VertexBufferWrapper*>(pVB)->Unlock();
        } else {
            bRet = FALSE;
        }
        SRenderCmdDrawVB* pCmd = new SRenderCmdDrawVB();
        if (pCmd != NULL) {
            pCmd->rcViewport = m_rcViewport;
            pCmd->pTarget = m_pBackBuffer;
            pCmd->pSrcTex = m_pCurrentTex;
            pCmd->pVB = pVB;
            pCmd->nPrimType = nPrimType;
            pCmd->nShaderMode = nVertType;
            pCmd->pVerts = pVerts;
            pCmd->nVertCount = dwCount;
            GetRenderQueue()->PushCommand(pCmd);
        } else {
            bRet = FALSE;
        }
        GetRenderQueue()->AddReleaseSurface((CKtglTexture*)pVB);
    } else {
        bRet = FALSE;
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140045350
BOOL CDisplayManager::FillRect(const RECT* pRect, DWORD dwColor, int nAlpha) {
    HRESULT hr = BltSurfaceEx(m_pBackBuffer, pRect, NULL, NULL, 0x01000400, &dwColor, 0, nAlpha, 0);
    return (hr == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140045420
void CSylphid::Update() {
}

// FUNCTION: DK4HD 0x140045430
void CSylphid::ExecChain() {
    CSylphid* pNext = m_pNext;
    Update();
    if (pNext != NULL) {
        pNext->ExecChain();
    }
}

// FUNCTION: DK4HD 0x1400454a0
BOOL CDisplayManager::PushSpriteScreen(const SSpriteScreenState* pState) {
    SSpriteScreenState sSpriteScreenState(0, 0, 0);
    if (pState != NULL) {
        sSpriteScreenState = *pState;
    }
    CSpriteScreen* pScreen = new CSpriteScreen(sSpriteScreenState);
    m_SpriteScreenManager.Push(pScreen);
    SetFullUpdate();
    return (pScreen != NULL) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140045630
BOOL CUpdateRectList::IntersectUpdateRect(const RECT& rc, RECT* pOut) {
    BOOL bRet = FALSE;
    RECT rcTarget;
    if (IntersectRectEx(&rc, &m_rcBound, &rcTarget)) {
        CRectLink* pLink = (CRectLink*)GetHead();
        while (pLink != NULL) {
            RECT rcConjunction;
            if (IntersectRectEx(&rcTarget, &pLink->GetRect(), &rcConjunction)) {
                if (bRet) {
                    *pOut = *pOut | rcConjunction;
                } else {
                    *pOut = rcConjunction;
                    bRet = TRUE;
                }
                if (*pOut == rcTarget) {
                    break;
                }
            }
            pLink = (CRectLink*)GetNext(pLink);
        }
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140045850
DWORD CSpriteScreen::GetBgColor() {
    return m_dwConvertedBgColor;
}

// FUNCTION: DK4HD 0x140045870
POINT CDInputManager::GetMousePos() {
    return m_ptMousePos;
}

// FUNCTION: DK4HD 0x1400458c0
RECT CRectLink::GetRect() const {
    return m_rc;
}

// FUNCTION: DK4HD 0x140045900
BOOL CDisplayManager::IntersectClipRect(const RECT& rcIn, RECT* pOut) {
    return GetClipRect(rcIn, pOut);
}

// FUNCTION: DK4HD 0x140045960
BOOL CDisplayManager::CopyScreenToSurface(CSurfaceBase* pDst, BOOL bPrimary, const RECT* pRcSrc) {
    void* pSrcTex = bPrimary ? m_pPrimarySurface : m_pBackBuffer;
    CRect rcCopySrc = GetPrimaryRect();
    if (pRcSrc != NULL) {
        *(RECT*)&rcCopySrc = *pRcSrc;
    }
    CRect rcPrimary = GetPrimaryRect();
    RECT rcScreen = rcPrimary;
    if (IsFullscreenMode() || !bPrimary) {
        rcScreen = rcCopySrc;
    } else if (pRcSrc != NULL) {
        CalcClippedSubRect(GetPrimaryRect(), *pRcSrc, rcPrimary, &rcScreen);
    }
    HRESULT hr = BltSurfaceEx(pDst->m_pTexture, NULL, pSrcTex, &rcScreen, 0x01000000, NULL, 0, 0xFF, 0);
    return (hr == 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140045bf0
CSpriteScreen* CSpriteScreenManager::GetCurrent() {
    CSimpleLink* pLink = GetHead();
    return static_cast<CSpriteScreen*>(pLink);
}

// FUNCTION: DK4HD 0x140045c60
const CSpriteScreen* CSpriteScreenManager::GetCurrent() const {
    CSimpleLink* pLink = GetHead();
    return static_cast<const CSpriteScreen*>(pLink);
}

// FUNCTION: DK4HD 0x140045cd0
const SSpriteScreenState* CSpriteScreen::GetState() const {
    return &m_State;
}

// FUNCTION: DK4HD 0x140045d10
BOOL CUpdateRectList::GetClipRect(const RECT& rc, RECT* pOut) {
    if (IsFullUpdate()) {
        return IntersectRectEx(&rc, &m_rcBound, pOut);
    } else {
        return IntersectUpdateRect(rc, pOut);
    }
}

// FUNCTION: DK4HD 0x140045da0
void CSylphid::Register() {
    m_bRegistered = TRUE;
    g_DisplayManager.AddSylphid(this);
}

// FUNCTION: DK4HD 0x140045e00
BOOL IsRectContained(const RECT& rcInner, const RECT& rcOuter) {
    return rcOuter.left <= rcInner.left &&
           rcInner.right <= rcOuter.right &&
           rcOuter.top <= rcInner.top &&
           rcInner.bottom <= rcOuter.bottom;
}

// FUNCTION: DK4HD 0x140045eb0
BOOL CUpdateRectList::IsFullUpdate() {
    return IsForceFullUpdate() || m_bFullUpdate;
}

// FUNCTION: DK4HD 0x140045f20
BOOL CDisplayManager::IsForceFullUpdate() const {
    if (m_bForceFullUpdate) {
        return TRUE;
    }
    const CSpriteScreen* pCur = m_SpriteScreenManager.GetCurrent();
    if (pCur != NULL) {
        return pCur->GetState()->m_bForceFullUpdate;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140045fb0
BOOL CUpdateRectList::IsForceFullUpdate() const {
    return FALSE;
}

// FUNCTION: DK4HD 0x140045fc0
BOOL CSpriteScreenManager::Pop() {
    CSpriteScreen* pCur = GetCurrent();
    BOOL bRet = CSimpleList::Remove(pCur);
    CSpriteScreen* pNext = GetCurrent();
    if (pNext != NULL) {
        pCur->ReattachAll();
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140046070
void CDisplayManager::RemoveSylphid(CSylphid* pSylphid) {
    if (m_pSylphidHead != NULL) {
        if (pSylphid != NULL && m_pSylphidHead == pSylphid) {
            m_pSylphidHead = pSylphid->m_pNext;
            pSylphid->m_pNext = NULL;
        } else {
            CSylphid* pCur = m_pSylphidHead;
            while (pCur != NULL) {
                if (pSylphid != NULL && pCur->m_pNext == pSylphid) {
                    pCur->m_pNext = pSylphid->m_pNext;
                    pSylphid->m_pNext = NULL;
                    break;
                }
                pCur = pCur->m_pNext;
            }
        }
    }
}

// FUNCTION: DK4HD 0x140046180
void CDisplayManager::Render() {
    CSpriteScreen* pScreen = m_SpriteScreenManager.GetCurrent();
    if (pScreen != NULL) {
        pScreen->Update();
    }
    if (!IsFullUpdate()) {
        if (pScreen != NULL) {
            pScreen->CheckUpdateBackward(this);
        }
        if (pScreen != NULL && pScreen->GetState()->m_bFillBg) {
            RECT rcDest;
            if (IntersectClipRect(GetPrimaryRect(), &rcDest)) {
                FillRect(&rcDest, pScreen->GetBgColor(), 0xFF);
                AddUpdateRect(rcDest);
            }
        }
        if (pScreen != NULL) {
            pScreen->CheckUpdateForward(this);
        }
    } else {
        if (pScreen != NULL && pScreen->GetState()->m_bFillBg) {
            FillRect(NULL, pScreen->GetBgColor(), 0xFF);
        }
    }
    if (pScreen != NULL) {
        pScreen->Draw(this);
    }
    CUpdateRectList::Clear();
}

// FUNCTION: DK4HD 0x140046520
void CUpdateRectList::ResetBoundRect(const RECT& rc) {
    m_rcBound = rc;
    Clear();
}

// FUNCTION: DK4HD 0x140046580
void CDisplayManager::ClearTexture() {
    CKtglContext* pCtx = (CKtglContext*)GetKtglContext(0);
    if (pCtx != NULL) {
        pCtx->SetTextureStage0(0, NULL);
        m_pCurrentTex = NULL;
    }
}

// FUNCTION: DK4HD 0x1400465f0
void CDisplayManager::SetForceFullUpdate(BOOL bForce) {
    if (m_bForceFullUpdate != bForce) {
        SetFullUpdate();
        m_bForceFullUpdate = bForce;
    }
}

// FUNCTION: DK4HD 0x140046660
void CDisplayManager::OnActivate(BOOL bActive) {
    SetFullUpdate();
    CDDrawManager::OnActivate(bActive);
}

// FUNCTION: DK4HD 0x1400466c0
SKtglColor& SKtglColor::Set(uint8_t nr, uint8_t ng, uint8_t nb, uint8_t na) {
    r = nr;
    g = ng;
    b = nb;
    a = na;
    return *this;
}

// FUNCTION: DK4HD 0x140046730
BOOL CDisplayManager::SetClipRect(const RECT* pRect) {
    return SetViewport(pRect);
}

// FUNCTION: DK4HD 0x140046790
BOOL CDisplayManager::SetRenderState(int nState) {
    return TRUE;
}

// FUNCTION: DK4HD 0x1400467b0
void CDisplayManager::SetTexture(CTexture* pTex, BOOL bColorKey) {
    if (m_pCurrentTex != NULL) {
        ClearTexture();
    }
    if (pTex != NULL) {
        if (pTex->IsLost()) {
            pTex->Restore();
        }
        CKtglTexture* pKtTex = (CKtglTexture*)pTex->GetTexture();
        if (pKtTex != NULL) {
            m_pCurrentTex = pKtTex;
        }
    }
}

// FUNCTION: DK4HD 0x140046880
void CDisplayManager::OnDisplayModeChange(BOOL bFlag) {
    if (bFlag) {
        InvalidateRect(g_MainWindow.GetHwnd(), NULL, FALSE);
    } else {
        SetFullUpdate();
    }
    CDDrawManager::OnDisplayModeChange(bFlag);
}

// FUNCTION: DK4HD 0x140046910
void CKtglContext::SetTextureStage0(int nStage, CKtglTexture* pTex) {
    SetTextureStage(4, nStage, (CKtglTexResource*)pTex);
}

// FUNCTION: DK4HD 0x140046970
void CUpdateRectList::SetFullUpdate() {
    m_bFullUpdate = TRUE;
}

// FUNCTION: DK4HD 0x140046990
void CSylphid::Unregister() {
    g_DisplayManager.RemoveSylphid(this);
    m_bRegistered = FALSE;
}

// FUNCTION: DK4HD 0x1400469f0
void CDisplayManager::Update() {
    if (IsReady()) {
        if (g_Config.m_nCursorMode == 1) {
        } else {
            m_pMouse->SetPos(&g_DInputManager.GetMousePos());
        }
        if (m_pSylphidHead != NULL) {
            m_pSylphidHead->ExecChain();
        }
        Render();
        if (!Flip()) {
            SetFullUpdate();
        }
    }
}
