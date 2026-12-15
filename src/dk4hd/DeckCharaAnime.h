#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Character.h"

class CDeckShipView;

class CDeckCharaAnime {
public:
    CDeckCharaAnime();
    virtual ~CDeckCharaAnime();

    void CreateChara(int nAction);
    BOOL Create();
    void Destroy();
    void FadeIn();

    CDeckShipView* m_pDeckShipView;   // +0x08
    CCharacterManager m_CharaManager; // +0x10
};
static_assert(sizeof(CDeckCharaAnime) == 0x2B0, "CDeckCharaAnime size must be 0x2B0");
static_assert(offsetof(CDeckCharaAnime, m_pDeckShipView) == 0x08, "CDeckCharaAnime::m_pDeckShipView");
static_assert(offsetof(CDeckCharaAnime, m_CharaManager) == 0x10, "CDeckCharaAnime::m_CharaManager");

void PlayDeckCharaAnime();
const char* GetDeckCharaMessage(int ePerson, int nMode);
