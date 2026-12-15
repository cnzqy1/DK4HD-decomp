#include "Base/UiLayout.h"

#include "View.h"
#include "ViewManager.h"
#include "ScreenEffect.h"
#include "Base/DisplayManager.h"

class CSound {
public:
    BOOL GetUnk54();                                                // 0x1402414e0
    void PlaySe(int nSeId, int nCh, int bFlag, float fPan);         // 0x140241d80
};
extern CSound g_Sound; // 0x14429f990

class CDk4Game;
extern CDk4Game g_Dk4Game; // 0x1442988f0

class CDk4Game {
public:
    BOOL IsRunning() const;                                         // 0x1400a8ba0
};

extern POINT ClampPointToRect(const POINT& pt, const RECT& rc);     // 0x1400353c0
extern RECT ClampRectToArea(const RECT& rc, const RECT& rcArea);    // 0x1400354f0
extern RECT& InflateRectSize(RECT& rc, const SIZE& sz);             // 0x14003c690

// GLOBAL: DK4HD 0x1442a95f8 (init 0x14002a9d0, dtor 0x14051f230)
STriggerState g_TriggerState0(1, 0x0f, POS_ZERO);

// GLOBAL: DK4HD 0x1442a9610 (init 0x14002a970, dtor 0x14051f200)
STriggerState g_TriggerState1(1, 0x10, POS_ZERO);

// GLOBAL: DK4HD 0x1442a9628
static POINT s_posDragStart;

// FUNCTION: DK4HD 0x1402991f0
static EFocusDir& operator++(EFocusDir& eDir) {
    eDir = (EFocusDir)((int)eDir + 1);
    return eDir;
}

// FUNCTION: DK4HD 0x140299220
static EFunctionKey& operator++(EFunctionKey& eKey) {
    eKey = (EFunctionKey)((int)eKey + 1);
    return eKey;
}

// FUNCTION: DK4HD 0x14029a690
static int FocusDirToKey(EFocusDir eDir) {
    if (eDir >= FOCUS_DIR_UP && eDir < FOCUS_DIR_COUNT) {
        return (int)eDir + 4;
    }
    return 0x14;
}

// FUNCTION: DK4HD 0x14029aa00
static DWORD GetKeyBit(int nKey) {
    return (DWORD)(1 << nKey);
}

// FUNCTION: DK4HD 0x14029b2f0
static BOOL IsKeyOn(DWORD dwKeys, int nKey) {
    return (dwKeys & GetKeyBit(nKey)) > 0;
}

// FUNCTION: DK4HD 0x14029e5a0
static int CalcOverlap(int a0, int a1, int b0, int b1) {
    int nMin = (a0 > b0) ? a0 : b0;
    int nMax = (a1 < b1) ? a1 : b1;
    return nMax - nMin;
}

// FUNCTION: DK4HD 0x14029e650
static int CalcCenterDist(int a0, int a1, int b0, int b1) {
    return Abs((a0 + a1) / 2 - (b0 + b1) / 2);
}

// FUNCTION: DK4HD 0x14029b3b0
BOOL CIndicateMarker::IsOwner(const CView* pOwner) {
    return pOwner == m_pOwner;
}

// FUNCTION: DK4HD 0x140298660
CButton::CButton() {
    m_bPressed = FALSE;
}

// FUNCTION: DK4HD 0x140298780
CPushButton::CPushButton() {
}

// FUNCTION: DK4HD 0x140298910
CRectView::CRectView() {
    m_bDragging = FALSE;
}

// FUNCTION: DK4HD 0x140298990
CRepeatButton::CRepeatButton() {
}

// FUNCTION: DK4HD 0x140298b00
CSlideButton::CSlideButton() {
    m_bSliding = FALSE;
}

// FUNCTION: DK4HD 0x140298c20
CView::CView() {
    m_pParent = NULL;
    m_nId = -1;
    m_bModal = FALSE;
    m_nModalResult = 0;
    m_bActive = FALSE;
    m_pFocusChild = NULL;
    m_nLastFocusId = -1;
    m_pUnk78 = NULL;
}

// FUNCTION: DK4HD 0x140298d30
CViewSeeker::CViewSeeker() {
    Init();
}

// FUNCTION: DK4HD 0x140298d90
STriggerState::STriggerState(int nState, int nSeId, const POINT& pos) {
    m_nState = nState;
    m_nSeId = nSeId;
    m_pos = pos;
}

// FUNCTION: DK4HD 0x140298e00
CButton::~CButton() {
}

// FUNCTION: DK4HD 0x140298ea0
CPushButton::~CPushButton() {
}

// FUNCTION: DK4HD 0x140298f60
CRectView::~CRectView() {
}

// FUNCTION: DK4HD 0x140298fc0
CRepeatButton::~CRepeatButton() {
}

// FUNCTION: DK4HD 0x140299070
CSlideButton::~CSlideButton() {
}

// FUNCTION: DK4HD 0x140299110
CView::~CView() {
    Release();
}

// FUNCTION: DK4HD 0x1402991b0
CViewSeeker::~CViewSeeker() {
}

// FUNCTION: DK4HD 0x1402991d0
STriggerState::~STriggerState() {
}

// FUNCTION: DK4HD 0x140299850
void CView::AddChild(CView* pChild) {
    if (pChild) {
        pChild->m_pParent = this;
        CSimpleList::AddHead(pChild);
    }
}

// FUNCTION: DK4HD 0x1402998c0
BOOL CView::ChangeFocus(CView* pView, BOOL bSaveLast) {
    if (m_pFocusChild != pView) {
        CView* pOld = m_pFocusChild;
        m_pFocusChild = pView;
        if (pOld) {
            pOld->OnFocus(FALSE);
        }
        if (m_pFocusChild) {
            m_pFocusChild->OnFocus(TRUE);
        }
        if (bSaveLast && m_pFocusChild) {
            m_nLastFocusId = m_pFocusChild->GetId();
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1402999d0
BOOL CView::ChangeFocusById(intptr_t nId, BOOL bFallbackFirst) {
    CView* pChild = GetHeadChild();
    while (pChild) {
        if (pChild->IsActive() && pChild->GetId() == nId && pChild->CanFocus()) {
            break;
        }
        pChild = GetNextChild(pChild);
    }
    if (pChild) {
        return ChangeFocus(pChild, TRUE);
    }
    if (bFallbackFirst && GetHeadChild()) {
        return ChangeFocus(GetNextFocusView(GetHeadChild()), TRUE);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140299b00
void CView::Close() {
    if (m_bActive) {
        BOOL bWasFocusTree = IsFocusTree();
        m_bActive = FALSE;
        OnClose();
        if (m_pParent && m_pParent->IsFocusChild(this) && bWasFocusTree) {
            m_pParent->ResetFocus(TRUE);
        }
        m_pFocusChild = NULL;
        g_ViewManager.OnCloseView(this);
    }
}

// FUNCTION: DK4HD 0x140299bf0
void CStraightViewSeeker::Check(CView* pView, int nDist, int nCross, int nOffset) {
    CViewSeeker::Check(pView, nDist, nCross, nOffset);
}

// FUNCTION: DK4HD 0x140299c60
void CViewSeeker::Check(CView* pView, int nDist, int nCross, int nOffset) {
    nDist += nOffset;
    nCross += Abs(nOffset);
    int nScore = nDist * nDist;
    if (nCross > 0) {
        nScore += nCross * nCross;
    }
    if (nDist > 0) {
        if (nScore < m_nBestFwdDist || (nScore == m_nBestFwdDist && (DWORD)nCross < m_dwBestFwdCross)) {
            m_pBestFwd = pView;
            m_dwBestFwdCross = nCross;
            m_nBestFwdDist = nScore;
        }
    } else {
        nDist = -nDist;
        if (m_nBestWrapDist < nDist || (nDist == m_nBestWrapDist && (DWORD)nCross < m_dwBestWrapCross)) {
            m_pBestWrap = pView;
            m_dwBestWrapCross = nCross;
            m_nBestWrapDist = nDist;
        }
    }
}

// FUNCTION: DK4HD 0x140299df0
BOOL CRectView::Create(const RECT& rc, intptr_t nId, CView* pParent) {
    BOOL bRet = CView::Create(nId, pParent);
    *(RECT*)&m_rcRect = rc;
    return bRet;
}

// FUNCTION: DK4HD 0x140299e80
BOOL CView::Create(intptr_t nId, CView* pParent) {
    m_nId = nId;
    if (pParent) {
        pParent->AddChild(this);
    } else {
        g_ViewManager.AddChild(this);
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x140299f10
void CView::Release() {
    if (m_pParent) {
        Close();
        BOOL bRemoved = m_pParent->RemoveChild(this);
        (void)bRemoved;
        m_pParent = NULL;
    }
}

// FUNCTION: DK4HD 0x140299f90
void CView::DestroyChildren() {
    CView* pChild = GetHeadChild();
    while (pChild) {
        if (pChild) {
            pChild->Release();
            delete pChild;
            pChild = NULL;
        }
        pChild = GetHeadChild();
    }
}

// FUNCTION: DK4HD 0x14029a070
void CView::DestroyAllChildren() {
    CView* pChild = GetHeadChild();
    while (pChild) {
        pChild->DestroyAllChildren();
        if (pChild) {
            pChild->Release();
            delete pChild;
            pChild = NULL;
        }
        pChild = GetHeadChild();
    }
}

// FUNCTION: DK4HD 0x14029a170
void CRectView::DragMove(const POINT& ptDelta) {
    switch (GetDragMode()) {
    case 0:
        {
            RECT rcScreen;
            rcScreen = GetScreenRect() + ptDelta;
            rcScreen = ClampRectToArea(rcScreen, g_DisplayManager.GetPrimaryRect());
            Move((GetPos() + GetRectTopLeft(rcScreen)) - GetScreenPos());
        }
        break;
    case 1:
        {
            CPoint size = GetSize();
            POINT xyBorder = { 16, 16 };
            CRect rcPrimary = g_DisplayManager.GetPrimaryRect();
            if (xyBorder.x < size.x && xyBorder.y < size.y) {
                InflateRectSize(rcPrimary, *reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(size - xyBorder)));
            }
            RECT rcScreen;
            rcScreen = GetScreenRect() + ptDelta;
            rcScreen = ClampRectToArea(rcScreen, rcPrimary);
            Move((GetPos() + GetRectTopLeft(rcScreen)) - GetScreenPos());
        }
        break;
    default:
        Move(GetPos() + ptDelta);
        break;
    }
}

// FUNCTION: DK4HD 0x14029a6c0
CView* CView::GetCancelView() {
    if (IsModalBarrier()) {
        CView* pView = GetFirstFocusView();
        if (pView && pView->IsActive() && pView->CanFocus()) {
            return pView;
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14029a760
CView* CView::GetChild(intptr_t nId) {
    CView* pChild = GetHeadChild();
    while (pChild) {
        if (pChild->GetId() == nId) {
            return pChild;
        }
        pChild = GetNextChild(pChild);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14029a800
DWORD CView::GetDefaultRepeatInterval(BOOL bRepeat) {
    return bRepeat ? 200 : 450;
}

// FUNCTION: DK4HD 0x14029a850
CView* CView::GetTailChild() {
    return (CView*)CSimpleList::GetTail();
}

// FUNCTION: DK4HD 0x14029a8a0
CView* CView::GetFirstFocusView() {
    CView* pChild = GetHeadChild();
    while (pChild) {
        if (pChild->IsActive() && pChild->CanFocus()) {
            return pChild;
        }
        pChild = GetNextChild(pChild);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14029a940
CView* CView::GetDefaultFocusView() {
    CView* pView = GetLastFocusView();
    if (pView) {
        return pView;
    }
    pView = GetTailChild();
    while (pView) {
        if (pView->IsActive() && pView->CanFocus()) {
            return pView;
        }
        pView = GetPrevChild(pView);
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14029aa50
CView* CView::GetLastFocusView() {
    if (m_nLastFocusId != -1) {
        CView* pChild = GetHeadChild();
        while (pChild) {
            if (pChild->IsActive() && pChild->CanFocus() && pChild->GetId() == m_nLastFocusId) {
                return pChild;
            }
            pChild = GetNextChild(pChild);
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14029ab20
CView* CView::GetNextFocusView(CView* pStart) {
    BOOL bWrap = TRUE;
    CView* pParent = pStart->GetParent();
    CView* pCur = GetNextChild(pStart);
    if (!pCur) {
        pCur = pParent->GetHeadChild();
        bWrap = FALSE;
    }
    while (pCur) {
        if (pCur->IsActive() && pCur->CanFocus()) {
            return pCur;
        }
        pCur = GetNextChild(pCur);
        if (!pCur && bWrap) {
            pCur = pParent->GetHeadChild();
        }
        if (pCur == pStart) {
            break;
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14029ac50
CView* CView::GetNextFocusView(CView* pStart, EFocusDir eDir) {
    CViewSeeker cViewSeeker;
    return SeekFocusView(&cViewSeeker, pStart, eDir);
}

// FUNCTION: DK4HD 0x14029ad10
CView* CView::GetPrevChild(CView* pChild) {
    return (CView*)CSimpleList::GetPrev(pChild);
}

// FUNCTION: DK4HD 0x14029ad60
CView* CView::GetPrevFocusView(CView* pStart) {
    BOOL bWrap = TRUE;
    CView* pParent = pStart->GetParent();
    CView* pCur = GetPrevChild(pStart);
    if (!pCur) {
        pCur = pParent->GetTailChild();
        bWrap = FALSE;
    }
    while (pCur) {
        if (pCur->IsActive() && pCur->CanFocus()) {
            return pCur;
        }
        pCur = GetPrevChild(pCur);
        if (!pCur && bWrap) {
            pCur = pParent->GetTailChild();
        }
        if (pCur == pStart) {
            break;
        }
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14029ae90
DWORD CRepeatButton::GetButtonRepeatInterval(BOOL bRepeat) {
    return bRepeat ? 150 : 450;
}

// FUNCTION: DK4HD 0x14029aee0
CView* CViewSeeker::GetResult() {
    if (m_pBestFwd) {
        return m_pBestFwd;
    }
    return m_pBestWrap;
}

// FUNCTION: DK4HD 0x14029af20
CPoint CView::GetScreenPos() {
    POINT posScreen = POS_ZERO;
    CView* pCur = this;
    while (pCur) {
        posScreen += pCur->GetPos();
        pCur = pCur->m_pParent;
    }
    return *(CPoint*)&posScreen;
}

// FUNCTION: DK4HD 0x14029aff0
void CView::HideChildren() {
    CView* pChild = GetHeadChild();
    while (pChild) {
        pChild->Close();
        pChild = GetNextChild(pChild);
    }
}

// FUNCTION: DK4HD 0x14029b070
void CViewSeeker::Init() {
    m_pBestFwd = NULL;
    m_dwBestFwdCross = 0xFFFFFFFF;
    m_nBestFwdDist = 0x7FFFFFFF;
    m_pBestWrap = NULL;
    m_dwBestWrapCross = 0xFFFFFFFF;
    m_nBestWrapDist = 0;
}

// FUNCTION: DK4HD 0x14029b0e0
BOOL CView::CheckKeyRepeat(int nKey, BOOL* pbRepeat) {
    *pbRepeat = FALSE;
    if (m_nRepeatKey != 0x14) {
        if (m_nRepeatKey == nKey) {
            if (g_ViewManager.GetElapsedTime(m_dwRepeatStart) < m_dwRepeatInterval) {
                return FALSE;
            } else {
                *pbRepeat = TRUE;
            }
        } else {
            m_nRepeatKey = 0x14;
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14029b1a0
BOOL CRectView::HitTest(const POINT& pos) {
    return (POS_ZERO <= pos && pos < GetSize()) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x14029b240
BOOL CView::IsFocus() {
    return g_ViewManager.GetFocusView() == this;
}

// FUNCTION: DK4HD 0x14029b2a0
BOOL CView::IsFocusTree() {
    return g_ViewManager.IsFocusTree(this);
}

// FUNCTION: DK4HD 0x14029b360
BOOL CView::IsMouseOver() {
    return g_ViewManager.IsHoverView(this);
}

// FUNCTION: DK4HD 0x14029b410
intptr_t CView::Modal(intptr_t nDefaultResult) {
    m_nModalResult = nDefaultResult;
    m_bModal = TRUE;
    while (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsRunning() && m_bModal) {
        g_ViewManager.PumpMessage();
    }
    return m_nModalResult;
}

// FUNCTION: DK4HD 0x14029b4b0
BOOL CView::MoveFocusByDirKey(const DWORD* pKey) {
    EFocusDir eFocusDir = FOCUS_DIR_NONE;
    int nKey = 0x14;
    for (EFocusDir _eFocusDir = FOCUS_DIR_UP; _eFocusDir < FOCUS_DIR_COUNT; ++_eFocusDir) {
        if (IsKeyOn(*pKey, FocusDirToKey(_eFocusDir))) {
            if (eFocusDir == FOCUS_DIR_NONE) {
                eFocusDir = _eFocusDir;
                nKey = FocusDirToKey(_eFocusDir);
            }
        } else if (IsKeyOn(*pKey, 8)) {
            if (eFocusDir == FOCUS_DIR_NONE) {
                eFocusDir = FOCUS_DIR_LEFT;
                nKey = 8;
            }
        } else if (IsKeyOn(*pKey, 9)) {
            if (eFocusDir == FOCUS_DIR_NONE) {
                eFocusDir = FOCUS_DIR_RIGHT;
                nKey = 9;
            }
        }
    }
    if (eFocusDir != FOCUS_DIR_NONE) {
        BOOL bOverCount = FALSE;
        if (CheckKeyRepeat(nKey, &bOverCount) && MoveFocusDir(eFocusDir)) {
            SetKeyRepeat(nKey, bOverCount);
            if (!g_Sound.GetUnk54()) {
                g_Sound.PlaySe(0x0E, 2, 1, 0.0f);
            }
        }
        return TRUE;
    }
    ResetRepeatKey();
    return FALSE;
}

// FUNCTION: DK4HD 0x14029b6e0
BOOL CView::MoveFocusByOrderKey(const DWORD* pKey) {
    if (*pKey & 4) {
        BOOL bOverCount = FALSE;
        if (CheckKeyRepeat(2, &bOverCount) && MoveFocusNext(TRUE)) {
            SetKeyRepeat(2, bOverCount);
            g_Sound.PlaySe(0x0E, 2, 1, 0.0f);
        }
        return TRUE;
    } else if (*pKey & 8) {
        BOOL bOverCount = FALSE;
        if (CheckKeyRepeat(3, &bOverCount) && MoveFocusNext(FALSE)) {
            SetKeyRepeat(3, bOverCount);
            g_Sound.PlaySe(0x0E, 2, 1, 0.0f);
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029b8b0
BOOL CView::MoveFocusNext(BOOL bForward) {
    if (m_pFocusChild) {
        CView* pNext;
        if (bForward) {
            pNext = GetNextFocusView(m_pFocusChild);
        } else {
            pNext = GetPrevFocusView(m_pFocusChild);
        }
        return ChangeFocus(pNext, TRUE);
    } else {
        if (GetHeadChild()) {
            CView* pNext;
            if (bForward) {
                pNext = GetNextFocusView(GetHeadChild());
            } else {
                pNext = GetPrevFocusView(GetHeadChild());
            }
            return ChangeFocus(pNext, TRUE);
        } else {
            return FALSE;
        }
    }
}

// FUNCTION: DK4HD 0x14029b9e0
BOOL CView::MoveFocusDir(EFocusDir eDir) {
    if (m_pFocusChild) {
        return ChangeFocus(GetNextFocusView(m_pFocusChild, eDir), TRUE);
    } else {
        if (GetHeadChild()) {
            return ChangeFocus(GetNextFocusView(GetHeadChild(), eDir), TRUE);
        } else {
            return FALSE;
        }
    }
}

// FUNCTION: DK4HD 0x14029bad0
void CButton::OnButton(const POINT* pPos) {
    int nState = 0;
    int nSeId = 0x0F;
    POINT pos = POS_ZERO;
    if (pPos) {
        pos = *pPos;
    } else {
        nState = 1;
    }
    STriggerState sTriggerState(nState, nSeId, pos);
    OnTrigger(&sTriggerState);
}

// FUNCTION: DK4HD 0x14029bc10
void CWaitTriggerView::OnButton(const POINT* pPos) {
    (void)pPos;
    SetModal(FALSE);
}

// FUNCTION: DK4HD 0x14029bc80
BOOL CView::OnCancel() {
    CView* pView = GetCancelView();
    if (pView) {
        WaitInputRelease();
        pView->OnTrigger(&g_TriggerState1);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029bd20
BOOL CButton::OnFocus(BOOL bFocus) {
    CView::OnFocus(bFocus);
    if (IsFocusCursor()) {
        if (bFocus) {
            if (IsMouseOver()) {
                GetFocusMarker()->ShowType(GetScreenRect(), 2, static_cast<CView*>(this), 0x259);
                GetOverMarker()->Release();
            } else {
                GetFocusMarker()->ShowType(GetScreenRect(), 0, static_cast<CView*>(this), 0x259);
            }
        } else {
            GetFocusMarker()->Release();
            if (IsMouseOver()) {
                GetOverMarker()->ShowType(GetScreenRect(), 1, static_cast<CView*>(this), 0x259);
            }
        }
    }
    return TRUE;
}

// FUNCTION: DK4HD 0x14029c100
BOOL CView::OnFocus(BOOL bFocus) {
    BOOL bRet = FALSE;
    if (m_pFocusChild) {
        bRet = m_pFocusChild->OnFocus(bFocus);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x14029c180
BOOL CView::OnFunctionKey(EFunctionKey eKey) {
    if (IsModalBarrier()) {
        CView* pView = GetFunctionKeyView(eKey);
        if (pView && pView->IsActive() && pView->CanFocus()) {
            WaitInputRelease();
            pView->OnTrigger(&g_TriggerState0);
            return TRUE;
        }
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029c260
BOOL CButton::OnKey(const DWORD* pKey) {
    if (*pKey & 1) {
        WaitInputRelease();
        OnButton(NULL);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029c2f0
BOOL CView::OnKey(const DWORD* pKey) {
    if (*pKey & 2) {
        if (OnCancel()) {
            return TRUE;
        }
    }
    if (*pKey & 0x7C00) {
        DWORD dwMask = 0x400;
        for (EFunctionKey eFunctionKey = FUNC_KEY_0; eFunctionKey < FUNC_KEY_COUNT; ++eFunctionKey) {
            if (*pKey & dwMask) {
                if (OnFunctionKey(eFunctionKey)) {
                    return TRUE;
                }
                break;
            }
            dwMask <<= 1;
        }
    }
    return OnDirKey(pKey);
}

// FUNCTION: DK4HD 0x14029c430
BOOL CWaitTriggerView::OnKey(const DWORD* pKey) {
    const DWORD dwMask = 3;
    if (*pKey & dwMask) {
        WaitInputRelease();
        OnButton(NULL);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029c4e0
BOOL CButton::OnLButtonDown(const POINT& pos) {
    (void)pos;
    BOOL bWasCapture = g_ViewManager.IsCaptureView(this);
    (void)bWasCapture;
    g_ViewManager.SetCapture(this);
    m_bPressed = TRUE;
    OnPressStateChanged(m_bPressed);
    return TRUE;
}

// FUNCTION: DK4HD 0x14029c620
BOOL CRectView::OnLButtonDown(const POINT& pos) {
    if (IsDraggable()) {
        g_ViewManager.SetCapture(this);
        s_posDragStart = pos;
        m_bDragging = TRUE;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029c6d0
BOOL CRepeatButton::OnLButtonDown(const POINT& posIn) {
    POINT pos = posIn;
    OnButton(&pos);
    SetKeyRepeat(0, FALSE);
    return CButton::OnLButtonDown(posIn);
}

// FUNCTION: DK4HD 0x14029c7e0
BOOL CSlideButton::OnLButtonDown(const POINT& pos) {
    g_ViewManager.SetCapture(this);
    m_bSliding = TRUE;
    OnSlideStateChanged(m_bSliding);
    m_posDown = pos;
    return TRUE;
}

// FUNCTION: DK4HD 0x14029c8e0
BOOL CButton::OnLButtonUp(const POINT& pos) {
    (void)pos;
    if (g_ViewManager.IsCaptureView(this)) {
        g_ViewManager.ReleaseCapture();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029c990
BOOL CPushButton::OnLButtonUp(const POINT& posIn) {
    if (CButton::OnLButtonUp(posIn)) {
        if (IsPushOnReleaseOutside() || HitTest(posIn)) {
            POINT pos = posIn;
            OnButton(&pos);
        }
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029caf0
BOOL CRectView::OnLButtonUp(const POINT& pos) {
    (void)pos;
    if (g_ViewManager.IsCaptureView(this)) {
        g_ViewManager.ReleaseCapture();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029cb70
BOOL CSlideButton::OnLButtonUp(const POINT& pos) {
    (void)pos;
    if (g_ViewManager.IsCaptureView(this)) {
        g_ViewManager.ReleaseCapture();
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029cc30
void CButton::OnLoseCapture() {
    if (m_bPressed) {
        m_bPressed = FALSE;
        OnPressStateChanged(m_bPressed);
    }
}

// FUNCTION: DK4HD 0x14029ccb0
void CRectView::OnLoseCapture() {
    m_bDragging = FALSE;
}

// FUNCTION: DK4HD 0x14029cce0
void CSlideButton::OnLoseCapture() {
    if (m_bSliding) {
        m_bSliding = FALSE;
        OnSlideStateChanged(m_bSliding);
    }
}

// FUNCTION: DK4HD 0x14029cd60
void CRectView::OnMouseHold(const POINT& pos, BOOL bInside, BOOL bHeld) {
    (void)bInside;
    (void)bHeld;
    if (IsDraggable() && m_bDragging && s_posDragStart != pos) {
        DragMove(pos - s_posDragStart);
    }
}

// FUNCTION: DK4HD 0x14029ce30
void CRepeatButton::OnMouseHold(const POINT& posIn, BOOL bInside, BOOL bHeld) {
    (void)bInside;
    (void)bHeld;
    BOOL bOverCount = FALSE;
    if (CheckKeyRepeat(0, &bOverCount)) {
        POINT pos = posIn;
        OnButton(&pos);
        SetKeyRepeat(0, TRUE);
    }
}

// FUNCTION: DK4HD 0x14029cf60
void CButton::OnMouseMove(const POINT& pos) {
    if (g_ViewManager.IsCaptureView(this)) {
        if (HitTest(pos)) {
            if (!m_bPressed) {
                m_bPressed = TRUE;
                OnPressStateChanged(m_bPressed);
            }
        } else {
            if (m_bPressed) {
                m_bPressed = FALSE;
                OnPressStateChanged(m_bPressed);
            }
        }
    }
}

// FUNCTION: DK4HD 0x14029d110
void CSlideButton::OnMouseMove(const POINT& posIn) {
    if (g_ViewManager.IsCaptureView(this) && posIn != m_posDown) {
        POINT pos = (GetPos() + posIn) - m_posDown;
        pos = ClampPointToRect(pos, m_rcLimit);
        NotifyParent(GetId(), &pos);
    }
}

// FUNCTION: DK4HD 0x14029d2f0
void CRectView::OnMove() {
    if (GetOverMarker()->IsOwner(this)) {
        GetOverMarker()->Move(GetScreenPos());
    }
    if (GetFocusMarker()->IsOwner(this)) {
        GetFocusMarker()->Move(GetScreenPos());
    }
    if (GetSelectMarker()->IsOwner(this)) {
        GetSelectMarker()->Move(GetScreenPos());
    }
    CView::OnMove();
}

// FUNCTION: DK4HD 0x14029d420
void CView::OnMove() {
    CView* pChild = GetHeadChild();
    while (pChild) {
        pChild->OnMove();
        pChild = GetNextChild(pChild);
    }
}

// FUNCTION: DK4HD 0x14029d4b0
void CButton::OnMouseOver(BOOL bOver) {
    if (IsOverCursor()) {
        if (bOver) {
            if (IsFocus()) {
                GetOverMarker()->ShowType(GetScreenRect(), 2, static_cast<CView*>(this), 0x259);
                GetFocusMarker()->Release();
            } else {
                GetOverMarker()->ShowType(GetScreenRect(), 1, static_cast<CView*>(this), 0x259);
            }
        } else {
            GetOverMarker()->Release();
            if (IsFocus()) {
                GetFocusMarker()->ShowType(GetScreenRect(), 0, static_cast<CView*>(this), 0x259);
            }
        }
    }
}

// FUNCTION: DK4HD 0x14029d870
void CButton::OnTrigger(const STriggerState* pState) {
    if (pState->m_nSeId != 0x4F && !g_Sound.GetUnk54()) {
        g_Sound.PlaySe(pState->m_nSeId, 2, 1, 0.0f);
    }
    NotifyParent(GetId(), pState);
}

// FUNCTION: DK4HD 0x14029d950
void CView::OnTrigger(const STriggerState* pState) {
    CView* pChild = GetFirstFocusView();
    if (pChild) {
        pChild->OnTrigger(pState);
    } else {
        if (pState->m_nSeId != 0x4F) {
            g_Sound.PlaySe(pState->m_nSeId, 2, 1, 0.0f);
        }
        NotifyParent(GetId(), pState);
    }
}

// FUNCTION: DK4HD 0x14029da30
void CView::Open() {
    if (!m_bActive) {
        m_bActive = TRUE;
        OnOpen();
        m_pFocusChild = GetFirstFocusView();
        ResetRepeatKey();
        g_ViewManager.OnOpenView(this);
    }
}

// FUNCTION: DK4HD 0x14029dad0
BOOL CView::RemoveChild(CView* pChild) {
    if (pChild) {
        return CSimpleList::Remove(pChild);
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x14029db30
void CView::ResetFocus(BOOL bSaveLast) {
    ChangeFocus(GetFirstFocusView(), bSaveLast);
}

// FUNCTION: DK4HD 0x14029db90
CView* CView::SeekFocusView(CViewSeeker* pSeeker, CView* pStart, EFocusDir eDir) {
    BOOL bForward = (eDir == FOCUS_DIR_UP || eDir == FOCUS_DIR_LEFT) ? TRUE : FALSE;
    CView* pParent = pStart->GetParent();
    BOOL bWrap = TRUE;
    CView* pCur = bForward ? GetNextChild(pStart) : GetPrevChild(pStart);
    if (!pCur) {
        pCur = bForward ? pParent->GetHeadChild() : pParent->GetTailChild();
        bWrap = FALSE;
    }
    RECT rcStart = pStart->GetRect();
    SIZE sizeStart = GetRectSize(rcStart);
    CView* pSamePos = NULL;
    pSeeker->Init();
    while (pCur) {
        if (pCur->IsActive() && pCur->CanFocus()) {
            RECT rc = pCur->GetRect();
            int nOffset = 0;
            int nDist = 0;
            int nCross = 0;
            switch (eDir) {
            case FOCUS_DIR_DOWN:
                nDist = rc.top - rcStart.bottom;
                nCross = CalcCenterDist(rcStart.left, rcStart.right, rc.left, rc.right);
                nOffset = (CalcOverlap(rcStart.top, rcStart.bottom, rc.top, rc.bottom) <= 0 && nDist < 0) ? -sizeStart.cy : sizeStart.cy;
                break;
            case FOCUS_DIR_UP:
                nDist = rcStart.top - rc.bottom;
                nCross = CalcCenterDist(rcStart.left, rcStart.right, rc.left, rc.right);
                nOffset = (CalcOverlap(rcStart.top, rcStart.bottom, rc.top, rc.bottom) <= 0 && nDist < 0) ? -sizeStart.cy : sizeStart.cy;
                break;
            case FOCUS_DIR_RIGHT:
                nDist = rc.left - rcStart.right;
                nCross = CalcCenterDist(rcStart.top, rcStart.bottom, rc.top, rc.bottom);
                nOffset = (CalcOverlap(rcStart.left, rcStart.right, rc.left, rc.right) <= 0 && nDist < 0) ? -sizeStart.cx : sizeStart.cx;
                break;
            case FOCUS_DIR_LEFT:
                nDist = rcStart.left - rc.right;
                nCross = CalcCenterDist(rcStart.top, rcStart.bottom, rc.top, rc.bottom);
                nOffset = (CalcOverlap(rcStart.left, rcStart.right, rc.left, rc.right) <= 0 && nDist < 0) ? -sizeStart.cx : sizeStart.cx;
                break;
            }
            if (nDist + nOffset == 0 && nCross == 0) {
                if (bWrap && !pSamePos) {
                    pSamePos = pCur;
                }
            } else {
                pSeeker->Check(pCur, nDist, nCross, nOffset);
            }
        }
        pCur = bForward ? GetNextChild(pCur) : GetPrevChild(pCur);
        if (!pCur && bWrap) {
            pCur = bForward ? pParent->GetHeadChild() : pParent->GetTailChild();
            bWrap = FALSE;
        }
        if (pCur == pStart) {
            break;
        }
    }
    if (pSamePos) {
        return pSamePos;
    }
    CView* pResult = pSeeker->GetResult();
    if (pResult) {
        return pResult;
    } else if (pStart->IsActive() && pStart->CanFocus()) {
        return pStart;
    }
    return NULL;
}

// FUNCTION: DK4HD 0x14029e390
void CView::SetKeyRepeat(int nKey, BOOL bRepeat) {
    m_nRepeatKey = nKey;
    m_dwRepeatStart = g_ViewManager.GetTick();
    m_dwRepeatInterval = GetRepeatInterval(bRepeat);
}

// FUNCTION: DK4HD 0x14029e420
void CRectView::Move(const POINT& pos) {
    CPoint size = GetSize();
    m_rcRect = MakeRectSize(pos, size);
    OnMove();
}

// FUNCTION: DK4HD 0x14029e520
void CView::ShowChildren() {
    CView* pChild = GetHeadChild();
    while (pChild) {
        pChild->Open();
        pChild = GetNextChild(pChild);
    }
}
