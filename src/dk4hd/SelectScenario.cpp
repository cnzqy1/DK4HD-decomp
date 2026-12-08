#include "Base/UiLayout.h"

#include "SelectScenario.h"

#include "Base/Balloon.h"
#include "Base/String.h"
#include "Base/SurfaceSprite.h"
#include "View.h"
#include "Zodiac.h"

class CDllManager;
class CDisplayManager {
public:
    CSize GetPrimarySize(); // 0x140092900
};
extern CDisplayManager g_DisplayManager;       // 0x1442967d0

class CRingStringBuffer {
public:
    char* Format(const char* pszFormat, ...);
};
extern CRingStringBuffer g_RingStringBuffer;   // 0x14429fac0
extern char* LongToString(int32_t nValue);     // 0x140246370

enum ESkill;
class CDk4Game;
extern CDk4Game g_Dk4Game;                     // 0x1442988f0
class CDk4Game {
public:
    BOOL IsRunning() const;                    // 0x1400a8ba0
};

// Exact SGameSeed layout (matches WorldData.h + constructor in Gun.cpp)
struct SGameSeed {
    SGameSeed(int nScenario = 0); // 0x140122e90
    virtual ~SGameSeed();         // 0x140122f10

    void Init(int nScenario, BOOL bFairData); // 0x140122fc0

    int          m_bFairData;        // +0x08
    int          m_nScenario;     // +0x0C
    char         m_szName1[17];   // +0x10..+0x20
    char         m_szName2[17];   // +0x21..+0x31
    char         m_szName3[17];   // +0x32..+0x42
    char         m_szName4[19];   // +0x43..+0x55
    int          m_nBirthMonth;   // +0x58
    int          m_nBirthDay;     // +0x5C
    int          m_anAnswer[3];   // +0x60..+0x6B
    CDllManager* m_pDllMgr;       // +0x70
};
static_assert(sizeof(SGameSeed) == 0x78, "SGameSeed size must be 0x78");

// External helpers and game functions
extern POINT operator+(const POINT& a, const POINT& b);                      // 0x14002c620
extern POINT ScalePoint(POINT pt, BOOL bScale);                              // 0x14002efa0
extern RECT ScaleRect(RECT rc, BOOL bScale);                                 // 0x14002f050
extern BOOL CSurface_FillRectColor(CSurface* pSurf, const RECT* pRc, DWORD dwCol); // 0x140034dc0
extern BOOL CSurfaceBase_SetColorKeyPoint(CSurfaceBase* pSurf, const POINT* pPt, int nFallback); // 0x140036de0
extern CMesBalloon* GetMesBalloon();                                         // 0x1400847e0
extern const char* CString_GetStr(const CString* pStr);                      // 0x140115290
extern POINT CalcMenuButtonPos(int nIndex, int nCount, const SIZE& rBtnSize, const SIZE& rMargin); // 0x140142e60
extern int ShowMenu(class CMenuData* pMenuData);                             // 0x1401439f0
extern const char* GetMessageText(int nMsgId);                               // 0x140146410
extern void ShowNarrationMessageId(int nMsgId, ...);                         // 0x1401472a0
extern BOOL ShowYesNoNarrationId(int nMsgId, ...);                           // 0x1401484c0
extern const char* FormatPersonFullName(const char* pszFirst, const char* pszMiddle, const char* pszFamily); // 0x1401c9700
extern const char* GetSkillName(ESkill nSkill);                              // 0x1401ca360
extern BOOL InputPlayerName(CString* pFirst, CString* pMiddle, CString* pFamily, BOOL bArg4, int nScenario, int nPriority); // 0x140255a00
extern BOOL InputForceName(CString* pName, BOOL bArg2, int nPriority);       // 0x140255870
extern BOOL ShowDatePad(int* pnMonth, int* pnDay, BOOL bArg3, BOOL bArg4, int nPriority); // 0x140297390
extern int GetZodiacFromDate(int nMonth, int nDay);                          // 0x1402aef00

#define ScaleSize(sz, b) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(ScalePoint(*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)), (b)))))
#define SetTextFontSize(pArea, rSize) ((pArea)->SetFontSize(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(rSize))))
#define CreateSurfaceBySize(pSurf, rSize) ((pSurf)->CSurface::Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(rSize))))
#define GetViewModalResult(pView) ((pView)->GetModalResult())
#define FillSurfaceColor CSurface_FillRectColor
#define SetSurfaceColorKeyPoint CSurfaceBase_SetColorKeyPoint
#define SetTextAreaCursorPos(pArea, pt) ((pArea)->SetPos(pt))
#define IsGameActive(p) (reinterpret_cast<const CDk4Game*>(p)->IsRunning())
#define GetCStringPtr CString_GetStr
#define ShowMessage ShowNarrationMessageId
#define ShowYesNoMessage ShowYesNoNarrationId
#define EditPlayerName InputPlayerName
#define EditForceName InputForceName
#define InputBirthDate ShowDatePad

// SurfaceSpriteView.cpp button classes (this TU cannot include SurfaceSpriteView.h: its ScreenEffect.h redefines
// the Base/Balloon.h classes)
#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance
class CModelFlatSpriteView : public virtual CModelFlatSprite, public virtual CRectView {
public:
    CModelFlatSpriteView();                                     // 0x1402473d0
    virtual ~CModelFlatSpriteView();                            // 0x140249130
    virtual BOOL Draw(CRenderTarget* pTarget);                  // 0x14024fc00
    virtual void OnOpen();                                      // 0x140251520
    virtual void OnClose();                                     // 0x140251030
    virtual BOOL HitTest(const POINT& pos);                     // 0x140250d50
    virtual void OnMove();                                      // 0x140251140
    virtual void Release();                                     // 0x14024ddf0

    CSurfaceBase* m_pBackSurface;   // +0x08
    BOOL m_bCreateSub;              // +0x10
    BOOL m_bIsSub;                  // +0x14
};

class CSurfaceSpriteView : public CModelFlatSpriteView, public CSurfaceSprite {
public:
    CSurfaceSpriteView();                                       // 0x140248e60
    virtual ~CSurfaceSpriteView();                              // 0x14024a170
    virtual void Release();                                     // 0x14024e5a0
};
static_assert(sizeof(CSurfaceSpriteView) == 0x1A8, "CSurfaceSpriteView size");

class CSurfaceSpriteModelButton : public CSurfaceSpriteView {
public:
    CSurfaceSpriteModelButton();                                // 0x140247d20
    virtual ~CSurfaceSpriteModelButton();                       // 0x140249710
    virtual void Release();                                     // 0x14024e270
    virtual BOOL UpdateSurface();                               // slot 11 (+0x58) 0x14024ea50
    virtual void Update();                                      // 0x1402509e0
    virtual BOOL CanFocus();                                    // 0x14006e250
    virtual BOOL HitTest(const POINT& pos);                     // 0x140250e20
    virtual BOOL OnFocus(BOOL bFocus);                          // 0x140250f20

    BOOL m_bEnabled;            // +0xB0
    BOOL m_bHighlight;          // +0xB4
    CSurface* m_pSurfNormal;    // +0xB8
    CSurface* m_pSurfPressed;   // +0xC0
    CSurface* m_pSurfOver;      // +0xC8
    int m_nState;               // +0xD0
    BOOL m_bBlinkActive;        // +0xD4
    BOOL m_bBlinkFadeOut;       // +0xD8
};
static_assert(sizeof(CSurfaceSpriteModelButton) == 0x1D8, "CSurfaceSpriteModelButton size");

class CSurfaceSpriteButton : public CSurfaceSpriteModelButton, public virtual CButton {
public:
    CSurfaceSpriteButton();                                     // 0x140247a70
    virtual ~CSurfaceSpriteButton();                            // 0x140249550
    virtual BOOL OnFocus(BOOL bFocus);                          // 0x14006e520
    virtual void OnMouseOver(BOOL bOver);                       // 0x140251200
    virtual void OnPressStateChanged(BOOL bPressed);            // 0x1402516e0
};
static_assert(sizeof(CSurfaceSpriteButton) == 0x1F8, "CSurfaceSpriteButton size");

class CSurfaceSpritePushButton : public CSurfaceSpriteButton, public CPushButton {
public:
    CSurfaceSpritePushButton();                                 // 0x140247f90
    virtual ~CSurfaceSpritePushButton();                        // 0x140249860
    virtual BOOL OnFocus(BOOL bFocus);                          // 0x14006e610
    virtual void OnMouseOver(BOOL bOver);                       // 0x14006e740
};
static_assert(sizeof(CSurfaceSpritePushButton) == 0x208, "CSurfaceSpritePushButton size");

class CSurfaceSpriteStringButton : public CSurfaceSpritePushButton {
public:
    CSurfaceSpriteStringButton();                               // 0x1402487c0
    virtual ~CSurfaceSpriteStringButton();                      // 0x140249db0
    virtual void Release();                                     // 0x14024e2c0
    virtual BOOL UpdateSurface();                               // 0x14024f0e0
    virtual BOOL CanFocus();                                    // 0x14011da60
    void Open();                                                // 0x1402518b0
    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                const char* pszText, BOOL bEnabled, const SIZE* pFontSize); // 0x14024c080

    int m_nTextAlign;                           // +0xF0
    BOOL m_bCenter;                             // +0xF4
    CString m_strText;                          // +0xF8
    SIZE m_sizeFont;                            // +0x110
    CSurfaceSpriteStringButton* m_pSubButton;   // +0x118
};
static_assert(sizeof(CSurfaceSpriteStringButton) == 0x238, "CSurfaceSpriteStringButton size");

class CStandardGraphicalButton : public CSurfaceSpritePushButton {
public:
    CStandardGraphicalButton();                                 // 0x1402476a0
    virtual ~CStandardGraphicalButton();                        // 0x140249340
    virtual void Release();                                     // 0x14024de90
    virtual BOOL UpdateSurface();                               // 0x14024e760
    virtual void Move(const POINT& pos);                        // 0x140252220
    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                const char* pszFile, int nIdx, const char* pszText, BOOL bEnabled,
                const SIZE* pFontSize, BOOL bVertical);         // 0x14024d180

    CSurface* m_pOwnNormal;                     // +0xF0
    CSurface* m_pOwnPressed;                    // +0xF8
    CSurface* m_pOwnUnused100;                  // +0x100
    CSurface* m_pOwnOver;                       // +0x108
    CString m_strText;                          // +0x110
    SIZE m_sizeFont;                            // +0x128
    BOOL m_bVertical;                           // +0x130
    POINT m_ptTextOffset;                       // +0x134
    CStandardGraphicalButton* m_pSubButton;     // +0x140
};
static_assert(sizeof(CStandardGraphicalButton) == 0x260, "CStandardGraphicalButton size");
#pragma warning(pop)

struct SMenuOption;
class CMenuData {
public:
    CMenuData(const SMenuOption* pOption = NULL);
    virtual int GetCount() = 0;                                                         // slot 0 (+0x00)
    virtual const char* GetText(int nIndex) = 0;                                        // slot 1 (+0x08)
    virtual BOOL IsVisible(int nIndex);                                                 // slot 2 (+0x10)
    virtual BOOL IsEnabled(int nIndex);                                                 // slot 3 (+0x18)
    virtual int GetCancelIndex();                                                       // slot 4 (+0x20)
    virtual BOOL IsCancelIndex(int nIndex);                                             // slot 5 (+0x28)
    virtual POINT GetButtonPos(int nIndex, int nCount, const SIZE& rBtnSize);           // slot 6 (+0x30)
    virtual BOOL OnCancel(const POINT* pPos, int* pnResult);                            // slot 7 (+0x38)
    virtual BOOL IsCenterText();                                                        // slot 8 (+0x40)
    virtual BOOL HasDimBackground();                                                    // slot 9 (+0x48)
    virtual SIZE GetMinButtonSize();                                                    // slot 10 (+0x50)
    virtual BOOL UseSubButton();                                                        // slot 11 (+0x58)

    const SMenuOption* m_pOption; // +0x08
};
static_assert(sizeof(CMenuData) == 0x10, "CMenuData size must be 0x10");

class CGoodSkillMenuData : public CMenuData {
public:
    CGoodSkillMenuData();

    virtual int GetCount();
    virtual const char* GetText(int nIndex);
    virtual BOOL IsEnabled(int nIndex);
    virtual POINT GetButtonPos(int nIndex, int nCount, const SIZE& rBtnSize);
    virtual BOOL IsCenterText();

    void Clear();
    void AddSkill(int nSkill);
    int GetSkill(int nIndex) const;

    int m_anSkill[3]; // +0x10
    int m_nCount;     // +0x1C
};
static_assert(sizeof(CGoodSkillMenuData) == 0x20, "CGoodSkillMenuData size must be 0x20");

class CProfileSurfaceSprite : public CSurfaceSprite {
public:
    CProfileSurfaceSprite();
    virtual ~CProfileSurfaceSprite();

    BOOL Create();
    void ReleaseSprite();
    void DrawProfile(const SGameSeed* pSeed);
    void DrawBirthDate(int nMonth, int nDay);
    void DrawForceName(const char* pszName);
    void DrawPlayerName(const SGameSeed* pSeed);

    POINT           m_aPos[7];        // +0x98..+0xCF
    SIZE            m_aSize[7];       // +0xD0..+0x107
    CSurfaceSprite* m_pNameSprite;    // +0x108
};
static_assert(sizeof(CProfileSurfaceSprite) == 0x168, "CProfileSurfaceSprite size must be 0x168");
static_assert(offsetof(CProfileSurfaceSprite, m_aPos) == 0x98, "m_aPos offset");
static_assert(offsetof(CProfileSurfaceSprite, m_aSize) == 0xD0, "m_aSize offset");
static_assert(offsetof(CProfileSurfaceSprite, m_pNameSprite) == 0x108, "m_pNameSprite offset");

class CScenarioButton : public CSurfaceSprite, public CPushButton {
public:
    CScenarioButton(BOOL bShowBalloon);
    CScenarioButton();
    virtual ~CScenarioButton();

    virtual void Release();
    virtual void OnMouseOver(BOOL bOver);

    BOOL Create(EScenario eScenario, const POINT& rPos, CView* pParent);

    EScenario m_eScenario;    // +0xA8
    BOOL        m_bShowBalloon; // +0xAC
};
static_assert(sizeof(CScenarioButton) == 0x1C0, "CScenarioButton size must be 0x1C0");
static_assert(offsetof(CScenarioButton, m_eScenario) == 0xA8, "m_eScenario offset");
static_assert(offsetof(CScenarioButton, m_bShowBalloon) == 0xAC, "m_bShowBalloon offset");

class CPlayerStatusView : public CView {
public:
    CPlayerStatusView();
    virtual ~CPlayerStatusView();

    virtual BOOL IsModalBarrier();
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);
    virtual void Release();

    BOOL Run(SGameSeed* pSeed);
    BOOL Create();

    POINT                  m_aPos[8];         // +0x80..+0xBF
    SIZE                   m_aSize[8];        // +0xC0..+0xFF
    SGameSeed              m_sSeed;           // +0x100..+0x177
    CProfileSurfaceSprite* m_pProfileSprite;  // +0x178
    CSurfaceSprite*        m_pBackSprite;     // +0x180
};
static_assert(sizeof(CPlayerStatusView) == 0x188, "CPlayerStatusView size must be 0x188");
static_assert(offsetof(CPlayerStatusView, m_sSeed) == 0x100, "m_sSeed offset");
static_assert(offsetof(CPlayerStatusView, m_pProfileSprite) == 0x178, "m_pProfileSprite offset");
static_assert(offsetof(CPlayerStatusView, m_pBackSprite) == 0x180, "m_pBackSprite offset");

class CScenarioMenuView : public CView {
public:
    CScenarioMenuView();
    virtual ~CScenarioMenuView();

    virtual BOOL IsModalBarrier();
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);
    virtual void Release();

    BOOL Create(const BOOL* pbEnable);
    EScenario Run(const BOOL* pbEnable);

    CScenarioButton* m_apButton[7]; // +0x80..+0xB7
    CSurfaceSprite*  m_apMask[7];   // +0xB8..+0xEF
};
static_assert(sizeof(CScenarioMenuView) == 0xF0, "CScenarioMenuView size must be 0xF0");

class CScenarioSelectView : public CView {
public:
    CScenarioSelectView();
    virtual ~CScenarioSelectView();

    virtual BOOL IsModalBarrier();
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);
    virtual void Release();

    BOOL Create();
    EScenario Run();

    SGameSeed        m_sSeed;         // +0x80..+0xF7
    CScenarioButton* m_apButton[7];   // +0xF8..+0x12F
    CSurfaceSprite*  m_pTitleSprite;  // +0x130
};
static_assert(sizeof(CScenarioSelectView) == 0x138, "CScenarioSelectView size must be 0x138");

static BOOL SelectGoodSkills(int* panSkill);

// ============================================================================
// Standalone / inline-emitted helpers
// ============================================================================

// FUNCTION: DK4HD 0x14021db10
static EScenario& operator++(EScenario& rScenario) {
    rScenario = (EScenario)((int)rScenario + 1);
    return rScenario;
}

// FUNCTION: DK4HD 0x140222c90
static const char* GetZodiacName(const SZodiac* pZodiac) {
    return pZodiac->pszName;
}

// FUNCTION: DK4HD 0x1402233d0
static void SetMesBalloonDefaultFont(CMesBalloon* pBalloon) {
    pBalloon->m_sizeFont = SIZE{ 9, 18 };
}

// FUNCTION: DK4HD 0x140223870
static void SetMesBalloonLargeFont(CMesBalloon* pBalloon) {
    pBalloon->m_sizeFont = SIZE{ 12, 24 };
}

// ============================================================================
// CGoodSkillMenuData
// ============================================================================

// FUNCTION: DK4HD 0x14021c6a0
CGoodSkillMenuData::CGoodSkillMenuData()
    : CMenuData(NULL)
{
}

// FUNCTION: DK4HD 0x14021dee0
void CGoodSkillMenuData::AddSkill(int nSkill) {
    m_anSkill[m_nCount] = nSkill;
    m_nCount++;
}

// FUNCTION: DK4HD 0x140222bb0
POINT CGoodSkillMenuData::GetButtonPos(int nIndex, int nCount, const SIZE& rBtnSize) {
    SIZE sizeMargin = { 0, 0 };
    return CalcMenuButtonPos(nIndex, nCount, rBtnSize, sizeMargin);
}

// FUNCTION: DK4HD 0x140222c60
int CGoodSkillMenuData::GetCount() {
    return 11;
}

// FUNCTION: DK4HD 0x140222c70
int CGoodSkillMenuData::GetSkill(int nIndex) const {
    return m_anSkill[nIndex];
}

// FUNCTION: DK4HD 0x140222cb0
const char* CGoodSkillMenuData::GetText(int nIndex) {
    if (nIndex < 10) {
        const char* aszTitle[10] = {
            "%6s\x81""F\x82g\x82o\x8d\xc5\x91\xe5\x92l\x81""B\x95""a\x8b""C\x82\xc8\x82\xc7\x82\xc9\x91\xce\x82\xb7\x82\xe9\x92\xef\x8dR\x97\xcd",
            "%6s\x81""F\x8a\xcd\x92\xb7\x81""E\x92\xf1\x93\xc2\x82\xcc\x8e\x91\x8e\xbf\x81""B\x8ew\x8a\xf6\x94\x5c\x97\xcd",
            "%6s\x81""F\x91\x80\x91""D\x82\xcc\x8e\x91\x8e\xbf\x81""B\x8dq\x8a""C\x8fp\x81""B\x91\xa2\x91""D\x94\x5c\x97\xcd",
            "%6s\x81""F\x95\xfb\x8c\xfc\x8a\xb4\x8ao\x81""A\x93y\x92n\x8a\xa8\x81""B\x8a""C\x90}\x8d\xec\x90\xac\x94\x5c\x97\xcd",
            "%6s\x81""F\x8f\xa4\x95i\x82\xcc\x8c\xa9\x8b\xc9\x82\xdf\x81""B\x91\x8a\x8f\xea\x8f\xee\x95\xf1\x82\xcc\x94\xbb\x92""f\x97\xcd",
            "%6s\x81""F\x8c\x95\x82\xcc\x8e\x91\x8e\xbf\x81""B\x94\x92\x95\xba\x90\xed\x82\xcc\x8ew\x8a\xf6\x94\x5c\x97\xcd",
            "%6s\x81""F\x96""C\x8c\x82\x82\xcc\x8e\x91\x8e\xbf\x81""B\x91\xe5\x96""C\x82\xcc\x96\xbd\x92\x86\x97\xcd",
            "%6s\x81""F\x95\xd9\x90\xe3\x82\xcc\x8e\x91\x8e\xbf\x81""B\x8aO\x8c\xf0\x8c\xf0\x8f\xc2\x82\xcc\x94\x5c\x97\xcd",
            "%6s\x81""F\x8d\xf4\x97\xaa\x82\xcc\x8e\x91\x8e\xbf\x81""B\x83X\x83p\x83""C\x94\x5c\x97\xcd",
            "%6s\x81""F\x94\xad\x8c\xa9\x82\xcc\x8e\x91\x8e\xbf\x81""B\x8a\xeb\x8c\xaf\x89\xf1\x94\xf0\x94\x5c\x97\xcd",
        };
        return g_RingStringBuffer.Format(aszTitle[nIndex], GetSkillName(static_cast<ESkill>(nIndex)));
    } else {
        return "\x83L\x83\x83\x83\x93\x83Z\x83\x8b";
    }
}

// FUNCTION: DK4HD 0x140223140
BOOL CGoodSkillMenuData::IsCenterText() {
    return FALSE;
}

// FUNCTION: DK4HD 0x140223180
BOOL CGoodSkillMenuData::IsEnabled(int nIndex) {
    if (nIndex < 10) {
        for (int i = 0; i < m_nCount; ++i) {
            if (m_anSkill[i] == nIndex) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x1402233b0
void CGoodSkillMenuData::Clear() {
    m_nCount = 0;
}

// ============================================================================
// CPlayerStatusView
// ============================================================================

// FUNCTION: DK4HD 0x14021c700
CPlayerStatusView::CPlayerStatusView()
    : m_aPos{
        { 0, 0 },
        { 0x10a, 0xbd },
        { 0xdc, 0x8f },
        { 0x47a, 0x2b8 },
        { 0x47a, 0x308 },
        { 0x503, 0x3b3 },
        { 0x42f, 0x3b3 },
        { 0x47a, 0x358 },
    }
    , m_aSize{
        { 0x780, 0x438 },
        { 0x21c, 0x29a },
        { 0x278, 0x2f8 },
        { 0x10e, 0x44 },
        { 0x10e, 0x44 },
        { 0xc0, 0x40 },
        { 0xc0, 0x40 },
        { 0x10e, 0x44 },
    }
    , m_sSeed(0)
{
    m_pProfileSprite = NULL;
    m_pBackSprite = NULL;
}

// FUNCTION: DK4HD 0x14021d4c0
CPlayerStatusView::~CPlayerStatusView() {
}

// FUNCTION: DK4HD 0x14021df30
BOOL CPlayerStatusView::Run(SGameSeed* pSeed) {
    m_sSeed = *pSeed;
    if (Create()) {
        Open();
        Modal(-1);
        Close();
    }
    BOOL bRet = FALSE;
    if (GetViewModalResult(this) == 11) {
        bRet = TRUE;
        *pSeed = m_sSeed;
    }
    Release();
    return bRet;
}

// FUNCTION: DK4HD 0x14021e030
BOOL CPlayerStatusView::Create() {
    CView::Create(-1, NULL);

    POINT pos = ScalePoint(m_aPos[2], TRUE);
    SIZE size = ScaleSize(m_aSize[2], TRUE);

    m_pBackSprite = new CSurfaceSprite();
    m_pBackSprite->Create((const CSize*)&size);
    m_pBackSprite->Attach(MakeRectSize(pos, *(const POINT*)&size), 1, NULL);
    FillSurfaceColor(m_pBackSprite, NULL, 0xff00ff);
    SetSurfaceColorKeyPoint(m_pBackSprite, &POS_ZERO, -1);

    {
        RECT rc = ScaleRect(MakeRectSize(m_aPos[1] - m_aPos[2], *(const POINT*)&m_aSize[1]), TRUE);
        m_pBackSprite->LoadG1TEx("FirstGrp.dk4", 0x29, &rc, NULL, 0, 0);
        m_pBackSprite->LoadG1TEx("FirstGrp.dk4", m_sSeed.m_nScenario + 9, &rc, NULL, 0, 0);
        rc = MakeRectSize(POS_ZERO, *(const POINT*)&size);
        m_pBackSprite->LoadG1TEx("FirstGrp.dk4", 1, &rc, NULL, 0, 0);
    }

    m_pProfileSprite = new CProfileSurfaceSprite();
    m_pProfileSprite->Create();
    m_pProfileSprite->DrawProfile(&m_sSeed);

    RECT rc;
    rc = ScaleRect(MakeRectSize(m_aPos[3], *(const POINT*)&m_aSize[3]), TRUE);
    CSurfaceSpriteStringButton* pNameBtn = new CSurfaceSpriteStringButton();
    SIZE sizeFont = ScaleSize((SIZE{ 15, 30 }), TRUE);
    pNameBtn->Create(0x65, rc, 8, this, "\x96\xbc\x91O\x95\xcf\x8dX", TRUE, &sizeFont);
    pNameBtn->Open();

    rc = ScaleRect(MakeRectSize(m_aPos[4], *(const POINT*)&m_aSize[4]), TRUE);
    CSurfaceSpriteStringButton* pForceBtn = new CSurfaceSpriteStringButton();
    pForceBtn->Create(0x65, rc, 9, this, "\x90\xa8\x97\xcd\x96\xbc\x95\xcf\x8dX", TRUE, &sizeFont);
    pForceBtn->Open();

    rc = ScaleRect(MakeRectSize(m_aPos[7], *(const POINT*)&m_aSize[7]), TRUE);
    CSurfaceSpriteStringButton* pBirthBtn = new CSurfaceSpriteStringButton();
    pBirthBtn->Create(0x65, rc, 10, this, "\x92""a\x90\xb6\x93\xfa\x95\xcf\x8dX", TRUE, &sizeFont);
    pBirthBtn->Open();

    CStandardGraphicalButton* pOkBtn = new CStandardGraphicalButton();
    rc = ScaleRect(MakeRectSize(m_aPos[6], *(const POINT*)&m_aSize[6]), TRUE);
    pOkBtn->Create(0x65, rc, 11, this, "InfoBox.dk4", 0x35, "\x8c\x88\x92\xe8", TRUE, NULL, 0);
    pOkBtn->Open();

    CStandardGraphicalButton* pCancelBtn = new CStandardGraphicalButton();
    rc = ScaleRect(MakeRectSize(m_aPos[5], *(const POINT*)&m_aSize[5]), TRUE);
    pCancelBtn->Create(0x65, rc, 7, this, "InfoBox.dk4", 0x20, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, 0);
    pCancelBtn->Open();

    return TRUE;
}

// FUNCTION: DK4HD 0x140220b00
void CPlayerStatusView::Release() {
    if (m_pBackSprite) {
        m_pBackSprite->Release();
        m_pBackSprite->Detach();
        delete m_pBackSprite;
        m_pBackSprite = NULL;
    }
    if (m_pProfileSprite) {
        m_pProfileSprite->ReleaseSprite();
        delete m_pProfileSprite;
        m_pProfileSprite = NULL;
    }
    DestroyChildren();
    CView::Release();
}

// FUNCTION: DK4HD 0x140222510
void CPlayerStatusView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    BOOL bRedraw = FALSE;
    switch (nId) {
    case 8: {
        CString cFirstName(17, m_sSeed.m_szName1);
        CString cMiddleName(17, m_sSeed.m_szName2);
        CString cFamilyName(17, m_sSeed.m_szName3);
        if (EditPlayerName(&cFirstName, &cMiddleName, &cFamilyName, FALSE, m_sSeed.m_nScenario, 0x191)) {
            lstrcpyA(m_sSeed.m_szName1, GetCStringPtr(&cFirstName));
            lstrcpyA(m_sSeed.m_szName2, GetCStringPtr(&cMiddleName));
            lstrcpyA(m_sSeed.m_szName3, GetCStringPtr(&cFamilyName));
            m_pProfileSprite->DrawPlayerName(&m_sSeed);
            bRedraw = TRUE;
        }
        break;
    }
    case 9: {
        CString cForceName(19, m_sSeed.m_szName4);
        if (EditForceName(&cForceName, FALSE, 0x191)) {
            lstrcpyA(m_sSeed.m_szName4, GetCStringPtr(&cForceName));
            m_pProfileSprite->DrawForceName(m_sSeed.m_szName4);
            bRedraw = TRUE;
        }
        break;
    }
    case 10: {
        int nMonth = m_sSeed.m_nBirthMonth;
        int nDay = m_sSeed.m_nBirthDay;
        if (InputBirthDate(&nMonth, &nDay, TRUE, FALSE, 0x191)) {
            m_sSeed.m_nBirthMonth = nMonth;
            m_sSeed.m_nBirthDay = nDay;
            m_pProfileSprite->DrawBirthDate(m_sSeed.m_nBirthMonth, m_sSeed.m_nBirthDay);
            bRedraw = TRUE;
        }
        break;
    }
    case 7:
        EndModal(nId, TRUE);
        break;
    case 11:
        if (m_sSeed.m_nScenario == 0) {
            if (SelectGoodSkills(m_sSeed.m_anAnswer)) {
                EndModal(nId, TRUE);
            }
        } else {
            EndModal(nId, TRUE);
        }
        break;
    }
    if (bRedraw) {
        m_pProfileSprite->Invalidate();
    }
}

// FUNCTION: DK4HD 0x140223150
BOOL CPlayerStatusView::IsModalBarrier() {
    return TRUE;
}

// ============================================================================
// CProfileSurfaceSprite
// ============================================================================

// FUNCTION: DK4HD 0x14021ca10
CProfileSurfaceSprite::CProfileSurfaceSprite()
    : m_aPos{
        { 0x368, 0x93 },
        { 0x3ae, 0x1ef },
        { 0x5d9, 0x174 },
        { 0x520, 0x17e },
        { 0x429, 0xdf },
        { 0x3f8, 0x150 },
        { 0x3f8, 0x17e },
    }
    , m_aSize{
        { 0x333, 0x20f },
        { 0x2a6, 0x7b },
        { 0x34, 0x34 },
        { 0xa6, 0x20 },
        { 0x1b3, 0x28 },
        { 0x214, 0x20 },
        { 0x132, 0x20 },
    }
{
    m_pNameSprite = NULL;
}

// FUNCTION: DK4HD 0x14021d540
CProfileSurfaceSprite::~CProfileSurfaceSprite() {
}

// FUNCTION: DK4HD 0x1402204f0
BOOL CProfileSurfaceSprite::Create() {
    CSize sizePrimary = g_DisplayManager.GetPrimarySize();
    (void)sizePrimary;

    m_pNameSprite = new CSurfaceSprite();
    POINT posName = ScalePoint(*(const POINT*)&MakeSize(m_aPos[0].x, m_aPos[4].y), TRUE);
    SIZE sizeName = ScaleSize(MakeSize(m_aSize[0].cx, m_aSize[4].cy * 2), TRUE);

    m_pNameSprite->Create((const CSize*)&sizeName);
    FillSurfaceColor(m_pNameSprite, NULL, 0xff00ff);
    SetSurfaceColorKeyPoint(m_pNameSprite, &POS_ZERO, -1);
    m_pNameSprite->Attach(MakeRectSize(posName, *(const POINT*)&sizeName), 2, NULL);

    CreateSurfaceBySize(this, ScaleSize(m_aSize[0], TRUE));
    SetSurfaceColorKeyPoint(this, &POS_ZERO, -1);
    Attach(ScaleRect(MakeRectSize(m_aPos[0], *(const POINT*)&m_aSize[0]), TRUE), 1, NULL);

    RECT rc = ScaleRect(MakeRectSize(POS_ZERO, *(const POINT*)&m_aSize[0]), TRUE);
    LoadG1TEx("InfoBox2.dk4", 0x2f, &rc, NULL, 0, 0);
    return TRUE;
}

// FUNCTION: DK4HD 0x140221050
void CProfileSurfaceSprite::DrawProfile(const SGameSeed* pSeed) {
    DrawPlayerName(pSeed);
    DrawForceName(pSeed->m_szName4);
    DrawBirthDate(pSeed->m_nBirthMonth, pSeed->m_nBirthDay);

    CSurfaceTextArea cWriter(this);
    POINT pos = ScalePoint(m_aPos[1] - m_aPos[0], TRUE);
    SIZE size = ScaleSize(m_aSize[1], TRUE);
    RECT rcText = MakeRectSize(pos, *(const POINT*)&size);
    cWriter.SetRect(rcText);
    CSize sizePitch;
    sizePitch.cx = 0;
    sizePitch.cy = 4;
    cWriter.SetMargin(&sizePitch);
    SetTextFontSize(&cWriter, ScaleSize((SIZE{ 16, 32 }), TRUE));

    int aeMessage[7] = { 0x6f, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75 };
    cWriter.DrawText(GetMessageText(aeMessage[pSeed->m_nScenario]), FALSE, NULL);
}

// FUNCTION: DK4HD 0x1402213e0
void CProfileSurfaceSprite::DrawBirthDate(int nMonth, int nDay) {
    POINT pos = ScalePoint(m_aPos[6] - m_aPos[0], TRUE);
    SIZE size = ScaleSize(m_aSize[6], TRUE);
    RECT rcName = MakeRectSize(pos, *(const POINT*)&size);
    RECT rcResource = MakeRectSize(m_aPos[6] - m_aPos[0], *(const POINT*)&m_aSize[6]);
    LoadG1TEx("InfoBox2.dk4", 0x2f, &rcName, &rcResource, 0, 0);

    CSurfaceTextArea cWriter(this);
    cWriter.SetRect(rcName);
    SetTextFontSize(&cWriter, ScaleSize((SIZE{ 16, 32 }), TRUE));

    int eZodiac = GetZodiacFromDate(nMonth, nDay);
    const SZodiac* pZodiac = GetZodiac(eZodiac);
    const char* pszDate = g_RingStringBuffer.Format(
        "%s\x8c\x8e%s\x93\xfa\x90\xb6\x82\xdc\x82\xea",
        LongToString(nMonth + 1),
        LongToString(nDay + 1));
    cWriter.DrawText(pszDate, FALSE, NULL);

    pos = ScalePoint(m_aPos[3] - m_aPos[0], TRUE);
    size = ScaleSize(m_aSize[3], TRUE);
    rcName = MakeRectSize(pos, *(const POINT*)&size);
    rcResource = MakeRectSize(m_aPos[3] - m_aPos[0], *(const POINT*)&m_aSize[3]);
    LoadG1TEx("InfoBox2.dk4", 0x2f, &rcName, &rcResource, 0, 0);

    cWriter.SetRect(rcName);
    SetTextFontSize(&cWriter, ScaleSize((SIZE{ 16, 32 }), TRUE));
    cWriter.DrawTextRight(GetZodiacName(pZodiac), NULL);

    pos = ScalePoint(m_aPos[2] - m_aPos[0], TRUE);
    size = ScaleSize(m_aSize[2], TRUE);
    RECT rc = MakeRectSize(pos, *(const POINT*)&size);
    CSurface* pZodiacSurf = CreateZodiacSurface(eZodiac);
    CopyFrom(pZodiacSurf, &rc, NULL);
    if (pZodiacSurf) {
        pZodiacSurf->Release();
        delete pZodiacSurf;
        pZodiacSurf = NULL;
    }
}

// FUNCTION: DK4HD 0x140221d00
void CProfileSurfaceSprite::DrawForceName(const char* pszName) {
    POINT pos = ScalePoint(m_aPos[5] - m_aPos[0], TRUE);
    SIZE size = ScaleSize(m_aSize[5], TRUE);
    RECT rcName = MakeRectSize(pos, *(const POINT*)&size);
    RECT rcResource = MakeRectSize(m_aPos[5] - m_aPos[0], *(const POINT*)&m_aSize[5]);
    LoadG1TEx("InfoBox2.dk4", 0x2f, &rcName, &rcResource, 0, 0);

    CSurfaceTextArea cWriter(this);
    cWriter.SetRect(rcName);
    SetTextFontSize(&cWriter, ScaleSize((SIZE{ 16, 32 }), TRUE));
    cWriter.Printf(pszName);
}

// FUNCTION: DK4HD 0x140222090
void CProfileSurfaceSprite::DrawPlayerName(const SGameSeed* pSeed) {
    if (m_pNameSprite) {
        FillSurfaceColor(m_pNameSprite, NULL, 0xff00ff);
        CSurfaceTextArea cWriter(m_pNameSprite);
        SetTextFontSize(&cWriter, ScaleSize((SIZE{ 20, 40 }), TRUE));

        const char* pszFullName = FormatPersonFullName(pSeed->m_szName1, pSeed->m_szName2, pSeed->m_szName3);
        POINT pos = POS_ZERO;
        SIZE size = m_pNameSprite->CSurfaceBase::GetSize();
        size.cy /= 2;

        if (lstrlenA(pszFullName) <= 34) {
            cWriter.SetRect(MakeRectSize(pos, *(const POINT*)&size));
            cWriter.DrawTextCenter(pszFullName, FALSE, *(const CPoint*)&POINT{ 0, 0 }, NULL);
            cWriter.InitArea();
        } else {
            cWriter.SetRect(MakeRectSize(pos, *(const POINT*)&size));
            SetTextAreaCursorPos(&cWriter, pos);
            cWriter.DrawTextCenter(FormatPersonFullName(pSeed->m_szName1, pSeed->m_szName2, NULL), FALSE, *(const CPoint*)&POINT{ 0, 0 }, NULL);
            pos.y += size.cy;
            cWriter.SetRect(MakeRectSize(pos, *(const POINT*)&size));
            cWriter.DrawTextCenter(pSeed->m_szName3, FALSE, *(const CPoint*)&POINT{ 0, 0 }, NULL);
            cWriter.InitArea();
        }
    }
}

// FUNCTION: DK4HD 0x140222e20
void CProfileSurfaceSprite::ReleaseSprite() {
    if (m_pNameSprite) {
        m_pNameSprite->Release();
        m_pNameSprite->Detach();
        delete m_pNameSprite;
        m_pNameSprite = NULL;
    }
    Detach();
    Release();
}

// ============================================================================
// CScenarioButton
// ============================================================================

// FUNCTION: DK4HD 0x14021cd60
CScenarioButton::CScenarioButton(BOOL bShowBalloon) {
    m_eScenario = SCENARIO_NONE;
    m_bShowBalloon = bShowBalloon;
}

// FUNCTION: DK4HD 0x14021d030
CScenarioButton::CScenarioButton() {
    m_eScenario = SCENARIO_NONE;
    m_bShowBalloon = TRUE;
}

// FUNCTION: DK4HD 0x14021d600
CScenarioButton::~CScenarioButton() {
}

// FUNCTION: DK4HD 0x14021f0e0
BOOL CScenarioButton::Create(EScenario eScenario, const POINT& rPos, CView* pParent) {
    m_eScenario = eScenario;
    SIZE size = { 0x128, 0x16a };
    POINT tempPos = ScalePoint(rPos, TRUE);
    SIZE tempSize = ScaleSize(size, TRUE);
    RECT rcArea = MakeRectSize(tempPos, *(const POINT*)&tempSize);
    CRectView::Create(rcArea, (intptr_t)m_eScenario, pParent);
    LoadFromFile("FirstGrp.dk4", 0x17, 0, 0);
    SetSurfaceColorKeyPoint(this, &POS_ZERO, -1);
    FillRect(NULL, 0xff00ff);
    RECT rc = MakeRectWH(0x22, 0x23, 0xe4, 0x124);
    LoadG1TEx("FirstGrp.dk4", 0x2a, &rc, NULL, 0, 0);
    LoadG1TEx("FirstGrp.dk4", (int)eScenario + 2, &rc, NULL, 0, 0);
    LoadG1TEx("FirstGrp.dk4", 0x17, NULL, NULL, 0, 0);
    Attach(rcArea, 0x65, NULL);
    return TRUE;
}

// FUNCTION: DK4HD 0x140220ce0
void CScenarioButton::Release() {
    CSurface::Release();
    Detach();
    CView::Release();
}

// FUNCTION: DK4HD 0x140223220
void CScenarioButton::OnMouseOver(BOOL bOver) {
    CButton::OnMouseOver(bOver);
    if (m_bShowBalloon) {
        if (bOver) {
            SetMesBalloonLargeFont(GetMesBalloon());
            GetMesBalloon()->Show(
                GetMessageText((int)m_eScenario + 0x76),
                GetScreenRect(),
                0,
                0,
                NULL,
                -4);
            SetMesBalloonDefaultFont(GetMesBalloon());
        } else {
            GetMesBalloon()->Hide();
        }
    }
}

// ============================================================================
// CScenarioMenuView
// ============================================================================

// FUNCTION: DK4HD 0x14021d300
CScenarioMenuView::CScenarioMenuView() {
    for (int i = 0; i < 7; ++i) {
        m_apButton[i] = NULL;
        m_apMask[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x14021d7b0
CScenarioMenuView::~CScenarioMenuView() {
}

// FUNCTION: DK4HD 0x14021f4d0
BOOL CScenarioMenuView::Create(const BOOL* pbEnable) {
    CView::Create(-1, NULL);

    POINT apos[7] = {
        { 0x10c, 0x7b },
        { 0x3e7, 0x7b },
        { 0x278, 0x7b },
        { 0x551, 0x7b },
        { 0x1c4, 0x1f8 },
        { 0x331, 0x1f8 },
        { 0x49e, 0x1f8 },
    };

    for (EScenario eScenario = SCENARIO_MIN; eScenario < NUM_SCENARIO; ++eScenario) {
        m_apButton[eScenario] = new CScenarioButton(FALSE);
        m_apButton[eScenario]->Create(eScenario, apos[eScenario], this);
        if (pbEnable[eScenario]) {
            m_apButton[eScenario]->Open();
        } else {
            m_apButton[eScenario]->SetVisible(TRUE);
            SIZE size = ScaleSize((SIZE{ 0xe4, 0x124 }), TRUE);
            POINT pos = ScalePoint(apos[eScenario] + *reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(MakeSize(0x22, 0x23))), TRUE);
            m_apMask[eScenario] = new CSurfaceSprite();
            m_apMask[eScenario]->Create((const CSize*)&size);
            m_apMask[eScenario]->Attach(MakeRectSize(pos, *(const POINT*)&size), 0x65, NULL);
            FillSurfaceColor(m_apMask[eScenario], NULL, 0xff00ff);
            SetSurfaceColorKeyPoint(m_apMask[eScenario], &POS_ZERO, -1);
            m_apMask[eScenario]->DrawHatch(NULL, 0);
        }
    }

    CStandardGraphicalButton* pCancelBtn = new CStandardGraphicalButton();
    RECT rc = { 0x35e, 0x38b, 0x422, 0x3cf };
    pCancelBtn->Create(0x65, ScaleRect(rc, TRUE), 7, this, "InfoBox.dk4", 0x20, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, 0);
    pCancelBtn->Open();
    return TRUE;
}

// FUNCTION: DK4HD 0x140220d80
void CScenarioMenuView::Release() {
    for (int i = 0; i < 7; ++i) {
        if (m_apMask[i]) {
            m_apMask[i]->Release();
            m_apMask[i]->Detach();
            delete m_apMask[i];
            m_apMask[i] = NULL;
        }
    }
    DestroyChildren();
    CView::Release();
}

// FUNCTION: DK4HD 0x140222ad0
void CScenarioMenuView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId >= 0 && nId <= 7) {
        EndModal(nId, TRUE);
    }
}

// FUNCTION: DK4HD 0x140223160
BOOL CScenarioMenuView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x140223610
EScenario CScenarioMenuView::Run(const BOOL* pbEnable) {
    if (Create(pbEnable)) {
        Open();
        Modal(-1);
        Close();
    }
    EScenario eResult = SCENARIO_NONE;
    if (GetViewModalResult(this) >= 0 && GetViewModalResult(this) < 7) {
        eResult = (EScenario)GetViewModalResult(this);
    }
    Release();
    return eResult;
}

// ============================================================================
// CScenarioSelectView
// ============================================================================

// FUNCTION: DK4HD 0x14021d3d0
CScenarioSelectView::CScenarioSelectView()
    : m_sSeed(0)
{
    m_pTitleSprite = NULL;
    for (int i = 0; i < 7; ++i) {
        m_apButton[i] = NULL;
    }
}

// FUNCTION: DK4HD 0x14021d810
CScenarioSelectView::~CScenarioSelectView() {
    Release();
}

// FUNCTION: DK4HD 0x14021fcf0
BOOL CScenarioSelectView::Create() {
    CView::Create(-1, NULL);

    m_pTitleSprite = new CSurfaceSprite();
    RECT rc = { 0x2b9, 1, 0x4c7, 0x69 };
    m_pTitleSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(ScaleSize(GetRectSize(rc), TRUE))));
    m_pTitleSprite->LoadG1TEx("InfoBox2.dk4", 0x48, NULL, NULL, 0, 0);
    m_pTitleSprite->Attach(ScaleRect(rc, TRUE), 0x65, NULL);

    CSurfaceTextArea cWriter(m_pTitleSprite);
    SetTextFontSize(&cWriter, ScaleSize((SIZE{ 20, 40 }), TRUE));
    cWriter.SetTextColor(0xffeaeaea);
    cWriter.DrawTextCenter("\x8e\xe5\x90l\x8c\xf6\x91I\x91\xf0", FALSE, *(const CPoint*)&POINT{ 0, 0 }, NULL);

    POINT apos[7] = {
        { 0x10c, 0x9b },
        { 0x3e7, 0x9b },
        { 0x278, 0x9b },
        { 0x551, 0x9b },
        { 0x1c4, 0x218 },
        { 0x331, 0x218 },
        { 0x49e, 0x218 },
    };

    for (EScenario eScenario = SCENARIO_MIN; eScenario < NUM_SCENARIO; ++eScenario) {
        m_apButton[eScenario] = new CScenarioButton();
        m_apButton[eScenario]->Create(eScenario, apos[eScenario], this);
        m_apButton[eScenario]->Open();
    }

    CStandardGraphicalButton* pCancelBtn = new CStandardGraphicalButton();
    rc = RECT{ 0x35e, 0x3ab, 0x422, 0x3ef };
    pCancelBtn->Create(0x65, ScaleRect(rc, TRUE), 7, this, "InfoBox.dk4", 0x20, "\x83L\x83\x83\x83\x93\x83Z\x83\x8b", TRUE, NULL, 0);
    pCancelBtn->Open();
    return TRUE;
}

// FUNCTION: DK4HD 0x140220f10
void CScenarioSelectView::Release() {
    if (m_pTitleSprite) {
        m_pTitleSprite->Release();
        m_pTitleSprite->Detach();
        delete m_pTitleSprite;
        m_pTitleSprite = NULL;
    }
    DestroyChildren();
    CView::Release();
}

// FUNCTION: DK4HD 0x140222b40
void CScenarioSelectView::OnNotify(CView* pSender, intptr_t nId, const void* pParam) {
    (void)pSender;
    (void)pParam;
    if (nId >= 0 && nId <= 7) {
        EndModal(nId, TRUE);
    }
}

// FUNCTION: DK4HD 0x140223170
BOOL CScenarioSelectView::IsModalBarrier() {
    return TRUE;
}

// FUNCTION: DK4HD 0x1402236f0
EScenario CScenarioSelectView::Run() {
    if (Create()) {
        Open();
        Modal(-1);
        Close();
    }
    EScenario eResult = SCENARIO_NONE;
    if (GetViewModalResult(this) >= 0 && GetViewModalResult(this) < 7) {
        eResult = (EScenario)GetViewModalResult(this);
    }
    Release();
    return eResult;
}

// ============================================================================
// Top-level functions
// ============================================================================

// FUNCTION: DK4HD 0x140222f80
BOOL SelectScenario(SGameSeed* pSeed) {
    pSeed->Init(0, TRUE);
    CScenarioSelectView cSenarioSelectView;
    while (IsGameActive(&g_Dk4Game)) {
        EScenario eScenario = cSenarioSelectView.Run();
        if (eScenario != SCENARIO_NONE) {
            pSeed->Init((int)eScenario, TRUE);
            CPlayerStatusView cStatusView;
            if (cStatusView.Run(pSeed)) {
                return TRUE;
            }
        } else {
            break;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140223420
static BOOL SelectGoodSkills(int* panSkill) {
    CGoodSkillMenuData cGoodSkillMenuData;
    do {
        cGoodSkillMenuData.Clear();
        ShowMessage(0x6b);
        for (int i = 0; i < 3; ++i) {
            int nSkill = ShowMenu(&cGoodSkillMenuData);
            if (nSkill < 10) {
                cGoodSkillMenuData.AddSkill(nSkill);
            } else {
                return FALSE;
            }
        }
        if (ShowYesNoMessage(
                0x6c,
                GetSkillName(static_cast<ESkill>(cGoodSkillMenuData.GetSkill(0))),
                GetSkillName(static_cast<ESkill>(cGoodSkillMenuData.GetSkill(1))),
                GetSkillName(static_cast<ESkill>(cGoodSkillMenuData.GetSkill(2))))) {
            for (int i = 0; i < 3; ++i) {
                panSkill[i] = cGoodSkillMenuData.GetSkill(i);
            }
            return TRUE;
        }
    } while (IsGameActive(&g_Dk4Game));
    return FALSE;
}

// FUNCTION: DK4HD 0x1402237c0
EScenario ShowScenarioMenu(const BOOL* pbEnable) {
    CScenarioMenuView cView;
    return cView.Run(pbEnable);
}
