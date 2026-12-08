#pragma once

#include <stddef.h>
#include <stdint.h>
#include "Base/BaseTypes.h"

struct SGameSeed;

enum EScenario {
    SCENARIO_MIN      = 0,
    SCENARIO_PK_START = 4, // the first World1.dll scenario (GameMenu.cpp)
    NUM_SCENARIO      = 7,
    SCENARIO_NONE     = 8,
};

BOOL SelectScenario(SGameSeed* pSeed);
EScenario ShowScenarioMenu(const BOOL* pbEnable);
