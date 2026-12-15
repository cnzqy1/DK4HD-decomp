#pragma once

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include "dk4_types.h"

class CDllManager {
public:
    CDllManager(int nWorld);
    CDllManager();
    virtual ~CDllManager();

    const FixFleet* GetFixFleet(int nScenario);
    const FixForce* GetFixForce(int nScenario);
    const FixItem* GetFixItem(int nScenario);
    const FixPerson* GetFixPerson(int nScenario);
    const FixTown* GetFixTown(int nScenario);

    void Load(int nWorld);
    void Free();

    HMODULE m_hModule; // +0x08
};
static_assert(sizeof(CDllManager) == 0x10, "CDllManager size must be 0x10");
