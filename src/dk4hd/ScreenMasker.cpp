#include "Base/UiLayout.h"

#include "ScreenMasker.h"
#include "dk4_globals.h"

struct SSpriteScreenState {
    SSpriteScreenState(BOOL bForceFull, BOOL bFillBg, DWORD dwBgColor); // 0x140043c40
    virtual ~SSpriteScreenState();                                      // 0x140043f40
    BOOL m_bForceFullUpdate;
    BOOL m_bFillBg;
    DWORD m_dwBgColor;
};
static_assert(sizeof(SSpriteScreenState) == 0x18, "SSpriteScreenState size");

class CUpdateRectList {
public:
    void SetFullUpdate(); // 0x140046970
};

class CDisplayManager {
public:
    BOOL CopyScreenToSurface(CSurfaceBase* pDst, BOOL bPrimary, const RECT* pRcSrc); // 0x140045960
    BOOL PushSpriteScreen(const SSpriteScreenState* pState);                         // 0x1400454a0
    void PopSpriteScreen();                                                          // 0x140044bf0
    void Update();                                                                   // 0x1400469f0
    CRect GetPrimaryRect();                                                          // 0x140035770
    CSize GetPrimarySize();                                                          // 0x140092900
};
extern CDisplayManager g_DisplayManager; // 0x1442967d0

class CViewManager {
public:
    DWORD GetTick();                         // 0x1400d6330
    DWORD GetElapsedTime(DWORD dwStart);     // 0x1401ee2a0
    BOOL PumpMessage();                      // 0x14029f160
};

class CDk4Game {
public:
    BOOL IsRunning() const;                  // 0x1400a8ba0
};

class CDk4Mouse {
public:
    void* GetMouseTexture();                 // 0x14003e810
};

extern void CSurfaceBase_SetAlpha(CSurfaceBase* pThis, int nAlpha);                                                           // 0x140036d60
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);                                        // 0x140034dc0
extern long BltSurfaceEx(void* pDst, const RECT* pDstRc, void* pSrc, const RECT* pSrcRc, DWORD dwFlags, const DWORD* pEx, int a7, int nAlpha, int a9); // 0x140060280
extern unsigned int MinUInt(unsigned int a, unsigned int b);                                                                  // 0x140106070

#define CSurfaceBase_GetTexture(p) (reinterpret_cast<CDk4Mouse*>(p)->GetMouseTexture())
#define CSurfaceBase_FillColor(s, r, c) CSurface_FillRectColor(static_cast<CSurface*>(s), (r), (c))
#define BltTexture(a, b, c, d, e, f, g, h, i) BltSurfaceEx((a), (b), (c), (d), (e), reinterpret_cast<const DWORD*>(f), (g), (h), (i))
#define CDisplayManager_CaptureScreen(d, s, p, r) ((d)->CopyScreenToSurface((s), (p), (r)))
#define CDisplayManager_PushScreenState(d, st) ((d)->PushSpriteScreen(st))
#define CDisplayManager_PopScreenState(d) ((d)->PopSpriteScreen())
#define CUpdateRectList_Clear(u) ((u)->SetFullUpdate())
#define CDisplayManager_Update(d) ((d)->Update())
#define CViewManager_GetTime(v) ((v)->GetTick())
#define CViewManager_GetElapsedTime(v, t) ((v)->GetElapsedTime(t))
#define CViewManager_Update(v) ((v)->PumpMessage())
#define CDk4Game_IsRunning(g) (reinterpret_cast<const CDk4Game*>(g)->IsRunning())
#define MaxInt(a, b) ((int)MinUInt((unsigned int)(a), (unsigned int)(b)))

// FUNCTION: DK4HD 0x140246550
CScreenMasker::CScreenMasker(DWORD dwColor) {
    m_bMasked = FALSE;
    m_dwColor = dwColor;
    m_pSprite = NULL;
}

// FUNCTION: DK4HD 0x1402465b0
CSimpleScreenMasker::CSimpleScreenMasker(BOOL bBlack, int nFrames)
    : CScreenMasker(bBlack ? 0x000000 : 0xFFFFFF) {
    m_nFrames = nFrames;
    m_bBlack = bBlack;
}

// FUNCTION: DK4HD 0x140246650
CScreenMasker::~CScreenMasker() {
    ReleaseSurface();
}

// FUNCTION: DK4HD 0x1402466b0
CSimpleScreenMasker::~CSimpleScreenMasker() {
}

// FUNCTION: DK4HD 0x1402467e0
void CScreenMasker::Unmask(void* pSrcTexture) {
    if (m_bMasked) {
        m_bMasked = FALSE;
        m_pSprite->Detach();
        if (pSrcTexture) {
            BltTexture(CSurfaceBase_GetTexture(m_pSprite), NULL, pSrcTexture, NULL, 0x1000000, NULL, 0, 0xFF, 0);
        } else {
            CDisplayManager_CaptureScreen(&g_DisplayManager, m_pSprite, 0, NULL);
        }
        CSurfaceBase_SetAlpha(m_pSprite, 0);
        SSpriteScreenState sScreenState(0, 1, m_dwColor);
        CDisplayManager_PushScreenState(&g_DisplayManager, &sScreenState);
        CRect rcScreen = g_DisplayManager.GetPrimaryRect();
        m_pSprite->Attach(rcScreen, -3, NULL);
        FadeIn();
        m_pSprite->Detach();
        CDisplayManager_PopScreenState(&g_DisplayManager);
        ReleaseSurface();
        CUpdateRectList_Clear(reinterpret_cast<CUpdateRectList*>(reinterpret_cast<char*>(&g_DisplayManager) + 0x78));
        CDisplayManager_Update(&g_DisplayManager);
    }
}

// FUNCTION: DK4HD 0x140246b20
BOOL CScreenMasker::CreateSurface() {
    m_pSprite = new CSurfaceSprite();
    m_pSprite->Create(&static_cast<const CSize&>(g_DisplayManager.GetPrimarySize()));
    return TRUE;
}

// FUNCTION: DK4HD 0x140246c20
void CScreenMasker::ReleaseSurface() {
    if (m_pSprite) {
        m_pSprite->Detach();
        m_pSprite->Release();
        delete m_pSprite;
        m_pSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x140246d30
BOOL CScreenMasker::Mask() {
    if (!m_bMasked) {
        m_bMasked = TRUE;
        CreateSurface();
        CDisplayManager_CaptureScreen(&g_DisplayManager, m_pSprite, 1, NULL);
        SSpriteScreenState sScreenState(0, 1, m_dwColor);
        CDisplayManager_PushScreenState(&g_DisplayManager, &sScreenState);
        CRect rcScreen = g_DisplayManager.GetPrimaryRect();
        m_pSprite->Attach(rcScreen, -3, NULL);
        FadeOut();
        m_pSprite->Detach();
        CDisplayManager_PopScreenState(&g_DisplayManager);
        CSurfaceBase_FillColor(m_pSprite, NULL, m_dwColor);
        CSurfaceBase_SetAlpha(m_pSprite, 0xFF);
        m_pSprite->Attach(rcScreen, -3, NULL);
        CUpdateRectList_Clear(reinterpret_cast<CUpdateRectList*>(reinterpret_cast<char*>(&g_DisplayManager) + 0x78));
        CDisplayManager_Update(&g_DisplayManager);
        return TRUE;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140247050
void CScreenMasker::FadeIn() {
}

// FUNCTION: DK4HD 0x140247060
void CSimpleScreenMasker::FadeIn() {
    if (m_nFrames > 1) {
        DWORD dwTotalTime = m_nFrames * 33;
        DWORD dwStartTime = CViewManager_GetTime(&g_ViewManager);
        for (int i = 1; i < m_nFrames && CDk4Game_IsRunning(&g_Dk4Game); ++i) {
            DWORD dwElapsed = CViewManager_GetElapsedTime(&g_ViewManager, dwStartTime);
            if (dwTotalTime < dwElapsed) {
                break;
            }
            int nAlpha = MaxInt((i * 255) / m_nFrames, (dwElapsed * 255) / dwTotalTime);
            CSurfaceBase_SetAlpha(m_pSprite, nAlpha);
            m_pSprite->Invalidate();
            CViewManager_Update(&g_ViewManager);
        }
    }
}

// FUNCTION: DK4HD 0x140247210
void CScreenMasker::FadeOut() {
}

// FUNCTION: DK4HD 0x140247220
void CSimpleScreenMasker::FadeOut() {
    if (m_nFrames > 1) {
        DWORD dwTotalTime = m_nFrames * 33;
        DWORD dwStartTime = CViewManager_GetTime(&g_ViewManager);
        for (int i = 1; i < m_nFrames && CDk4Game_IsRunning(&g_Dk4Game); ++i) {
            DWORD dwElapsed = CViewManager_GetElapsedTime(&g_ViewManager, dwStartTime);
            if (dwTotalTime < dwElapsed) {
                break;
            }
            int nAlpha = 255 - MaxInt((i * 255) / m_nFrames, (dwElapsed * 255) / dwTotalTime);
            CSurfaceBase_SetAlpha(m_pSprite, nAlpha);
            m_pSprite->Invalidate();
            CViewManager_Update(&g_ViewManager);
        }
    }
}
