#pragma once

#include <stddef.h>
#include <stdint.h>

class CTownScene;

class CMpDock {
public:
    CMpDock();
    virtual ~CMpDock();

    void Enter(CTownScene* pTownScene);

private:
    enum EDockMenu {
        DOCK_MENU_CHANGE_SHIP = 0,
    };

    void AppointCaptain();
    void CreateProxyFleet();
    void OrganizeProxyFleet();
    void DisbandProxyFleet();
    EDockMenu SelectMenu();

public:
    CTownScene* m_pTownScene; // +0x08
};
static_assert(sizeof(CMpDock) == 0x10, "CMpDock size must be 0x10");
static_assert(offsetof(CMpDock, m_pTownScene) == 0x08, "CMpDock::m_pTownScene offset");
