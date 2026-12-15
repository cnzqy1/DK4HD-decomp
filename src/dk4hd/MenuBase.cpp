#include "Base/UiLayout.h"

#include "MenuBase.h"
#include "Sound.h"

class CDisplayManager {
public:
    CRect GetPrimaryRect(); // 0x140035770
    CSize GetPrimarySize(); // 0x140092900
};
extern CDisplayManager g_DisplayManager; // 0x1442967d0

class CFont {
public:
    SIZE GetTextSize(const char* pszText, CSize szFont, int nLineSpace, char bVertical); // 0x140049500
};

class CDk4Game;
extern CDk4Game g_Dk4Game; // 0x1442988f0

class CDk4Game {
public:
    BOOL IsRunning() const; // 0x1400a8ba0
};
#define DK4GAME_IS_RUNNING() (reinterpret_cast<const CDk4Game*>(&g_Dk4Game)->IsRunning())

extern CFont* GetFont(); // 0x140035f20
extern void WaitInputRelease(); // 0x14029ff20
extern POINT ScalePoint(POINT pt, BOOL bScale); // 0x14002efa0
extern SIZE MakeSize(int cx, int cy); // 0x1400360c0
extern POINT operator*(const POINT& pt, int n); // 0x14002c510
extern SIZE operator*(const SIZE& a, const SIZE& b); // 0x14003ac50
extern POINT operator+(const POINT& a, const POINT& b); // 0x14002c620
extern POINT operator-(const POINT& a, const POINT& b); // 0x14002c590
extern POINT operator/(const SIZE& a, int n); // 0x140033f30
extern RECT MakeRectSize(const POINT& pos, const POINT& size); // 0x1400308a0
extern int GetMaxInt(int a, int b); // 0x14003ab90

// FUNCTION: DK4HD 0x14008d870
inline int MaxInt(int a, int b) {
    return (a > b) ? a : b;
}

#define AS_PT_REF(sz) (*reinterpret_cast<const POINT*>(&static_cast<const SIZE&>(sz)))
#define AS_SZ_REF(pt) (*reinterpret_cast<const SIZE*>(&static_cast<const POINT&>(pt)))

static const SIZE s_sizeMenuPad = { 106, 8 }; // 0x14055dc68

// FUNCTION: DK4HD 0x1401423e0
CElementalMenuData::CElementalMenuData(int nCount, const SElementalMenuItem* pItems, const SMenuOption* pOption)
    : CMenuData(pOption)
{
    m_pItems = pItems;
    m_nCount = nCount;
}

// FUNCTION: DK4HD 0x140142470
CElementalProcMenuData::CElementalProcMenuData(int nCount, const SElementalProcMenuItem* pItems)
    : CElementalMenuData(nCount, NULL, NULL)
{
    m_pProcItems = pItems;
}

// FUNCTION: DK4HD 0x1401424f0
CMenuBaseView::CMenuBaseView(CMenuData* pMenuData) {
    m_pMenuData = pMenuData;
}

// FUNCTION: DK4HD 0x1401426d0
CStringMenuData::CStringMenuData(int nCount, const char** ppszItems, const SMenuOption* pOption)
    : CMenuData(pOption)
{
    m_ppszItems = ppszItems;
    m_nCount = nCount;
}

// FUNCTION: DK4HD 0x140142760
CStringProcMenuData::CStringProcMenuData(int nCount, const SStringProcMenuItem* pItems)
    : CStringMenuData(nCount, NULL, NULL)
{
    m_pProcItems = pItems;
}

// FUNCTION: DK4HD 0x140142950
BOOL CMenuBaseView::Create(const RECT& rc, intptr_t nId, CView* pParent) {
    BOOL bRet = CRectView::Create(rc, nId, pParent);
    if (bRet && m_pMenuData->HasDimBackground()) {
        m_pDimSprite = new CSurfaceSprite();
        m_pDimSprite->Create(reinterpret_cast<const CSize*>(&static_cast<const SIZE&>(GetRectSize(rc))));
        m_pDimSprite->FillRectAlpha(NULL, 0, 0x66);
        m_pDimSprite->Attach(rc, 500, NULL);
    }
    return bRet;
}

// FUNCTION: DK4HD 0x140142b40
void CMenuBaseView::Release() {
    CView::Release();
    if (m_pMenuData->HasDimBackground() && m_pDimSprite) {
        m_pDimSprite->Release();
        m_pDimSprite->Detach();
        delete m_pDimSprite;
        m_pDimSprite = NULL;
    }
}

// FUNCTION: DK4HD 0x140142ca0
POINT CMenuData::GetButtonPos(int nIndex, int nCount, const SIZE& rBtnSize) {
    return CalcMenuButtonPos(nIndex, nCount, rBtnSize);
}

// FUNCTION: DK4HD 0x140142d20
int CMenuData::GetCancelIndex() {
    int nLast = GetCount() - 1;
    if (IsVisible(nLast) && IsEnabled(nLast)) {
        return nLast;
    }
    return -1;
}

// FUNCTION: DK4HD 0x140142dc0
int CElementalMenuData::GetCount() {
    return m_nCount;
}

// FUNCTION: DK4HD 0x140142de0
int CStringMenuData::GetCount() {
    return m_nCount;
}

// FUNCTION: DK4HD 0x140142e00
int CMenuData::GetDefaultIndex() {
    return m_pOption ? m_pOption->m_nDefaultIndex : 0;
}

// FUNCTION: DK4HD 0x140142e60
POINT CalcMenuButtonPos(int nIndex, int nCount, const SIZE& rBtnSize, const SIZE& rMargin) {
    SIZE sizeMenu = AS_SZ_REF(AS_PT_REF(rBtnSize * MakeSize(1, nCount)) + (AS_PT_REF(rMargin) * (nCount - 1)));
    POINT posButton = AS_SZ_REF(AS_PT_REF(g_DisplayManager.GetPrimarySize()) - AS_PT_REF(sizeMenu)) / 2;
    POINT pos;
    pos.x = posButton.x + rMargin.cx * nIndex;
    pos.y = posButton.y + (rBtnSize.cy + rMargin.cy) * nIndex;
    return pos;
}

// FUNCTION: DK4HD 0x140143020
POINT CalcMenuButtonPos(int nIndex, int nCount, const SIZE& rBtnSize) {
    SIZE temp = { 0, 14 };
    SIZE sizeMargin = AS_SZ_REF(ScalePoint(AS_PT_REF(temp), TRUE));
    return CalcMenuButtonPos(nIndex, nCount, rBtnSize, sizeMargin);
}

// FUNCTION: DK4HD 0x1401430f0
const SElementalMenuItem* CElementalMenuData::GetItem(int nIndex) {
    return &m_pItems[nIndex];
}

// FUNCTION: DK4HD 0x140143120
const SElementalMenuItem* CElementalProcMenuData::GetItem(int nIndex) {
    return &m_pProcItems[nIndex].item;
}

// FUNCTION: DK4HD 0x140143150
const char* CStringMenuData::GetString(int nIndex) {
    return m_ppszItems[nIndex];
}

// FUNCTION: DK4HD 0x140143180
const char* CStringProcMenuData::GetString(int nIndex) {
    return m_pProcItems[nIndex].pszText;
}

// FUNCTION: DK4HD 0x1401431b0
const char* CElementalMenuData::GetText(int nIndex) {
    return GetItem(nIndex)->pszText;
}

// FUNCTION: DK4HD 0x140143200
const char* CStringMenuData::GetText(int nIndex) {
    return GetString(nIndex);
}

// FUNCTION: DK4HD 0x140143270
BOOL CElementalMenuData::IsCancelIndex(int nIndex) {
    return ((GetItem(nIndex)->dwFlags & 1) > 0) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401432f0
BOOL CMenuData::IsCancelIndex(int nIndex) {
    return (GetCancelIndex() == nIndex) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140143360
BOOL CMenuData::IsDisableCancel() {
    return m_pOption ? m_pOption->m_bDisableCancel : FALSE;
}

// FUNCTION: DK4HD 0x1401433e0
BOOL CElementalMenuData::IsVisible(int nIndex) {
    return GetItem(nIndex)->bVisible;
}

// FUNCTION: DK4HD 0x140143430
BOOL CStringMenuData::IsVisible(int nIndex) {
    return (GetString(nIndex) != NULL) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x1401434a0
BOOL CElementalMenuData::IsEnabled(int nIndex) {
    return GetItem(nIndex)->bEnabled;
}

// FUNCTION: DK4HD 0x1401434f0
BOOL CStringMenuData::IsEnabled(int nIndex) {
    return (GetString(nIndex) != NULL) ? TRUE : FALSE;
}

// FUNCTION: DK4HD 0x140143570
void CMenuBaseView::OnButton(const POINT* pPos) {
    int lLoopOut = -1;
    if (m_pMenuData->OnCancel(pPos, &lLoopOut)) {
        EndModal(lLoopOut, TRUE);
    }
}

// FUNCTION: DK4HD 0x140143650
BOOL CMenuBaseView::OnCancel() {
    int lLoopOut = -1;
    if (m_pMenuData->OnCancel(NULL, &lLoopOut)) {
        g_Sound.PlaySe(16, 2, 1, 0.0f);
        EndModal(lLoopOut, TRUE);
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x140143750
BOOL CMenuBaseView::OnKey(const DWORD* pKey) {
    return CView::OnKey(pKey);
}

// FUNCTION: DK4HD 0x1401437d0
void RunElementalProcMenu(const SElementalProcMenuItem* pItems, int nCount) {
    if (nCount > 0) {
        while (DK4GAME_IS_RUNNING()) {
            CElementalProcMenuData cSimpleMenuData(nCount, pItems);
            int nRet = ShowMenu(&cSimpleMenuData);
            if (nRet != -1) {
                if (!pItems[nRet].pfnProc()) {
                    break;
                }
            } else {
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x140143890
void RunStringProcMenu(const SStringProcMenuItem* pItems, int nCount) {
    if (nCount > 0) {
        while (DK4GAME_IS_RUNNING()) {
            CStringProcMenuData cSimpleMenuData(nCount, pItems);
            int nRet = ShowMenu(&cSimpleMenuData);
            if (nRet != -1) {
                if (!pItems[nRet].pfnProc()) {
                    break;
                }
            } else {
                break;
            }
        }
    }
}

// FUNCTION: DK4HD 0x140143950
BOOL CMenuData::OnCancel(const POINT* pPos, int* pnResult) {
    if (IsDisableCancel()) {
        return FALSE;
    }
    int nCancelIdx = GetCancelIndex();
    if (nCancelIdx != -1 && pPos == NULL) {
        *pnResult = nCancelIdx;
        return TRUE;
    }
    return FALSE;
}

// FUNCTION: DK4HD 0x1401439f0
int ShowMenu(CMenuData* pMenuData) {
    if (pMenuData->GetCount() <= 0) {
        return -1;
    }
    int nVisibleCount = 0;
    SIZE sizeFontOrigin = { 15, 30 };
    int nMaxTextW = sizeFontOrigin.cx * 8;
    for (int i = 0; i < pMenuData->GetCount(); ++i) {
        if (pMenuData->IsVisible(i)) {
            SIZE sizeText = GetFont()->GetTextSize(pMenuData->GetText(i), *reinterpret_cast<const CSize*>(&sizeFontOrigin), 0, FALSE);
            int nW = sizeText.cx;
            if (nMaxTextW < nW) {
                nMaxTextW = nW;
            }
            ++nVisibleCount;
        }
    }
    if (nVisibleCount <= 0) {
        return -1;
    }
    CMenuBaseView cBaseView(pMenuData);
    cBaseView.Create(g_DisplayManager.GetPrimaryRect(), -1, NULL);

    const int nBorderW = 106;
    const int nBtnH = 68;
    (void)nBorderW;
    (void)nBtnH;
    SIZE sizeFont = AS_SZ_REF(ScalePoint(AS_PT_REF(sizeFontOrigin), TRUE));
    SIZE sizeButtonOrigin;
    sizeButtonOrigin.cx = MaxInt(nMaxTextW + s_sizeMenuPad.cx, 212);
    sizeButtonOrigin.cy = 68;
    sizeButtonOrigin.cx = GetMaxInt(sizeButtonOrigin.cx, pMenuData->GetMinButtonSize().cx);
    sizeButtonOrigin.cy = GetMaxInt(sizeButtonOrigin.cy, pMenuData->GetMinButtonSize().cy);
    SIZE sizeButton = AS_SZ_REF(ScalePoint(AS_PT_REF(sizeButtonOrigin), TRUE));

    int nVisIdx = 0;
    CView* pDefaultFocus = NULL;
    for (int i = 0; i < pMenuData->GetCount(); ++i) {
        if (pMenuData->IsVisible(i)) {
            CSurfaceSpriteStringButton* pBtn = new CSurfaceSpriteStringButton();
            POINT pos = pMenuData->GetButtonPos(nVisIdx, nVisibleCount, sizeButton);
            if (!pMenuData->IsCenterText()) {
                pBtn->SetCenter(FALSE);
            }
            if (pMenuData->UseSubButton()) {
                pBtn->SetCreateSub(TRUE);
            }
            pBtn->Create(501, MakeRectSize(pos, AS_PT_REF(sizeButton)), i, &cBaseView,
                         pMenuData->GetText(i), pMenuData->IsEnabled(i), &sizeFont);
            if (pMenuData->IsEnabled(i)) {
                if (pDefaultFocus == NULL) {
                    pDefaultFocus = pBtn;
                }
                if (i == pMenuData->GetDefaultIndex()) {
                    pDefaultFocus = pBtn;
                }
            } else {
                pBtn->SetEnabled(FALSE);
            }
            pBtn->Open();
            ++nVisIdx;
        }
    }
    cBaseView.Open();
    cBaseView.ChangeFocus(pDefaultFocus, TRUE);
    WaitInputRelease();
    cBaseView.Modal(-1);
    cBaseView.Close();
    cBaseView.DestroyChildren();
    cBaseView.Release();
    WaitInputRelease();
    return (int)cBaseView.GetModalResult();
}

// FUNCTION: DK4HD 0x140144340
int ShowStringMenu(const char** ppszItems, int nCount, const SMenuOption* pOption) {
    (void)pOption;
    int nRet = -1;
    if (nCount > 0) {
        CStringMenuData cStringMenuData(nCount, ppszItems, NULL);
        nRet = ShowMenu(&cStringMenuData);
    }
    return nRet;
}

// FUNCTION: DK4HD 0x1401443f0
int ShowElementalMenu(const SElementalMenuItem* pItems, int nCount, const SMenuOption* pOption) {
    int nRet = -1;
    if (nCount > 0) {
        CElementalMenuData cSimpleMenuData(nCount, pItems, pOption);
        nRet = ShowMenu(&cSimpleMenuData);
    }
    return nRet;
}
