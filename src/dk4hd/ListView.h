#pragma once

#include "ScrollBar.h"

#pragma warning(push)
#pragma warning(disable: 4250) // inherits via dominance

class CObject;

class COLBDrawLine; // defined at the end of this file

class CListView : public virtual CRectView {
public:
    CListView();                                                               // 0x140138920
    virtual ~CListView();                                                      // 0x140139430

    // Own virtuals (+0x00..+0x20)
    virtual void OnSelectLine(int nLine);                                      // slot 0 (+0x00) 0x14013e080
    virtual void OnOverLine(BOOL bOver, int nLine);                            // slot 1 (+0x08) 0x14013eb20
    virtual void OnSelectLineChange(BOOL bSelect, int nLine);                  // slot 2 (+0x10) 0x14013e4b0
    virtual RECT GetLineRect(int nLine);                                       // slot 3 (+0x18) 0x14013ca70
    virtual void DrawLines(int nStart, int nCount) = 0;                        // slot 4 (+0x20) _purecall

    // CRectView / CView overrides
    virtual void OnMouseOver(BOOL bOver);                                      // 0x14013ed00
    virtual BOOL OnLButtonDown(const POINT& pos);                              // 0x14013ddb0
    virtual BOOL OnLButtonUp(const POINT& pos);                                // 0x14013def0
    virtual void OnMouseMove(const POINT& pos);                                // 0x14013e520
    virtual void OnLoseCapture();                                              // 0x14013e160

    int GetLineCount() const { return m_nLineCount; }                          // 0x14013c980
    int GetSelectLine() const { return m_nSelectLine; }                        // 0x14013c7b0
    int GetLineFromPos(const POINT& pos);                                      // 0x14013c7d0
    void SetLineParam(RECT rcFirst, int nHeight, int nCount);                  // 0x14013f370
    BOOL SetSelectLine(int nLine);                                             // 0x14013f2b0
    BOOL SetOverLine(int nLine);                                               // 0x14013f410

    RECT m_rcFirstLine;                                                        // +0x10
    int m_nLineHeight;                                                         // +0x20
    int m_nLineCount;                                                          // +0x24
    RECT m_rcListArea;                                                         // +0x28
    int m_nSelectLine;                                                         // +0x38
    int m_nOverLine;                                                           // +0x3C
};
static_assert(sizeof(CListView) == 0xE0, "CListView size");
static_assert(offsetof(CListView, m_rcFirstLine) == 0x10, "CListView::m_rcFirstLine");
static_assert(offsetof(CListView, m_nSelectLine) == 0x38, "CListView::m_nSelectLine");

class CSurfaceSpriteListView : public CSurfaceSpriteView, public CListView {
public:
    CSurfaceSpriteListView();                                                  // 0x1401390e0
    virtual ~CSurfaceSpriteListView();                                         // 0x140139790

    virtual void ClearSurface();                                               // slot 11 (+0x58) 0x14013a080

    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                const RECT& rcLine, int nLineHeight, int nLineCount);          // 0x14013b7d0
};
static_assert(sizeof(CSurfaceSpriteListView) == 0x1E8, "CSurfaceSpriteListView size");

class CListBox : public CSurfaceSpriteListView {
public:
    CListBox();                                                                // 0x140138360
    virtual ~CListBox();                                                       // 0x140139280

    // CSurfaceSpriteListView / CSurfaceSpriteView / CRectView overrides
    virtual void Release();                                                    // 0x14013b8c0
    virtual DWORD GetRepeatInterval(BOOL bRepeat);                             // 0x14013c670
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam);   // 0x14013c5c0
    virtual BOOL OnKey(const DWORD* pKey);                                     // 0x14013da80
    virtual BOOL OnFocus(BOOL bFocus);                                         // 0x14013d980

    // Own virtuals (+0x60..+0x70 on primary vtable)
    virtual void OnDecide(int nIndex);                                         // slot 12 (+0x60) 0x14013d7d0
    virtual void OnFocusLine(BOOL bFocus, int nLine);                          // slot 13 (+0x68) 0x14013dfa0
    virtual void DrawItem(int nIndex, CSurfaceTextArea* pWriter, CSurface* pSurf,
                          const RECT& rcLine, BOOL bFocus, BOOL bSelect);      // slot 14 (+0x70) 0x14013bbf0

    // CListView overrides
    virtual void OnSelectLine(int nLine);                                      // 0x14013dff0
    virtual void OnOverLine(BOOL bOver, int nLine);                            // 0x14013e6a0
    virtual void OnSelectLineChange(BOOL bSelect, int nLine);                  // 0x14013e240
    virtual RECT GetLineRect(int nLine);                                       // 0x14013c9a0
    virtual void DrawLines(int nStart, int nCount);                            // 0x14013bd30

    BOOL Create(int nLineHeight, int nScrollWidth, int nTotal, int nPos,
                int nPriority, const RECT& rc, intptr_t nId, CView* pParent);  // 0x14013a0e0
    BOOL Create(int nPriority, const RECT& rc, intptr_t nId, CView* pParent,
                const RECT& rcLine, int nLineHeight, int nPage, int nTotal,
                int nPos, CScrollBarView* pScrollBar);                         // 0x14013a520

    int GetFocusIndex() const { return m_nFocusIndex; }                        // 0x14013c790
    int GetSelectedIndex() const { return m_nSelectedIndex; }                  // 0x14013ce80
    int GetTotal() const;                                                      // 0x14013c720
    int GetPage() const;                                                       // 0x14013cd50
    int GetPos() const;                                                        // 0x14013cdc0
    int GetLineFromIndex(int nIndex) const;                                    // 0x14013c8f0
    void Redraw();                                                             // 0x14013ee30
    BOOL SetFocusIndex(int nIndex);                                            // 0x14013f120

    int m_nFocusIndex;                                                         // +0xF0
    int m_nSelectedIndex;                                                      // +0xF4
    CScrollBarView* m_pScrollBar;                                              // +0xF8
};
static_assert(sizeof(CListBox) == 0x1F8, "CListBox size");
static_assert(offsetof(CListBox, m_nFocusIndex) == 0xF0, "CListBox::m_nFocusIndex");
static_assert(offsetof(CListBox, m_pScrollBar) == 0xF8, "CListBox::m_pScrollBar");

class CObjectListBox : public CListBox {
public:
    CObjectListBox();                                                          // 0x140138a30
    virtual ~CObjectListBox();                                                 // 0x1401394d0

    virtual void DrawItem(int nIndex, CSurfaceTextArea* pWriter, CSurface* pSurf,
                          const RECT& rcLine, BOOL bFocus, BOOL bSelect);      // 0x14013bc10

    BOOL Create(const int* panObjectKey, COLBDrawLine* pDrawer,
                const RECT& rcLine, int nLineHeight, int nPage, int nTotal,
                int nPos, int nPriority, const RECT& rc, intptr_t nId,
                CView* pParent, CScrollBarView* pScrollBar);                   // 0x14013a8e0
    CObject* GetObject(int nIndex);                                            // 0x14013ccf0

    const int* m_panObjectKey;                                                 // +0x100
    COLBDrawLine* m_pDrawer;                                                   // +0x108
};
static_assert(sizeof(CObjectListBox) == 0x208, "CObjectListBox size");
static_assert(offsetof(CObjectListBox, m_panObjectKey) == 0x100, "CObjectListBox::m_panObjectKey");
static_assert(offsetof(CObjectListBox, m_pDrawer) == 0x108, "CObjectListBox::m_pDrawer");

class CListBoxScrollView : public CScrollBarView {
public:
    // compiler-generated ctor: 0x1401385b0
    // compiler-generated dtor: 0x1401393f0

    virtual void LoadSurfaces(const RECT& rc);                                 // 0x14013ceb0

    POINT m_aptPos[6] = {                                                      // +0xD8
        { 961, 347 },
        { 958, 342 },
        { 955, 321 },
        { 955, 321 },
        { 955, 345 },
        { 955, 712 },
    };
    POINT m_aptSize[6] = {                                                     // +0x108
        { 30, 10 },
        { 36, 372 },
        { 44, 415 },
        { 44, 24 },
        { 44, 10 },
        { 44, 24 },
    };
};
static_assert(sizeof(CListBoxScrollView) == 0x1F8, "CListBoxScrollView size");
static_assert(offsetof(CListBoxScrollView, m_aptPos) == 0xD8, "CListBoxScrollView::m_aptPos");
static_assert(offsetof(CListBoxScrollView, m_aptSize) == 0x108, "CListBoxScrollView::m_aptSize");

class CSelectObjectView : public CSurfaceSpriteView {
public:
    CSelectObjectView();                                                       // 0x140138c80
    virtual ~CSelectObjectView();                                              // 0x140139640

    virtual void Release();                                                    // 0x14013ba40
    virtual BOOL OnDirKey(const DWORD* pKey);                                  // 0x14013d750
    virtual BOOL IsModalBarrier() { return TRUE; }                             // 0x14013d700

    BOOL Create(const int* panObjectKey, int nCount, COLBDrawLine* pDrawer,
                int nPos, const POINT* pPos, int nPriority, BOOL bCancel);     // 0x14013a9e0
    int Exec();                                                                // 0x14013bad0
    CObjectListBox* GetListBox();                                              // 0x14013cc00
    int GetSelectedIndex();                                                    // 0x14013cc90
    void Redraw();                                                             // 0x14013ef40

    POINT m_aptPos[8] = {                                                      // +0xB0
        { 130, 261 },
        { 524, 735 },
        { 241, 356 },
        { 241, 426 },
        { 241, 496 },
        { 241, 566 },
        { 241, 636 },
        { 988, 321 },
    };
    POINT m_aptSize[8] = {                                                     // +0xF0
        { 982, 594 },
        { 140, 46 },
        { 718, 66 },
        { 718, 66 },
        { 718, 66 },
        { 718, 66 },
        { 718, 66 },
        { 44, 415 },
    };
    CListBoxScrollView* m_pScrollBar;                                          // +0x130
};
static_assert(sizeof(CSelectObjectView) == 0x230, "CSelectObjectView size");
static_assert(offsetof(CSelectObjectView, m_aptPos) == 0xB0, "CSelectObjectView::m_aptPos");
static_assert(offsetof(CSelectObjectView, m_pScrollBar) == 0x130, "CSelectObjectView::m_pScrollBar");

int SelectObjectFromList(const int* panObjectKey, int nCount,
                         COLBDrawLine* pDrawer, int nPos,
                         const POINT* pPos, int nPriority);                    // 0x14013efc0

// The object list's line drawer (RTTI; SelectObject.cpp defines it). Defined after the list views so that its
// members are declared where SelectShip.h declared them before.
class COLBDrawLine {
public:
    COLBDrawLine();                                                            // 0x140215b80 (SelectObject.cpp)
    virtual void Draw(CObject* pObj, CSurfaceTextArea* pWriter, CSurface* pSurf,
                      const RECT& rcLine, BOOL bFocus, BOOL bSelect) = 0;
    virtual ~COLBDrawLine();                                                   // 0x140216f60 (SelectObject.cpp)
};
static_assert(sizeof(COLBDrawLine) == 0x08, "COLBDrawLine size");

#pragma warning(pop)
