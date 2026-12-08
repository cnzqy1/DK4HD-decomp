#include "Base/UiLayout.h"

#include "CharacterPushButton.h"

// FUNCTION: DK4HD 0x140075a50
void SetRectHeight(RECT& rc, int nHeight) {
    rc.bottom = rc.top + nHeight;
}

// FUNCTION: DK4HD 0x140075b90
void SetRectWidth(RECT& rc, int nWidth) {
    rc.right = rc.left + nWidth;
}

// FUNCTION: DK4HD 0x1400750f0
CCharacterPushButton::CCharacterPushButton() {
    m_posOffset.x = 0;
    m_posOffset.y = 0;
}

// FUNCTION: DK4HD 0x1400752e0
CCharacterPushButton::~CCharacterPushButton() {
}

// FUNCTION: DK4HD 0x140075530
BOOL CCharacterPushButton::Create(const POINT& pos, int nCharId, int nPriority, intptr_t nId, CView* pParent) {
    CCharacter::Create(nCharId, nPriority);
    CRect rcCharacter = CModelFlatSprite::GetRect();
    RECT rc;
    rc.left = pos.x;
    rc.top = pos.y;
    SetRectWidth(rc, GetRectWidth(rcCharacter));
    SetRectHeight(rc, GetRectHeight(rcCharacter));
    CRectView::Create(rc, nId, pParent);
    CPoint pos2 = GetScreenPos();
    CModelFlatSprite::SetPos(pos2);
    CSprite::SetVisible(TRUE);
    return TRUE;
}

// FUNCTION: DK4HD 0x140075730
BOOL CCharacterPushButton::Create(const RECT& rc, int nCharId, int nPriority, intptr_t nId, CView* pParent) {
    CCharacter::Create(nCharId, nPriority);
    CRect rcCharacter = CModelFlatSprite::GetRect();
    m_posOffset.x = (GetRectWidth(rc) - GetRectWidth(rcCharacter)) / 2;
    m_posOffset.y = (GetRectHeight(rc) - GetRectHeight(rcCharacter)) / 2;
    CRectView::Create(rc, nId, pParent);
    CPoint posChar = GetScreenPos();
    posChar.x += m_posOffset.x;
    posChar.y += m_posOffset.y;
    CModelFlatSprite::SetPos(posChar);
    CSprite::SetVisible(TRUE);
    return TRUE;
}

// FUNCTION: DK4HD 0x1400759a0
void CCharacterPushButton::Release() {
    CView::Release();
    CCharacter::Destroy();
}

// FUNCTION: DK4HD 0x140075a90
void CCharacterPushButton::Move(const POINT& pos) {
    CRectView::Move(pos);
    CPoint posChar = GetScreenPos();
    posChar.x += m_posOffset.x;
    posChar.y += m_posOffset.y;
    CModelFlatSprite::SetPos(posChar);
}
