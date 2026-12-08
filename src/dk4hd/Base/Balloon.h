#pragma once

#include "SurfaceSprite.h"

class CFont;

enum ESmoke {
    SMOKE_0 = 0,
    SMOKE_MAX = 8,
    SMOKE_NONE = 9,
};

enum EBarmaid {
    BARMAID_0 = 0,
    BARMAID_MAX = 21,
};

struct SBarmaid {
    uint8_t m_byPerson;
    uint8_t m_byTown;
    uint8_t m_byItem;
};
static_assert(sizeof(SBarmaid) == 3, "SBarmaid size");

class CObject {
public:
    virtual ~CObject() {}
    virtual void vfunc_08() {}
    virtual const char* GetName() = 0; // slot 2 (+0x10)
};

struct SSmokeData {
    BOOL Set(const char* pszText, const POINT& ptPos, int nLife, int nPriority); // 0x140036e60
    SIZE GetTextSize() const;                                                    // 0x140035b70
    SIZE GetBalloonSize() const;                                                 // 0x140035a20

    char m_szText[44];  // +0x00..+0x2B
    POINT m_ptPos;      // +0x2C..+0x33
    int m_nLife;        // +0x34..+0x37
    int m_nPriority;    // +0x38..+0x3B
};
static_assert(sizeof(SSmokeData) == 0x3C, "SSmokeData size");

class CBalloon : public CModelFlatSprite {
public:
    CBalloon();                          // 0x140033930
    virtual ~CBalloon();                 // 0x140033cf0
    virtual CSurfaceBase* GetSurface();  // 0x140035af0

    void Create();                       // 0x1400343e0
    void Release();                      // 0x140034990
    void Hide();                         // 0x140035cc0
    BOOL IsShowing();                    // 0x140036010
    void Show(const char* pszText, const POINT& ptPos, int nDir, DWORD dwColor, int nPriority, const RECT* pRcArea);     // 0x140036f30
    void Show(CObject* pObj, const POINT& ptPos, int nDir, DWORD dwColor, int nPriority, const RECT* pRcArea);        // 0x1400373d0
    RECT CalcDestRect(const POINT& ptBase, int nDir, const SIZE& sizeBalloon, const RECT& rcArea);                         // 0x140035840
    int Suspend();                       // 0x140039910
    int Resume();                        // 0x140039980

    CSurface* m_pSurface; // +0x50
    int m_nHideCount;     // +0x58
    POINT m_ptPos;        // +0x5C
};
static_assert(sizeof(CBalloon) == 0x68, "CBalloon size");
static_assert(offsetof(CBalloon, m_pSurface) == 0x50, "CBalloon::m_pSurface");
static_assert(offsetof(CBalloon, m_nHideCount) == 0x58, "CBalloon::m_nHideCount");
static_assert(offsetof(CBalloon, m_ptPos) == 0x5C, "CBalloon::m_ptPos");

class CMesBalloon : public CModelFlatSprite {
public:
    CMesBalloon();                       // 0x140033a40
    virtual ~CMesBalloon();              // 0x140033d90
    virtual CSurfaceBase* GetSurface();  // 0x140035b20

    void Create();                       // 0x1400345a0
    void Release();                      // 0x140034a60
    void Hide();                         // 0x140035df0
    BOOL IsShowing();                    // 0x140084d10 (CombatCrew.cpp)
    void Show(const char* pszText, const RECT& rcTarget, int nDir, DWORD dwColor, const RECT* pRcArea, int nPriority); // 0x140038350

    CSurface* m_pSurface;      // +0x50
    CSurface* m_pFrameSurface; // +0x58
    SIZE m_sizeFont;           // +0x60
};
static_assert(sizeof(CMesBalloon) == 0x68, "CMesBalloon size");
static_assert(offsetof(CMesBalloon, m_pSurface) == 0x50, "CMesBalloon::m_pSurface");
static_assert(offsetof(CMesBalloon, m_pFrameSurface) == 0x58, "CMesBalloon::m_pFrameSurface");
static_assert(offsetof(CMesBalloon, m_sizeFont) == 0x60, "CMesBalloon::m_sizeFont");

class CIndicateMarker : public CModelFlatSprite {
public:
    CIndicateMarker();                           // 0x1400339b0
    virtual ~CIndicateMarker();                  // 0x140033d40
    virtual BOOL Draw(CRenderTarget* pTarget);   // 0x140034e30
    virtual CSurfaceBase* GetSurface();          // 0x140035b10

    void Release();                              // 0x140035d00
    BOOL IsFlashable();                          // 0x140035f50
    void Move(const POINT& ptPos);               // 0x140036310
    void Show(const RECT& rcRect, DWORD dwColor, void* pOwner, int nPriority);     // 0x140037470
    void ShowType(const RECT& rcRect, int nType, void* pOwner, int nPriority);     // 0x1400382c0

    DWORD m_dwColor;      // +0x50
    void* m_pOwner;       // +0x58
    BOOL m_bFlash;        // +0x60
    BOOL m_bFadeOut;      // +0x64
    int m_nAlpha;         // +0x68
    CSurface* m_pSurface; // +0x70
    int m_nType;          // +0x78
};
static_assert(sizeof(CIndicateMarker) == 0x80, "CIndicateMarker size");
static_assert(offsetof(CIndicateMarker, m_dwColor) == 0x50, "CIndicateMarker::m_dwColor");
static_assert(offsetof(CIndicateMarker, m_pOwner) == 0x58, "CIndicateMarker::m_pOwner");
static_assert(offsetof(CIndicateMarker, m_bFlash) == 0x60, "CIndicateMarker::m_bFlash");
static_assert(offsetof(CIndicateMarker, m_bFadeOut) == 0x64, "CIndicateMarker::m_bFadeOut");
static_assert(offsetof(CIndicateMarker, m_nAlpha) == 0x68, "CIndicateMarker::m_nAlpha");
static_assert(offsetof(CIndicateMarker, m_pSurface) == 0x70, "CIndicateMarker::m_pSurface");
static_assert(offsetof(CIndicateMarker, m_nType) == 0x78, "CIndicateMarker::m_nType");

class CSmokeSprite : public CSurfaceSprite {
public:
    CSmokeSprite();                      // 0x140033ba0
    virtual ~CSmokeSprite();             // 0x140033e40
    virtual void Update();               // 0x140035200

    int GetRemainLife();                 // 0x1400356b0
    void Show(const SSmokeData& rData);  // 0x1400366d0

    int m_nElapsed; // +0x98
    int m_nLife;    // +0x9C
};
static_assert(sizeof(CSmokeSprite) == 0xF8, "CSmokeSprite size");
static_assert(offsetof(CSmokeSprite, m_nElapsed) == 0x98, "CSmokeSprite::m_nElapsed");
static_assert(offsetof(CSmokeSprite, m_nLife) == 0x9C, "CSmokeSprite::m_nLife");

class CSmokeManager {
public:
    CSmokeManager();                     // 0x140033ad0
    virtual ~CSmokeManager();            // 0x140033de0

    void Add(const char* pszText, const POINT& ptPos, int nLife, int nPriority); // 0x140034250
    BOOL Create();                       // 0x140034830
    void Release();                      // 0x140034bc0
    void HideAll();                      // 0x140035e30
    void CheckStart();                   // 0x140036440
    ESmoke FindFreeSmoke(ESmoke* pShortLifeSmoke);                               // 0x140036c20
    void StartNext();                    // 0x1400397f0

    CSmokeSprite* m_apSmoke[SMOKE_MAX];  // +0x008..+0x047
    SSmokeData m_aQueue[16];             // +0x048..+0x407
    int m_nWriteIdx;                     // +0x408
    int m_nReadIdx;                      // +0x40C
};
static_assert(sizeof(CSmokeManager) == 0x410, "CSmokeManager size");
static_assert(offsetof(CSmokeManager, m_apSmoke) == 0x008, "CSmokeManager::m_apSmoke");
static_assert(offsetof(CSmokeManager, m_aQueue) == 0x048, "CSmokeManager::m_aQueue");
static_assert(offsetof(CSmokeManager, m_nWriteIdx) == 0x408, "CSmokeManager::m_nWriteIdx");
static_assert(offsetof(CSmokeManager, m_nReadIdx) == 0x40C, "CSmokeManager::m_nReadIdx");

// Shared utility functions & helpers emitted in Balloon.cpp
POINT operator/(const SIZE& a, int n);                                      // 0x140033f30
RECT& OffsetRectX(RECT& rc, int dx);                                        // 0x140034340
RECT& OffsetRectY(RECT& rc, int dy);                                        // 0x140034390
int ScaleInt(int nVal, BOOL bScale);                                        // 0x140035190
int GetRectHeight(const RECT& rc);                                          // 0x1400353a0
POINT ClampPointToRect(const POINT& pt, const RECT& rc);                    // 0x1400353c0
RECT ClampRectToArea(const RECT& rc, const RECT& rcArea);                   // 0x1400354f0
CSmokeManager* GetSmokeManager();                                           // 0x140035aa0
int GetRectWidth(const RECT& rc);                                           // 0x140035c00
SIZE GetRectSize(const RECT& rc);                                           // 0x140035c20
CFont* GetFont();                                                           // 0x140035f20
SIZE MakeSize(int cx, int cy);                                              // 0x1400360c0
RECT MakeRectFromSize(const SIZE& size);                                    // 0x140036130
RECT MakeRectWH(int x, int y, int w, int h);                                // 0x140036210
CFont* GetFontInstance();                                                   // 0x140039c20
const SBarmaid* GetBarmaid(EBarmaid eBarmaid);                              // 0x140039cf0
const SBarmaid* FindBarmaidByTown(int nTown);                               // 0x140039d20
