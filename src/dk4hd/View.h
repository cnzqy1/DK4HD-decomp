#pragma once

#include "Base/BaseTypes.h"
#include "Base/SimpleList.h"

const POINT POS_ZERO = { 0, 0 };

// Shared geometry helpers (defined in Base/Balloon.cpp, AcrossGame.cpp, ListView.cpp, etc.)
inline int Abs(int nVal) { // 0x1400856a0
    return (nVal > 0) ? nVal : -nVal;
}

POINT operator+(const POINT& a, const POINT& b);        // 0x14002c620
POINT operator-(const POINT& a, const POINT& b);        // 0x14002c590
POINT& operator+=(POINT& a, const POINT& b);            // 0x14006a970
BOOL operator<(const POINT& a, const POINT& b);         // 0x1401f6b80
BOOL operator<=(const POINT& a, const POINT& b);        // 0x1401f6c00
POINT ClampPointToRect(const POINT& pt, const RECT& rc);      // 0x1400353c0
POINT GetRectTopLeft(const RECT& rc);                   // 0x14002fca0
SIZE GetRectSize(const RECT& rc);                       // 0x140035c20
int GetRectWidth(const RECT& rc);                       // 0x140035c00
int GetRectHeight(const RECT& rc);                      // 0x1400353a0
void SetRectWidth(RECT& rc, int nWidth);                // 0x140075b90
void SetRectHeight(RECT& rc, int nHeight);              // 0x140075a50
RECT MakeRect(const POINT& p1, const POINT& p2);        // 0x1400306d0
RECT MakeRectSize(const POINT& pos, const POINT& size); // 0x1400308a0
RECT operator+(const RECT& rc, const POINT& pt);        // 0x140139910
RECT ClampRectToArea(const RECT& rc, const RECT& rcBound);    // 0x1400354f0
RECT& InflateRectSize(RECT& rc, const SIZE& sz);        // 0x14003c690

enum EFocusDir {
    FOCUS_DIR_UP    = 0,
    FOCUS_DIR_RIGHT = 1,
    FOCUS_DIR_DOWN  = 2,
    FOCUS_DIR_LEFT  = 3,
    FOCUS_DIR_COUNT = 4,
    FOCUS_DIR_NONE  = 5,
};

enum EFunctionKey {
    FUNC_KEY_0     = 0,
    FUNC_KEY_1     = 1,
    FUNC_KEY_2     = 2,
    FUNC_KEY_3     = 3,
    FUNC_KEY_4     = 4,
    FUNC_KEY_COUNT = 5,
};

struct STriggerState {
    STriggerState(int nState, int nSeId, const POINT& pos); // 0x140298d90
    virtual ~STriggerState();                               // 0x1402991d0

    int m_nState;   // +0x08
    int m_nSeId;    // +0x0C
    POINT m_pos;    // +0x10
};
static_assert(sizeof(STriggerState) == 0x18, "STriggerState size");

extern STriggerState g_TriggerState0; // 0x1442a95f8
extern STriggerState g_TriggerState1; // 0x1442a9610

class CView;

class CViewSeeker {
public:
    CViewSeeker();                                                          // 0x140298d30
    virtual ~CViewSeeker();                                                 // 0x1402991b0
    virtual void Check(CView* pView, int nDist, int nCross, int nOffset);   // 0x140299c60

    void Init();        // 0x14029b070
    CView* GetResult(); // 0x14029aee0

    CView* m_pBestFwd;      // +0x08
    DWORD m_dwBestFwdCross; // +0x10
    int m_nBestFwdDist;     // +0x14
    CView* m_pBestWrap;     // +0x18
    DWORD m_dwBestWrapCross;// +0x20
    int m_nBestWrapDist;    // +0x24
};
static_assert(sizeof(CViewSeeker) == 0x28, "CViewSeeker size");

class CStraightViewSeeker : public CViewSeeker {
public:
    virtual void Check(CView* pView, int nDist, int nCross, int nOffset);   // 0x140299bf0
};
static_assert(sizeof(CStraightViewSeeker) == 0x28, "CStraightViewSeeker size");

class CView : public CSimpleLink, public CSimpleList {
public:
    CView();                                                                // 0x140298c20
    virtual ~CView();                                                       // 0x140299110
    virtual CView* GetNextFocusView(CView* pStart, EFocusDir eDir);         // slot  1 (+0x08) 0x14029ac50
    virtual DWORD GetRepeatInterval(BOOL bRepeat) {                         // slot  2 (+0x10) 0x14002fab0
        return GetDefaultRepeatInterval(bRepeat);
    }
    virtual BOOL OnDirKey(const DWORD* pKey) {                              // slot  3 (+0x18) 0x1400309b0
        return MoveFocusByDirKey(pKey);
    }
    virtual BOOL CanFocus() { return TRUE; }                                // slot  4 (+0x20) 0x14002ffe0
    virtual CView* GetFirstFocusView();                                     // slot  5 (+0x28) 0x14029a8a0
    virtual CView* GetDefaultFocusView();                                   // slot  6 (+0x30) 0x14029a940
    virtual void OnOpen() {}                                                // slot  7 (+0x38) 0x140031190
    virtual void OnClose() {}                                               // slot  8 (+0x40) 0x140030f40
    virtual CPoint GetPos() { return *(const CPoint*)&POS_ZERO; }           // slot  9 (+0x48) 0x140084890
    virtual RECT GetRect() {                                                // slot 10 (+0x50) 0x14002fb70
        CPoint pos = GetPos();
        return MakeRect(pos, pos);
    }
    virtual BOOL HitTest(const POINT& pos) { (void)pos; return TRUE; }      // slot 11 (+0x58) 0x140084c70
    virtual BOOL IsModalBarrier() { return FALSE; }                         // slot 12 (+0x60) 0x140030500
    virtual void OnNotify(CView* pSender, intptr_t nId, const void* pParam){// slot 13 (+0x68) 0x14002ef40
        (void)pSender;
        (void)pParam;
        EndModal(nId, TRUE);
    }
    virtual CView* GetFunctionKeyView(EFunctionKey eKey) {                  // slot 14 (+0x70) 0x14002fc60
        (void)eKey;
        return NULL;
    }
    virtual void OnMouseOver(BOOL bOver) { (void)bOver; }                   // slot 15 (+0x78) 0x140031160
    virtual BOOL OnLButtonDown(const POINT& pos) { (void)pos; return FALSE; }// slot 16 (+0x80) 0x140084d50
    virtual BOOL OnLButtonUp(const POINT& pos) { (void)pos; return FALSE; }  // slot 17 (+0x88) 0x140084d70
    virtual void OnMouseMove(const POINT& pos) { (void)pos; }               // slot 18 (+0x90) 0x140030fd0
    virtual BOOL OnChar(DWORD dwChar) { (void)dwChar; return FALSE; }       // slot 19 (+0x98) 0x1400311d0
    virtual BOOL OnKey(const DWORD* pKey);                                  // slot 20 (+0xA0) 0x14029c2f0
    virtual CView* GetCancelView();                                         // slot 21 (+0xA8) 0x14029a6c0
    virtual BOOL OnCancel();                                                // slot 22 (+0xB0) 0x14029bc80
    virtual BOOL OnFunctionKey(EFunctionKey eKey);                          // slot 23 (+0xB8) 0x14029c180
    virtual BOOL OnFocus(BOOL bFocus);                                      // slot 24 (+0xC0) 0x14029c100
    virtual void OnLoseCapture() {}                                         // slot 25 (+0xC8) 0x140084d90
    virtual void OnMouseHold(const POINT& pos, BOOL bInside, BOOL bHeld) {  // slot 26 (+0xD0) 0x140084da0
        (void)pos; (void)bInside; (void)bHeld;
    }
    virtual void OnTrigger(const STriggerState* pState);                    // slot 27 (+0xD8) 0x14029d950
    virtual void OnMove();                                                  // slot 28 (+0xE0) 0x14029d420
    virtual void Release();                                                 // slot 29 (+0xE8) 0x140299f10

    // Non-virtual methods (defined in View.cpp)
    void AddChild(CView* pChild);                                           // 0x140299850
    BOOL ChangeFocus(CView* pView, BOOL bSaveLast);                         // 0x1402998c0
    BOOL ChangeFocusById(intptr_t nId, BOOL bFallbackFirst);                // 0x1402999d0
    void Close();                                                           // 0x140299b00
    BOOL Create(intptr_t nId, CView* pParent);                              // 0x140299e80
    void DestroyChildren();                                                 // 0x140299f90
    void DestroyAllChildren();                                              // 0x14029a070
    CView* GetChild(intptr_t nId);                                          // 0x14029a760
    static DWORD GetDefaultRepeatInterval(BOOL bRepeat);                    // 0x14029a800
    CView* GetTailChild();                                                  // 0x14029a850
    CView* GetLastFocusView();                                              // 0x14029aa50
    CView* GetNextFocusView(CView* pStart);                                 // 0x14029ab20
    CView* GetPrevChild(CView* pChild);                                     // 0x14029ad10
    CView* GetPrevFocusView(CView* pStart);                                 // 0x14029ad60
    CPoint GetScreenPos();                                                  // 0x14029af20
    void HideChildren();                                                    // 0x14029aff0
    BOOL CheckKeyRepeat(int nKey, BOOL* pbRepeat);                          // 0x14029b0e0
    BOOL IsFocus();                                                         // 0x14029b240
    BOOL IsFocusTree();                                                     // 0x14029b2a0
    BOOL IsMouseOver();                                                     // 0x14029b360
    intptr_t Modal(intptr_t nDefaultResult);                                // 0x14029b410
    BOOL MoveFocusByDirKey(const DWORD* pKey);                              // 0x14029b4b0
    BOOL MoveFocusByOrderKey(const DWORD* pKey);                            // 0x14029b6e0
    BOOL MoveFocusNext(BOOL bForward);                                      // 0x14029b8b0
    BOOL MoveFocusDir(EFocusDir eDir);                                      // 0x14029b9e0
    void Open();                                                            // 0x14029da30
    BOOL RemoveChild(CView* pChild);                                        // 0x14029dad0
    void ResetFocus(BOOL bSaveLast);                                        // 0x14029db30
    CView* SeekFocusView(CViewSeeker* pSeeker, CView* pStart, EFocusDir eDir);// 0x14029db90
    void SetKeyRepeat(int nKey, BOOL bRepeat);                              // 0x14029e390
    void ShowChildren();                                                    // 0x14029e520

    // Inline helpers
    intptr_t GetId() const { return m_nId; }                                // 0x14002fc80
    BOOL IsActive() const { return m_bActive; }                             // 0x14007e380
    CView* GetParent() const { return m_pParent; }                          // 0x1400b0e40
    CView* GetHeadChild() { return (CView*)CSimpleList::GetHead(); }        // 0x140211b10
    CView* GetNextChild(CView* pChild) { return (CView*)CSimpleList::GetNext(pChild); } // 0x140211350
    BOOL IsFocusChild(CView* pView) const { return m_pFocusChild == pView; }// 0x1400304a0
    void ResetRepeatKey() { m_nRepeatKey = 0x14; }                          // 0x14013efa0
    void SetModal(BOOL bModal) { m_bModal = bModal; }                       // 0x14009dc90
    BOOL IsModal() const;                                                   // 0x14009c070 (DeckPersonnel.cpp)
    BOOL IsFocusDirect();                                                   // 0x14009bf80 (DeckPersonnel.cpp)
    intptr_t GetModalResult() const { return m_nModalResult; }              // 0x14002fd10
    void EndModal(intptr_t nResult, BOOL bEnd) {                            // 0x140031a40
        m_nModalResult = nResult;
        if (bEnd) {
            m_bModal = FALSE;
        }
    }
    BOOL Notify(CView* pTarget, intptr_t nId, const void* pParam) {         // 0x1400963a0
        if (pTarget) {
            pTarget->OnNotify(this, nId, pParam);
            return TRUE;
        }
        return FALSE;
    }
    BOOL NotifyParent(intptr_t nId, const void* pParam) {                   // 0x1400ac9d0
        return Notify(GetParent(), nId, pParam);
    }

    CView* m_pParent;           // +0x30
    intptr_t m_nId;             // +0x38
    BOOL m_bModal;              // +0x40
    intptr_t m_nModalResult;    // +0x48
    BOOL m_bActive;             // +0x50
    CView* m_pFocusChild;       // +0x58
    int m_nRepeatKey;           // +0x60
    DWORD m_dwRepeatStart;      // +0x64
    DWORD m_dwRepeatInterval;   // +0x68
    intptr_t m_nLastFocusId;    // +0x70
    void* m_pUnk78;             // +0x78
};
static_assert(sizeof(CView) == 0x80, "CView size");
static_assert(offsetof(CView, m_pParent) == 0x30, "CView::m_pParent");
static_assert(offsetof(CView, m_nId) == 0x38, "CView::m_nId");
static_assert(offsetof(CView, m_bModal) == 0x40, "CView::m_bModal");
static_assert(offsetof(CView, m_nModalResult) == 0x48, "CView::m_nModalResult");
static_assert(offsetof(CView, m_bActive) == 0x50, "CView::m_bActive");
static_assert(offsetof(CView, m_pFocusChild) == 0x58, "CView::m_pFocusChild");
static_assert(offsetof(CView, m_nRepeatKey) == 0x60, "CView::m_nRepeatKey");
static_assert(offsetof(CView, m_nLastFocusId) == 0x70, "CView::m_nLastFocusId");

class CRectView : public CView {
public:
    CRectView();                                                            // 0x140298910
    virtual ~CRectView();                                                   // 0x140298f60
    virtual CPoint GetPos() {                                               // slot  9 0x14002fe90
        return static_cast<const CPoint&>(GetRectTopLeft(m_rcRect));
    }
    virtual BOOL HitTest(const POINT& pos);                                 // slot 11 0x14029b1a0
    virtual BOOL OnLButtonDown(const POINT& pos);                           // slot 16 0x14029c620
    virtual BOOL OnLButtonUp(const POINT& pos);                             // slot 17 0x14029caf0
    virtual void OnLoseCapture();                                           // slot 25 0x14029ccb0
    virtual void OnMouseHold(const POINT& pos, BOOL bInside, BOOL bHeld);   // slot 26 0x14029cd60
    virtual void OnMove();                                                  // slot 28 0x14029d2f0
    virtual void Move(const POINT& pos);                                    // slot 30 (+0xF0) 0x14029e420
    virtual BOOL IsDraggable() { return FALSE; }                            // slot 31 (+0xF8) 0x1400303f0
    virtual int GetDragMode() { return 1; }                                 // slot 32 (+0x100) 0x14002fb60

    BOOL Create(const RECT& rc, intptr_t nId, CView* pParent);              // 0x140299df0
    void DragMove(const POINT& ptDelta);                                    // 0x14029a170

    CPoint GetSize() const {                                                // 0x140078290
        return *reinterpret_cast<const CPoint*>(&static_cast<const SIZE&>(GetRectSize(m_rcRect)));
    }
    RECT GetLocalRect() const {                                             // 0x1400b0ec0
        return m_rcRect;
    }
    RECT GetScreenRect() {                                                  // 0x140078190
        return MakeRectSize(GetScreenPos(), GetSize());
    }

    RECT m_rcRect;      // +0x80
    BOOL m_bDragging;   // +0x90
};
static_assert(sizeof(CRectView) == 0x98, "CRectView size");
static_assert(offsetof(CRectView, m_rcRect) == 0x80, "CRectView::m_rcRect");
static_assert(offsetof(CRectView, m_bDragging) == 0x90, "CRectView::m_bDragging");

class CButton : public virtual CRectView {
public:
    CButton();                                                              // 0x140298660
    virtual ~CButton();                                                     // 0x140298e00

    // Own virtuals (vtable at +0x00)
    virtual void OnButton(const POINT* pPos);                               // own slot 0 (+0x00) 0x14029bad0
    virtual BOOL IsFocusCursor() { return TRUE; }                           // own slot 1 (+0x08) 0x140030490
    virtual BOOL IsOverCursor() { return TRUE; }                            // own slot 2 (+0x10) 0x1400305d0
    virtual void OnPressStateChanged(BOOL bPressed) { (void)bPressed; }     // own slot 3 (+0x18) 0x1400311c0

    // CView / CRectView overrides
    virtual void OnMouseOver(BOOL bOver);                                   // 0x14029d4b0
    virtual BOOL OnLButtonDown(const POINT& pos);                           // 0x14029c4e0
    virtual BOOL OnLButtonUp(const POINT& pos);                             // 0x14029c8e0
    virtual void OnMouseMove(const POINT& pos);                             // 0x14029cf60
    virtual BOOL OnKey(const DWORD* pKey);                                  // 0x14029c260
    virtual BOOL OnFocus(BOOL bFocus);                                      // 0x14029bd20
    virtual void OnLoseCapture();                                           // 0x14029cc30
    virtual void OnTrigger(const STriggerState* pState);                    // 0x14029d870

    BOOL m_bPressed;    // +0x10
};
static_assert(sizeof(CButton) == 0xB8, "CButton size");

class CPushButton : public virtual CButton {
public:
    CPushButton();                                                          // 0x140298780
    virtual ~CPushButton();                                                 // 0x140298ea0

    virtual BOOL IsPushOnReleaseOutside() { return FALSE; }                 // own slot 0 (+0x00) 0x1400305e0

    virtual BOOL OnLButtonUp(const POINT& pos);                             // 0x14029c990
};
static_assert(sizeof(CPushButton) == 0xC8, "CPushButton size");

class CRepeatButton : public virtual CButton {
public:
    CRepeatButton();                                                        // 0x140298990
    virtual ~CRepeatButton();                                               // 0x140298fc0

    virtual DWORD GetRepeatInterval(BOOL bRepeat) {                         // 0x14013c6e0
        return GetButtonRepeatInterval(bRepeat);
    }
    virtual BOOL OnLButtonDown(const POINT& pos);                           // 0x14029c6d0
    virtual void OnMouseMove(const POINT& pos) { (void)pos; }               // 0x14013e690
    virtual void OnMouseHold(const POINT& pos, BOOL bInside, BOOL bHeld);   // 0x14029ce30

    static DWORD GetButtonRepeatInterval(BOOL bRepeat);                     // 0x14029ae90

    POINT m_posUnk08;   // +0x08
};
static_assert(sizeof(CRepeatButton) == 0xC8, "CRepeatButton size");

class CSlideButton : public virtual CRectView {
public:
    CSlideButton();                                                         // 0x140298b00
    virtual ~CSlideButton();                                                // 0x140299070

    virtual void OnSlideStateChanged(BOOL bSliding) { (void)bSliding; }     // own slot 0 (+0x00) 0x1402516a0

    virtual BOOL OnLButtonDown(const POINT& pos);                           // 0x14029c7e0
    virtual BOOL OnLButtonUp(const POINT& pos);                             // 0x14029cb70
    virtual void OnMouseMove(const POINT& pos);                             // 0x14029d110
    virtual void OnLoseCapture();                                           // 0x14029cce0

    void SetLimitRect(const RECT& rc) {                                     // 0x14020bff0
        *reinterpret_cast<RECT*>(&m_rcLimit) = rc;
    }

    BOOL m_bSliding;    // +0x10
    POINT m_posDown;    // +0x14
    CRect m_rcLimit;    // +0x1C
};
static_assert(sizeof(CSlideButton) == 0xD0, "CSlideButton size");

class CWaitTriggerView : public CPushButton {
public:
    virtual void OnButton(const POINT* pPos);                               // 0x14029bc10
    virtual BOOL IsFocusCursor() { return FALSE; }                          // 0x14029f6c0
    virtual BOOL IsOverCursor() { return FALSE; }                           // 0x14029f780
    virtual BOOL IsModalBarrier() { return TRUE; }                          // 0x14029f770
    virtual BOOL OnKey(const DWORD* pKey);                                  // 0x14029c430
};
static_assert(sizeof(CWaitTriggerView) == 0xC8, "CWaitTriggerView size");
