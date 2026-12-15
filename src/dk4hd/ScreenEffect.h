#pragma once

#include "Base/SurfaceSprite.h"
#include "CaptionSurfaceSprite.h"
#include "ScreenMasker.h"

class CObject;

// Forward-sized Base/Balloon.cpp subobjects embedded in CScreenEffect
class CBalloon : public CModelFlatSprite {
public:
    CBalloon();                // 0x140033930
    virtual ~CBalloon();       // 0x140033cf0
    virtual CSurfaceBase* GetSurface();
    void Create();             // 0x1400343e0
    void Release();            // 0x140034990
    void Hide();               // 0x140035cc0
    BOOL IsShowing();          // 0x140036010
    void Show(const char* pszText, const POINT& ptPos, int nDir, DWORD dwColor, int nPriority, const RECT* pRcArea); // 0x140036f30
    void Show(CObject* pObj, const POINT& ptPos, int nDir, DWORD dwColor, int nPriority, const RECT* pRcArea);  // 0x1400373d0
    int Suspend();             // 0x140039910
    int Resume();              // 0x140039980
    POINT GetPos() const;      // 0x140211020 (SeaAreaMap.cpp)

    uint8_t pad_50[0x18];      // +0x50..+0x67
};
static_assert(sizeof(CBalloon) == 0x68, "CBalloon size");

class CMesBalloon : public CModelFlatSprite {
public:
    CMesBalloon();             // 0x140033a40
    virtual ~CMesBalloon();    // 0x140033d90
    virtual CSurfaceBase* GetSurface();
    void Create();             // 0x1400345a0
    void Release();            // 0x140034a60
    void Hide();               // 0x140035df0
    void Show(const char* pszText, const RECT& rcTarget, int nDir, DWORD dwColor, const RECT* pRcArea, int nPriority); // 0x140038350

    uint8_t pad_50[0x18];      // +0x50..+0x67
};
static_assert(sizeof(CMesBalloon) == 0x68, "CMesBalloon size");

class CView;

class CIndicateMarker : public CModelFlatSprite {
public:
    CIndicateMarker();         // 0x1400339b0
    virtual ~CIndicateMarker();// 0x140033d40
    virtual CSurfaceBase* GetSurface();
    void Release();            // 0x140035d00
    void Move(const POINT& ptPos); // 0x140036310
    void Show(const RECT& rcRect, DWORD dwColor, void* pOwner, int nPriority); // 0x140037470
    void ShowType(const RECT& rcRect, int nType, void* pOwner, int nPriority); // 0x1400382c0
    void Show(const RECT& rc, int nType, CView* pOwner, int nPriority); // legacy alias
    void MovePos(const POINT& pos); // legacy alias
    BOOL IsOwner(const CView* pOwner); // 0x14029b3b0

    uint8_t pad_50[0x08];      // +0x50..+0x57
    CView* m_pOwner;           // +0x58
    uint8_t pad_60[0x20];      // +0x60..+0x7F
};
static_assert(sizeof(CIndicateMarker) == 0x80, "CIndicateMarker size");
static_assert(offsetof(CIndicateMarker, m_pOwner) == 0x58, "CIndicateMarker::m_pOwner");

class CSmokeManager {
public:
    CSmokeManager();           // 0x140033ad0
    virtual ~CSmokeManager();  // 0x140033de0
    BOOL Create();             // 0x140034830
    void Release();            // 0x140034bc0
    void Add(const char* pszText, const POINT& ptPos, int nLife, int nPriority); // 0x140034250

    uint8_t pad_08[0x408];     // +0x08..+0x40F
};
static_assert(sizeof(CSmokeManager) == 0x410, "CSmokeManager size");

class CSelectSurfaceSprite : public CSurfaceSprite {
public:
    enum EColorPhase {
        PHASE_0 = 0,
        PHASE_1 = 1,
        PHASE_2 = 2,
        PHASE_3 = 3,
        PHASE_4 = 4,
        PHASE_5 = 5,
        PHASE_COUNT = 6,
    };

    CSelectSurfaceSprite();
    virtual ~CSelectSurfaceSprite();
    virtual void Release();
    virtual void Update();

    BOOL Create(const RECT& rc, int nPriority);

    uint8_t m_byR;             // +0x98
    uint8_t m_byG;             // +0x99
    uint8_t m_byB;             // +0x9A
    EColorPhase m_ePhase;      // +0x9C
    int m_nFrameWidth;         // +0xA0
    int m_nStep;               // +0xA4
};
static_assert(sizeof(CSelectSurfaceSprite) == 0x100, "CSelectSurfaceSprite size");

class CScreenEffect {
public:
    CScreenEffect();
    virtual ~CScreenEffect();

    void Unmask(void* pSrcTexture = NULL);
    BOOL Create();
    void Release();
    BOOL DrawNumber(CSurface* pDst, const char* pszNum, int nFontIdx, const POINT* pPos);
    void FadeIn(BOOL bBlack, int nFrames, void* pSrcTexture);
    void FadeOut(BOOL bBlack, int nFrames);
    void Mask(CScreenMasker* pMasker);
    void FlashMask(CScreenMasker* pMasker);
    CBalloon* GetBalloon();                                   // 0x14002f9d0
    CSurface* GetInfoBox(int nType, int nPart);               // 0x140250c60 (SurfaceSpriteView.cpp)
    CSurface* GetWaitAnimeSurface();                          // 0x1401463f0 (Message.cpp)

    CIndicateMarker* GetOverMarker() { return &m_Marker0; }   // 0x14013ce40
    CIndicateMarker* GetFocusMarker() { return &m_Marker1; }  // 0x1400928a0
    CIndicateMarker* GetSelectMarker() { return &m_Marker2; } // 0x14007d5d0

    CBalloon m_Balloon;                         // +0x008
    CMesBalloon m_MesBalloon;                   // +0x070
    CIndicateMarker m_Marker0;                  // +0x0D8
    CIndicateMarker m_Marker1;                  // +0x158
    CIndicateMarker m_Marker2;                  // +0x1D8
    CSmokeManager m_SmokeManager;               // +0x258
    CSimpleScreenMasker m_SimpleMasker;         // +0x668
    CScreenMasker* m_pCurMasker;                // +0x688
    CCaptionSurfaceSprite* m_pCaptionSprite;    // +0x690
    CSurface* m_apInfoBox[5][3];                // +0x698
    CSurface* m_pMainBox;                       // +0x710
    CSurface* m_apNumberSurf[2];                // +0x718
};
static_assert(sizeof(CScreenEffect) == 0x728, "CScreenEffect size");
static_assert(offsetof(CScreenEffect, m_SmokeManager) == 0x258, "CScreenEffect::m_SmokeManager");
static_assert(offsetof(CScreenEffect, m_SimpleMasker) == 0x668, "CScreenEffect::m_SimpleMasker");
static_assert(offsetof(CScreenEffect, m_apInfoBox) == 0x698, "CScreenEffect::m_apInfoBox");
static_assert(offsetof(CScreenEffect, m_apNumberSurf) == 0x718, "CScreenEffect::m_apNumberSurf");

extern CScreenEffect g_ScreenEffect; // 0x14429f040

inline CIndicateMarker* GetOverMarker() { return g_ScreenEffect.GetOverMarker(); }     // 0x14013ce10
inline CIndicateMarker* GetFocusMarker() { return g_ScreenEffect.GetFocusMarker(); }   // 0x140092870
inline CIndicateMarker* GetSelectMarker() { return g_ScreenEffect.GetSelectMarker(); } // 0x14007d5a0
