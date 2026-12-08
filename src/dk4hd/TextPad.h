#pragma once

#include "ScrollBar.h"
#include "Base/KanjiManager.h"
#include "Base/String.h"

class CIndicateMarker;
class CPerson;
class CShip;
class CTextPadView;

enum ENameArea {
    NAME_AREA_FIRST  = 0,
    NAME_AREA_MIDDLE = 1,
    NAME_AREA_FAMILY = 2,
    NAME_AREA_DONE   = 3,
    NAME_AREA_NONE   = 4,
};

ENameArea& operator++(ENameArea& eArea);                                       // 0x1402545b0

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CCaretSprite : public CSurfaceSprite {
public:
    CCaretSprite();                                                            // 0x140252620
    virtual ~CCaretSprite();                                                   // 0x140253df0

    virtual void Update();                                                     // 0x14025aaf0
    void ResetBlink();                                                         // 0x14025d050

    int m_nBlinkCount;                                                         // +0x98
};
static_assert(sizeof(CCaretSprite) == 0xF8, "CCaretSprite size");

class CDk4KanjiManager : public CKanjiManager {
public:
    CDk4KanjiManager();                                                        // 0x140252760

    virtual const SKanjiGroup* GetGroup(EKanjiIndex eIdx);                     // 0x14025afe0
    virtual int GetGroupCount();                                               // 0x14025afd0
};
static_assert(sizeof(CDk4KanjiManager) == 0x08, "CDk4KanjiManager size");

class CLetterSelectButton : public CPushButton {
public:
};
static_assert(sizeof(CLetterSelectButton) == 0xC8, "CLetterSelectButton size");

class CLetterSelectScrollView : public CScrollBarView {
public:
    virtual void LoadSurfaces(const RECT& rc);                                 // 0x14025c010

    POINT m_aPos[6] = {                                                        // +0xD8
        { 0x5ea, 0x2b7 },
        { 0x5e6, 0x2b1 },
        { 0x5e3, 0x29f },
        { 0x5e3, 0x29f },
        { 0x5e3, 0x2b7 },
        { 0x5e3, 0x3b7 },
    };
    SIZE m_aSize[6] = {                                                        // +0x108
        { 0x1e, 0x0a },
        { 0x24, 0x107 },
        { 0x2c, 0x130 },
        { 0x2c, 0x18 },
        { 0x2c, 0x0a },
        { 0x2c, 0x18 },
    };
};
static_assert(sizeof(CLetterSelectScrollView) == 0x1F8, "CLetterSelectScrollView size");

class CLetterSelectView : public CSurfaceSpriteView {
public:
    CLetterSelectView();                                                       // 0x140252cc0
    virtual ~CLetterSelectView();                                              // 0x140253f90

    virtual void Release();                                                    // 0x1402591e0
    virtual CView* GetFirstFocusView();                                        // 0x14025ad60
    virtual void OnOpen();                                                     // 0x14025cf80
    virtual void OnClose();                                                    // 0x14025cc00
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x14025a6e0
    virtual void OnMouseMove(const POINT& pos);                                // 0x14025cf00
    virtual BOOL OnKey(const DWORD* pKey);                                     // 0x14025cce0
    virtual CView* GetCancelView();                                            // 0x14025abe0
    virtual BOOL OnCancel();                                                   // 0x14025cb70

    BOOL Create(CTextPadView* pTextPad, int nPriority, const POINT& pos,
                intptr_t nId, CView* pParent);                                 // 0x1402562a0
    void DrawBackground();                                                     // 0x1402598d0
    void DrawLetters();                                                        // 0x140259920
    void HideLetters();                                                        // 0x14025a3f0
    CSize GetFontSize() const;                                                 // 0x14025aed0
    RECT GetLetterButtonRect(int nIndex) const;                                // 0x14025b530
    RECT GetLetterAreaRect() const;                                            // 0x14025b7f0
    int GetStartIndex() const;                                                 // 0x14025bea0
    BOOL IsInLetterArea(const POINT& pos) const;                               // 0x14025cac0
    void SetKanjiGroup(const char* pszLabel);                                  // 0x14025d440

    POINT m_aPos[3] = {                                                        // +0xB0
        { 0x3dd, 0x277 },
        { 0x488, 0x2d8 },
        { 0x5e3, 0x29f },
    };
    SIZE m_aSize[3] = {                                                        // +0xC8
        { 0x276, 0x17c },
        { 0x11e, 0xaf },
        { 0x2c, 0x130 },
    };
    CSurface* m_pBackSurface;                                                  // +0xE0
    CLetterSelectScrollView* m_pScrollBar;                                     // +0xE8
    CTextPadView* m_pTextPad;                                                  // +0xF0
    BOOL m_bMouseMoved;                                                        // +0xF8
    int m_nPadFC;                                                              // +0xFC
    EKanjiIndex m_eKanjiIndex;                                                 // +0x100
    int m_nDisplayCount;                                                       // +0x104
};
static_assert(sizeof(CLetterSelectView) == 0x200, "CLetterSelectView size");

class CPlayerNameView : public CSurfaceSpriteView {
public:
    CPlayerNameView();                                                         // 0x140252fe0
    virtual ~CPlayerNameView();                                                // 0x140254100

    virtual void Release();                                                    // 0x140259420

    BOOL Create(int nPriority, int nChara, const POINT* pPos);                 // 0x140256850
    void DrawNames(const char* pszFirst, const char* pszMiddle,
                   const char* pszFamily);                                     // 0x140259bd0
    RECT GetNameRect(ENameArea eArea) const;                                   // 0x14025ba00
    RECT GetLabelRect(ENameArea eArea) const;                                  // 0x14025bbb0
    void SetFocusArea(ENameArea eArea);                                        // 0x14025d0d0

    POINT m_aPos[9] = {                                                        // +0xB0
        { 0x12d, 0x45 },
        { 0x165, 0x7a },
        { 0x151, 0x66 },
        { 0x26d, 0x81 },
        { 0x26d, 0xe5 },
        { 0x26d, 0x149 },
        { 0x27f, 0xaa },
        { 0x27f, 0x10e },
        { 0x27f, 0x172 },
    };
    SIZE m_aSize[9] = {                                                        // +0xF8
        { 0x2b0, 0x196 },
        { 0xe0, 0x120 },
        { 0x10c, 0x158 },
        { 0x14c, 0x1a },
        { 0x14c, 0x1a },
        { 0x14c, 0x1a },
        { 0x128, 0x1a },
        { 0x128, 0x1a },
        { 0x128, 0x1a },
    };
    CSurface* m_pBackSurface;                                                  // +0x140
    CIndicateMarker* m_pMarker;                                                // +0x148
};
static_assert(sizeof(CPlayerNameView) == 0x248, "CPlayerNameView size");

class CTargetStringView : public CSurfaceSpriteView, public CString {
public:
    CTargetStringView(int nMaxLen);                                            // 0x1402534b0
    virtual ~CTargetStringView();                                              // 0x140254270

    virtual void Release();                                                    // 0x1402595e0
    virtual BOOL CanFocus() { return FALSE; }                                  // 0x14025ca50
    virtual BOOL OnLButtonDown(const POINT& pos);                              // 0x14025cdf0

    void InsertText(const char* pszText);                                      // 0x140254da0
    BOOL CanInsert() const;                                                    // 0x140255110
    void SetCaretPos(int nPos);                                                // 0x140255180
    void MoveCaretToEnd();                                                     // 0x140255590
    void MoveCaretLeft();                                                      // 0x140255610
    void MoveCaretRight();                                                     // 0x140255660
    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent);  // 0x140257610
    void DeleteChar();                                                         // 0x140258fb0
    void DrawText();                                                           // 0x14025a0e0
    CSize GetFontSize() const;                                                 // 0x14025af50
    int GetMaxLength() const;                                                  // 0x14025b9b0
    int GetLength() const;                                                     // 0x14025be50
    void SetText(const char* pszText);                                         // 0x14025d3d0

    int m_nCaretPos;                                                           // +0xC8
    CCaretSprite* m_pCaret;                                                    // +0xD0
    POINT m_ptTextOrigin;                                                      // +0xD8
};
static_assert(sizeof(CTargetStringView) == 0x1D8, "CTargetStringView size");

class CTextPadView : public CSurfaceSpriteView, public CDk4KanjiManager {
public:
    CTextPadView();                                                            // 0x140253730
    virtual ~CTextPadView();                                                   // 0x140254410

    virtual void Release();                                                    // 0x140259720
    virtual CView* GetNextFocusView(CView* pStart, EFocusDir eDir);            // 0x14025bd70
    virtual CView* GetFirstFocusView();                                        // 0x14025ae20
    virtual BOOL IsModalBarrier() { return TRUE; }                             // 0x14025cb50
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x14025a8c0
    virtual CView* GetCancelView();                                            // 0x14025aca0

    void AddText(const char* pszText);                                         // 0x1402550c0
    BOOL Create(const POINT& pos, int nPriority);                              // 0x140257910
    RECT GetKanaButtonRect(int nIndex) const;                                  // 0x14025b080
    void InitTargetString(int nMaxLen, const char* pszInit);                   // 0x14025bf90
    BOOL Input(char* pszBuf, int nMaxLen, int nPriority, const POINT* pPos);   // 0x14025c7b0

    POINT m_aPos[15] = {                                                       // +0xB8
        { 0x285, 0x45 },
        { 0x3dd, 0x277 },
        { 0x3dd, 0x45 },
        { 0x5a3, 0x211 },
        { 0x418, 0xad },
        { 0x47d, 0xad },
        { 0x5c3, 0xaf },
        { 0x50c, 0x211 },
        { 0x410, 0x7a },
        { 0x46c, 0x101 },
        { 0x46c, 0x131 },
        { 0x46c, 0x161 },
        { 0x46c, 0x191 },
        { 0x46c, 0x1c1 },
        { 0x56c, 0x1c8 },
    };
    SIZE m_aSize[15] = {                                                       // +0x130
        { 0x276, 0x21a },
        { 0x276, 0x17c },
        { 0x276, 0x21a },
        { 0x8c, 0x2e },
        { 0x44, 0x2e },
        { 0x44, 0x2e },
        { 0x6c, 0x2e },
        { 0x8c, 0x2e },
        { 0x20e, 0x1a },
        { 0x160, 0x20 },
        { 0x160, 0x20 },
        { 0x160, 0x20 },
        { 0x160, 0x20 },
        { 0xfe, 0x20 },
        { 0x60, 0x18 },
    };
    CTargetStringView* m_pTargetString;                                        // +0x1A8
    CLetterSelectView* m_pLetterSelect;                                        // +0x1B0
};
static_assert(sizeof(CTextPadView) == 0x2B0, "CTextPadView size");

#pragma warning(pop)

BOOL ChangeShipNameMenu(CPerson* pPerson, int nPriority);                      // 0x1402556b0
BOOL InputForceName(CString* pForceName, BOOL bConfirm, int nPriority);        // 0x140255870
BOOL InputPlayerName(CString* pFirst, CString* pMiddle, CString* pFamily,
                     BOOL bConfirm, int nChara, int nPriority);                // 0x140255a00
BOOL InputShipNameString(CString* pShipName, int nPriority);                   // 0x140256070
BOOL InputShipName(CShip* pShip, int nPriority);                               // 0x140256180
BOOL ShowTextPad(char* pszBuf, int nMaxLen, int nPriority, const POINT* pPos); // 0x14025c6a0
