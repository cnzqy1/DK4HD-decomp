#include "ScreenEffect.h"
#include "dk4_globals.h"

// GLOBAL: DK4HD 0x14429f040
CScreenEffect g_ScreenEffect;

static const POINT c_ptZero = { 0, 0 };
static const SIZE c_sizeNumber = { 24, 24 };

extern SIZE GetRectSize(const RECT& rc);                                                         // 0x140035c20
extern RECT MakeRectSize(const POINT& pt, const POINT& sz);                                      // 0x1400308a0
extern POINT ScalePoint(POINT pt, BOOL bScale);                                                  // 0x14002efa0
extern int ScaleInt(int nVal, BOOL bScale);                                                      // 0x140035190
extern BOOL CSurface_FillRectColor(CSurface* pThis, const RECT* pRect, DWORD dwColor);           // 0x140034dc0
extern BOOL CSurface_DrawBoxColor(CSurface* pThis, const RECT* pRect, DWORD dwColor, int nWidth);// 0x140034d40
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pThis, const POINT* pPt, int nFallback); // 0x140036de0

// FUNCTION: DK4HD 0x140206130
CSelectSurfaceSprite::EColorPhase& operator++(CSelectSurfaceSprite::EColorPhase& rPhase) {
    rPhase = static_cast<CSelectSurfaceSprite::EColorPhase>(rPhase + 1);
    return rPhase;
}

// FUNCTION: DK4HD 0x140205bd0
CScreenEffect::CScreenEffect()
    : m_SimpleMasker(TRUE, 25) {
    m_pCurMasker = NULL;
    m_pCaptionSprite = NULL;
    m_pMainBox = NULL;
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 3; ++j) {
            m_apInfoBox[i][j] = NULL;
        }
    }
    for (int i = 0; i < 2; ++i) {
        m_apNumberSurf[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x140205dd0
CSelectSurfaceSprite::CSelectSurfaceSprite() {
    m_byR = 0xFF;
    m_byG = 0;
    m_byB = 0;
    m_ePhase = PHASE_0;
    m_nFrameWidth = 2;
    m_nStep = 0;
}

// FUNCTION: DK4HD 0x140205f60
CScreenEffect::~CScreenEffect() {
    Release();
}

// FUNCTION: DK4HD 0x140206070
CSelectSurfaceSprite::~CSelectSurfaceSprite() {
}

// FUNCTION: DK4HD 0x1402062b0
void CScreenEffect::Unmask(void* pSrcTexture) {
    if (m_pCurMasker) {
        m_pCurMasker->Unmask(pSrcTexture);
        m_pCurMasker = NULL;
    }
}

// FUNCTION: DK4HD 0x140206330
BOOL CScreenEffect::Create() {
    m_Balloon.Create();
    m_MesBalloon.Create();
    m_SmokeManager.Create();
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 3; ++j) {
            m_apInfoBox[i][j] = new CSurface();
            m_apInfoBox[i][j]->LoadFromFile("InfoBox.dk4", i * 3 + j + 2, 0, 0);
        }
    }
    m_pMainBox = new CSurface();
    m_pMainBox->LoadFromFile("mainbox.dk4", 3, 0, 0);
    CSurfaceBase_SetColorKeyPoint(m_pMainBox, &c_ptZero, -1);
    for (int i = 0; i < 2; ++i) {
        m_apNumberSurf[i] = new CSurface();
        m_apNumberSurf[i]->LoadFromFile("ScEffect.dk4", i, 0, 0);
        CSurfaceBase_SetColorKeyPoint(m_apNumberSurf[i], &c_ptZero, -1);
    }
    m_pCaptionSprite = new CCaptionSurfaceSprite();
    m_pCaptionSprite->Create();
    return TRUE;
}

// FUNCTION: DK4HD 0x140206790
BOOL CSelectSurfaceSprite::Create(const RECT& rc, int nPriority) {
    CSurface::Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(rc))));
    CSurface_FillRectColor(this, NULL, 0xFF00FF);
    CSurfaceBase_SetColorKeyPoint(this, &c_ptZero, -1);
    Attach(rc, nPriority, NULL);
    return TRUE;
}

// FUNCTION: DK4HD 0x140206870
void CScreenEffect::Release() {
    if (m_pCaptionSprite) {
        m_pCaptionSprite->Detach();
        m_pCaptionSprite->Release();
        delete m_pCaptionSprite;
        m_pCaptionSprite = NULL;
    }
    for (int i = 0; i < 2; ++i) {
        if (m_apNumberSurf[i]) {
            m_apNumberSurf[i]->Release();
            delete m_apNumberSurf[i];
            m_apNumberSurf[i] = NULL;
        }
    }
    if (m_pMainBox) {
        m_pMainBox->Release();
        delete m_pMainBox;
        m_pMainBox = NULL;
    }
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (m_apInfoBox[i][j]) {
                m_apInfoBox[i][j]->Release();
                delete m_apInfoBox[i][j];
                m_apInfoBox[i][j] = NULL;
            }
        }
    }
    m_Marker0.Release();
    m_Marker1.Release();
    m_Marker2.Release();
    m_SmokeManager.Release();
    m_Balloon.Release();
    m_MesBalloon.Release();
    Unmask(NULL);
    m_SimpleMasker.ReleaseSurface();
}

// FUNCTION: DK4HD 0x140206e10
void CSelectSurfaceSprite::Release() {
    CSurface::Release();
    Detach();
}

// FUNCTION: DK4HD 0x140206e80
BOOL CScreenEffect::DrawNumber(CSurface* pDst, const char* pszNum, int nFontIdx, const POINT* pPos) {
    POINT pos;
    pos.x = 0;
    pos.y = 0;
    if (pPos) {
        pos = *pPos;
    }
    CSurface* pNumSurf = m_apNumberSurf[nFontIdx];
    SIZE size = c_sizeNumber;
    const char* p = pszNum;
    while (*p) {
        if (*p >= '0' && *p <= '9') {
            int nDigit = *p - '0';
            RECT rcSrc;
            rcSrc.left = 0;
            rcSrc.top = nDigit * size.cy;
            rcSrc.right = size.cx;
            rcSrc.bottom = (nDigit + 1) * size.cy;
            RECT rcDst = MakeRectSize(pos, ScalePoint(*reinterpret_cast<const POINT*>(&size), 1));
            pDst->CopyFrom(pNumSurf, &rcDst, &rcSrc);
        }
        pos.x += ScaleInt(size.cx, 1);
        p++;
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140207100
void CScreenEffect::FadeIn(BOOL bBlack, int nFrames, void* pSrcTexture) {
    m_SimpleMasker.SetBlack(bBlack);
    if (nFrames >= 0) {
        m_SimpleMasker.SetFrames(nFrames);
    }
    Unmask(pSrcTexture);
}

// FUNCTION: DK4HD 0x1402071a0
void CScreenEffect::FadeOut(BOOL bBlack, int nFrames) {
    m_SimpleMasker.SetBlack(bBlack);
    if (nFrames >= 0) {
        m_SimpleMasker.SetFrames(nFrames);
    }
    Mask(&m_SimpleMasker);
}

// FUNCTION: DK4HD 0x140207250
void CSelectSurfaceSprite::Update() {
    if (++m_nStep > 10) {
        m_nStep = 0;
        if (++m_ePhase >= PHASE_COUNT) {
            m_ePhase = PHASE_0;
        }
    }
    uint8_t byVal = static_cast<uint8_t>(m_nStep * 255 / 10);
    switch (m_ePhase) {
    case PHASE_0:
        m_byB = byVal;
        if (m_byB == 0xFF) {
            m_byB = 0xF7;
        }
        break;
    case PHASE_1:
        if (m_nStep == 1) {
            m_byB = 0xFF;
        }
        m_byR = static_cast<uint8_t>(255 - byVal);
        break;
    case PHASE_2:
        m_byG = byVal;
        break;
    case PHASE_3:
        m_byB = static_cast<uint8_t>(255 - byVal);
        break;
    case PHASE_4:
        m_byR = byVal;
        break;
    case PHASE_5:
        m_byG = static_cast<uint8_t>(255 - byVal);
        break;
    }
    CSurface_DrawBoxColor(this, NULL, RGB(m_byR, m_byG, m_byB), m_nFrameWidth);
    Invalidate();
}

// FUNCTION: DK4HD 0x1402074c0
void CScreenEffect::Mask(CScreenMasker* pMasker) {
    Unmask(NULL);
    if (pMasker) {
        m_pCurMasker = pMasker;
        m_pCurMasker->Mask();
    }
}

// FUNCTION: DK4HD 0x140207540
void CScreenEffect::FlashMask(CScreenMasker* pMasker) {
    Mask(pMasker);
    Unmask(NULL);
}
