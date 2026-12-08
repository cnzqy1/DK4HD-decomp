#pragma once

#include <stddef.h>
#include <stdint.h>

class CTownScene;

class CPalace {
public:
    CPalace();
    virtual ~CPalace();

    void Enter(CTownScene* pTownScene);

private:
    enum EPalaceMenu {
        PALACE_MENU_CONTRACT = 0,
    };

    void Contract();
    void MilitaryInvest();
    void Present();
    void DepositItem();
    void WithdrawItem();
    EPalaceMenu SelectMenu();
    void UseLetter();

public:
    CTownScene* m_pTownScene; // +0x08
};
static_assert(sizeof(CPalace) == 0x10, "CPalace size must be 0x10");
static_assert(offsetof(CPalace, m_pTownScene) == 0x08, "CPalace::m_pTownScene offset");
