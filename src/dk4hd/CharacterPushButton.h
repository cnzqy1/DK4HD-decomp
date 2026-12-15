#pragma once

#include "View.h"
#include "Character.h"

class CCharacterPushButton : public CPushButton, public CCharacter {
public:
    CCharacterPushButton();
    virtual ~CCharacterPushButton();

    virtual void Release();
    virtual void Move(const POINT& pos);

    BOOL Create(const POINT& pos, int nCharId, int nPriority, intptr_t nId, CView* pParent);
    BOOL Create(const RECT& rc, int nCharId, int nPriority, intptr_t nId, CView* pParent);

    POINT m_posOffset; // +0xA8
};
static_assert(sizeof(CCharacterPushButton) == 0x168, "CCharacterPushButton size");
static_assert(offsetof(CCharacterPushButton, m_posOffset) == 0xA8, "CCharacterPushButton::m_posOffset");
